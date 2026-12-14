#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class CommonData {
protected:
    // XP2 declaration 0x2d67310
    void SetString(String::BasicU8 & kDest, const char * pszSource);
public:
    // XP2 declaration 0x2d681b0
    void SetDirty(bool bState);
    // XP2 declaration 0x2d681c0
    CommonData();
private:
    bool m_bDirty;  // 0x0
};

} // namespace xp2::GameCore::WorldBuilder::Mod
