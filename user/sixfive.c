#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"

char space[] = {" -\r\t\n./,"};
char num[] = {"0123456789"};
char str[512];

void multiple(char* buf, int n)
{
  if (n == 0) return;
  for(int i = 0; i < n; ++i) {
    if (!strchr(num, buf[i])) {
        return;
    }
  }

  buf[n] = '\0';
  int i = atoi(buf);
  if (i % 5 == 0 || i % 6 == 0) {
      printf("%d\n", i);
  }
}

void sixfive(int fd) {
  int n;
  int s = 0;
  char buf[64];

  while ((n = read(fd, buf, sizeof(buf))) > 0) {
    for (int i = 0; i < n; ++i) {
      if (strchr(space, buf[i])) {
        multiple(str, s);
        s = 0;
      } else {
        if (s < sizeof(str) - 1) {
          str[s++] = buf[i];
        } else {
          fprintf(2, "sixfive: string buffer overflow\n");
          s = 0;
        }
      }
    }
  }
  if (n < 0) {
    fprintf(2, "sixfive: read error\n");
    exit(1);
  }
  multiple(str, s);
}

int main(int argc, char *argv[]) {
  if (argc <= 1) {
    exit(0);
  }
  int fd;

  for (int i = 1; i < argc; ++i) {
    if ((fd = open(argv[i], O_RDONLY)) < 0) {
      fprintf(2, "sixfive: cannot open %s\n", argv[1]);
      exit(1);
    }
    sixfive(fd);
    close(fd);
  }

  exit(0);
}