#ifndef __CHRONOS_ORCHESTRATOR_H
#define __CHRONOS_ORCHESTRATOR_H

#include "chronos_vault.h"

/* * Komut Seti (Minimalist & Dahice):
 * Her komut sadece 8 bit (1 byte) uzunluğundadır.
 */
#define CMD_SYS_INFO 0xA1      // Sistem bilgilerini sızdır
#define CMD_NET_SNIFF 0xB2     // Ağ trafiğini 10 saniye izle
#define CMD_SHADOW_RUN 0xC3    // Bellek içi gizli payload'u tetikle
#define CMD_SELF_DESTRUCT 0xFF // Tüm izleri sil ve çık

typedef struct {
  __u8 opcode;
  void (*handler)(void);
} command_t;

/* * Operasyonel Mantık:
 * Komutların bellekteki karşılıklarını tutan sessiz tablo.
 */
void handle_sys_info(void);
void handle_net_sniff(void);
void handle_shadow_run(void);
void handle_self_destruct(void);

#endif