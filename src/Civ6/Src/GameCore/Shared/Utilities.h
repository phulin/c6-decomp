#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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
    for (int i = 0; i < count; ++i) {
        const int offset = random.Get(static_cast<unsigned short>(count - i), nullptr);
        if (offset) std::swap(values[i], values[i + offset]);
    }
}

} // namespace GameCore::Utilities
