#pragma once

#include "GameCore/Utilities/WeightedVector.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "Serialization/ContainerStreams.hpp"
#include "fastdelegate/FastDelegate2.inl"
#include <algorithm>

namespace GameCore::Utilities {

// Linux XP2 template WeightedVector.operator=
// Linux XP2 template WeightedVector.WeightedElement.operator=
// Linux XP2 template WeightedVector.WeightedElement.~WeightedElement
// Implicit assignment and element destruction in the generated declarations.

// Linux XP2 template WeightedVector.WeightedVector
template<class T, int N>
WeightedVector<T, N>::WeightedVector() = default;

// Linux XP2 template WeightedVector.~WeightedVector
template<class T, int N>
WeightedVector<T, N>::~WeightedVector() = default;

template<class T, int N>
WeightedVector<T, N>::WeightedElement::WeightedElement() : m_Element(), m_iWeight(0) {}

// Linux XP2 template WeightedVector.WeightedElement.WeightedElement
template<class T, int N>
WeightedVector<T, N>::WeightedElement::WeightedElement(const WeightedElement& other)
    : m_Element(other.m_Element), m_iWeight(other.m_iWeight) {}

// Linux XP2 template WeightedVector.WeightedElement.operator<
template<class T, int N>
bool WeightedVector<T, N>::WeightedElement::operator<(const WeightedElement& rhs) const {
    return m_iWeight > rhs.m_iWeight;
}

// Linux XP2 template WeightedVector.WeightedElement.Read
template<class T, int N>
void WeightedVector<T, N>::WeightedElement::Read(::Serialization::IStream& stream) {
    stream >> m_Element;
    stream >> m_iWeight;
}

// Linux XP2 template WeightedVector.WeightedElement.Write
template<class T, int N>
void WeightedVector<T, N>::WeightedElement::Write(::Serialization::OStream& stream) const {
    stream << m_Element;
    stream << m_iWeight;
}

// Linux XP2 template WeightedVector.Read
template<class T, int N>
void WeightedVector<T, N>::Read(::Serialization::IStream& stream) { stream >> m_pItems; }

// Linux XP2 template WeightedVector.Write
template<class T, int N>
void WeightedVector<T, N>::Write(::Serialization::OStream& stream) const { stream << m_pItems; }

// Linux XP2 template WeightedVector.reserve
template<class T, int N>
void WeightedVector<T, N>::reserve(uint count) { m_pItems.reserve(count); }

// Linux XP2 template WeightedVector.clear
template<class T, int N>
void WeightedVector<T, N>::clear() { m_pItems.clear(); }

// Linux XP2 template WeightedVector.size
template<class T, int N>
int WeightedVector<T, N>::size() const { return static_cast<int>(m_pItems.size()); }

// Linux XP2 template WeightedVector.begin
template<class T, int N>
typename WeightedVector<T, N>::const_iterator WeightedVector<T, N>::begin() const { return m_pItems.begin(); }

// Linux XP2 template WeightedVector.end
template<class T, int N>
typename WeightedVector<T, N>::const_iterator WeightedVector<T, N>::end() const { return m_pItems.end(); }

template<class T, int N>
typename WeightedVector<T, N>::iterator WeightedVector<T, N>::begin() { return m_pItems.begin(); }

template<class T, int N>
typename WeightedVector<T, N>::iterator WeightedVector<T, N>::end() { return m_pItems.end(); }

// Linux XP2 template WeightedVector.GetElement
template<class T, int N>
const T& WeightedVector<T, N>::GetElement(unsigned i) const { return m_pItems[i].m_Element; }

// Linux XP2 template WeightedVector.SetWeight
template<class T, int N>
void WeightedVector<T, N>::SetWeight(unsigned i, int weight) { m_pItems[i].m_iWeight = weight; }

// Linux XP2 template WeightedVector.push_back
template<class T, int N>
unsigned WeightedVector<T, N>::push_back(const T& element, int weight) {
    WeightedElement item;
    item.m_Element = element;
    item.m_iWeight = weight;
    return m_pItems.push_back(item);
}

// Linux XP2 template WeightedVector.StableSortItems
template<class T, int N>
void WeightedVector<T, N>::StableSortItems() { std::stable_sort(m_pItems.begin(), m_pItems.end()); }

// Linux XP2 template WeightedVector.GetTotalWeight
template<class T, int N>
int WeightedVector<T, N>::GetTotalWeight() {
    unsigned total = 0;
    for (std::size_t i = 0; i < m_pItems.size(); ++i) {
        const WeightedElement item(m_pItems[i]);
        total += item.m_iWeight;
    }
    return static_cast<int>(total);
}

// Linux XP2 template WeightedVector.ChooseAtRandom
template<class T, int N>
T WeightedVector<T, N>::ChooseAtRandom(Random::RandomNumberDelegate* roll, const char* name) {
    const auto i = (*roll)(static_cast<unsigned short>(m_pItems.size()), name);
    WeightedElement item(m_pItems[i]);
    return item.m_Element;
}

// Linux XP2 template WeightedVector.RemoveAtRandom
template<class T, int N>
T WeightedVector<T, N>::RemoveAtRandom(Random::RandomNumberDelegate* roll, const char* name) {
    const auto i = (*roll)(static_cast<unsigned short>(m_pItems.size()), name);
    WeightedElement item(m_pItems[i]);
    m_pItems.erase(m_pItems.get_iterator(i));
    return item.m_Element;
}

// Linux XP2 template WeightedVector.ChooseByWeight
template<class T, int N>
T WeightedVector<T, N>::ChooseByWeight(Random::RandomNumberDelegate* roll, const char* name) {
    WeightedElement selected;
    unsigned remaining = (*roll)(static_cast<unsigned short>(GetTotalWeight()), name);
    for (unsigned i = 0; i < m_pItems.size(); ++i) {
        selected = m_pItems[i];
        remaining -= selected.m_iWeight;
        if (static_cast<int>(remaining) < 0) return selected.m_Element;
    }
    return selected.m_Element;
}

} // namespace GameCore::Utilities
