#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Utilities {

template<class T, int Nui>
class WeightedVector {
    struct WeightedElement;
    using ItemVectorType = ::Types::Vector<WeightedElement, ::Types::LinearAlloc::DefaultInline<WeightedElement, Nui, 1, 0> >;
    using iterator = WeightedElement *;
    using const_iterator = const WeightedElement *;
    struct WeightedElement {
        // Linux XP2 RVA 0x282a330
        friend ::Serialization::OStream& operator<<(::Serialization::OStream& out, const WeightedElement& item) {
            item.Write(out);
            return out;
        }
        // Linux XP2 RVA 0x282b770
        friend ::Serialization::IStream& operator>>(::Serialization::IStream& in, WeightedElement& item) {
            item.Read(in);
            return in;
        }
        T m_Element;
        int m_iWeight;
        // XP2 declaration 0x1ffa940
        // XP2 declaration 0x2053a30
        // XP2 declaration 0x2140790
        // XP2 declaration 0x2182590
        // XP2 declaration 0x2190ed0
        // XP2 declaration 0x263ece0
        // XP2 declaration 0x26ab970
        // XP2 declaration 0x2704cc0
        // XP2 declaration 0x282b7b0
        // XP2 declaration 0x283e510
        // XP2 declaration 0x294d620
        // XP2 declaration 0x2976610
        // XP2 declaration 0x297f350
        // XP2 declaration 0x297f860
        // XP2 declaration 0x2980280
        // XP2 declaration 0x29d9330
        // XP2 declaration 0x29de200
        // XP2 declaration 0x29fe9d0
        // XP2 declaration 0x29ff040
        // XP2 declaration 0x2a045f0
        // XP2 declaration 0x2a31350
        // XP2 declaration 0x2b08d00
        // XP2 declaration 0x2b55cc0
        // XP2 declaration 0x2bb94e0
        // XP2 declaration 0x2c547a0
        // XP2 declaration 0x2c55100
        // XP2 declaration 0x2c975f0
        // XP2 declaration 0x2d85530
        // XP2 declaration 0x2de3940
        // XP2 declaration 0x2ded0a0
        // XP2 declaration 0x2df8df0
        // XP2 declaration 0x2df91d0
        // XP2 declaration 0x2df95b0
        // XP2 declaration 0x2df9990
        // XP2 declaration 0x2df9d70
        WeightedElement();
        // XP2 declaration 0x1ffa930
        // XP2 declaration 0x2053a20
        // XP2 declaration 0x2140770
        // XP2 declaration 0x2182710
        // XP2 declaration 0x2191050
        // XP2 declaration 0x263ee60
        // XP2 declaration 0x26abaf0
        // XP2 declaration 0x2704e40
        // XP2 declaration 0x2708f80
        // XP2 declaration 0x283e4e0
        // XP2 declaration 0x294d7a0
        // XP2 declaration 0x2976790
        // XP2 declaration 0x297f500
        // XP2 declaration 0x297f9f0
        // XP2 declaration 0x2980400
        // XP2 declaration 0x29d94b0
        // XP2 declaration 0x29de380
        // XP2 declaration 0x29fe960
        // XP2 declaration 0x29ff1e0
        // XP2 declaration 0x2a047a0
        // XP2 declaration 0x2a314d0
        // XP2 declaration 0x2b08eb0
        // XP2 declaration 0x2b55e70
        // XP2 declaration 0x2bb96a0
        // XP2 declaration 0x2c54920
        // XP2 declaration 0x2c55280
        // XP2 declaration 0x2c974d0
        // XP2 declaration 0x2d856b0
        // XP2 declaration 0x2de3ac0
        // XP2 declaration 0x2ded220
        // XP2 declaration 0x2df8f70
        // XP2 declaration 0x2df9350
        // XP2 declaration 0x2df9730
        // XP2 declaration 0x2df9b10
        // XP2 declaration 0x2df9ef0
        WeightedElement(const WeightedElement & source);
        // XP2 declaration 0x282b7c0
        void Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x282a350
        void Write(::Serialization::OStream & saveTo) const;
        AutoVariableString toString() const;
        // XP2 declaration 0x282cbc0
        // XP2 declaration 0x29debc0
        bool operator<(const WeightedElement & b2) const;
    };
    ItemVectorType m_pItems;
public:
    // XP2 declaration 0x1fe5810
    // XP2 declaration 0x203b990
    // XP2 declaration 0x213caf0
    // XP2 declaration 0x217a4b0
    // XP2 declaration 0x2189e90
    // XP2 declaration 0x263cdb0
    // XP2 declaration 0x26a8cb0
    // XP2 declaration 0x2704960
    // XP2 declaration 0x28292e0
    // XP2 declaration 0x2832da0
    // XP2 declaration 0x294d220
    // XP2 declaration 0x2974840
    // XP2 declaration 0x297a9b0
    // XP2 declaration 0x297ac90
    // XP2 declaration 0x297ae90
    // XP2 declaration 0x29d4200
    // XP2 declaration 0x29db900
    // XP2 declaration 0x29fc9c0
    // XP2 declaration 0x29fee20
    // XP2 declaration 0x2a02480
    // XP2 declaration 0x2a2e650
    // XP2 declaration 0x2b079e0
    // XP2 declaration 0x2b557b0
    // XP2 declaration 0x2baabb0
    // XP2 declaration 0x2c4f370
    // XP2 declaration 0x2c4f9e0
    // XP2 declaration 0x2c97120
    // XP2 declaration 0x2d85290
    // XP2 declaration 0x2dd9620
    // XP2 declaration 0x2dea210
    // XP2 declaration 0x2df2a40
    // XP2 declaration 0x2df2b70
    // XP2 declaration 0x2df2ca0
    // XP2 declaration 0x2df2de0
    // XP2 declaration 0x2df2f20
    WeightedVector();
    // XP2 declaration 0x1fe58e0
    // XP2 declaration 0x203ba50
    // XP2 declaration 0x213cc20
    // XP2 declaration 0x217a590
    // XP2 declaration 0x2189f50
    // XP2 declaration 0x263cf30
    // XP2 declaration 0x26a6180
    // XP2 declaration 0x26a8d90
    // XP2 declaration 0x2704a20
    // XP2 declaration 0x2832f40
    // XP2 declaration 0x294d2d0
    // XP2 declaration 0x2974930
    // XP2 declaration 0x297ab90
    // XP2 declaration 0x297ae60
    // XP2 declaration 0x297b030
    // XP2 declaration 0x29d4270
    // XP2 declaration 0x29dba60
    // XP2 declaration 0x29fcab0
    // XP2 declaration 0x29fef70
    // XP2 declaration 0x2a02560
    // XP2 declaration 0x2a2e7f0
    // XP2 declaration 0x2b07b60
    // XP2 declaration 0x2b558c0
    // XP2 declaration 0x2baad70
    // XP2 declaration 0x2c4f680
    // XP2 declaration 0x2c4faa0
    // XP2 declaration 0x2c971b0
    // XP2 declaration 0x2d85370
    // XP2 declaration 0x2dd9740
    // XP2 declaration 0x2dea350
    // XP2 declaration 0x2df2b60
    // XP2 declaration 0x2df2c90
    // XP2 declaration 0x2df2dd0
    // XP2 declaration 0x2df2f10
    // XP2 declaration 0x2df3050
    ~WeightedVector();
    // XP2 declaration 0x1fe58d0
    // XP2 declaration 0x297b010
    // XP2 declaration 0x29dba50
    // XP2 declaration 0x2a2e7d0
    const T & GetElement(unsigned int iIndex) const;
    int GetWeight(unsigned int) const;
    void IncreaseWeight(unsigned int, int);
    // XP2 declaration 0x297b020
    // XP2 declaration 0x2a2e7e0
    void SetWeight(unsigned int iIndex, int iWeight);
    // XP2 declaration 0x2140980
    // XP2 declaration 0x263ef30
    // XP2 declaration 0x283e690
    // XP2 declaration 0x2976860
    // XP2 declaration 0x2980620
    // XP2 declaration 0x29feb50
    // XP2 declaration 0x29ff330
    // XP2 declaration 0x2a04860
    // XP2 declaration 0x2a316f0
    // XP2 declaration 0x2b08f80
    // XP2 declaration 0x2b55f40
    // XP2 declaration 0x2bea640
    // XP2 declaration 0x2d85770
    int GetTotalWeight();
    // XP2 declaration 0x1fe5880
    // XP2 declaration 0x203b9b0
    // XP2 declaration 0x213cb10
    // XP2 declaration 0x217a4f0
    // XP2 declaration 0x2189eb0
    // XP2 declaration 0x263ce10
    // XP2 declaration 0x26a8cc0
    // XP2 declaration 0x2704980
    // XP2 declaration 0x2829c20
    // XP2 declaration 0x2832e20
    // XP2 declaration 0x294d230
    // XP2 declaration 0x2974850
    // XP2 declaration 0x297aa50
    // XP2 declaration 0x297ad10
    // XP2 declaration 0x297aec0
    // XP2 declaration 0x29d41c0
    // XP2 declaration 0x29db960
    // XP2 declaration 0x29fc9e0
    // XP2 declaration 0x29fee30
    // XP2 declaration 0x2a02490
    // XP2 declaration 0x2a2e680
    // XP2 declaration 0x2b07a80
    // XP2 declaration 0x2b557e0
    // XP2 declaration 0x2baabc0
    // XP2 declaration 0x2c4f390
    // XP2 declaration 0x2c4f9f0
    // XP2 declaration 0x2c971d0
    // XP2 declaration 0x2d852a0
    // XP2 declaration 0x2dd9670
    // XP2 declaration 0x2dea280
    // XP2 declaration 0x2df2a90
    // XP2 declaration 0x2df2bc0
    // XP2 declaration 0x2df2d00
    // XP2 declaration 0x2df2e40
    // XP2 declaration 0x2df2f80
    unsigned int push_back(const T & element, int iWeight);
    // XP2 declaration 0x213cb60
    // XP2 declaration 0x2189ea0
    // XP2 declaration 0x28293c0
    // XP2 declaration 0x29d4190
    // XP2 declaration 0x2a134d0
    // XP2 declaration 0x2c971c0
    // XP2 declaration 0x2c98820
    // XP2 declaration 0x2c99490
    // XP2 declaration 0x2c99df0
    // XP2 declaration 0x2c9a700
    void clear();
    void resize(uint);
    // XP2 declaration 0x1fe5820
    // XP2 declaration 0x203b9a0
    // XP2 declaration 0x213cb00
    // XP2 declaration 0x2832dd0
    // XP2 declaration 0x29fbac0
    // XP2 declaration 0x29fc9d0
    void reserve(uint uiNewSize);
    // XP2 declaration 0x1fe58c0
    // XP2 declaration 0x203b9f0
    // XP2 declaration 0x213cb70
    // XP2 declaration 0x217a530
    // XP2 declaration 0x2189ef0
    // XP2 declaration 0x263ce70
    // XP2 declaration 0x26a6170
    // XP2 declaration 0x26a8d00
    // XP2 declaration 0x27049c0
    // XP2 declaration 0x2974890
    // XP2 declaration 0x297aa90
    // XP2 declaration 0x297ad60
    // XP2 declaration 0x297aea0
    // XP2 declaration 0x29d4210
    // XP2 declaration 0x29dba40
    // XP2 declaration 0x2a2e660
    // XP2 declaration 0x2b07ac0
    // XP2 declaration 0x2b55820
    // XP2 declaration 0x2baac20
    // XP2 declaration 0x2c4f3d0
    // XP2 declaration 0x2c97130
    // XP2 declaration 0x2dd96b0
    // XP2 declaration 0x2dea2c0
    // XP2 declaration 0x2df2ad0
    // XP2 declaration 0x2df2c00
    // XP2 declaration 0x2df2d40
    // XP2 declaration 0x2df2e80
    // XP2 declaration 0x2df2fc0
    int size() const;
    // XP2 declaration 0x2829c00
    // XP2 declaration 0x2832f10
    // XP2 declaration 0x29fbc90
    iterator begin();
    // XP2 declaration 0x2708f60
    const_iterator begin() const;
    // XP2 declaration 0x2829c10
    // XP2 declaration 0x2832f20
    // XP2 declaration 0x29fbca0
    iterator end();
    // XP2 declaration 0x2708f70
    const_iterator end() const;
    iterator erase(iterator);
    void SortItems();
    // XP2 declaration 0x2829c60
    // XP2 declaration 0x29db9b0
    void StableSortItems();
    T ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x203ba00
    // XP2 declaration 0x213d080
    // XP2 declaration 0x217a540
    // XP2 declaration 0x2189f00
    // XP2 declaration 0x264cda0
    // XP2 declaration 0x27049d0
    // XP2 declaration 0x294d280
    // XP2 declaration 0x297aaa0
    // XP2 declaration 0x297ad70
    // XP2 declaration 0x29d4220
    // XP2 declaration 0x2dd96f0
    // XP2 declaration 0x2dea300
    // XP2 declaration 0x2df2b10
    // XP2 declaration 0x2df2c40
    // XP2 declaration 0x2df2d80
    // XP2 declaration 0x2df2ec0
    // XP2 declaration 0x2df3000
    T ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // XP2 declaration 0x26a8d20
    // XP2 declaration 0x2a81180
    // XP2 declaration 0x2b8e870
    // XP2 declaration 0x2baac60
    // XP2 declaration 0x2c4f3e0
    // XP2 declaration 0x2c4fa30
    // XP2 declaration 0x2c97140
    // XP2 declaration 0x2c987b0
    // XP2 declaration 0x2c9a690
    T RemoveAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // XP2 declaration 0x213cb80
    // XP2 declaration 0x263ce80
    // XP2 declaration 0x2832e70
    // XP2 declaration 0x29748a0
    // XP2 declaration 0x297af80
    // XP2 declaration 0x29fca20
    // XP2 declaration 0x29feea0
    // XP2 declaration 0x2a024d0
    // XP2 declaration 0x2a2e740
    // XP2 declaration 0x2b07ad0
    // XP2 declaration 0x2b55830
    // XP2 declaration 0x2bea460
    // XP2 declaration 0x2d852e0
    T ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    T ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x282b670
    void Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x282a230
    void Write(::Serialization::OStream & saveTo) const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Utilities

#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include <algorithm>

namespace GameCore::Utilities {

// Linux XP2 template WeightedVector.operator=
// Linux XP2 template WeightedVector.WeightedElement.operator=
// Linux XP2 template WeightedVector.WeightedElement.~WeightedElement
// Implicit assignment and element destruction in the generated declarations.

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
    for (uint i = 0; i < m_pItems.size(); ++i) {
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

// Linux XP2 template WeightedVector.WeightedVector
template<class T, int N>
WeightedVector<T, N>::WeightedVector() = default;

// Linux XP2 template WeightedVector.~WeightedVector
template<class T, int N>
WeightedVector<T, N>::~WeightedVector() = default;

} // namespace GameCore::Utilities

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

// Linux XP2 RVA 0x282b5d0
template<class T, int N>
IStream& operator>>(IStream& stream, GameCore::Utilities::WeightedVector<T, N>& values) {
    values.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x28290b0
template<class T, int N>
OStream& operator<<(OStream& stream, const GameCore::Utilities::WeightedVector<T, N>& values) {
    values.Write(stream);
    return stream;
}

} // namespace Serialization
