#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::Map::Terrain {

class NamedTerritory {
public:
    int m_eNamedTerritory;
    int m_iTerritory;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    // XP2 declaration 0x2df3210
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain
