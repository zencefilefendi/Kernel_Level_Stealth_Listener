#ifndef __CHRONOS_CRYPT_H
#define __CHRONOS_CRYPT_H

/* * XOR Anahtarı:
 * Her operasyon için bu anahtarı değiştirmek, imzayı (signature) değiştirir.
 */
#define XOR_KEY 0x42

/**
 * Basit XOR Obfuscator:
 * Metni yerinde (in-place) şifreler/çözer.
 */
static inline void xcrypt(char *data, size_t len) {
  for (size_t i = 0; i < len; i++) {
    data[i] ^= XOR_KEY;
  }
}

/* * Dahice Bir Macro:
 * Statik metinleri tanımlarken doğrudan xcrypt ile kullanacağız.
 * Örn: DECRYPT_STR(fake_name, "\x6d\x2b\x20\x2d\x27\x2f\x26\x2b");
 */

#endif