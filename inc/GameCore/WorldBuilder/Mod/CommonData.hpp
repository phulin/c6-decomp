#pragma once

#include "Libraries.hpp"

#include "String/BasicU8.hpp"

namespace GameCore::WorldBuilder::Mod {

class CommonData {
protected:
    bool m_bDirty;
    // XP2 declaration 0x2d67310
    void SetString(::String::BasicU8 & kDest, const char * pszSource);
public:
    // XP2 declaration 0x2d681c0
    CommonData();
    bool IsDirty() const;
    // XP2 declaration 0x2d681b0
    void SetDirty(bool bState);
};

} // namespace GameCore::WorldBuilder::Mod
