#pragma once

#include "GameCore/Player/ComponentID.hpp"
#include "Types/Vector.hpp"

namespace Types {

// The map's inline vector starts without a block. Its first eight components
// fit in the object and larger stacks use separately owned storage.
template<>
struct LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8, 1, 51> {
protected:
    alignas(8) unsigned char m_aInlineBuffer[80];
};

template<>
class Vector<GameCore::Player::ComponentID, LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8, 1, 51>>
    : public LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8, 1, 51> {
    using ID = GameCore::Player::ComponentID;
    static_assert(std::is_nothrow_copy_constructible_v<ID>);
    LinearAlloc::LinearBlock<ID> m_kBlock{};
    unsigned m_nCurrSize = 0;

    ID* local() { return reinterpret_cast<ID*>(m_aInlineBuffer); }
    void release() {
        if (size()) std::destroy_n(data(), size());
        if (data() && data() != local()) std::allocator<ID>{}.deallocate(data(), capacity());
    }
    void reserve(unsigned count) {
        if (count <= capacity()) return;
        auto* next = count <= 8 ? local() : std::allocator<ID>{}.allocate(count);
        if (size()) std::uninitialized_copy_n(data(), size(), next);
        release();
        m_kBlock.pBlock = next;
        m_kBlock.nElements = std::max(8u, count);
    }
public:
    Vector() = default;
    Vector(const Vector& other) { *this = other; }
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            reserve(other.size());
            const unsigned common = std::min(size(), other.size());
            if (common) std::copy_n(other.data(), common, data());
            if (other.size() > common)
                std::uninitialized_copy_n(other.data() + common, other.size() - common, data() + common);
            else if (size() > common)
                std::destroy_n(data() + common, size() - common);
            m_nCurrSize = other.size();
        }
        return *this;
    }
    ~Vector() { release(); }

    unsigned size() const { return m_nCurrSize; }
    unsigned capacity() const { return m_kBlock.nElements; }
    bool empty() const { return !size(); }
    ID* data() { return m_kBlock.pBlock; }
    const ID* data() const { return m_kBlock.pBlock; }
    ID* begin() { return data(); }
    const ID* begin() const { return data(); }
    ID* end() { return data() + size(); }
    const ID* end() const { return data() + size(); }
    const ID& front() const { return *data(); }
    const ID& back() const { return data()[size() - 1]; }
    const ID& operator[](unsigned i) const { return data()[i]; }
    ID& operator[](unsigned i) { return data()[i]; }
    // Linux XP2 RVA 0x2a4ee30
    void resize(unsigned long count) {
        if (count > UINT32_MAX) throw std::length_error("map unit stack overflow");
        reserve(count);
        if (count > size()) std::uninitialized_value_construct_n(end(), count - size());
        else if (count < size()) std::destroy_n(data() + count, size() - count);
        m_nCurrSize = count;
    }
    void push_back(ID value) {
        if (size() == UINT32_MAX) throw std::length_error("map unit stack overflow");
        reserve(size() + 1);
        std::construct_at(end(), value);
        ++m_nCurrSize;
    }
    void erase(ID* pos) {
        std::move(pos + 1, end(), pos);
        --m_nCurrSize;
        std::destroy_at(end());
    }
};

} // namespace Types

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4eec0 (implicit default constructor)
// Linux XP2 RVA 0x24272d0 (implicit copy constructor)
// Linux XP2 RVA 0x27c4560 (implicit copy assignment)
class ComponentIDFixedVector : public ::Types::InlineVector<GameCore::Player::ComponentID, 8, true, 51> {
public:
    GameCore::Player::ComponentID* Find(const GameCore::Player::ComponentID&);
    const GameCore::Player::ComponentID* Find(const GameCore::Player::ComponentID&) const;
    void Add(const GameCore::Player::ComponentID&);
    bool Remove(const GameCore::Player::ComponentID&);
};

static_assert(sizeof(ComponentIDFixedVector) == 104);

} // namespace GameCore::Map
