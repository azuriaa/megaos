# Mega OS v0.1

`MegaOS` adalah serial shell modular, memory-safe, dan sistem runner script yang dirancang khusus untuk platform **Arduino Mega 2560** dengan ekspansi Ethernet dan SD Card. Sistem ini dirancang untuk beroperasi dengan batasan SRAM yang ketat (8KB) dan mendukung akses perintah melalui Serial Monitor maupun Telnet.

## Fitur Utama
- **Memory-Safe:** Tanpa penggunaan `String` dinamis, menggunakan *fixed buffer* dan `F()` macros.
- **Unified Stream:** Perintah yang sama berfungsi untuk Serial dan Telnet melalui `Print&`.
- **Modular:** Kode terbagi berdasarkan sistem (Guard, Shell, FS, I/O, Network).
- **Scripting:** Mendukung `.sh` script dengan *recursion depth guard*.

## Daftar Perintah (Command Table)

| Kategori | Perintah | Deskripsi | Contoh Penggunaan |
| :--- | :--- | :--- | :--- |
| **System** | `help` | Daftar semua perintah | `help` |
| | `uname` | Info versi sistem | `uname` |
| | `uptime` | Waktu aktif sistem (detik) | `uptime` |
| | `mem` | Sisa SRAM tersedia | `mem` |
| | `reboot` | Reset sistem | `reboot` |
| **FS** | `ls` | Daftar isi direktori | `ls` |
| | `pwd` | Lokasi direktori saat ini | `pwd` |
| | `cd` | Berpindah direktori | `cd` |
| | `sh` | Menjalankan script file | `sh boot.sh` |
| **I/O** | `pinmode` | Set mode pin (in/out/pullup) | `pinmode 13 out` |
| | `gpio` | Operasi pin digital | `gpio write 13 1`, `gpio read 13` |
| | `pwm` | Output PWM (0-255) | `pwm 9 128` |
| | `adc` | Baca input analog | `adc 14` (A0) |
| **Net** | `ifconfig` | Tampilkan IP lokal | `ifconfig` |
| | `tcpcheck` | Test koneksi TCP | `tcpcheck 192.168.1.1 80` |
| | `curl` | HTTP GET request | `curl google.com` |

## Cara Penggunaan Scripting (`.sh`)
Anda dapat membuat file teks pada kartu SD (format FAT16/32) dengan ekstensi `.sh`. Baris yang diawali dengan `#` akan dianggap sebagai komentar dan dilewati.

**Contoh isi `/init.sh`:**
```bash
# Setup output pin
pinmode 13 out
# Turn on LED
gpio write 13 1
# Log status
mem
```
Jalankan di shell: `sh init.sh`

## Catatan Teknis
1.  **SPI Safety:** Sistem mengelola CS pin secara otomatis (SD = 4, ETH = 10, SS = 53).
2.  **SRAM Guard:** Jika sistem menunjukkan error `Err: 1` (ERR_LOW_MEM), artinya penggunaan memori mendekati batas aman (512 bytes).
3.  **Boot Flow:** Sistem otomatis mencari `/boot.sh` saat startup jika kartu SD berhasil di-mount.
4.  **Telnet Access:** Akses shell melalui port 23 dengan koneksi telnet standar (misalnya `telnet <IP_ADDRESS> 23`).
