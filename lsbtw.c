#include <stdio.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>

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

            printf("%s %s %s %s\n", uname, gname, path, entry->d_name);
        }
        else printf("%s\n", entry->d_name);
    }

    closedir(dir);

    return 0;
}
