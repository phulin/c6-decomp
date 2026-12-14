#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

template<> class InitializeOnUse<xp2::Type<"int">> {
public:
    // XP2 declaration 0x2c0d730
    // DWARF: InitializeOnUse(GameCore::InitializeOnUse<int>::IntitializerFunction func);
    InitializeOnUse(xp2::Type<"GameCore::InitializeOnUse<int>::IntitializerFunction"> func);
    // XP2 declaration 0x2c0d740
    const int & Get() const;
    // XP2 declaration 0x2c0d7a0
    ~InitializeOnUse();
private:
    xp2::Type<"GameCore::InitializeOnUse<int>::IntitializerFunction"> m_Func;  // 0x0
    int m_Value;  // 0x30
    bool m_bInitialized;  // 0x34
};

} // namespace xp2::GameCore
