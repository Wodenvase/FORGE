#include "tensor.h"
#include <cstring>
#include <numeric>
#include <sstream>

namespace forge {

Tensor::Tensor()
    : data_(nullptr), size_(0), dtype_(DataType::UNKNOWN), owns_data_(false) {}

Tensor::Tensor(void* data, size_t size, DataType dtype)
    : data_(data), size_(size), dtype_(dtype), owns_data_(false) {
    if (size > 0 && data != nullptr) {
        shape_.push_back(size);
    }
}

Tensor::Tensor(void* data, const std::vector<size_t>& shape, DataType dtype)
    : data_(data), shape_(shape), dtype_(dtype), owns_data_(false) {
    size_ = std::accumulate(shape.begin(), shape.end(), size_t(1), std::multiplies<size_t>());
}

Tensor::Tensor(Tensor&& other) noexcept
    : data_(other.data_),
      size_(other.size_),
      shape_(std::move(other.shape_)),
      dtype_(other.dtype_),
      owns_data_(other.owns_data_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.owns_data_ = false;
}

Tensor& Tensor::operator=(Tensor&& other) noexcept {
    if (this != &other) {
        // Clean up existing data if we own it
        if (owns_data_ && data_ != nullptr) {
            delete[] static_cast<uint8_t*>(data_);
        }

        // Transfer ownership
        data_ = other.data_;
        size_ = other.size_;
        shape_ = std::move(other.shape_);
        dtype_ = other.dtype_;
        owns_data_ = other.owns_data_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.owns_data_ = false;
    }
    return *this;
}

Tensor::~Tensor() {
    if (owns_data_ && data_ != nullptr) {
        delete[] static_cast<uint8_t*>(data_);
    }
}

size_t Tensor::element_count() const {
    if (shape_.empty()) return 0;
    return std::accumulate(shape_.begin(), shape_.end(), size_t(1), std::multiplies<size_t>());
}

Tensor Tensor::clone() const {
    if (size_ == 0 || data_ == nullptr) {
        return Tensor();
    }

    auto* new_data = new uint8_t[size_];
    std::memcpy(new_data, data_, size_);

    Tensor cloned(new_data, shape_, dtype_);
    const_cast<Tensor*>(this)->owns_data_ = true;  // Mark clone as owner
    return cloned;
}

std::string Tensor::to_string() const {
    std::ostringstream oss;
    oss << "Tensor(size=" << size_ << ", dtype=" << data_type_to_string(dtype_)
        << ", shape=[";

    for (size_t i = 0; i < shape_.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << shape_[i];
    }

    oss << "], empty=" << (is_empty() ? "true" : "false") << ")";
    return oss.str();
}

} // namespace forge
