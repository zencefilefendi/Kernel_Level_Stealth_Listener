#ifndef __CHRONOS_VAULT_H
#define __CHRONOS_VAULT_H

/* macOS (Apple) IDE linting hatalarını çözmek için sahte tipler */
#ifdef __APPLE__
    #include <stdint.h>
    typedef uint8_t  __u8;
    typedef uint16_t __u16;
    typedef uint32_t __u32;
    typedef uint64_t __u64;
#else
    #include <linux/types.h>
#endif

/* * Zamanlama Parametreleri: 
 * Bu değerler ağın doğal 'jitter' değerine göre ince ayar gerektirir.
 */
#define IAT_THRESHOLD_NS 8000000    // 8ms: '1' ve '0' arasındaki ayrım noktası
#define SYNC_PREAMBLE    0xDEADBEEF // Senkronizasyon için beklenen bit dizisi
#define MAX_OPCODE_SIZE  1024       // 1KB kısıtlamasına sadık kalıyoruz

/* eBPF ve User-land arasında veri aktarımı için yapı */
struct chronos_event {
    __u64 delta_ns;    // İki paket arasındaki nanosaniye farkı
    __u32 packet_len;  // Paket boyutu (Gürültü analizi için kullanılabilir)
    __u32 cpu_id;      // Hangi CPU çekirdeğinde işlendiği
};

/* * Bit State Machine:
 * Zamanlamadan bitleri çıkarırken kullanılacak durumlar.
 */
enum chronos_state {
    STATE_IDLE,
    STATE_SYNCING,
    STATE_RECEIVING,
    STATE_EXECUTING
};

#endif
