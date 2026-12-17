#pragma once

#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>

namespace GameCore {

// Non-owning fixed-capacity buffer vector matching Types::BufferVector<FixedPointT<8>>.
struct FixedPointBufferVector {
    using iterator = FixedPoint*;
    using const_iterator = const FixedPoint*;

    FixedPointBufferVector() = default;
    FixedPointBufferVector(FixedPoint* buffer, std::size_t capacity, std::size_t initial_size = 0)
        : buffer_(buffer), capacity_(capacity), size_(validate_size(initial_size, capacity)) {}
    explicit FixedPointBufferVector(std::span<FixedPoint> storage, std::size_t initial_size = 0)
        : FixedPointBufferVector(storage.data(), storage.size(), initial_size) {}
    FixedPointBufferVector(const FixedPointBufferVector&) = delete;
    FixedPointBufferVector& operator=(const FixedPointBufferVector&) = delete;
    ~FixedPointBufferVector() = default;

    [[nodiscard]] std::size_t size() const noexcept { return size_; }
    [[nodiscard]] std::size_t capacity() const noexcept { return capacity_; }
    [[nodiscard]] bool empty() const noexcept { return size_ == 0; }

    void resize(std::size_t count) {
        if (count > capacity_) throw std::length_error("fixed buffer capacity");
        if (count > size_) std::fill(buffer_ + size_, buffer_ + count, FixedPoint{});
        size_ = count;
    }

    iterator begin() noexcept { return buffer_; }
    iterator end() noexcept { return buffer_ + size_; }
    const_iterator begin() const noexcept { return buffer_; }
    const_iterator end() const noexcept { return buffer_ + size_; }
    FixedPoint& operator[](std::size_t i) noexcept { return buffer_[i]; }
    const FixedPoint& operator[](std::size_t i) const noexcept { return buffer_[i]; }

private:
    static std::size_t validate_size(std::size_t initial_size, std::size_t capacity) {
        if (initial_size > capacity) throw std::length_error("fixed buffer capacity");
        return initial_size;
    }

    FixedPoint* buffer_ = nullptr;
    std::size_t capacity_ = 0;
    std::size_t size_ = 0;
};

} // namespace GameCore

namespace GameCore::Rules {

void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd1, const GameCore::FixedPointBufferVector & aAdd2);
} // namespace GameCore::Rules
