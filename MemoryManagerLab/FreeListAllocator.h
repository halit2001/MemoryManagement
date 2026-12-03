#pragma once

#include <cstddef> 
#include <cstdint> 

using std::max_align_t;
using std::size_t;
using std::uint8_t;

class FreeListAllocator
{
public:
    FreeListAllocator() = default;
    explicit FreeListAllocator(size_t totalSize);
    ~FreeListAllocator();

    FreeListAllocator(const FreeListAllocator&) = delete;
    FreeListAllocator& operator=(const FreeListAllocator&) = delete;

    void init(size_t totalSize);
    void reset();

    void* allocate(size_t size, size_t alignment = alignof(max_align_t));
    void deallocate(void* ptr);

    size_t getTotalSize() const;
    size_t getUsedMemory() const;
    size_t getFreeMemory() const;
    size_t getPeakUsedMemory() const;

private:
    struct FreeNode
    {
        size_t blockSize = 0;
        FreeNode* prev = nullptr;
        FreeNode* next = nullptr;
    };

    struct AllocationHeader
    {
        size_t blockSize = 0;
        size_t padding = 0;
    };

private:
    void insertNode(FreeNode* previousNode, FreeNode* newNode);
    void removeNode(FreeNode* deleteNode);

    FreeNode* findFirst(size_t size, size_t alignment, size_t& padding, FreeNode*& previousNode) const;

    void splitBlock(FreeNode* node, size_t requiredTotalSize);
    void coalesce(FreeNode* node);

    size_t alignUp(size_t size, size_t alignment) const;
    bool isPowerOfTwo(size_t value) const;

private:
    uint8_t* m_buffer = nullptr;     // Ham bellek alanının başlangıcı
    FreeNode* m_freeHead = nullptr;  // Adres sırasına göre tutulan ilk boş blok düğümü
    size_t m_totalSize = 0;          // Toplam ayrılan bellek boyutu (byte)
    size_t m_usedMemory = 0;         // O an kullanımda olan bellek miktarı (byte)
    size_t m_peakUsedMemory = 0;     // Aynı anda kullanılan en yüksek bellek miktarı (byte)
    size_t m_alignment = alignof(max_align_t);
};