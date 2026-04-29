#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
 * Bellek Kazıma:
 * Kritik tampon bölgelerini (buffers) rastgele verilerle doldurur ve sıfırlar.
 */
void secure_wipe(void *ptr, size_t size) {
  if (!ptr)
    return;

  // Önce rastgele gürültü ile doldur (Analizi zorlaştırır)
  unsigned char *p = (unsigned char *)ptr;
  for (size_t i = 0; i < size; i++) {
    p[i] = rand() % 256;
  }

  // Sonra tamamen sıfırla
  explicit_bzero(ptr, size);
}

/**
 * Dosya İmhası:
 * Disk üzerindeki binary dosyasını silmeden önce üzerine yazar.
 */
void melt_binary(const char *filename) {
  FILE *f = fopen(filename, "r+b");
  if (f) {
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *junk = malloc(size);
    memset(junk, 0xAA, size); // Rastgele patern
    fwrite(junk, 1, size, f);
    fflush(f);
    free(junk);
    fclose(f);
  }
  unlink(filename); // Dosyayı diskten kaldır
}