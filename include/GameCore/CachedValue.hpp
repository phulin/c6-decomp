#pragma once

namespace GameCore {

// Implicit move, copy assignment and copy construction copy both members.
// Linux XP2 RVA 0x28b7db0 0x28b7dd0 0x28b7e00
template<class T>
class CachedValue {
public:
    // Linux XP2 RVA 0x289be60
    CachedValue() : m_bIsCached(false) {}

    // Linux XP2 RVA 0x289bdf0
    void Reset() { m_bIsCached = false; }

    // Linux XP2 RVA 0x289c3e0
    bool IsCached() const { return m_bIsCached; }

    // Linux XP2 RVA 0x289c3f0
    const T& Get() const { return m_Value; }

    // Linux XP2 RVA 0x289c400
    const T& Set(const T& value) const {
        m_Value = value;
        m_bIsCached = true;
        return m_Value;
    }

private:
    mutable T m_Value;
    mutable bool m_bIsCached;
};

} // namespace GameCore
