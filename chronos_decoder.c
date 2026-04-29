#include "chronos_vault.h"
#include "chronos_orchestrator.h"
#include <bpf/libbpf.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

// Basit bir Üstel Hareketli Ortalama (EMA) ile gürültü filtreleme
static __u64 baseline_iat = 0;
static const float alpha = 0.1; // Gürültüye adaptasyon hızı

static int handle_event(void *ctx, void *data, size_t data_sz) {
  const struct chronos_event *e = data;
  static __u32 bit_buffer = 0;
  static int bit_count = 0;
  static enum chronos_state current_state = STATE_SYNCING;
  static __u8 current_opcode = 0;

  // İlk paketlerde baz hattını (baseline) oluştur
  if (baseline_iat == 0) {
    baseline_iat = e->delta_ns;
    return 0;
  }

  // Dinamik baz hattı güncelleme (Ağdaki doğal dalgalanmaya uyum sağlar)
  baseline_iat = (unsigned long long)((alpha * e->delta_ns) +
                                      ((1 - alpha) * baseline_iat));

  // Bit Kararı: Eşik değerinin üzerinde bir sapma var mı?
  int bit = (e->delta_ns > baseline_iat + IAT_THRESHOLD_NS) ? 1 : 0;

  if (current_state == STATE_SYNCING) {
    // Bitleri birleştir ve Preamble (Açılış Sekansı) ara
    bit_buffer = (bit_buffer << 1) | bit;

    if (bit_buffer == SYNC_PREAMBLE) {
      printf("[!] Sinyal Yakalandı: Senkronizasyon Başarılı. Opcode bekleniyor...\n");
      current_state = STATE_RECEIVING;
      bit_count = 0;
      current_opcode = 0;
    }
  } else if (current_state == STATE_RECEIVING) {
    // 8 bitlik Opcode'u topla
    current_opcode = (current_opcode << 1) | bit;
    bit_count++;

    if (bit_count == 8) {
      printf("[*] Opcode Başarıyla Çözüldü: 0x%02X\n", current_opcode);
      
      /* DAHİCE KÖPRÜ (The Bridge): 
       * Opcode elde edildiği an, JIT/Shadow işlemlerini yönetecek olan
       * Orchestrator'a doğrudan sevk edilir. Ana döngü kesintiye uğramaz.
       */
      route_command(current_opcode);

      // İşlem bitince dinleme moduna (Idle/Sync) geri dön
      current_state = STATE_SYNCING;
      bit_buffer = 0;
    }
  }

  return 0;
}

int main(int argc, char **argv) {
  // Pinlenmiş haritaya bağlan (FD'yi doğrudan kernel'dan alıyoruz)
  int map_fd = bpf_obj_get("/sys/fs/bpf/chronos_maps/events_ringbuf");
  if (map_fd < 0) {
    fprintf(stderr, "[-] Hata: Kernel haritasına erişilemedi. Kurulum betiğini çalıştırdın mı?\n");
    return 1;
  }

  struct ring_buffer *rb = NULL;

  // Ring Buffer kurulumu (eBPF map FD'si üzerinden)
  rb = ring_buffer__new(map_fd, handle_event, NULL, NULL);
  if (!rb) {
    fprintf(stderr, "[-] Hata: Ring buffer oluşturulamadı.\n");
    return 1;
  }

  printf("[*] Chronos Dinleyici Aktif. Ağ gürültüsü analiz ediliyor...\n");
  while (1) {
    ring_buffer__poll(rb, 100); // 100ms zaman aşımı ile polleme
  }

  return 0;
}