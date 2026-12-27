#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/NamedDesertTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::Map::Terrain {

class Desert {
public:
    GameCore::NamedDesertTypes m_eDesert;
    int m_iTerritory;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    // XP2 declaration 0x2df3110
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain
