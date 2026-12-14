#pragma once

#include "GameCore/Unit/Movement.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <new>
#include <type_traits>

namespace Types::LinearAlloc {

// The pathfinder uses heap 1, flags 0. Host storage keeps the 16-byte alignment.
template<unsigned Heap, unsigned Flags>
struct Default {
    static_assert(Heap == 1 && Flags == 0);
    template<class T>
    static T* allocate(unsigned count) {
        return static_cast<T*>(::operator new(sizeof(T) * count, std::align_val_t{16}));
    }
    static void deallocate(void* ptr) { ::operator delete(ptr, std::align_val_t{16}); }
};

template<class T, unsigned N>
struct InlinedLinearBlock {
    union {
        alignas(T) std::byte local[sizeof(T) * N]{};
        T* external;
    };
    std::uint16_t capacity = N;
    std::uint16_t size = 0;

    T* data() { return capacity > N ? external : reinterpret_cast<T*>(local); }
};

} // namespace Types::LinearAlloc

namespace GameCore::Pathfinder {

template<class T, unsigned N, class Allocator = Types::LinearAlloc::Default<1, 0>>
class NodeVector : public Allocator {
    static_assert(std::is_trivially_copyable_v<T> && std::is_trivially_destructible_v<T>);
    using INLINE_LINEAR_BLOCK = Types::LinearAlloc::InlinedLinearBlock<T, N>;
    INLINE_LINEAR_BLOCK m_kBlock;

public:
    // Linux XP2 RVA 0x2a527a0
    NodeVector() = default;
    NodeVector(const NodeVector&) = delete;
    NodeVector& operator=(const NodeVector&) = delete;

    // Linux XP2 RVA 0x2a54610
    ~NodeVector() {
        Destroy(m_kBlock.data(), size());
        if (m_kBlock.capacity > N) Allocator::deallocate(m_kBlock.external);
    }

    // Linux XP2 RVA 0x2a52580
    unsigned size() const { return m_kBlock.size; }

    // Linux XP2 RVA 0x2a52590
    T& operator[](std::size_t index) { return m_kBlock.data()[index]; }

    // Linux XP2 RVA 0x2a52930
    void clear() {
        Destroy(m_kBlock.data(), size());
        m_kBlock.size = 0;
    }

    // Linux XP2 RVA 0x2a52ac0
    unsigned push_back(T&& value) {
        if (size() == m_kBlock.capacity) RequestLinearBlock(m_kBlock.capacity + 1, false);
        std::construct_at(m_kBlock.data() + size(), std::move(value));
        return ++m_kBlock.size;
    }

protected:
    // Linux XP2 RVA 0x2a52810
    void Destroy(T*, unsigned) {}

    // Linux XP2 RVA 0x2a52b50
    void RequestLinearBlock(unsigned requested, bool exact) {
        const unsigned old = m_kBlock.capacity > N ? m_kBlock.capacity : 0;
        if (requested <= N) {
            if (old) {
                // XP2 release() resets size before its copy loop, leaving no elements.
                Allocator::deallocate(m_kBlock.external);
                m_kBlock = {};
            }
            return;
        }
        if (requested == old || (!exact && requested < old)) return;
        const unsigned capacity = exact ? requested : std::max(requested, 2 * old);
        if (capacity < size() || capacity > std::numeric_limits<std::uint16_t>::max())
            throw std::bad_array_new_length();
        T* block = Allocator::template allocate<T>(capacity);
        std::uninitialized_copy_n(m_kBlock.data(), size(), block);
        Destroy(m_kBlock.data(), size());
        if (old) Allocator::deallocate(m_kBlock.external);
        m_kBlock.external = block;
        m_kBlock.capacity = static_cast<std::uint16_t>(capacity);
    }
};

} // namespace GameCore::Pathfinder
