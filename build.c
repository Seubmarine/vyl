// printf
#include <stdio.h>

// readdir
#include <dirent.h>
#include <sys/types.h>

// Stat
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>

// strlen and memcpy l
#include <stdlib.h>
#include <string.h>

char *str_append(char *a, char *b) {
    size_t a_len = strlen(a);
    size_t b_len = strlen(b);
    if (a == NULL) {
        a = malloc(b_len);
    } else {
        a = realloc(a, a_len + b_len + 1);
    }
    memcpy(a + a_len, b, b_len);
    a[a_len + b_len] = '\0';
    return a;
}

struct SourceObject {
    char *src;
    char *obj;
};

typedef struct BuildInfo {
    char *include_file[256];
    size_t include_file_count;

    char *source_file[256];
    char *object_file[256];
    size_t source_file_count; // There should be as much source_file as there is
                              // object_file

    char *folder_file[256];
    size_t folder_file_count;
    char *executable_str;
    int shell_error;
} BuildInfo;

char *strjoin_sep(char *s1, char *sep, char *s2) {
    char *src_new = NULL;
    src_new = strdup(s1);
    src_new = str_append(src_new, sep);
    src_new = str_append(src_new, s2);
    return src_new;
}

void recursive_search(BuildInfo *info, char *folder) {

    int folder_already_in_include = 0;
    DIR *current_dir = opendir(folder);
    if (!current_dir) {
        printf("build: opendir failed with %s\n", folder);
        return;
    }
    while (1) {
        struct dirent *dir = readdir(current_dir);
        if (dir == NULL) {
            break;
        }
        if (dir->d_name[0] == '.') {
            if (dir->d_name[1] == '.' || dir->d_name[1] == '\0') {
                continue;
            }
        }

        char *file_name = strjoin_sep(folder, "/", dir->d_name);

        struct stat file_stat;
        int stat_return = stat(file_name, &file_stat);
        if (stat_return == -1) {
            continue;
        }

        // Recursively search every directory from src
        if (S_ISDIR(file_stat.st_mode)) {
            info->folder_file[info->folder_file_count++] = file_name;
            recursive_search(info, file_name);
            continue;
        }

        char *extension = strrchr(file_name, '.');
        if (extension == NULL) {
            printf("file %s doesn't have any extention\n", file_name);
            continue;
        }
        extension++;
        if (extension[0] == 'c') {
            info->source_file[info->source_file_count++] = file_name;
        } else if (extension[0] == 'h') {
            free(file_name);
            if (folder_already_in_include) {
                continue;
            }
            info->include_file[info->include_file_count++] = folder;
            folder_already_in_include = 1;
        }
    }
    closedir(current_dir);
}

void mkdir_object_directory(BuildInfo *info) {
    mkdir("obj", 0755);
    for (size_t i = 0; i < info->folder_file_count; i++) {
        char *folder_str = info->folder_file[i];
        memmove(folder_str, "obj", 3);
        mkdir(folder_str, 0755);
    }
}

char *flags = "-g3 ";

void compile(BuildInfo *info) {

    int executable_need_recompilation = 0;
    for (size_t i = 0; i < info->source_file_count; i++) {
        char *src_str = info->source_file[i];
        char *obj_str = strdup(src_str);
        memmove(obj_str, "obj", 3);
        obj_str[strlen(obj_str) - 1] = 'o';
        info->object_file[i] = obj_str;
        struct stat src_stat = {};
        struct stat obj_stat = {};

        int src_stat_return = stat(src_str, &src_stat);
        int obj_stat_return = stat(obj_str, &obj_stat);

        // printf("obj_stat: %i\n", obj_stat_return);
        // printf("src: %lu, obj: %lu\n", src_stat.st_mtime, obj_stat.st_mtime);
        // printf("diff: %lu\n", obj_stat.st_mtime - src_stat.st_mtime);

        if (obj_stat_return == -1 || src_stat.st_mtime > obj_stat.st_mtime) {
            char command[8192];

            sprintf(command, "gcc %s -c %s -o %s", flags, src_str, obj_str);
            printf("%s\n", command);
            int shell_return = system(command);
            if (info->shell_error == 0) {
                info->shell_error = shell_return;
            }
            executable_need_recompilation = 1;
        } else {
            printf("build: nothing to do \"%s\" is older than \"%s\"\n",
                   src_str, obj_str);
        }
    }

    if (!executable_need_recompilation) {
        return;
    }
    char *includes = "";
    for (size_t i = 0; i < info->include_file_count; i++) {
        includes = strjoin_sep(includes, " -I ", info->include_file[i]);
    }

    char *objs = "";
    for (size_t i = 0; i < info->source_file_count; i++) {
        // src file should be transformed from "src/..." "to obj/..."
        objs = strjoin_sep(objs, " ", info->object_file[i]);
        // printf("obj : %s\n", info->object_file[i]);
        // printf("objs: %s\n", objs);
    }

    if (info->shell_error != 0) {
        printf("build: can't make \"%s\" because of source code error \n",
               info->executable_str);
        return;
    }

    char command[8192];
    sprintf(command, "gcc %s %s %s -o %s", flags, includes, objs,
            info->executable_str);
    printf("%s\n", command);
    system(command);
}

void build_info_free(BuildInfo *info) {
    for (size_t i = 0; i < info->folder_file_count; i++) {
        free(info->folder_file[i]);
    }
    for (size_t i = 0; i < info->source_file_count; i++) {
        free(info->source_file[i]);
        free(info->object_file[i]);
    }
}

int main(int argc, char **argv) {

    if (argc < 2) {
        printf("build: missing name for the executable\n");
        return 1;
    }

    BuildInfo info = {};
    info.executable_str = argv[1];
    recursive_search(&info, "src");
    mkdir_object_directory(&info);
    compile(&info);
    build_info_free(&info);
    // if (info.shell_error == 0) {
    //     char *command = strjoin_sep("./", "", info.executable_str);
    //     system(command);
    // }
}