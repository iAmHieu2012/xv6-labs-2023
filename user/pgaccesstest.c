#include "kernel/param.h"
#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"

void simple_access_test();
void repeated_access_test();
void access_count_test();

int
main(int argc, char *argv[])
{
  simple_access_test();
  repeated_access_test();
  access_count_test();
  printf("pgaccesstest: all tests succeeded\n");
  exit(0);
}

char *testname = "???";

void
err(char *why)
{
  printf("pgaccesstest: %s failed: %s, pid=%d\n", testname, why, getpid());
  exit(1);
}

void
simple_access_test()
{
  char *buf;
  unsigned int abits;
  
  printf("simple_access_test starting\n");
  testname = "simple_access_test";
  
  buf = malloc(32 * PGSIZE);
  if (buf == 0)
    err("malloc failed");
  
  // Clear access bits first
  if (pgaccess(buf, 32, &abits) < 0)
    err("pgaccess failed");
  
  // Access a few pages
  buf[PGSIZE * 1] += 1;
  buf[PGSIZE * 3] += 1;
  buf[PGSIZE * 7] += 1;
  
  if (pgaccess(buf, 32, &abits) < 0)
    err("pgaccess failed");
  
  if (abits != ((1 << 1) | (1 << 3) | (1 << 7)))
    err("incorrect access bits set");
  
  free(buf);
  printf("simple_access_test: OK\n");
}

void
repeated_access_test()
{
  char *buf;
  unsigned int abits;
  
  printf("repeated_access_test starting\n");
  testname = "repeated_access_test";
  
  buf = malloc(32 * PGSIZE);
  if (buf == 0)
    err("malloc failed");
  
  // First access
  buf[0] += 1;
  buf[PGSIZE * 5] += 1;
  
  if (pgaccess(buf, 32, &abits) < 0)
    err("pgaccess failed");
  
  if (abits != ((1 << 0) | (1 << 5)))
    err("first access bits incorrect");
  
  // Second access - should be cleared
  if (pgaccess(buf, 32, &abits) < 0)
    err("pgaccess failed");
  
  if (abits != 0)
    err("access bits should be cleared after second pgaccess");
  
  // Access more pages
  buf[PGSIZE * 10] += 1;
  buf[PGSIZE * 20] += 1;
  
  if (pgaccess(buf, 32, &abits) < 0)
    err("pgaccess failed");
  
  if (abits != ((1 << 10) | (1 << 20)))
    err("third access bits incorrect");
  
  free(buf);
  printf("repeated_access_test: OK\n");
}

void
access_count_test()
{
  char *buf;
  unsigned int abits;
  int i;
  
  printf("access_count_test starting\n");
  testname = "access_count_test";
  
  buf = malloc(64 * PGSIZE);
  if (buf == 0)
    err("malloc failed");
  
  // Access every other page
  for (i = 0; i < 64; i += 2)
    buf[PGSIZE * i] += 1;
  
  if (pgaccess(buf, 64, &abits) < 0)
    err("pgaccess failed");
  
  // Verify all even-numbered pages are marked as accessed
  for (i = 0; i < 64; i++) {
    unsigned int expected = (i % 2 == 0) ? 1 : 0;
    unsigned int actual = (abits >> i) & 1;
    if (actual != expected)
      err("access bit mismatch");
  }
  
  free(buf);
  printf("access_count_test: OK\n");
}