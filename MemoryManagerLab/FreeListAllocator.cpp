#include "FreeListAllocator.h"
#include <cstddef>
#include <cstdint>
#include <cassert>
#include <new>
#include <algorithm>
#include <cstring>
#include <utility>

FreeListAllocator::FreeListAllocator(size_t totalSize)
{
    init(totalSize);
}

FreeListAllocator::~FreeListAllocator()
{
    if (m_buffer != nullptr)
    {
        ::operator delete(m_buffer, std::align_val_t(m_alignment));
        m_buffer = nullptr;
    }

    m_freeHead = nullptr;
    m_totalSize = 0;
    m_usedMemory = 0;
    m_peakUsedMemory = 0;
}

void FreeListAllocator::init(size_t totalSize)
{
    assert(totalSize >= sizeof(FreeNode));
    assert(isPowerOfTwo(m_alignment));

    if (m_buffer != nullptr)
    {
        ::operator delete(m_buffer, std::align_val_t(m_alignment));
        m_buffer = nullptr;
    }

    m_totalSize = totalSize;
    m_usedMemory = 0;
    m_peakUsedMemory = 0;

    m_buffer = static_cast<uint8_t*>(::operator new(m_totalSize, std::align_val_t(m_alignment)));

    reset();
}

void FreeListAllocator::reset()
{
    if (m_buffer == nullptr || sizeof(FreeNode) > m_totalSize) return;
    m_usedMemory = 0;

    FreeNode* node = reinterpret_cast<FreeNode*>(m_buffer);
    node->blockSize = m_totalSize;
    node->next = nullptr;
    node->prev = nullptr;
    m_freeHead = node;
}

void* FreeListAllocator::allocate(size_t size, size_t alignment)
{
    return nullptr;
}

void FreeListAllocator::deallocate(void* ptr)
{
}

size_t FreeListAllocator::getTotalSize() const { return m_totalSize; }

size_t FreeListAllocator::getUsedMemory() const { return m_usedMemory; }

size_t FreeListAllocator::getFreeMemory() const { return m_totalSize - m_usedMemory; }

size_t FreeListAllocator::getPeakUsedMemory() const { return m_peakUsedMemory; }

void FreeListAllocator::insertNode(FreeNode* previousNode, FreeNode* newNode)
{
    assert(newNode != nullptr);

    if (previousNode == nullptr)
    {
        newNode->prev = nullptr;
        newNode->next = m_freeHead;
        if (m_freeHead != nullptr) m_freeHead->prev = newNode;
        m_freeHead = newNode;
    }
    else
    {
        newNode->prev = previousNode;
        newNode->next = previousNode->next;
        if (previousNode->next != nullptr) previousNode->next->prev = newNode;
        previousNode->next = newNode;
    }
}

void FreeListAllocator::removeNode(FreeNode* deleteNode)
{
    assert(deleteNode != nullptr);

    if (deleteNode->prev == nullptr)
    {
        m_freeHead = deleteNode->next;
    }
    else
    {
        deleteNode->prev->next = deleteNode->next;
    }

    if (deleteNode->next != nullptr)
    {
        deleteNode->next->prev = deleteNode->prev;
    }

    deleteNode->prev = nullptr;
    deleteNode->next = nullptr;
}

FreeListAllocator::FreeNode* FreeListAllocator::findFirst(size_t size, size_t alignment, size_t& padding, FreeNode*& previousNode) const
{
    FreeNode* current = m_freeHead;
    padding = 0;
    previousNode = nullptr;

    while (current != nullptr)
    {
        uintptr_t startAddress = reinterpret_cast<uintptr_t>(current);
    }
}

void FreeListAllocator::splitBlock(FreeNode* node, size_t requiredTotalSize)
{
}

void FreeListAllocator::coalesce(FreeNode* node)
{
}

size_t FreeListAllocator::alignUp(size_t size, size_t alignment) const
{
    assert(isPowerOfTwo(alignment));
    assert(size <= SIZE_MAX - (alignment - 1));
    return (size + alignment - 1) & ~(alignment - 1);
}

bool FreeListAllocator::isPowerOfTwo(size_t value) const
{
    return value != 0 && (value & (value - 1)) == 0;
}