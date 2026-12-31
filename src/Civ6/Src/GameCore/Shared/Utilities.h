#pragma once

#include <functional>
#include <EASTL/vector.h>

namespace GameCore {

template<class T>
class InitializeOnUse {
    using IntitializerFunction = std::function<T ()>;
    IntitializerFunction m_Func;
    mutable T m_Value;
    mutable bool m_bInitialized;
public:
    // XP2 declaration 0x2c0d730
    InitializeOnUse(IntitializerFunction func);
    // XP2 declaration 0x2c0d740
    const T & Get() const;
    operator const T &() const;
    void Reset();
    void SetInitializer(IntitializerFunction);
};

template<class T>
class CachedValue {
    using IntitializerFunction = std::function<T ()>;
    mutable T m_Value;
    mutable bool m_bIsCached;
public:
    // XP2 declaration 0x289be60
    CachedValue();
    // XP2 declaration 0x289c3e0
    bool IsCached() const;
    // XP2 declaration 0x289c3f0
    const T & Get() const;
    const T & Get(IntitializerFunction) const;
    const T & Get(IntitializerFunction, bool) const;
    operator const T &() const;
    // XP2 declaration 0x289bdf0
    void Reset();
    // XP2 declaration 0x289c400
    const T & Set(const T & kValue) const;
};

} // namespace GameCore

namespace GameCore::Utilities {

using AliasArray = eastl::vector<unsigned int, eastl::allocator>;

} // namespace GameCore::Utilities

namespace GameCore {

// Linux XP2 RVA 0x2c0d730
template<class T>
InitializeOnUse<T>::InitializeOnUse(IntitializerFunction func)
    : m_Func(func), m_bInitialized(false) {}

// Linux XP2 RVA 0x2c0d740
template<class T>
const T& InitializeOnUse<T>::Get() const {
    if (!m_bInitialized && m_Func) {
        m_bInitialized = true;
        m_Value = m_Func();
    }
    return m_Value;
}

// Linux XP2 RVA 0x289be60
template<class T>
CachedValue<T>::CachedValue() : m_Value(), m_bIsCached(false) {}

// Linux XP2 RVA 0x289bdf0
template<class T>
void CachedValue<T>::Reset() {
    m_bIsCached = false;
}

// Linux XP2 RVA 0x289c3e0
template<class T>
bool CachedValue<T>::IsCached() const {
    return m_bIsCached;
}

// Linux XP2 RVA 0x289c3f0
template<class T>
const T& CachedValue<T>::Get() const {
    return m_Value;
}

// Linux XP2 RVA 0x289c400
template<class T>
const T& CachedValue<T>::Set(const T& kValue) const {
    m_Value = kValue;
    m_bIsCached = true;
    return m_Value;
}

} // namespace GameCore

#include "Civ6/Src/GameCore/Shared/Random.h"
#include <utility>

namespace GameCore::Utilities {

// Linux XP2 RVA 0x28e8a90, 0x2d19af0, 0x2d57e00
template<class T>
void ShuffleArray(T* values, int count, Random& random) {
    int i, j;
    for (i = 0; i < count; i++) {
        j = random.Get(static_cast<unsigned short>(count - i), nullptr) + i;
        if (i != j) {
            const T temp = values[i];
            values[i] = values[j];
            values[j] = temp;
        }
    }
}

} // namespace GameCore::Utilities

#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"

namespace GameCore::Rules {

// XP2 declaration 0x2bf5770
void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd);
// XP2 declaration 0x2bf5810
void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd1, const GameCore::FixedPointBufferVector & aAdd2);

} // namespace GameCore::Rules

namespace Crypto { class CRC; }
namespace Data { class TypedVariant; }
namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore { class Random; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Utilities {

// XP2 declaration 0x2d578f0
int ClampToInt(int64 iNum);
// XP2 declaration 0x2d57910
int ClampToPositveInt(int64 iNum);
// XP2 declaration 0x2d57aa0
int ComputePercentComplete(int iProgressRequired, GameCore::FixedPoint iProgressSoFar);
// XP2 declaration 0x2d57990
int ComputeTurnsLeft(int iProgressRequired, GameCore::FixedPoint xProgressSoFar, GameCore::FixedPoint xProgressPerTurn);
// XP2 declaration 0x2d57b70
const ::Data::TypedVariant * FindVariant(const ::Data::TypedVariantKeyedContainer & kParameters, uint uiParamType);
// XP2 declaration 0x2d57b40
const ::Data::TypedVariant * FindVariant(const ::Data::TypedVariantKeyedContainer & kParameters, uint uiParamType, uint uiParamTypeAlias);
// XP2 declaration 0x2d57d30
uint GetAlias(uint uiParamType);
// XP2 declaration 0x2d57bf0
const GameCore::Utilities::AliasArray & GetAliasArray(uint uiParamType);
// XP2 declaration 0x2d57820
uint GetChecksumSeed();
// XP2 declaration 0x2d57760
Crypto::CRC & GetLazyHasher();
// XP2 declaration 0x2d57dc0
uint GetNumberOrHash(const ::Data::TypedVariant * pkVariant);
// XP2 declaration 0x2d57860
uint MakeChecksum(const void * pvData, uint uiSize);
// XP2 declaration 0x2d57830
uint MakeChecksum(const void * pvData, uint uiSize, uint uiCurrentChecksum);
// XP2 declaration 0x2d577e0
uint MakeHash(const char16 * pszString);
// XP2 declaration 0x2d577c0
uint MakeHash(const char * pszString);
// XP2 declaration 0x2d57800
uint MakeHash(const wchar_t * pszString);
// XP2 declaration 0x2d57890
void MakeShuffledArray(int * piShuffle, int iNum, GameCore::Random & rand_wincompatible);
// XP2 declaration 0x2d578d0
float Range(float fNum, float fLow, float fHigh);
// XP2 declaration 0x2d578c0
int Range(int iNum, int iLow, int iHigh);
// XP2 declaration 0x2d57c60
void RegisterAlias(uint uiParamType, uint uiParamAlias);
// XP2 declaration 0x2d57930
int ScaleByPercentageClamped(int iNum, int iMultiplier);
// XP2 declaration 0x2d57970
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor);

} // namespace GameCore::Utilities
