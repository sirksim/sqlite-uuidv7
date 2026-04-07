#include <bits/types/struct_timeval.h>
#include <inttypes.h>
#include <sqlite3ext.h>
#include <stdio.h>
#include <stdlib.h>
SQLITE_EXTENSION_INIT1

#include <stdint.h>
#include <sys/random.h>
#include <sys/time.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

u64 unix_ts_ms() {
  struct timeval time;
  gettimeofday(&time, NULL);
  u64 milliseconds = (u64)(time.tv_sec * 1000ULL + time.tv_usec / 1000ULL);
  return milliseconds;
}

u64 bytes_to_u64(u8 *arr, int len) {
  u64 result = 0;
  for (int i = 0; i < len; i++) {
    result = (result << 8) | arr[i];
  }
  return result;
}

void print_slice(u8 *arr, int start, int len) {
  for (int i = 0; i < len; i++) {
    printf("%02X ", arr[start + i]);
  }
  printf("\n");
}

void gen_uuidv7(u8 *uuid) {
  u8 rdn[10];
  if (getrandom(rdn, sizeof rdn, GRND_RANDOM | GRND_NONBLOCK) == -1) {
    perror("Cannot get random bytes from urandom");
    exit(-1);
  }
  u64 time = unix_ts_ms();
  uuid[0] = (u8)(time >> 8 * 5);
  uuid[1] = (u8)(time >> 8 * 4);
  uuid[2] = (u8)(time >> 8 * 3);
  uuid[3] = (u8)(time >> 8 * 2);
  uuid[4] = (u8)(time >> 8 * 1);
  uuid[5] = (u8)(time >> 8 * 0);

  uuid[6] = (rdn[0] & 0x0F) | 0x70;
  uuid[7] = (u8)rdn[1];
  uuid[8] = (rdn[2] & 0x3F) | 0x80;
  uuid[9] = (u8)rdn[3];
  uuid[10] = rdn[4];
  uuid[11] = rdn[5];
  uuid[12] = rdn[6];
  uuid[13] = rdn[7];
  uuid[14] = rdn[8];
  uuid[15] = rdn[9];
}

void uuid_to_str(u8 uuid[16], char buf[37]) {
  const char hex[] = "0123456789ABCDEF";
  int i = 0, j = 0;
  const int dash_after[] = {4, 6, 8, 10, -1};
  int group = 0;
  for (i = 0; i < 16; i++) {
    buf[j++] = hex[uuid[i] >> 4];
    buf[j++] = hex[uuid[i] & 0x0F];
    if (dash_after[group] == i + 1) {
      buf[j++] = '-';
      group++;
    }
  }
  buf[36] = '\0';
}

int main(int argc, const char *argv[]) {
  u8 uuid[16];
  char buf[37];
  for (u8 i = 0; i < 3; i++) {
    gen_uuidv7(uuid);
    uuid_to_str(uuid, buf);
    printf("%s\n", buf);
  }
  return 0;
}
