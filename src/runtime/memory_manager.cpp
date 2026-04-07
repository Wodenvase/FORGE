#include "memory_manager.h"
#include <numeric>
#include <stdexcept>

namespace forge {

// ============================================================================
// MemoryPool Implementation
// ============================================================================

MemoryPool::MemoryPool(size_t capacity)
    : buffer_(capacity), capacity_(capacity), allocated_(0), offset_(0) {}

void* MemoryPool::allocate(size_t size) {
    if (offset_ + size > capacity_) {
        throw std::runtime_error("Memory pool exhausted");
    }

    void* ptr = buffer_.data() + offset_;
    offset_ += size;
    allocated_ += size;

    return ptr;
}

void MemoryPool::deallocate(void* ptr) {
    // Linear allocator: deallocate is no-op
    // In production, use free list or buddy allocator
}

void MemoryPool::reset() {
    offset_ = 0;
    allocated_ = 0;
}

// ============================================================================
// MemoryManager Implementation
// ============================================================================

MemoryManager::MemoryManager(size_t buffer_size) : pool_(buffer_size) {}

Tensor MemoryManager::allocate_tensor(size_t size, DataType dtype) {
    void* data = pool_.allocate(size);
    return Tensor(data, size, dtype);
}

Tensor MemoryManager::allocate_tensor(const std::vector<size_t>& shape, DataType dtype) {
    size_t total_size = std::accumulate(shape.begin(), shape.end(), size_t(1), std::multiplies<size_t>());
    void* data = pool_.allocate(total_size);
    return Tensor(data, shape, dtype);
}

void MemoryManager::reset() {
    pool_.reset();
}

MemoryManager::Stats MemoryManager::get_stats() const {
    Stats stats;
    stats.total_allocated = pool_.allocated();
    stats.pool_capacity = pool_.capacity();
    stats.utilization_percent = (static_cast<double>(pool_.allocated()) / pool_.capacity()) * 100.0;
    return stats;
}

} // namespace forge
