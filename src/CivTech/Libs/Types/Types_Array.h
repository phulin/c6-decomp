#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

template<class T, std::uint64_t SIZE>
struct StaticArray {
private:
    T m_aData[SIZE];
public:
    // XP2 declaration 0x2721230
    // XP2 declaration 0x2ab6b90
    // XP2 declaration 0x2add1c0
    // XP2 declaration 0x2add4b0
    // XP2 declaration 0x2c489c0
    void fill(const T & kValue);
    ::Types::ArrayWrapper<T > to_array();
    ::Types::ArrayWrapper<const T > to_array() const;
    ::Types::ArrayWrapper<const T > to_carray() const;
    ::Types::ArrayWrapper<const T > to_carray(size_t, size_t);
    ::Types::ArrayWrapper<T > to_array(size_t);
    ::Types::ArrayWrapper<T > to_array(size_t, size_t);
    ::Types::ArrayWrapper<const T > to_array(size_t) const;
    ::Types::ArrayWrapper<const T > to_array(size_t, size_t) const;
    // XP2 declaration 0x206fcf0
    // XP2 declaration 0x27063f0
    // XP2 declaration 0x2706400
    // XP2 declaration 0x2721cf0
    // XP2 declaration 0x274ce70
    // XP2 declaration 0x274ce80
    // XP2 declaration 0x274ce90
    // XP2 declaration 0x27cf3c0
    // XP2 declaration 0x27cf3f0
    // XP2 declaration 0x2a15540
    // XP2 declaration 0x2a15550
    // XP2 declaration 0x2acc350
    // XP2 declaration 0x2ad6220
    // XP2 declaration 0x2adf750
    // XP2 declaration 0x2adf9f0
    // XP2 declaration 0x2c48a00
    // XP2 declaration 0x2c63f90
    // XP2 declaration 0x2c63fa0
    // XP2 declaration 0x2c640e0
    // XP2 declaration 0x2c640f0
    // XP2 declaration 0x2c64330
    // XP2 declaration 0x2c64340
    // XP2 declaration 0x2c64560
    // XP2 declaration 0x2c64570
    // XP2 declaration 0x2c64650
    // XP2 declaration 0x2c64660
    // XP2 declaration 0x2c64740
    // XP2 declaration 0x2c64750
    // XP2 declaration 0x2c64a00
    // XP2 declaration 0x2c64a10
    // XP2 declaration 0x2c64af0
    // XP2 declaration 0x2c64b00
    // XP2 declaration 0x2c64be0
    // XP2 declaration 0x2c64bf0
    // XP2 declaration 0x2c64ec0
    // XP2 declaration 0x2c64ed0
    // XP2 declaration 0x2c651a0
    // XP2 declaration 0x2c651b0
    // XP2 declaration 0x2c65480
    // XP2 declaration 0x2c65490
    // XP2 declaration 0x2c65760
    // XP2 declaration 0x2c65770
    // XP2 declaration 0x2c65a20
    // XP2 declaration 0x2c65a30
    // XP2 declaration 0x2c65b10
    // XP2 declaration 0x2c65b20
    // XP2 declaration 0x2c65df0
    // XP2 declaration 0x2c65e00
    const T & at(size_t i) const;
    // XP2 declaration 0x204bee0
    // XP2 declaration 0x27063d0
    // XP2 declaration 0x27063e0
    // XP2 declaration 0x2707370
    // XP2 declaration 0x270ca50
    // XP2 declaration 0x270f210
    // XP2 declaration 0x2711040
    // XP2 declaration 0x2717d40
    // XP2 declaration 0x2721810
    // XP2 declaration 0x2726a60
    // XP2 declaration 0x2729ba0
    // XP2 declaration 0x272a380
    // XP2 declaration 0x273f1f0
    // XP2 declaration 0x273fbf0
    // XP2 declaration 0x27405d0
    // XP2 declaration 0x2740fd0
    // XP2 declaration 0x2741ac0
    // XP2 declaration 0x27422a0
    // XP2 declaration 0x27490f0
    // XP2 declaration 0x274d0a0
    // XP2 declaration 0x274d0b0
    // XP2 declaration 0x274d0c0
    // XP2 declaration 0x274dbe0
    // XP2 declaration 0x274fd30
    // XP2 declaration 0x2750540
    // XP2 declaration 0x2753c90
    // XP2 declaration 0x2754490
    // XP2 declaration 0x2759940
    // XP2 declaration 0x275cbe0
    // XP2 declaration 0x2760730
    // XP2 declaration 0x2760f40
    // XP2 declaration 0x2765b70
    // XP2 declaration 0x2768d60
    // XP2 declaration 0x276baf0
    // XP2 declaration 0x27be5d0
    // XP2 declaration 0x27bf040
    // XP2 declaration 0x27bf820
    // XP2 declaration 0x27bffd0
    // XP2 declaration 0x27c5520
    // XP2 declaration 0x27c75d0
    // XP2 declaration 0x27ccca0
    // XP2 declaration 0x27cf3d0
    // XP2 declaration 0x27cf3e0
    // XP2 declaration 0x27d0070
    // XP2 declaration 0x27d3b70
    // XP2 declaration 0x27d4a20
    // XP2 declaration 0x27d51c0
    // XP2 declaration 0x27d98c0
    // XP2 declaration 0x27db820
    // XP2 declaration 0x27dd410
    // XP2 declaration 0x27df200
    // XP2 declaration 0x27e0e80
    // XP2 declaration 0x27e6a20
    // XP2 declaration 0x27e9300
    // XP2 declaration 0x27eb370
    // XP2 declaration 0x27edc00
    // XP2 declaration 0x27ef930
    // XP2 declaration 0x27f1fd0
    // XP2 declaration 0x27f6c50
    // XP2 declaration 0x27fbaf0
    // XP2 declaration 0x27fd6d0
    // XP2 declaration 0x2800070
    // XP2 declaration 0x2801f90
    // XP2 declaration 0x2803da0
    // XP2 declaration 0x2808a70
    // XP2 declaration 0x280a540
    // XP2 declaration 0x2816110
    // XP2 declaration 0x2a148f0
    // XP2 declaration 0x2a14900
    // XP2 declaration 0x2a4f3d0
    // XP2 declaration 0x2ad77f0
    // XP2 declaration 0x2ad7800
    // XP2 declaration 0x2adf730
    // XP2 declaration 0x2adf9d0
    // XP2 declaration 0x2bfe540
    // XP2 declaration 0x2c48a10
    // XP2 declaration 0x2c62770
    // XP2 declaration 0x2c62780
    // XP2 declaration 0x2c62790
    // XP2 declaration 0x2c627a0
    // XP2 declaration 0x2c627b0
    // XP2 declaration 0x2c627c0
    // XP2 declaration 0x2c627d0
    // XP2 declaration 0x2c627e0
    // XP2 declaration 0x2c627f0
    // XP2 declaration 0x2c62800
    // XP2 declaration 0x2c62810
    // XP2 declaration 0x2c62820
    // XP2 declaration 0x2c62830
    // XP2 declaration 0x2c62840
    // XP2 declaration 0x2c62850
    // XP2 declaration 0x2c62860
    // XP2 declaration 0x2c62870
    // XP2 declaration 0x2c62880
    // XP2 declaration 0x2c62890
    // XP2 declaration 0x2c628a0
    // XP2 declaration 0x2c628b0
    // XP2 declaration 0x2c628c0
    // XP2 declaration 0x2c628d0
    // XP2 declaration 0x2c628e0
    // XP2 declaration 0x2c628f0
    // XP2 declaration 0x2c62900
    // XP2 declaration 0x2c62910
    // XP2 declaration 0x2c62920
    // XP2 declaration 0x2c62930
    // XP2 declaration 0x2c62940
    // XP2 declaration 0x2c62950
    // XP2 declaration 0x2c62960
    T & at(size_t i);
    // XP2 declaration 0x206fce0
    // XP2 declaration 0x27063b0
    // XP2 declaration 0x27063c0
    // XP2 declaration 0x2721380
    // XP2 declaration 0x274c280
    // XP2 declaration 0x274c390
    // XP2 declaration 0x274c3b0
    // XP2 declaration 0x27cf140
    // XP2 declaration 0x27cf1f0
    // XP2 declaration 0x2a13b40
    // XP2 declaration 0x2a13b50
    // XP2 declaration 0x2acc340
    // XP2 declaration 0x2ad6170
    // XP2 declaration 0x2add260
    // XP2 declaration 0x2add530
    // XP2 declaration 0x2c489e0
    // XP2 declaration 0x2c5f7f0
    // XP2 declaration 0x2c5f810
    // XP2 declaration 0x2c5f980
    // XP2 declaration 0x2c5f9c0
    // XP2 declaration 0x2c5fae0
    // XP2 declaration 0x2c5fb20
    // XP2 declaration 0x2c5fca0
    // XP2 declaration 0x2c5fcd0
    // XP2 declaration 0x2c5fe10
    // XP2 declaration 0x2c5fe30
    // XP2 declaration 0x2c5ff90
    // XP2 declaration 0x2c5ffb0
    // XP2 declaration 0x2c60110
    // XP2 declaration 0x2c60130
    // XP2 declaration 0x2c602c0
    // XP2 declaration 0x2c602e0
    // XP2 declaration 0x2c60400
    // XP2 declaration 0x2c60430
    // XP2 declaration 0x2c60590
    // XP2 declaration 0x2c605d0
    // XP2 declaration 0x2c60770
    // XP2 declaration 0x2c607c0
    // XP2 declaration 0x2c60950
    // XP2 declaration 0x2c60990
    // XP2 declaration 0x2c60ad0
    // XP2 declaration 0x2c60b10
    // XP2 declaration 0x2c60c20
    // XP2 declaration 0x2c60c40
    // XP2 declaration 0x2c60da0
    // XP2 declaration 0x2c60de0
    // XP2 declaration 0x2c60f40
    // XP2 declaration 0x2c60f90
    const T & operator[](size_t i) const;
    // XP2 declaration 0x204bed0
    // XP2 declaration 0x2706380
    // XP2 declaration 0x2706390
    // XP2 declaration 0x27212d0
    // XP2 declaration 0x274c410
    // XP2 declaration 0x274c500
    // XP2 declaration 0x274c5b0
    // XP2 declaration 0x27cf1a0
    // XP2 declaration 0x27cf1d0
    // XP2 declaration 0x2a133f0
    // XP2 declaration 0x2a13400
    // XP2 declaration 0x2ab6b30
    // XP2 declaration 0x2ab6b40
    // XP2 declaration 0x2add200
    // XP2 declaration 0x2add4d0
    // XP2 declaration 0x2c489f0
    // XP2 declaration 0x2c5f7d0
    // XP2 declaration 0x2c5f7e0
    // XP2 declaration 0x2c5f910
    // XP2 declaration 0x2c5f970
    // XP2 declaration 0x2c5fac0
    // XP2 declaration 0x2c5fad0
    // XP2 declaration 0x2c5fc30
    // XP2 declaration 0x2c5fc90
    // XP2 declaration 0x2c5fdf0
    // XP2 declaration 0x2c5fe00
    // XP2 declaration 0x2c5ff20
    // XP2 declaration 0x2c5ff80
    // XP2 declaration 0x2c600a0
    // XP2 declaration 0x2c60100
    // XP2 declaration 0x2c60250
    // XP2 declaration 0x2c602b0
    // XP2 declaration 0x2c603e0
    // XP2 declaration 0x2c603f0
    // XP2 declaration 0x2c60520
    // XP2 declaration 0x2c60580
    // XP2 declaration 0x2c60700
    // XP2 declaration 0x2c60760
    // XP2 declaration 0x2c608e0
    // XP2 declaration 0x2c60940
    // XP2 declaration 0x2c60ab0
    // XP2 declaration 0x2c60ac0
    // XP2 declaration 0x2c60c00
    // XP2 declaration 0x2c60c10
    // XP2 declaration 0x2c60d30
    // XP2 declaration 0x2c60d90
    // XP2 declaration 0x2c60ed0
    // XP2 declaration 0x2c60f30
    T & operator[](size_t i);
    const T * data() const;
    T * data();
    // XP2 declaration 0x28a25a0
    // XP2 declaration 0x2ac0fb0
    // XP2 declaration 0x2acc470
    // XP2 declaration 0x2ad6340
    // XP2 declaration 0x2adf370
    // XP2 declaration 0x2adf490
    const T * begin() const;
    // XP2 declaration 0x2899fd0
    // XP2 declaration 0x2a139b0
    // XP2 declaration 0x2a139d0
    // XP2 declaration 0x2ab4480
    T * begin();
    // XP2 declaration 0x28a25b0
    // XP2 declaration 0x2ac0fc0
    // XP2 declaration 0x2acc480
    // XP2 declaration 0x2ad6350
    // XP2 declaration 0x2adf380
    // XP2 declaration 0x2adf4a0
    const T * end() const;
    // XP2 declaration 0x2899fe0
    // XP2 declaration 0x2a139c0
    // XP2 declaration 0x2a139e0
    // XP2 declaration 0x2ab4490
    T * end();
    const T * cbegin() const;
    const T * cend() const;
    const T & back() const;
    T & back();
    const T & front() const;
    T & front();
    // XP2 declaration 0x274c240
    // XP2 declaration 0x274c270
    // XP2 declaration 0x274c380
    // XP2 declaration 0x274c3a0
    // XP2 declaration 0x280d110
    // XP2 declaration 0x2c5f800
    // XP2 declaration 0x2c5f9b0
    // XP2 declaration 0x2c5fb10
    // XP2 declaration 0x2c5fcc0
    // XP2 declaration 0x2c5fe20
    // XP2 declaration 0x2c5ffa0
    // XP2 declaration 0x2c60120
    // XP2 declaration 0x2c602d0
    // XP2 declaration 0x2c60420
    // XP2 declaration 0x2c605c0
    // XP2 declaration 0x2c607b0
    // XP2 declaration 0x2c60980
    // XP2 declaration 0x2c60b00
    // XP2 declaration 0x2c60c30
    // XP2 declaration 0x2c60dd0
    // XP2 declaration 0x2c60f80
    uint size() const;
    uint capacity() const;
    bool empty() const;
};

} // namespace Types

namespace Types::Details {

template<bool bPOD>
struct DynamicArrayUtility {
    // XP2 declaration 0x2d076a0
    // XP2 declaration 0x2d1d010
    template<class MethodT0>
    static void construct(MethodT0 * pkBegin, unsigned int nSize);
    // XP2 declaration 0x2d076d0
    // XP2 declaration 0x2d1d040
    template<class MethodT0>
    static void destruct(MethodT0 * pkBegin, unsigned int nSize);
};

} // namespace Types::Details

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

// Linux XP2 RVA 0x2d08000
// Linux XP2 RVA 0x2d097d0
// Linux XP2 RVA 0x2d19b70
template<class T>
ArrayWrapper<T>::ArrayWrapper(T* data, size_t count)
    : m_nCount(static_cast<uint>(count)), m_pElements(data) {}

// Linux XP2 RVA 0x2d06dd0
// Linux XP2 RVA 0x2d08610
// Linux XP2 RVA 0x2d09240
template<class T>
uint ArrayWrapper<T>::size() const {
    return m_nCount;
}

// Linux XP2 RVA 0x2d08620
// Linux XP2 RVA 0x2d08de0
// Linux XP2 RVA 0x2d09250
template<class T>
T& ArrayWrapper<T>::operator[](size_t index) const {
    return m_pElements[index];
}

// Linux XP2 RVA 0x2c489c0
template<class T, size_t N>
void StaticArray<T, N>::fill(const T& value) {
    for (auto& element : m_aData) element = value;
}

// Linux XP2 RVA 0x2707370
template<class T, size_t N>
T& StaticArray<T, N>::at(size_t i) {
    return m_aData[i];
}

// Linux XP2 RVA 0x206fcf0
template<class T, size_t N>
const T& StaticArray<T, N>::at(size_t i) const {
    return m_aData[i];
}

// Linux XP2 RVA 0x204bed0
template<class T, size_t N>
T& StaticArray<T, N>::operator[](size_t i) { return at(i); }

// Linux XP2 RVA 0x206fce0
template<class T, size_t N>
const T& StaticArray<T, N>::operator[](size_t i) const { return at(i); }

template<class T, size_t N>
uint StaticArray<T, N>::size() const { return N; }

} // namespace Types

#include <new>

namespace Types::Details {

// Linux XP2 RVA 0x2d076a0
// Linux XP2 RVA 0x2d1d010
template<bool Pod>
template<class T>
void DynamicArrayUtility<Pod>::construct(T* begin, unsigned count) {
    if (!Pod) {
        for (unsigned i = 0; i < count; ++i)
            ::new (static_cast<void*>(begin + i)) T;
    }
}

// Linux XP2 RVA 0x2d076d0
// Linux XP2 RVA 0x2d1d040
template<bool Pod>
template<class T>
void DynamicArrayUtility<Pod>::destruct(T* begin, unsigned count) {
    if (!Pod) {
        for (unsigned i = 0; i < count; ++i)
            begin[i].~T();
    }
}

} // namespace Types::Details

namespace Types {

// Linux XP2 RVA 0x2d072a0
// Linux XP2 RVA 0x2d1cd10
template<class T, class MemHook, bool Pod>
DynamicArray<T, MemHook, Pod>::DynamicArray(MemHook hook)
    : MemHook(hook), m_pData(nullptr), m_nSize(0) {}

// Linux XP2 RVA 0x2d07430
// Linux XP2 RVA 0x2d1ce60
template<class T, class MemHook, bool Pod>
DynamicArray<T, MemHook, Pod>::~DynamicArray() {
    deallocate();
}

// Linux XP2 RVA 0x2d07670
// Linux XP2 RVA 0x2d1cfe0
template<class T, class MemHook, bool Pod>
void DynamicArray<T, MemHook, Pod>::deallocate() {
    Details::DynamicArrayUtility<Pod>::destruct(m_pData, m_nSize);
    this->LocalFree(m_pData);
    m_pData = nullptr;
    m_nSize = 0;
}

// Linux XP2 RVA 0x2d073d0
// Linux XP2 RVA 0x2d1ce00
template<class T, class MemHook, bool Pod>
void DynamicArray<T, MemHook, Pod>::resize(size_t count) {
    if (m_nSize == static_cast<uint>(count)) return;
    deallocate();
    if (count == 0) return;
    m_nSize = static_cast<uint>(count);
    m_pData = static_cast<T*>(this->LocalAlloc(count * sizeof(T), alignof(T)));
    Details::DynamicArrayUtility<Pod>::construct(m_pData, m_nSize);
}

// Linux XP2 RVA 0x2d08600
// Linux XP2 RVA 0x2d1ded0
template<class T, class MemHook, bool Pod>
T& DynamicArray<T, MemHook, Pod>::at(size_t index) {
    return m_pData[index];
}

// Linux XP2 RVA 0x2d07ef0
// Linux XP2 RVA 0x2d1dd80
template<class T, class MemHook, bool Pod>
T& DynamicArray<T, MemHook, Pod>::operator[](size_t index) {
    return at(index);
}

} // namespace Types

namespace Types {

template<class T, size_t N>
T* StaticArray<T, N>::begin() { return m_aData; }

template<class T, size_t N>
const T* StaticArray<T, N>::begin() const { return m_aData; }

template<class T, size_t N>
T* StaticArray<T, N>::end() { return m_aData + N; }

template<class T, size_t N>
const T* StaticArray<T, N>::end() const { return m_aData + N; }

} // namespace Types
