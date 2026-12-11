# Smart Lock Remote

Firmware berbasis PlatformIO untuk sistem kontrol dan remote *smart lock* (kunci pintar). Proyek ini dirancang untuk mengelola akses penguncian secara jarak jauh dengan arsitektur kode yang modular dan mudah dikembangkan.

---

## Fitur Utama

- **Kontrol Jarak Jauh**: Mengunci dan membuka kunci secara nirkabel.
- **Arsitektur Modular**: Pemisahan kode yang rapi antara konfigurasi, *library* internal, dan kode utama berbasis PlatformIO.
- **Siap Pengujian**: Dilengkapi direktori khusus untuk *unit testing* perangkat keras maupun logika program.

---

## Struktur Proyek

```text
smart_lock_remote/
├── .vscode/          # Konfigurasi editor dan environment VS Code
├── include/          # File header proyek (.h)
├── lib/              # Library privat atau modul khusus proyek
├── src/              # Kode sumber utama (main.cpp, dsb.)
├── test/             # Kode pengujian (unit tests)
├── .gitignore        # Daftar file/folder yang diabaikan Git
└── platformio.ini    # Konfigurasi board, framework, dan dependensi PlatformIO
```

---

## Prasyarat

Sebelum memulai, pastikan perangkat lunak berikut sudah terpasang:

- [Visual Studio Code](https://code.visualstudio.com/)
- Ekstensi [PlatformIO IDE](https://platformio.org/install/ide?install=vscode)
- Driver USB-to-Serial yang sesuai dengan mikrokontroler yang digunakan (misalnya CP210x atau CH340)

---

## Instalasi & Penggunaan

1. **Clone repositori ini**
   ```bash
   git clone https://github.com/antho-firuze/smart_lock_remote.git
   cd smart_lock_remote
   ```

2. **Buka di VS Code**
   Buka folder proyek menggunakan Visual Studio Code. PlatformIO akan secara otomatis membaca file `platformio.ini` dan mengunduh *toolchain* serta dependensi yang diperlukan.

3. **Sesuaikan Konfigurasi (Opsional)**
   Periksa file `platformio.ini` serta file header di dalam folder `include/` untuk menyesuaikan jenis *board*, pin GPIO, atau kredensial jaringan (jika menggunakan Wi-Fi/BLE).

4. **Compile & Upload ke Perangkat**
   - Klik ikon **Build** (tanda centang) di bilah bawah PlatformIO untuk mengompilasi kode.
   - Hubungkan mikrokontroler ke komputer melalui kabel USB.
   - Klik ikon **Upload** (tanda panah kanan) untuk mengunggah firmware ke perangkat.

5. **Monitor Serial**
   Buka **Serial Monitor** di PlatformIO untuk melihat log status dan proses *debugging* secara langsung.

---

## Kontribusi

Kontribusi sangat terbuka untuk pengembangan fitur maupun perbaikan *bug*:

1. *Fork* repositori ini.
2. Buat *branch* fitur baru (`git checkout -b fitur-baru`).
3. *Commit* perubahan Anda (`git commit -m 'Menambahkan fitur baru'`).
4. *Push* ke *branch* tersebut (`git push origin fitur-baru`).
5. Buat *Pull Request*.

---

## Lisensi

Proyek ini didistribusikan di bawah lisensi MIT. Silakan lihat file `LICENSE` untuk informasi lebih lanjut.
