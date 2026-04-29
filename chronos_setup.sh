#!/bin/bash

# --- Project Chronos: Tactical Deployment Script ---
INTERFACE="eth0" # Hedef ağ arayüzü
BPF_OBJ="chronos_monitor.o"
MAP_PATH="/sys/fs/bpf/chronos_maps"

echo "[*] Çekirdek seviyesi konuşlandırma başlatılıyor..."

# 1. BPF Dosya sistemini hazırla (Eğer yoksa)
if ! mount | grep -q /sys/fs/bpf; then
    sudo mount -t bpf bpf /sys/fs/bpf
fi

# 2. Eski kalıntıları temizle
sudo rm -rf $MAP_PATH
sudo mkdir -p $MAP_PATH

# 3. XDP Programını yükle ve haritaları pinle
# Bu komut eBPF haritalarını /sys/fs/bpf altına kalıcı olarak yerleştirir.
sudo ip link set dev $INTERFACE xdp obj $BPF_OBJ sec xdp

# 4. Haritaların FD (File Descriptor) erişimi için izinleri ayarla
sudo chmod -R 777 $MAP_PATH

echo "[+] Konuşlandırma başarılı. Haritalar $MAP_PATH adresinde sabitlendi."
echo "[>] Şimdi 'sudo ./chronos_ghost' komutu ile beyni başlatabilirsin."