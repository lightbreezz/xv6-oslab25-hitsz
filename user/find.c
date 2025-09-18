#include "kernel/types.h"
#include "user.h"

#include "kernel/stat.h"
#include "kernel/fs.h"

// 发现这个函数不需要
// char *fmtname(char *path) 

void find(char *path, char *filename) {
  char buf[512], *p; 
  int fd;
  struct dirent de;
  struct stat st;

  if ((fd = open(path, 0)) < 0) {
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  if (fstat(fd, &st) < 0) {
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

    if( st.type != T_DIR ) {
        fprintf(2, "find: %s is not a directory\n", path);
        exit(-1); // 退出并返回错误码 -1
    }

    if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf) {
        printf("find: path too long\n");
        exit(-1); // 退出并返回错误码 -1
    }
    
    strcpy(buf, path);
    p = buf + strlen(buf);
    *p++ = '/';
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
        if (de.inum == 0) continue;
        // 不查找 . 和 ..
        if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
            continue;
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;
        if (stat(buf, &st) < 0) {
            printf("find: cannot stat %s\n", buf);
            continue;
        }
        // 关键点：目录继续递归/一一比对，文件一一比对
        if(st.type == T_DIR) {
            if(strcmp(de.name, filename) == 0) {
                printf("%s\n", buf);
            }
            // 还是要继续查找
            find(buf, filename);
        } else if(strcmp(de.name, filename) == 0) {
            printf("%s\n", buf);
        }
    }
  close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: find <path> <filename>\n");
        exit(-1); // 退出并返回错误码 -1
    }
    char *path = argv[1];
    char *filename = argv[2];
    find(path, filename);
    exit(0);
}
