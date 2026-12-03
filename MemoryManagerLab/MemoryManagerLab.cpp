#include "LinearAllocator.h"
#include <cstdio>
#include <cstdint>

using std::uintptr_t;

int main()
{
    LinearAllocator arena(1024);

    arena.allocate(1);                    // 1 byte al, adres bozulsun
    /*void* p = arena.allocate(8, 64);       // 8'e hizalı 8 byte iste*/

    /*std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(p);
    std::printf("Adres: %llu\n", (unsigned long long)addr);
    std::printf("8'e bolunuyor mu: %s\n", (addr % 8 == 0) ? "evet" : "hayir");*/

    /*uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    std::printf("64'e bolunuyor mu: %s\n", (addr % 64 == 0) ? "evet" : "hayir");*/

    void* huge = arena.allocate(5000);   // kapasite 1024, çok büyük
    std::printf("Buyuk istek: %s\n", huge ? "basarili" : "nullptr (beklenen)");

}