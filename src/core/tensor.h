#pragma once

#include "types.h"
#include <memory>
#include <vector>

namespace forge {

/**
 * Tensor: Lightweight container for data flowing through the computation graph
 *
 * Supports:
 *  - Arbitrary data types (String, numeric, binary)
 *  - Move semantics for zero-copy efficiency
 *  - Shape information for multi-dimensional data
 *  - Reference counting for memory safety
 */
class Tensor {
public:
    // ========================================================================
    // Constructors & Destruction
    // ========================================================================

    /**
     * Default constructor: creates an empty tensor
     */
    Tensor();

    /**
     * Constructor with data and type
     */
    Tensor(void* data, size_t size, DataType dtype);

    /**
     * Constructor with shape information
     */
    Tensor(void* data, const std::vector<size_t>& shape, DataType dtype);

    /**
     * Move constructor: transfers ownership
     */
    Tensor(Tensor&& other) noexcept;

    /**
     * Move assignment: transfers ownership
     */
    Tensor& operator=(Tensor&& other) noexcept;

    /**
     * Deleted copy constructor/assignment (prevent expensive copies)
     */
    Tensor(const Tensor&) = delete;
    Tensor& operator=(const Tensor&) = delete;

    /**
     * Destructor
     */
    ~Tensor();

    // ========================================================================
    // Properties
    // ========================================================================

    /**
     * Get raw data pointer
     */
    void* data() const { return data_; }

    /**
     * Get data size in bytes
     */
    size_t size() const { return size_; }

    /**
     * Get tensor shape (dimensions)
     */
    const std::vector<size_t>& shape() const { return shape_; }

    /**
     * Get data type
     */
    DataType dtype() const { return dtype_; }

    /**
     * Check if tensor is empty
     */
    bool is_empty() const { return size_ == 0 || data_ == nullptr; }

    /**
     * Get total number of elements (product of shape)
     */
    size_t element_count() const;

    // ========================================================================
    // Operations
    // ========================================================================

    /**
     * Clone the tensor (deep copy)
     */
    Tensor clone() const;

    /**
     * Get string representation for debugging
     */
    std::string to_string() const;

private:
    void* data_;
    size_t size_;
    std::vector<size_t> shape_;
    DataType dtype_;
    bool owns_data_;  // Whether this instance owns the memory
};

} // namespace forge
