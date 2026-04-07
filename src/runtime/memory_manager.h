#pragma once

#include "../core/tensor.h"
#include <cstddef>
#include <vector>
#include <memory>

namespace forge {

/**
 * MemoryPool: Manages pre-allocated memory for tensors
 */
class MemoryPool {
public:
    /**
     * Create a memory pool with specified capacity
     */
    explicit MemoryPool(size_t capacity);

    /**
     * Allocate memory from pool
     */
    void* allocate(size_t size);

    /**
     * Deallocate memory (returns to pool)
     */
    void deallocate(void* ptr);

    /**
     * Reset pool (deallocate all)
     */
    void reset();

    /**
     * Get total allocated size
     */
    size_t allocated() const { return allocated_; }

    /**
     * Get pool capacity
     */
    size_t capacity() const { return capacity_; }

private:
    std::vector<uint8_t> buffer_;
    size_t capacity_;
    size_t allocated_;
    size_t offset_;
};

/**
 * MemoryManager: Manages memory allocation for graph execution
 */
class MemoryManager {
public:
    /**
     * Create memory manager with specified buffer size
     */
    explicit MemoryManager(size_t buffer_size = 1024 * 1024 * 100);  // 100MB default

    /**
     * Allocate tensor with given size and type
     */
    Tensor allocate_tensor(size_t size, DataType dtype);

    /**
     * Allocate tensor with shape
     */
    Tensor allocate_tensor(const std::vector<size_t>& shape, DataType dtype);

    /**
     * Reset manager (clear allocations)
     */
    void reset();

    /**
     * Get memory usage statistics
     */
    struct Stats {
        size_t total_allocated;
        size_t pool_capacity;
        double utilization_percent;
    };

    Stats get_stats() const;

private:
    MemoryPool pool_;
};

} // namespace forge
