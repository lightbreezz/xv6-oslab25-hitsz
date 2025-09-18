#include "kernel/types.h"
#include "user.h"

int main(int argc, char *argv[]) {
    // 如果参数数量不对，提示错误并退出
  if (argc != 2) {
    printf("Sleep needs one argument!\n");
    exit(-1); // 退出并返回错误码 -1
  }
  // ticks 表示需要睡眠的时间
  int ticks = atoi(argv[1]);
  sleep(ticks);
  printf("(nothing happens for a little while)\n");
  exit(0);
}