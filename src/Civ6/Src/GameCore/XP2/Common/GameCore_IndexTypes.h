#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore {

template<class T, class COLLECTION, const COLLECTION &(*CALLFUNC)(), class Enable>
class IndexList {
    ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> > m_data;
    T s_Purgatory;
public:
    // XP2 declaration 0x1ff6650
    // XP2 declaration 0x1ff75c0
    // XP2 declaration 0x20028d0
    // XP2 declaration 0x2003b40
    // XP2 declaration 0x20703a0
    // XP2 declaration 0x2070a50
    // XP2 declaration 0x2070ea0
    // XP2 declaration 0x20a0e70
    // XP2 declaration 0x211b680
    // XP2 declaration 0x211ca10
    // XP2 declaration 0x2129a30
    // XP2 declaration 0x2129a40
    // XP2 declaration 0x214df00
    // XP2 declaration 0x218f270
    // XP2 declaration 0x21ac130
    // XP2 declaration 0x26a8410
    // XP2 declaration 0x26b7660
    // XP2 declaration 0x26b7680
    // XP2 declaration 0x26b76a0
    // XP2 declaration 0x26b76c0
    // XP2 declaration 0x26b76e0
    // XP2 declaration 0x26b7700
    // XP2 declaration 0x26b7720
    // XP2 declaration 0x26b7740
    // XP2 declaration 0x294d130
    // XP2 declaration 0x294d140
    // XP2 declaration 0x29fba60
    // XP2 declaration 0x2a1d430
    // XP2 declaration 0x2a55a40
    // XP2 declaration 0x2ab4ed0
    // XP2 declaration 0x2ad6090
    // XP2 declaration 0x2b432b0
    // XP2 declaration 0x2b49c80
    // XP2 declaration 0x2b78350
    // XP2 declaration 0x2c3f020
    // XP2 declaration 0x2c4e9e0
    // XP2 declaration 0x2c53750
    IndexList();
    // XP2 declaration 0x206c860
    // XP2 declaration 0x20a0d00
    // XP2 declaration 0x20a0fb0
    // XP2 declaration 0x20a10d0
    // XP2 declaration 0x21949e0
    // XP2 declaration 0x21d57b0
    // XP2 declaration 0x2920e40
    // XP2 declaration 0x29fbc00
    // XP2 declaration 0x2b98270
    IndexList(const T & init);
    // XP2 declaration 0x206d3d0
    // XP2 declaration 0x2127260
    // XP2 declaration 0x21272b0
    // XP2 declaration 0x218a110
    // XP2 declaration 0x29fba70
    // XP2 declaration 0x2b34e20
    // XP2 declaration 0x2dd8c80
    void Initialize(const T & init);
    // XP2 declaration 0x1ff7150
    // XP2 declaration 0x1ff80c0
    // XP2 declaration 0x2006fa0
    // XP2 declaration 0x2008de0
    // XP2 declaration 0x2070560
    // XP2 declaration 0x2070c90
    // XP2 declaration 0x2071060
    // XP2 declaration 0x2118e00
    // XP2 declaration 0x2119490
    // XP2 declaration 0x21511c0
    // XP2 declaration 0x218a300
    // XP2 declaration 0x2194fa0
    // XP2 declaration 0x21950d0
    // XP2 declaration 0x21ad360
    // XP2 declaration 0x26a8bf0
    // XP2 declaration 0x294d0a0
    // XP2 declaration 0x294d460
    // XP2 declaration 0x2a1df20
    // XP2 declaration 0x2a55db0
    // XP2 declaration 0x2abe560
    // XP2 declaration 0x2abe9b0
    // XP2 declaration 0x2b35260
    // XP2 declaration 0x2b43da0
    // XP2 declaration 0x2b74b30
    // XP2 declaration 0x2c3fb10
    // XP2 declaration 0x2c4efe0
    // XP2 declaration 0x2c50190
    void Reset();
    // XP2 declaration 0x1fe3c40
    // XP2 declaration 0x1fe3cc0
    // XP2 declaration 0x2002960
    // XP2 declaration 0x2003e20
    // XP2 declaration 0x206bec0
    // XP2 declaration 0x206c1a0
    // XP2 declaration 0x206c300
    // XP2 declaration 0x207f300
    // XP2 declaration 0x20a0e80
    // XP2 declaration 0x20a2cc0
    // XP2 declaration 0x20a2ee0
    // XP2 declaration 0x20a2f20
    // XP2 declaration 0x214f6a0
    // XP2 declaration 0x2191190
    // XP2 declaration 0x2194a20
    // XP2 declaration 0x2194a60
    // XP2 declaration 0x21abf70
    // XP2 declaration 0x21d6ed0
    // XP2 declaration 0x26b8980
    // XP2 declaration 0x26b89c0
    // XP2 declaration 0x26b8a00
    // XP2 declaration 0x26b8a40
    // XP2 declaration 0x26b8a80
    // XP2 declaration 0x26b8ac0
    // XP2 declaration 0x26b8b00
    // XP2 declaration 0x26b8b40
    // XP2 declaration 0x294d160
    // XP2 declaration 0x294d1a0
    // XP2 declaration 0x29ff520
    // XP2 declaration 0x2a1c560
    // XP2 declaration 0x2a55b20
    // XP2 declaration 0x2ab6b50
    // XP2 declaration 0x2b34d20
    // XP2 declaration 0x2b351a0
    // XP2 declaration 0x2b74010
    // XP2 declaration 0x2c2c1c0
    void Reset(const T & value);
    // XP2 declaration 0x1ff7550
    // XP2 declaration 0x1ff84e0
    // XP2 declaration 0x2007150
    // XP2 declaration 0x20096b0
    // XP2 declaration 0x206fe70
    // XP2 declaration 0x206ff20
    // XP2 declaration 0x206ffd0
    // XP2 declaration 0x20a2d20
    // XP2 declaration 0x211c4b0
    // XP2 declaration 0x211d740
    // XP2 declaration 0x2156c60
    // XP2 declaration 0x218fee0
    // XP2 declaration 0x2194aa0
    // XP2 declaration 0x2194ee0
    // XP2 declaration 0x21ad1f0
    // XP2 declaration 0x26a8c00
    // XP2 declaration 0x26b8b80
    // XP2 declaration 0x294d2e0
    // XP2 declaration 0x294d300
    // XP2 declaration 0x2a1dfd0
    // XP2 declaration 0x2a55c20
    // XP2 declaration 0x2ad6210
    // XP2 declaration 0x2b43f50
    // XP2 declaration 0x2b4a900
    // XP2 declaration 0x2b78eb0
    // XP2 declaration 0x2c3fcf0
    // XP2 declaration 0x2c50170
    const ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x1ff7200
    // XP2 declaration 0x1ff8170
    // XP2 declaration 0x2002bf0
    // XP2 declaration 0x2008e90
    // XP2 declaration 0x206e5e0
    // XP2 declaration 0x2070610
    // XP2 declaration 0x2070d40
    // XP2 declaration 0x2071110
    // XP2 declaration 0x210cea0
    // XP2 declaration 0x210fa30
    // XP2 declaration 0x2118fa0
    // XP2 declaration 0x2118fe0
    // XP2 declaration 0x2195040
    // XP2 declaration 0x2195180
    // XP2 declaration 0x21ad410
    // XP2 declaration 0x26a8bc0
    // XP2 declaration 0x294d200
    // XP2 declaration 0x294d210
    // XP2 declaration 0x2a1df30
    // XP2 declaration 0x2a55e60
    // XP2 declaration 0x2abe610
    // XP2 declaration 0x2abea60
    // XP2 declaration 0x2b43e50
    // XP2 declaration 0x2b4a810
    // XP2 declaration 0x2b78e50
    // XP2 declaration 0x2c3fbc0
    // XP2 declaration 0x2c50240
    // XP2 declaration 0x2c51010
    ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x206e040
    // XP2 declaration 0x206e0a0
    // XP2 declaration 0x206e140
    // XP2 declaration 0x208f0d0
    // XP2 declaration 0x20a1410
    // XP2 declaration 0x20bd120
    // XP2 declaration 0x20e0f90
    // XP2 declaration 0x20e1010
    // XP2 declaration 0x21192b0
    // XP2 declaration 0x2119320
    // XP2 declaration 0x212a1d0
    // XP2 declaration 0x214f140
    // XP2 declaration 0x2189cc0
    // XP2 declaration 0x2194ab0
    // XP2 declaration 0x21d66e0
    // XP2 declaration 0x263e1c0
    // XP2 declaration 0x26a8240
    // XP2 declaration 0x28bcfd0
    // XP2 declaration 0x2b356c0
    // XP2 declaration 0x2c2c740
    // XP2 declaration 0x2c4fe40
    const T & operator[](int i) const;
    // XP2 declaration 0x1fe5420
    // XP2 declaration 0x2004230
    // XP2 declaration 0x206c010
    // XP2 declaration 0x206e0e0
    // XP2 declaration 0x206e180
    // XP2 declaration 0x20a0d70
    // XP2 declaration 0x20a0ec0
    // XP2 declaration 0x20a1010
    // XP2 declaration 0x20a1120
    // XP2 declaration 0x21194a0
    // XP2 declaration 0x21194e0
    // XP2 declaration 0x2127bf0
    // XP2 declaration 0x212a140
    // XP2 declaration 0x212a180
    // XP2 declaration 0x218a020
    // XP2 declaration 0x21ac950
    // XP2 declaration 0x21d5830
    // XP2 declaration 0x243b0a0
    // XP2 declaration 0x26a8320
    // XP2 declaration 0x26b83c0
    // XP2 declaration 0x26b8460
    // XP2 declaration 0x26b84a0
    // XP2 declaration 0x26b84e0
    // XP2 declaration 0x26b8520
    // XP2 declaration 0x26b8560
    // XP2 declaration 0x26b85a0
    // XP2 declaration 0x26b8610
    // XP2 declaration 0x29fba80
    // XP2 declaration 0x2a1c600
    // XP2 declaration 0x2a55c30
    // XP2 declaration 0x2b35680
    // XP2 declaration 0x2b74920
    // XP2 declaration 0x2c2c280
    // XP2 declaration 0x2c4f180
    T & operator[](int i);
    // XP2 declaration 0x20a0d50
    // XP2 declaration 0x2c2c250
    // XP2 declaration 0x2c4fe20
    bool IsValidIndex(uint uiIndex) const;
    // XP2 declaration 0x2002de0
    // XP2 declaration 0x2119390
    // XP2 declaration 0x2b73dc0
    typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // XP2 declaration 0x2002df0
    // XP2 declaration 0x21193a0
    typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x20a0db0
    // XP2 declaration 0x20a0f00
    // XP2 declaration 0x20a1170
    // XP2 declaration 0x21d58b0
    // XP2 declaration 0x289a1a0
    // XP2 declaration 0x2b741f0
    typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // XP2 declaration 0x20a0dc0
    // XP2 declaration 0x20a0f10
    // XP2 declaration 0x20a1180
    // XP2 declaration 0x21d58c0
    // XP2 declaration 0x289a1b0
    typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::iterator end();
    typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x1ff7210
    // XP2 declaration 0x1ff8180
    // XP2 declaration 0x2006fb0
    // XP2 declaration 0x2008ea0
    // XP2 declaration 0x2070620
    // XP2 declaration 0x2070d50
    // XP2 declaration 0x2071130
    // XP2 declaration 0x2151270
    // XP2 declaration 0x2191a10
    // XP2 declaration 0x2195000
    // XP2 declaration 0x2195190
    // XP2 declaration 0x21ad420
    // XP2 declaration 0x294d3a0
    // XP2 declaration 0x294d470
    // XP2 declaration 0x2a1df40
    // XP2 declaration 0x2a55e70
    // XP2 declaration 0x2abea70
    // XP2 declaration 0x2b4e0d0
    // XP2 declaration 0x2b7b720
    // XP2 declaration 0x2c3fbd0
    // XP2 declaration 0x2c50250
    template<class MethodT0>
    std::enable_if_t<std::is_arithmetic<MethodT0>::value || std::is_same<MethodT0, FixedPoint>::value, void> DoReset();
    // XP2 declaration 0x211a000
    // XP2 declaration 0x211dd80
    // XP2 declaration 0x26ab430
    // XP2 declaration 0x2abe630
    // XP2 declaration 0x2c543c0
    template<class MethodT0>
    std::enable_if_t<!std::is_arithmetic<MethodT0>::value && !std::is_same<MethodT0, FixedPoint>::value && std::is_class<MethodT0>::value, void> DoReset();
public:
    IndexList(const IndexList&) = default;
    IndexList(IndexList&&);
    IndexList& operator=(const IndexList&) = default;
    IndexList& operator=(IndexList&&);
    ~IndexList();
};

// Linux XP2 template IndexList.IndexList
template<class T, class C, const C& (*F)(), class E>
IndexList<T, C, F, E>::IndexList() = default;

template<class T, class C, const C& (*F)(), class E>
IndexList<T, C, F, E>::IndexList(const T& init) { Reset(init); }

template<class T, class C, const C& (*F)(), class E>
IndexList<T, C, F, E>::IndexList(IndexList&&) = default;

// Linux XP2 template IndexList.operator=
template<class T, class C, const C& (*F)(), class E>
IndexList<T, C, F, E>& IndexList<T, C, F, E>::operator=(IndexList&&) = default;

// Linux XP2 template IndexList.Initialize
template<class T, class C, const C& (*F)(), class E>
void IndexList<T, C, F, E>::Initialize(const T& init) { Reset(init); }

// Linux XP2 template IndexList.ResetValue
template<class T, class C, const C& (*F)(), class E>
void IndexList<T, C, F, E>::Reset(const T& value) {
    s_Purgatory = value;
    m_data.assign(F().GetCount(), value);
}

// Linux XP2 template IndexList.Reset
template<class T, class C, const C& (*F)(), class E>
void IndexList<T, C, F, E>::Reset() {
    C6If(std::is_enum<T>(), [&](auto) { this->Reset(s_Purgatory); },
        [&](auto id) { this->template DoReset<std::decay_t<decltype(id(std::declval<T>()))>>(); });
}

// Linux XP2 template IndexList.DoReset
template<class T, class C, const C& (*F)(), class E>
template<class U>
std::enable_if_t<std::is_arithmetic<U>::value || std::is_same<U, FixedPoint>::value, void>
IndexList<T, C, F, E>::DoReset() {
    s_Purgatory = 0;
    const auto count = F().GetCount();
    m_data.assign(count, T(0));
}

template<class T, class C, const C& (*F)(), class E>
template<class U>
std::enable_if_t<!std::is_arithmetic<U>::value && !std::is_same<U, FixedPoint>::value &&
                 std::is_class<U>::value, void>
IndexList<T, C, F, E>::DoReset() {
    s_Purgatory = T();
    const auto count = F().GetCount();
    m_data.assign(count, T());
}

// Linux XP2 template IndexList.get
template<class T, class C, const C& (*F)(), class E>
const ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>& IndexList<T, C, F, E>::get() const {
    return m_data;
}

// Linux XP2 template IndexList.edit
template<class T, class C, const C& (*F)(), class E>
::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>& IndexList<T, C, F, E>::edit() {
    return m_data;
}

// Linux XP2 template IndexList.IsValidIndex
template<class T, class C, const C& (*F)(), class E>
bool IndexList<T, C, F, E>::IsValidIndex(uint i) const { return i < get().size(); }

// Linux XP2 template IndexList.operator[]
template<class T, class C, const C& (*F)(), class E>
T& IndexList<T, C, F, E>::operator[](int i) {
    return i >= 0 && i < static_cast<int>(m_data.size()) ? m_data[i] : s_Purgatory;
}

template<class T, class C, const C& (*F)(), class E>
const T& IndexList<T, C, F, E>::operator[](int i) const {
    return i >= 0 && i < static_cast<int>(m_data.size()) ? m_data[i] : s_Purgatory;
}

// Linux XP2 template IndexList.begin
template<class T, class C, const C& (*F)(), class E>
typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>::const_iterator
IndexList<T, C, F, E>::begin() const { return m_data.begin(); }

// Linux XP2 template IndexList.end
template<class T, class C, const C& (*F)(), class E>
typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>::const_iterator
IndexList<T, C, F, E>::end() const { return m_data.end(); }

template<class T, class C, const C& (*F)(), class E>
typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>::iterator
IndexList<T, C, F, E>::begin() { return m_data.begin(); }

template<class T, class C, const C& (*F)(), class E>
typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>::iterator
IndexList<T, C, F, E>::end() { return m_data.end(); }

// Linux XP2 template IndexList.~IndexList
template<class T, class C, const C& (*F)(), class E>
IndexList<T, C, F, E>::~IndexList() = default;

} // namespace GameCore

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

namespace Serialization {

// Linux XP2 template Serialization.WriteIndexHashArray
template<class T, class Collection>
bool WriteIndexHashArray(OStream& out, const T* values, const Collection& definitions) {
    const uint count = definitions.GetCount();
    out << count;
    for (uint i = 0; i < count; ++i) {
        out << static_cast<uint>(definitions.At(i)->GetTypeHash());
        out << values[i];
    }
    return true;
}

// Linux XP2 template Serialization.ReadIndexHashArray
template<class T, class Collection>
bool ReadIndexHashArray(IStream& in, T* values, const Collection& definitions) {
    uint count;
    in >> count;
    for (uint i = 0; i < count; ++i) {
        uint hash;
        in >> hash;
        const auto index = HashToIndex(hash, definitions);
        if (index >= 0) {
            in >> values[index];
        } else {
            T discarded;
            in >> discarded;
        }
    }
    return true;
}

// Linux XP2 RVA 0x1ff7480
// Linux XP2 RVA 0x2a55ae0
// Linux XP2 RVA 0x2b78e70
template<class T, class C, const C& (*F)()>
OStream& operator<<(OStream& out, const GameCore::IndexList<T, C, F, void>& list) {
    WriteIndexHashArray(out, list.get().data(), F());
    return out;
}

// Linux XP2 RVA 0x1ff7100
// Linux XP2 RVA 0x2a55a90
// Linux XP2 RVA 0x2b78e00
template<class T, class C, const C& (*F)()>
IStream& operator>>(IStream& in, GameCore::IndexList<T, C, F, void>& list) {
    list.Reset();
    ReadIndexHashArray(in, list.edit().data(), F());
    return in;
}

// Linux XP2 template Serialization.ReadIndexHashArrayVersioned
template<class T, class Default, class Collection>
bool ReadIndexHashArrayVersioned(IStream& in, T* values, const Collection& definitions,
                                 int version, int&& required, Default&& fallback) {
    if (version < required) {
        for (const auto& row : definitions) values[row->GetCollectionIndex()] = fallback;
        return true;
    }
    return ReadIndexHashArray(in, values, definitions);
}

// Linux XP2 template Serialization.ReadArrayVersioned
template<class T, class Default>
int ReadArrayVersioned(IStream& in, T* values, std::size_t capacity,
                       int version, int&& required, Default fallback) {
    uint count;
    if (version < required) {
        for (uint i = 0; i < capacity; ++i) values[i] = fallback;
        count = static_cast<uint>(capacity);
    } else {
        in >> count;
        for (uint i = 0; i < count; ++i) {
            if (i >= capacity) {
                T discarded;
                in >> discarded;
            } else {
                in >> values[i];
            }
        }
    }
    return static_cast<int>(count);
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

// Linux XP2 RVA 0x1ff7570
template<class T, class Definitions, const Definitions& (*GetDefinitions)()>
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::IndexList<T, Definitions, GetDefinitions, void>& readFrom) {
    saveTo << readFrom.get();
    return saveTo;
}
