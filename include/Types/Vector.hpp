#pragma once

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <memory>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace Platform {
template<int ePool, int nTag> struct StaticHeapAllocator;
}

namespace Types {

// The cache owns host allocations. Native allocator pools and inline blocks
// are still outside the implemented cache paths.
namespace Ptr64Support {
template<class T>
union Storage {
    std::uint64_t uiForce64Bit;
    T * ptr = nullptr;
};
}

template<class T>
class ptr64 {
    Ptr64Support::Storage<T> m_Storage;
public:
    ptr64& operator=(T* ptr) {
        m_Storage.ptr = ptr;
        return *this;
    }
    operator T*() const { return m_Storage.ptr; }
};

namespace LinearAlloc {

template<class T>
struct LinearBlock {
    ptr64<T> pBlock;
    unsigned int nElements = 0;
    unsigned int nPadding;
};

template<class STATIC_ALLOC>
struct DefaultStatic {};

template<unsigned int ePool, unsigned int nTag>
struct Default : DefaultStatic<Platform::StaticHeapAllocator<ePool, nTag>> {
    // The pathfinder uses heap 1, flags 0. Host storage keeps the 16-byte alignment.
    template<class T>
    static T* allocate(unsigned count) requires (ePool == 1 && nTag == 0) {
        return static_cast<T*>(::operator new(sizeof(T) * count, std::align_val_t{16}));
    }
    static void deallocate(void* ptr) requires (ePool == 1 && nTag == 0) {
        ::operator delete(ptr, std::align_val_t{16});
    }
};

template<class T, unsigned int BUFFER_ELEMENTS, class STATIC_ALLOC>
struct DefaultInlineStatic;

// DWARF records a 208-byte inline allocation for eight visibility layers.
// The two 64-player specializations are declared with their AI owners.
template<class T>
    requires (sizeof(T) == 24)
struct DefaultInlineStatic<T, 8, Platform::StaticHeapAllocator<51, 0>> {
private:
    unsigned char m_aInlineBuffer[208];
};

template<class T, unsigned int BUFFER_ELEMENTS, unsigned int ePool, unsigned int nTag>
struct DefaultInline : DefaultInlineStatic<T, BUFFER_ELEMENTS, Platform::StaticHeapAllocator<ePool, nTag>> {};

} // namespace LinearAlloc

template<class T, class LINEAR_ALLOCATOR>
class Vector : public LINEAR_ALLOCATOR {
    using LINEAR_BLOCK = LinearAlloc::LinearBlock<T>;
    void take_block(Vector& other) noexcept {
        m_kBlock.pBlock = static_cast<T*>(other.m_kBlock.pBlock);
        other.m_kBlock.pBlock = nullptr;
        m_kBlock.nElements = std::exchange(other.m_kBlock.nElements, 0);
        m_nCurrSize = std::exchange(other.m_nCurrSize, 0);
    }
protected:
    LINEAR_BLOCK m_kBlock;
    unsigned int m_nCurrSize = 0;
    unsigned int m_nPadding = 0;
public:
    using iterator = T*;
    using const_iterator = const T*;

    Vector() = default;
    // Movement lists can exceed the inline block on a full map.
    static constexpr bool growing_inline = requires(LINEAR_ALLOCATOR& a) { a.initial_data(); };
    Vector() requires growing_inline {
        m_kBlock.pBlock = this->initial_data();
        m_kBlock.nElements = LINEAR_ALLOCATOR::inline_capacity;
    }
    Vector(const Vector&) requires growing_inline = delete;
    Vector& operator=(const Vector&) requires growing_inline = delete;
    // Some lists start with no block, take their inline buffer on the first
    // insertion and retain the current allocation across clear and assignment.
    static constexpr bool lazy_inline = requires(LINEAR_ALLOCATOR& a) { a.GetAlignedBuffer(); };
    Vector(const Vector& other) requires lazy_inline : Vector() {
        push_back(other.begin(), other.size());
    }
    Vector(std::initializer_list<T> values) requires lazy_inline : Vector() {
        push_back(values.begin(), values.size());
    }
    Vector& operator=(const Vector& other) requires lazy_inline {
        if (this != &other) {
            clear();
            push_back(other.begin(), other.size());
        }
        return *this;
    }
    bool operator==(const Vector& other) const requires lazy_inline {
        return size() == other.size() && std::equal(begin(), end(), other.begin());
    }
    void reserve(std::size_t count) requires lazy_inline {
        if (count > UINT32_MAX) throw std::length_error("inline vector overflow");
        if (count > capacity()) request_block(static_cast<unsigned>(count), true);
    }
    void push_back(const T* values, std::size_t count) requires lazy_inline {
        if (!count) return;
        if (count > UINT32_MAX - size()) throw std::length_error("inline vector overflow");
        const auto total = size() + static_cast<unsigned>(count);
        if (total > capacity()) request_block(total, false);
        std::uninitialized_copy_n(values, count, end());
        m_nCurrSize = total;
    }
    void push_back(const T& value) requires lazy_inline {
        if (size() == UINT32_MAX) throw std::length_error("inline vector overflow");
        if (size() == capacity()) request_block(size() + 1, false, &value);
        else std::construct_at(end(), value);
        ++m_nCurrSize;
    }
    void push_back() requires lazy_inline {
        if (size() == UINT32_MAX) throw std::length_error("inline vector overflow");
        if (size() == capacity()) request_block(size() + 1, false);
        std::construct_at(end());
        ++m_nCurrSize;
    }
    // Player-indexed inline storage never grows beyond the configured slot count.
    static constexpr bool fixed_inline = requires(LINEAR_ALLOCATOR& a) { a.inline_data(); };
    Vector() requires fixed_inline {
        m_kBlock.pBlock = this->inline_data();
        m_kBlock.nElements = LINEAR_ALLOCATOR::inline_capacity;
    }
    Vector(const Vector& other) requires (fixed_inline && std::is_same_v<T, bool>) : Vector() {
        *this = other;
    }
    Vector& operator=(const Vector& other) requires (fixed_inline && std::is_same_v<T, bool>) {
        if (this != &other) {
            resize(other.size());
            std::copy_n(other.data(), size(), data());
        }
        return *this;
    }
    Vector(const Vector&) requires (fixed_inline && !std::is_same_v<T, bool>) = delete;
    Vector& operator=(const Vector&) requires (fixed_inline && !std::is_same_v<T, bool>) = delete;
    ~Vector() requires fixed_inline { clear(); }
    void resize(std::size_t count) requires fixed_inline {
        if (count > capacity()) throw std::length_error("inline player capacity");
        if (count > size())
            std::uninitialized_value_construct_n(data() + size(), count - size());
        else if (count < size())
            std::destroy_n(data() + count, size() - count);
        m_nCurrSize = static_cast<unsigned>(count);
    }
    Vector(const Vector&) = default;
    Vector(const Vector& other) requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        push_back(other.m_kBlock.pBlock, other.size());
    }
    Vector(Vector&& other) noexcept requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        // Both cache blocks use the same stateless host allocator.
        take_block(other);
    }
    void clear() {
        if (T* data = m_kBlock.pBlock) std::destroy_n(data, m_nCurrSize);
        m_nCurrSize = 0;
    }
    void push_back(const T& value) requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        push_back(&value, 1);
    }
    Vector& operator=(const Vector&) = default;
    Vector& operator=(const Vector& other) requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        if (this != &other) {
            clear();
            push_back(other.m_kBlock.pBlock, other.size());
        }
        return *this;
    }
    Vector& operator=(Vector&& other) noexcept requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        if (this != &other) {
            Vector old(std::move(*this));
            take_block(other);
        }
        return *this;
    }
    void push_back(const T* values, unsigned int count)
        requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        if (!count) return;
        if (count > UINT32_MAX - m_nCurrSize) throw std::length_error("cache array overflow");
        const unsigned int size = m_nCurrSize + count;
        T* data = m_kBlock.pBlock;
        if (size > m_kBlock.nElements) {
            // Keep the previous allocation alive through aliased or throwing copies.
            Vector next;
            auto* block = std::allocator<T>{}.allocate(size);
            next.m_kBlock.pBlock = block;
            next.m_kBlock.nElements = size;
            if (data) std::uninitialized_copy_n(data, m_nCurrSize, block);
            next.m_nCurrSize = m_nCurrSize;
            std::uninitialized_copy_n(values, count, block + m_nCurrSize);
            next.m_nCurrSize = size;
            *this = std::move(next);
            return;
        }
        std::uninitialized_copy_n(values, count, data + m_nCurrSize);
        m_nCurrSize = size;
    }
    template<class... Args>
    T& emplace_back(Args&&... args)
        requires (std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> &&
                  std::is_move_constructible_v<T>) {
        if (size() == capacity()) {
            // Construct first in case an argument refers to an existing element.
            T value(std::forward<Args>(args)...);
            reserve(size() ? std::size_t(size()) * 2 : 1);
            std::construct_at(end(), std::move(value));
        } else {
            std::construct_at(end(), std::forward<Args>(args)...);
        }
        return data()[m_nCurrSize++];
    }
    T& front() { return data()[0]; }
    const T& back() const { return data()[size() - 1]; }
    T& back() { return data()[size() - 1]; }
    // Visibility layers keep their cell buffers when the host array grows.
    template<class... Args>
    T& emplace_back(Args&&... args)
        requires (growing_inline || std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::DefaultInline<T, 8, 51, 0>>) {
        if (m_nCurrSize == m_kBlock.nElements) {
            if (m_nCurrSize > UINT32_MAX / 2) throw std::length_error("inline vector overflow");
            const unsigned capacity = m_nCurrSize ? m_nCurrSize * 2 : 8;
            auto* next = std::allocator<T>{}.allocate(capacity);
            if (T* previous = data()) {
                static_assert(std::is_nothrow_move_constructible_v<T>);
                std::uninitialized_move_n(previous, m_nCurrSize, next);
                std::destroy_n(previous, m_nCurrSize);
                release_block(previous);
            }
            m_kBlock.pBlock = next;
            m_kBlock.nElements = capacity;
        }
        auto* value = std::construct_at(data() + m_nCurrSize, std::forward<Args>(args)...);
        ++m_nCurrSize;
        return *value;
    }
private:
    void request_block(unsigned count, bool exact, const T* append = nullptr) requires lazy_inline {
        static_assert(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_copy_constructible_v<T>);
        const bool local = count <= LINEAR_ALLOCATOR::inline_capacity;
        const auto next = local ? LINEAR_ALLOCATOR::inline_capacity :
            exact ? count : std::max(count, capacity() * 2);
        auto* block = local ? this->GetAlignedBuffer() : std::allocator<T>{}.allocate(next);
        T* old = data();
        if (old) std::uninitialized_move_n(old, size(), block);
        // An appended row can refer to the old block.
        if (append) std::construct_at(block + size(), *append);
        if (old) {
            std::destroy_n(old, size());
            release_block(old);
        }
        m_kBlock.pBlock = block;
        m_kBlock.nElements = next;
    }
    void release_block(T* block) {
        if constexpr (lazy_inline) {
            if (block == this->GetAlignedBuffer()) return;
        }
        if constexpr (growing_inline) {
            if (block == this->initial_data()) return;
        }
        std::allocator<T>{}.deallocate(block, m_kBlock.nElements);
    }
public:
    ~Vector() = default;
    ~Vector() requires (lazy_inline || growing_inline || std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> ||
                        std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::DefaultInline<T, 8, 51, 0>>) {
        if (T* data = m_kBlock.pBlock) {
            std::destroy_n(data, m_nCurrSize);
            release_block(data);
        }
    }
    T* data() { return m_kBlock.pBlock; }
    const T* data() const { return m_kBlock.pBlock; }
    void resize(std::size_t count)
        requires (std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> &&
                  (std::is_trivial_v<T> ||
                   (std::is_nothrow_move_constructible_v<T> && std::is_nothrow_default_constructible_v<T>))) {
        if (count > UINT32_MAX) throw std::length_error("cache array overflow");
        if (count > m_kBlock.nElements) {
            auto* next = std::allocator<T>{}.allocate(count);
            if (T* previous = data()) {
                if constexpr (std::is_trivial_v<T>)
                    std::uninitialized_copy_n(previous, m_nCurrSize, next);
                else
                    std::uninitialized_move_n(previous, m_nCurrSize, next);
                std::destroy_n(previous, m_nCurrSize);
                std::allocator<T>{}.deallocate(previous, m_kBlock.nElements);
            }
            m_kBlock.pBlock = next;
            m_kBlock.nElements = static_cast<unsigned>(count);
        }
        if (count > m_nCurrSize)
            std::uninitialized_value_construct_n(data() + m_nCurrSize, count - m_nCurrSize);
        else if (count < m_nCurrSize)
            std::destroy_n(data() + count, m_nCurrSize - count);
        m_nCurrSize = static_cast<unsigned>(count);
    }
    bool empty() const { return size() == 0; }
    void assign(unsigned count, T value)
        requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        clear();
        reserve(count);
        if (count) std::uninitialized_fill_n(data(), count, value);
        m_nCurrSize = count;
    }
    unsigned int capacity() const { return m_kBlock.nElements; }
    void reserve(std::size_t count)
        requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        if (count <= capacity()) return;
        if (count > UINT32_MAX) throw std::length_error("cache array overflow");
        Vector next;
        next.m_kBlock.pBlock = std::allocator<T>{}.allocate(count);
        next.m_kBlock.nElements = static_cast<unsigned>(count);
        if (m_nCurrSize) {
            if constexpr (std::is_copy_constructible_v<T>)
                std::uninitialized_copy_n(data(), m_nCurrSize, next.data());
            else
                std::uninitialized_move_n(data(), m_nCurrSize, next.data());
        }
        next.m_nCurrSize = m_nCurrSize;
        *this = std::move(next);
    }
    unsigned int size() const { return m_nCurrSize; }
    iterator begin() { return data(); }
    const_iterator begin() const { return data(); }
    iterator end() { return data() + size(); }
    const_iterator end() const { return data() + size(); }
    iterator erase(iterator pos)
        requires (std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> &&
                  std::is_move_assignable_v<T>) {
        auto* tail = std::move(pos + 1, end(), pos);
        std::destroy_at(tail);
        --m_nCurrSize;
        return pos;
    }
    T& at(std::size_t i) {
        if (i >= size()) throw std::out_of_range("vector index");
        return data()[i];
    }
    const T& at(std::size_t i) const {
        if (i >= size()) throw std::out_of_range("vector index");
        return data()[i];
    }
    T& operator[](std::size_t i) { return m_kBlock.pBlock[i]; }
    const T& operator[](std::size_t i) const { return m_kBlock.pBlock[i]; }
};

template<class T, unsigned int N, bool grow = true, unsigned int pool = 0>
using InlineVector = Vector<T, LinearAlloc::DefaultInline<T, N, grow, pool>>;

static_assert(sizeof(Vector<int, LinearAlloc::Default<1, 0>>) == 24);

} // namespace Types
