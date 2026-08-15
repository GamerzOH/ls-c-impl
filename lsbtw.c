#include <stdio.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

// target --
// total 28K
// drwxrwxrwx 1 shreyo shreyo  512 Aug  4 11:44 .
// drwxrwxrwx 1 shreyo shreyo  512 Aug  4 04:39 ..
// -rwxrwxrwx 1 shreyo shreyo   63 Aug  3 06:06 build.sh
// drwxrwxrwx 1 shreyo shreyo  512 Aug  3 07:58 .git
// -rwxrwxrwx 1 shreyo shreyo  463 Aug  3 06:27 .gitignore
// -rwxrwxrwx 1 shreyo shreyo 1.1K Aug  3 06:27 LICENSE
// -rwxrwxrwx 1 shreyo shreyo  17K Aug  3 07:53 lsbtw
// -rwxrwxrwx 1 shreyo shreyo 1.5K Aug  3 07:57 lsbtw.c
// -rwxrwxrwx 1 shreyo shreyo   67 Aug  3 06:27 README.md
// permissions - hardlink count - owner - group - last modification time - filename/dirname

void time_set(struct stat st, char* str) {
    struct timespec time_s = st.st_mtim;
    struct tm* time_int = localtime(&time_s.tv_sec);
    strftime(str, sizeof(char)*28, "%b\t%d %H:%M", time_int);
}

void mode_set(mode_t mode, char* str) {
    //file type
    if (S_ISDIR(mode)) str[0]='d';
    else if (S_ISLNK(mode)) str[0]='l';
    else if (S_ISFIFO(mode)) str[0]='p';
    else if (S_ISSOCK(mode)) str[0]='s';
    else if (S_ISBLK(mode)) str[0]='b';
    else if (S_ISCHR(mode)) str[0]='c';
    else                    str[0]='-';

    str[1] = (mode&S_IRUSR)?'r':'-';
    str[2] = (mode&S_IWUSR)?'w':'-';
    str[3] = (mode&S_IXUSR)?'x':'-';
    str[4] = (mode&S_IRGRP)?'r':'-';
    str[5] = (mode&S_IWGRP)?'w':'-';
    str[6] = (mode&S_IXGRP)?'x':'-';
    str[7] = (mode&S_IROTH)?'r':'-';
    str[8] = (mode&S_IWOTH)?'w':'-';
    str[9] = (mode&S_IXOTH)?'x':'-';
    str[10] = '\0';
}

int main(int argc, char *argv[]) {
    int show_all = 0;
    int show_details = 0;

    int opt;

    while ((opt = getopt(argc, argv, "al"))!=-1) {
        switch(opt) {
            case 'a':
                show_all=1;
                break;
            case 'l':
                show_details=1;
                break;
            default:
                fprintf(stderr, "usage: %s [-al] [path]\n", argv[0]);
                return 1;
        }
    }

    const char* path = (optind<argc)?argv[optind]:".";

    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return 1;
    }

    struct dirent *entry;

    while ((entry=readdir(dir))!=NULL) {
        if (!show_all && entry->d_name[0]=='.') continue;
        else if (show_details) {
            char fullpath[4096];
            snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);

            struct stat st;
            if (lstat(fullpath, &st)<0) {
                perror(entry->d_name);
                return 1;
            }

            struct passwd *pw = getpwuid(st.st_uid);
            struct group *gr = getgrgid(st.st_gid);
            const char *uname = pw?pw->pw_name:"?";
            const char *gname = gr?gr->gr_name:"?";

            char permissions[11];

            mode_t filemode = st.st_mode;

            mode_set(filemode, permissions);
            char time_str[64];
            time_set(st, time_str);

            // printf("%s %ld %s %s %s\n", permissions, st.st_nlink, uname, gname, entry->d_name);
            printf("%s %ld %s %s %s %s\n", permissions, st.st_nlink, uname, gname, time_str, entry->d_name);
        }
        else printf("%s\n", entry->d_name);z
    }

    closedir(dir);

    return 0;
}
