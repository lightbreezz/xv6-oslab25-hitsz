#include "kernel/types.h"
#include "user.h"

int main(int argc, char *argv[]) {
    int c2f[2], f2c[2];
    // 增加错误检测
    // 函数声明：int pipe (int __pipedes[2]) 
    if(pipe(c2f) < 0 || pipe(f2c) < 0) {
        printf("pipe error\n");
        exit(-1); //返回错误码 -1
    }

    // fork
    int fork_status = fork();
    if(fork_status < 0) {
        printf("fork error\n");
        exit(-1); //返回错误码 -1
    }else if(fork_status == 0) { // child
        // c2f 写  f2c 读
        close(c2f[0]);
        close(f2c[1]);

        int ppid;
        read(f2c[0], &ppid, sizeof(ppid)); // ppid 存放的是父进程的pid
        printf("%d: received pong from pid %d\n", getpid(), ppid); 
        int cpid = getpid(); 
        write(c2f[1], &cpid, sizeof(cpid)); // cpid 存放的是子进程的pid

        close(c2f[1]); 
        close(f2c[0]); 

        exit(0);
    } else { // parent
        // c2f 读  f2c 写
        close(c2f[1]);
        close(f2c[0]);

        // 必须一个先写，一个先读，否则会死锁
        // 不然就添加一个初始状态，这个就比较麻烦
        int ppid = getpid(); 
        write(f2c[1], &ppid, sizeof(ppid)); // ppid 存放的是父进程的pid
        int cpid;
        read(c2f[0], &cpid, sizeof(cpid)); // cpid 存放的是子进程的pid
        printf("%d: received ping from pid %d\n", getpid(), cpid); 

        close(c2f[0]); 
        close(f2c[1]); 

        int status;
        wait(&status); // 其实使用 waitpid 更好
        exit(0);
    }

}