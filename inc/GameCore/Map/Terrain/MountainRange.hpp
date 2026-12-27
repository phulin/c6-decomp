#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/NamedMountainTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::Map::Terrain {

class MountainRange {
public:
    GameCore::NamedMountainTypes m_eMountainRange;
    int m_iTerritory;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    // XP2 declaration 0x2df3190
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain
