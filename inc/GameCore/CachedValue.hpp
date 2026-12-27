#pragma once

#include "Libraries.hpp"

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
    const T & Get(CachedValue::IntitializerFunction) const;
    const T & Get(CachedValue::IntitializerFunction, bool) const;
    operator const T &() const;
    // XP2 declaration 0x289bdf0
    void Reset();
    // XP2 declaration 0x289c400
    const T & Set(const T & kValue) const;
};

} // namespace GameCore
