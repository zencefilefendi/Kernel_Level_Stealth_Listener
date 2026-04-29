# --- Project Chronos-Vanish: Tactical Build ---

CC = gcc
CLANG = clang
USER_CFLAGS = -O2 -Wall -lbpf
BPF_CFLAGS = -target bpf -O2 -g

# Dosya Grupları
USER_SRCS = chronos_main.c chronos_decoder.c chronos_executor.c \
            chronos_orchestrator.c chronos_stealth.c chronos_shredder.c \
            chronos_ghost_out.c
BPF_SRC = chronos_monitor.c

# Çıktılar
USER_BIN = chronos_ghost
BPF_OBJ = chronos_monitor.o

all: $(BPF_OBJ) $(USER_BIN)

# Kernel Katmanı
$(BPF_OBJ): $(BPF_SRC)
	@echo "[*] Dövülüyor (Kernel): $@"
	$(CLANG) $(BPF_CFLAGS) -c $< -o $@

# Brain Katmanı (Tüm modüller birleşiyor)
$(USER_BIN): $(USER_SRCS)
	@echo "[*] İnşa ediliyor (Brain): $@"
	$(CC) $(USER_SRCS) $(USER_CFLAGS) -o $@

clean:
	@echo "[!] Olay yeri temizleniyor..."
	rm -f $(USER_BIN) $(BPF_OBJ)

.PHONY: all clean
