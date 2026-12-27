#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace Types {

template<class T>
struct ArrayWrapper {
    uint m_nCount;
    T * m_pElements;
    ArrayWrapper();
    // XP2 declaration 0x2d08000
    // XP2 declaration 0x2d097d0
    // XP2 declaration 0x2d19b70
    ArrayWrapper(T * pData, size_t nCount);
    void reset(T *, size_t);
    // XP2 declaration 0x2d06dd0
    // XP2 declaration 0x2d08610
    // XP2 declaration 0x2d09240
    uint size() const;
    // XP2 declaration 0x2d08620
    // XP2 declaration 0x2d08de0
    // XP2 declaration 0x2d09250
    T & operator[](size_t i) const;
    const T * data() const;
    T * data();
    const T * begin() const;
    T * begin();
    const T * end() const;
    T * end();
    const T * cbegin() const;
    const T * cend() const;
    bool empty() const;
    const T & back() const;
    T & back();
    ::Types::ArrayWrapper<const T> to_carray() const;
    ::Types::ArrayWrapper<const T> to_carray(size_t) const;
    ::Types::ArrayWrapper<const T> to_carray(size_t, size_t) const;
    ArrayWrapper to_array(size_t);
    ArrayWrapper to_array(size_t, size_t);
    ::Types::ArrayWrapper<const T> to_array(size_t) const;
    ::Types::ArrayWrapper<const T> to_array(size_t, size_t) const;
};

} // namespace Types
