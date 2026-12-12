# Mega OS++ User Manual

Selamat datang di Mega OS++, sistem operasi *next-generation* untuk perangkat berbasis ATmega2560 (Arduino Mega). Sistem ini dirancang untuk memberikan fleksibilitas tinggi dalam mengelola periferal perangkat keras dan menjalankan skrip otomasi dengan antarmuka berbasis *shell*.

## Cara Mengakses Sistem
Anda dapat berinteraksi dengan Mega OS++ melalui dua cara:
1.  **Serial Monitor**: Terhubung langsung via kabel USB (baud rate 9600).
2.  **Telnet**: Terhubung melalui jaringan Ethernet pada port 23.

Saat sistem siap, Anda akan melihat prompt: `user@megaos:/$`

---

## Daftar Fitur & Perintah
Berikut adalah perintah yang dapat Anda gunakan di terminal:

### Sistem & Informasi
*   `uname`    : Menampilkan informasi versi OS dan arsitektur sistem.
*   `uptime`   : Menampilkan durasi waktu sistem telah berjalan (detik).
*   `mem`      : Menampilkan sisa memori SRAM yang tersedia.
*   `help`     : Daftar semua perintah.
*   `reboot`   : Reset sistem.

### Manajemen File & Direktori (SD Card)
*   `ls`       : Menampilkan daftar file dan direktori pada SD Card.
*   `pwd`      : Lokasi direktori saat ini.
*   `cd`       : Berpindah direktori.
*   `cat <path>` : Menampilkan isi file teks atau membaca data dari perangkat VFS.
*   `rm <file>`  : Menghapus file dari SD Card.

### Manajemen Periferal (VFS)
Sistem menggunakan Virtual File System (VFS) untuk berinteraksi dengan perangkat keras:
*   **GPIO**: Baca/Tulis status pin digital.
    *   `cat /gpio/13` : Membaca status pin 13.
    *   `echo 1 > /gpio/13` : Mengatur pin 13 ke HIGH.
*   **ADC**: Membaca sensor analog.
    *   `cat /adc/0` : Membaca nilai dari pin analog A0.
*   **PWM**: Output PWM.
    *   `pwm <pin> <val>` : Output PWM (0-255).
*   **EEPROM**: Menyimpan data permanen.
    *   `cat /eeprom/10` : Membaca nilai di alamat 10.
    *   `echo 255 > /eeprom/10` : Menyimpan nilai 255 ke alamat 10.
*   **Pin Mode**:
    *   `pinmode <pin> <mode>` : Set mode pin (in/out/pullup).

### Jaringan
*   `ifconfig` : Menampilkan alamat IP perangkat.
*   `ping <host>` : Melakukan pengecekan latensi koneksi ke server.
*   `tcpcheck` : Test koneksi TCP.
*   `curl <GET|POST> <host> <path> [body]` : Melakukan request HTTP sederhana.

### Skrip Otomasi
Anda dapat menjalankan skrip `.sh` yang disimpan di SD Card dengan perintah:
*   `sh <filename>` : Mengeksekusi skrip otomasi.
    *   Mendukung struktur `loop <N> { ... }` untuk perulangan.
    *   Mendukung kondisi `if [ <cond> ]`.
*   **Interrupt**: Tekan `Ctrl+C` (ASCII 0x03) pada serial untuk membatalkan skrip yang sedang berjalan secara instan.

---
## Catatan Teknis
1.  **SPI Safety:** Sistem mengelola CS pin secara otomatis (SD = 4, ETH = 10, SS = 53).
2.  **SRAM Guard:** Jika sistem menunjukkan error `Err: 1` (ERR_LOW_MEM), artinya penggunaan memori mendekati batas aman (512 bytes).
3.  **Boot Flow:** Sistem otomatis mencari `/boot.sh` saat startup jika kartu SD berhasil di-mount.

*Mega OS++ dirancang untuk memberikan kendali penuh pada perangkat keras Anda dengan kemudahan pengelolaan sistem berbasis file.*

