#pragma once

#include "Libraries.hpp"

#include "Types/ArrayWrapper.hpp"
#include "uint.hpp"

namespace Types {

template<class T, class MEM_HOOK, bool bPOD>
struct DynamicArray : protected MEM_HOOK {
private:
    T * m_pData;
    uint m_nSize;
public:
    DynamicArray();
    // XP2 declaration 0x2d072a0
    // XP2 declaration 0x2d1cd10
    DynamicArray(MEM_HOOK kMemHook);
    DynamicArray(size_t);
    DynamicArray(size_t, MEM_HOOK);
    DynamicArray(DynamicArray &&);
    DynamicArray & operator=(DynamicArray &&);
    // XP2 declaration 0x2d07430
    // XP2 declaration 0x2d1ce60
    ~DynamicArray();
    ::Types::ArrayWrapper<T> to_array();
    ::Types::ArrayWrapper<const T> to_array() const;
    ::Types::ArrayWrapper<const T> to_carray() const;
    ::Types::ArrayWrapper<T> to_array(size_t);
    ::Types::ArrayWrapper<T> to_array(size_t, size_t);
    ::Types::ArrayWrapper<const T> to_array(size_t) const;
    ::Types::ArrayWrapper<const T> to_array(size_t, size_t) const;
    ::Types::ArrayWrapper<const T> to_carray(size_t) const;
    ::Types::ArrayWrapper<const T> to_carray(size_t, size_t) const;
    // XP2 declaration 0x2d07670
    // XP2 declaration 0x2d1cfe0
    void deallocate();
    // XP2 declaration 0x2d073d0
    // XP2 declaration 0x2d1ce00
    void resize(size_t nSize);
    void set_mem_hook(MEM_HOOK);
    void fill(const T &);
    uint size() const;
    uint capacity() const;
    bool empty() const;
    const T & at(size_t) const;
    // XP2 declaration 0x2d08600
    // XP2 declaration 0x2d1ded0
    T & at(size_t i);
    const T & operator[](size_t) const;
    // XP2 declaration 0x2d07ef0
    // XP2 declaration 0x2d1dd80
    T & operator[](size_t i);
    const T * data() const;
    T * data();
    const T * begin() const;
    T * begin();
    const T * end() const;
    T * end();
    const T * cbegin() const;
    const T * cend() const;
    const T & back() const;
    T & back();
    const T & front() const;
    T & front();
private:
    DynamicArray(DynamicArray &);
    const DynamicArray & operator=(const DynamicArray &);
};

} // namespace Types
