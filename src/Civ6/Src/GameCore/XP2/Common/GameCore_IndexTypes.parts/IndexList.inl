#pragma once

#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore {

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

} // namespace GameCore
