#pragma once

#include "Libraries.hpp"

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
