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

} // namespace GameCore

namespace GameCore {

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
