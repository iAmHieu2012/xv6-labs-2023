#include "kernel/types.h"
#include "user/user.h"
#include "kernel/memlayout.h"
int main() {
    int a = getpid();
    int b = ugetpid();
    printf("getpid() = %d\n", a);
    printf("ugetpid() = %d\n", b);
    if (a == b)
        printf("Same\n");
    else
        printf("Different\n");
    exit(0);
}