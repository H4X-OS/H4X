


#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(int argc, char **argv) {
  if (argc != 2) return 2;
  FILE *f = fopen(argv[1], "wb");
  if (!f) return 1;
  uint8_t block[1024];
  memset(block, 0, sizeof(block));
  uint32_t header[4] = {0x48345831u, 1024u, 32u, 1u};
  memcpy(block, header, sizeof(header));
  fwrite(block, 1, sizeof(block), f);
  const char msg[] = "H4X filesystem image\n";
  fwrite(msg, 1, sizeof(msg) - 1, f);
  fclose(f);
  return 0;
}
