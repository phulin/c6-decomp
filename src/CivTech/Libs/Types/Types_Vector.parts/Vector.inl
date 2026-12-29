#pragma once

#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"

#include <new>
#include <utility>

namespace Types {

// Linux XP2 RVA 0x212c9e0
template<class T, class A>
Vector<T, A>::Vector(Vector&& other) : m_nCurrSize(0), m_nPadding(0) {
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
    *this = std::move(other);
}

// Linux XP2 RVA 0x212ce50
template<class T, class A>
Vector<T, A>& Vector<T, A>::operator=(Vector&& other) {
    if (&other == this) return *this;
    if (static_cast<A&>(*this) == static_cast<A&>(other)) {
        deallocate();
        m_kBlock.pBlock = other.m_kBlock.pBlock;
        m_kBlock.nElements = other.m_kBlock.nElements;
        m_nCurrSize = other.m_nCurrSize;
        other.m_kBlock.pBlock = nullptr;
        other.m_kBlock.nElements = 0;
        other.m_nCurrSize = 0;
    } else {
        clear();
        push_back_rvalue(other.begin(), other.size());
    }
    return *this;
}

// Linux XP2 RVA 0x212cee0
template<class T, class A>
void Vector<T, A>::deallocate() {
    Destroy(m_kBlock.pBlock, m_nCurrSize);
    this->FreeLinearBlock(m_kBlock);
    m_nCurrSize = 0;
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
}

// Linux XP2 RVA 0x212cf20
template<class T, class A>
void Vector<T, A>::push_back_rvalue(T* elements, unsigned count) {
    const unsigned total = m_nCurrSize + count;
    if (total > m_kBlock.nElements) RequestLinearBlock(total, false);
    for (unsigned i = m_nCurrSize; i < total; ++i)
        ::new (m_kBlock.pBlock + i) T(std::move(*elements++));
    m_nCurrSize = total;
}

// Linux XP2 RVA 0x26c9a20
template<class T, class A>
void Vector<T, A>::clear() {
    Destroy(m_kBlock.pBlock, m_nCurrSize);
    m_nCurrSize = 0;
}

// Linux XP2 RVA 0x26c8110
template<class T, class A>
void Vector<T, A>::reserve(size_t count) {
    if (m_kBlock.nElements < count) RequestLinearBlock(static_cast<unsigned>(count), true);
}

// Linux XP2 RVA 0x26c8130
template<class T, class A>
void Vector<T, A>::RequestLinearBlock(unsigned requested, bool exact) {
    const auto old = m_kBlock;
    m_kBlock = this->AllocLinearBlock(old, requested, exact);
    if (old.pBlock == m_kBlock.pBlock) return;
    for (unsigned i = 0; i < m_nCurrSize; ++i)
        ::new (m_kBlock.pBlock + i) T(std::move(old.pBlock[i]));
    Destroy(old.pBlock, m_nCurrSize);
    this->FreeLinearBlock(old);
}

// Linux XP2 RVA 0x26cb300
template<class T, class A>
unsigned Vector<T, A>::push_back() {
    if (m_nCurrSize == m_kBlock.nElements) RequestLinearBlock(m_kBlock.nElements + 1, false);
    ::new (m_kBlock.pBlock + m_nCurrSize) T;
    return m_nCurrSize++;
}

// Linux XP2 RVA 0x26cb290
template<class T, class A>
T& Vector<T, A>::emplace_back() {
    const unsigned index = push_back();
    return m_kBlock.pBlock[index];
}

// Linux XP2 RVA 0x2d06d30
template<class T, class A>
ArrayWrapper<T> Vector<T, A>::to_array() { return ArrayWrapper<T>(begin(), size()); }

// Linux XP2 RVA 0x2a13440
template<class T, class A>
template<class... Args>
unsigned Vector<T, A>::emplace_back(Args&&... args) {
    if (m_nCurrSize == m_kBlock.nElements) RequestLinearBlock(m_kBlock.nElements + 1, false);
    ::new (m_kBlock.pBlock + m_nCurrSize) T(std::forward<Args>(args)...);
    return m_nCurrSize++;
}

// Linux XP2 RVA 0x26e7890
template<class T, class A>
void Vector<T, A>::push_back(const T* elements, unsigned count) {
    const unsigned total = m_nCurrSize + count;
    if (total > m_kBlock.nElements) RequestLinearBlock(total, false);
    for (unsigned i = m_nCurrSize; i < total; ++i)
        ::new (m_kBlock.pBlock + i) T(*elements++);
    m_nCurrSize = total;
}

// Linux XP2 RVA 0x2b556d0
template<class T, class A>
void Vector<T, A>::push_back_copy(const T& value, unsigned count) {
    const unsigned total = m_nCurrSize + count;
    if (total > m_kBlock.nElements) RequestLinearBlock(total, false);
    for (unsigned i = m_nCurrSize; i < total; ++i)
        ::new (m_kBlock.pBlock + i) T(value);
    m_nCurrSize = total;
}

// Linux XP2 RVA 0x26e7840
template<class T, class A>
Vector<T, A>& Vector<T, A>::operator=(const Vector& other) {
    if (&other != this) {
        clear();
        push_back(other.begin(), other.size());
    }
    return *this;
}

// Linux XP2 RVA 0x2071120
// Linux XP2 RVA 0x2708960
template<class T, class A>
T* Vector<T, A>::data() { return m_kBlock.pBlock; }

// Linux XP2 RVA 0x206ffe0
// Linux XP2 RVA 0x2708970
template<class T, class A>
const T* Vector<T, A>::data() const { return m_kBlock.pBlock; }

// Linux XP2 RVA 0x26cecf0
template<class T, class A>
const T* Vector<T, A>::begin() const { return m_kBlock.pBlock; }

// Linux XP2 RVA 0x26ced00
template<class T, class A>
const T* Vector<T, A>::end() const { return m_kBlock.pBlock + m_nCurrSize; }

// Linux XP2 RVA 0x26cd930
template<class T, class A>
T& Vector<T, A>::back() { return m_kBlock.pBlock[m_nCurrSize - 1]; }

// Linux XP2 RVA 0x26cedb0
template<class T, class A>
unsigned Vector<T, A>::size() const { return m_nCurrSize; }

// Linux XP2 RVA 0x2423d00
template<class T, class A>
T& Vector<T, A>::at(size_t i) { return m_kBlock.pBlock[i]; }

// Linux XP2 RVA 0x26cb2d0
template<class T, class A>
T& Vector<T, A>::operator[](size_t i) { return m_kBlock.pBlock[i]; }

// Linux XP2 RVA 0x26e3d20
template<class T, class A>
const T& Vector<T, A>::operator[](size_t i) const { return m_kBlock.pBlock[i]; }

// Linux XP2 RVA 0x26c75b0
template<class T, class A>
Vector<T, A>::Vector(const Vector& other) : m_nCurrSize(0), m_nPadding(0) {
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
    push_back(other.begin(), other.size());
}

// Linux XP2 RVA 0x26c4a60
template<class T, class A>
T* Vector<T, A>::begin() { return m_kBlock.pBlock; }

// Linux XP2 RVA 0x26c4a70
template<class T, class A>
T* Vector<T, A>::end() { return m_kBlock.pBlock + m_nCurrSize; }

// Linux XP2 RVA 0x26c4a90
template<class T, class A>
unsigned Vector<T, A>::push_back(T&& value) {
    if (m_nCurrSize == m_kBlock.nElements) RequestLinearBlock(m_kBlock.nElements + 1, false);
    ::new (m_kBlock.pBlock + m_nCurrSize) T(std::move(value));
    return m_nCurrSize++;
}

// Linux XP2 RVA 0x1fe7760
template<class T, class A>
void Vector<T, A>::RequestAndAppendLinearBlock(unsigned count, const T& value, bool exact) {
    const auto old = m_kBlock;
    m_kBlock = this->AllocLinearBlock(old, count, exact);
    if (old.pBlock != m_kBlock.pBlock) {
        for (unsigned i = 0; i < m_nCurrSize; ++i)
            ::new (m_kBlock.pBlock + i) T(std::move(old.pBlock[i]));
        ::new (m_kBlock.pBlock + m_nCurrSize) T(value);
        Destroy(old.pBlock, m_nCurrSize);
        this->FreeLinearBlock(old);
    } else {
        ::new (m_kBlock.pBlock + m_nCurrSize) T(value);
    }
}

// Linux XP2 RVA 0x1fe5a80
template<class T, class A>
unsigned Vector<T, A>::push_back(const T& value) {
    if (m_nCurrSize == m_kBlock.nElements)
        RequestAndAppendLinearBlock(m_kBlock.nElements + 1, value, false);
    else
        ::new (m_kBlock.pBlock + m_nCurrSize) T(value);
    return m_nCurrSize++;
}

// Linux XP2 RVA 0x21e0270
template<class T, class A>
void Vector<T, A>::pop_back() {
    Destroy(m_kBlock.pBlock + --m_nCurrSize, 1);
}

// Linux XP2 RVA 0x20b43f0
template<class T, class A>
T* Vector<T, A>::erase(T* pos) {
    if (pos < m_kBlock.pBlock || pos >= m_kBlock.pBlock + m_nCurrSize) return end();
    T* const itEnd = m_kBlock.pBlock + m_nCurrSize;
    for (T* it = pos + 1; it < itEnd; ++it) it[-1] = std::move(*it);
    Destroy(m_kBlock.pBlock + --m_nCurrSize, 1);
    return pos;
}

// Linux XP2 RVA 0x20599d0
template<class T, class A>
void Vector<T, A>::resize(size_t count) {
    if (m_kBlock.nElements < count) RequestLinearBlock(count, false);
    const unsigned size = static_cast<unsigned>(count);
    if (m_nCurrSize > size) Destroy(m_kBlock.pBlock + count, m_nCurrSize - size);
    for (unsigned i = m_nCurrSize; i < size; ++i) ::new (m_kBlock.pBlock + i) T;
    m_nCurrSize = size;
}

// Linux XP2 RVA 0x2052860
template<class T, class A>
void Vector<T, A>::resize(unsigned count, const T& value) {
    if (m_kBlock.nElements < count) RequestLinearBlock(count, false);
    if (m_nCurrSize > count) Destroy(m_kBlock.pBlock + count, m_nCurrSize - count);
    for (unsigned i = m_nCurrSize; i < count; ++i) ::new (m_kBlock.pBlock + i) T(value);
    m_nCurrSize = count;
}

// Linux XP2 RVA 0x1fe3f40
template<class T, class A>
void Vector<T, A>::assign(unsigned count, const T& value) {
    if (m_kBlock.nElements < count) RequestLinearBlock(count, false);
    if (m_nCurrSize > count) {
        Destroy(m_kBlock.pBlock + count, m_nCurrSize - count);
    }
    assign_impl(count, value, std::is_copy_assignable<T>{});
    m_nCurrSize = count;
}

// Linux XP2 RVA 0x1ff9040
template<class T, class A>
void Vector<T, A>::assign_impl(unsigned count, const T& value, std::true_type) {
    for (unsigned i = 0; i < m_nCurrSize; ++i) m_kBlock.pBlock[i] = value;
    for (unsigned i = m_nCurrSize; i < count; ++i) ::new (m_kBlock.pBlock + i) T(value);
}

// Linux XP2 RVA 0x26ab600
template<class T, class A>
void Vector<T, A>::assign_impl(unsigned count, const T&, std::false_type) {
    for (unsigned i = m_nCurrSize; i < count; ++i) ::new (m_kBlock.pBlock + i) T;
}

// Linux XP2 RVA 0x20599c0
template<class T, class A>
bool Vector<T, A>::empty() const { return size() == 0; }

// Linux XP2 RVA 0x2002f20
template<class T, class A>
T& Vector<T, A>::front() { return m_kBlock.pBlock[0]; }

// Linux XP2 RVA 0x20031d0
template<class T, class A>
const T& Vector<T, A>::front() const { return *m_kBlock.pBlock; }

// Linux XP2 RVA 0x283e310
template<class T, class A>
const T& Vector<T, A>::back() const { return m_kBlock.pBlock[m_nCurrSize - 1]; }

// Linux XP2 RVA 0x20b4480
template<class T, class A>
T* Vector<T, A>::get_iterator(unsigned index) const { return m_kBlock.pBlock + index; }

// Linux XP2 RVA 0x206fc80
template<class T, class A>
const T* Vector<T, A>::get_iterator_const(unsigned index) const { return m_kBlock.pBlock + index; }

} // namespace Types
