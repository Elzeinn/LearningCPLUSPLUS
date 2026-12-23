#include <windows.h>
#include <cstdint>
#include <iostream>
#include <string>
#include <process.h>
#include <limits>
void PrintLastError(const char *step)
{
    std::cout << "[ERROR] " << step << " gagal. GetLastError = " << GetLastError() << "\n";
}

std::uintptr_t ParseHexAddress(const std::string &text)
{

    // TODO 1: ubah text hex (contoh "0x000000A3F1FFC4") jadi std::uintptr_t.
    // Hint: std::stoull(text, nullptr, 16)
    // Kalau input bukan hex valid, tangkap exception dan kembalikan 0.
    try
    {
        return static_cast<std::uintptr_t>(
            std::stoull(text, nullptr, 16));
    }
    catch (const std::exception &)
    {
        return 0;
    }
}

int main()
{
    DWORD pid = 0;
    std::string addressText;
    int newValue = 0;

    std::cout << "PID target: ";
    std::cin >> pid;

    std::cout << "Alamat target (hex): ";
    std::cin >> addressText;

    std::cout << "Nilai baru (int): ";
    std::cin >> newValue;

    const std::uintptr_t address = ParseHexAddress(addressText);
    if (address == 0)
    {
        std::cout << "Alamat tidak valid.\n";
        return 1;
    }
    std::cout << "Address: 0x" << std::hex << address << std::dec << '\n';
    // TODO 2: buka handle ke proses target dengan OpenProcess.
    // Izin: PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION
    // Cek hasil: kalau handle == nullptr -> PrintLastError("OpenProcess"); return 1;
    // HANDLE process = ...;
    HANDLE hProcess = OpenProcess(
        PROCESS_VM_READ |
            PROCESS_VM_WRITE |
            PROCESS_VM_OPERATION,
        FALSE,
        pid);
    if (hProcess == nullptr)
    {
        PrintLastError("OpenProcess");
        return 1;
    }

    // TODO 3: baca nilai lama dengan ReadProcessMemory ke variabel int valueBefore.
    // Tampilkan nilai lama: std::cout << "Nilai sebelum: " << valueBefore << "\n";
    // Kalau gagal: PrintLastError("ReadProcessMemory"); CloseHandle(process); return 1;
    int valueBefore = 0;

    SIZE_T readBytes = 0;

    BOOL rProcess = ReadProcessMemory(hProcess, reinterpret_cast<void *>(address), &valueBefore, sizeof(valueBefore), &readBytes);
    if (!rProcess || readBytes != sizeof(valueBefore))
    {
        PrintLastError("ReadProcessMemory");
        CloseHandle(hProcess);
        return 1;
    }
    std::cout << "Nilai sebelum: " << valueBefore << "\n";
    // TODO 4: ubah proteksi halaman target dengan VirtualProtectEx ke PAGE_READWRITE.
    // Simpan proteksi lama di DWORD oldProtect.
    // Ukuran yang diubah: sizeof(int).
    DWORD oldProtect = 0;
    BOOL ok = VirtualProtectEx(
        hProcess,
        reinterpret_cast<void *>(address),
        sizeof(int),
        PAGE_READWRITE, // izin baru: boleh dibaca dan ditulis
        &oldProtect);   // output: izin lama
    if (!ok)
    {
        PrintLastError("VirtualProtectEx");
        CloseHandle(hProcess);
        return 1;
    }
    // TODO 5: tulis newValue ke alamat target dengan WriteProcessMemory.
    // Simpan jumlah byte tertulis di SIZE_T written.
    // Cek: hasil != FALSE DAN written == sizeof(int).
    // Kalau gagal: PrintLastError("WriteProcessMemory"); (kembalikan proteksi lalu tutup handle) return 1;
    SIZE_T written = 0;
    BOOL writeOk = WriteProcessMemory(
        hProcess,
        reinterpret_cast<void *>(address),
        &newValue,
        sizeof(newValue),
        &written);
    if (!writeOk || written != sizeof(newValue))
    {
        PrintLastError("WriteProcessMemory");
        DWORD temp = 0;
        VirtualProtectEx(hProcess, reinterpret_cast<void *>(address), sizeof(int), oldProtect, &temp);
        CloseHandle(hProcess);
        return 1;
    }

    // TODO 6: kembalikan proteksi halaman ke oldProtect dengan VirtualProtectEx lagi.
    // Pakai variabel DWORD temp untuk output proteksi sekarang.
    DWORD temp = 0;
    BOOL restoreOk = VirtualProtectEx(
        hProcess,
        reinterpret_cast<void *>(address),
        sizeof(int),
        oldProtect,
        &temp);
    if (!restoreOk)
    {
        PrintLastError("VirtualProtectEx (restore)");
    }

    // TODO 7: baca ulang dengan ReadProcessMemory ke int valueAfter.
    // Tampilkan: std::cout << "Nilai sesudah: " << valueAfter << "\n";
    int valueAfter = 0;
    SIZE_T readAfter = 0;
    BOOL readAfterOk = ReadProcessMemory(
        hProcess,
        reinterpret_cast<void *>(address),
        &valueAfter,
        sizeof(valueAfter),
        &readAfter);
    if (!readAfterOk || readAfter != sizeof(valueAfter))
    {
        PrintLastError("ReadProcessMemory (verifikasi)");
        CloseHandle(hProcess);
        return 1;
    }
    std::cout << "Nilai sesudah: " << valueAfter << "\n";

    // TODO 8: tutup handle dengan CloseHandle(process).
    CloseHandle(hProcess);
    system("pause");
    return 0;
}
