#pragma once

#include <functional>

namespace GameCore {

// The implicit destructor releases m_Func.
// Linux XP2 RVA 0x2c0d7a0
template<class T>
class InitializeOnUse {
public:
    using IntitializerFunction = std::function<T()>;

    // Linux XP2 RVA 0x2c0d730
    InitializeOnUse(IntitializerFunction func) : m_Func(func), m_bInitialized(false) {}

    // Linux XP2 RVA 0x2c0d740
    const T& Get() const {
        if (!m_bInitialized && m_Func) {
            m_bInitialized = true;
            m_Value = m_Func();
        }
        return m_Value;
    }

private:
    IntitializerFunction m_Func;
    mutable T m_Value;
    mutable bool m_bInitialized;
};

} // namespace GameCore
