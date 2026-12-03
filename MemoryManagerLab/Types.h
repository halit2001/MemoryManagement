// Header guard veya pragma once

// Gerekli standart başlıklar: <cstddef>, <cstdint>, <type_traits> (veya benzeri)
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace mm
{
    // TODO: Byte, Size, UIntPtr alias'larını ve kDefaultAlignment sabitini tanımla
    using Byte = std::uint8_t;
    using Size = std::size_t;
    using UIntPtr = std::uintptr_t;

    inline constexpr Size kDefaultAlignment = alignof(std::max_align_t);


    struct MemoryStats
    {
        // TODO: capacity, used, peakUsed, allocationCount alanlarını tanımla

        void reset()
        {
            // TODO: sıfırlama mantığını yaz
        }

        void recordAllocation(Size bytes)
        {
            // TODO: used, allocationCount ve peakUsed güncellemesini yaz
        }
    };
}
