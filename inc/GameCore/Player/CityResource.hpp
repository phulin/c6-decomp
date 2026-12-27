#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/ResourceTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

class CityResource {
public:
    uint m_cityID;
    GameCore::ResourceTypes m_eResource;
    // XP2 declaration 0x2b6bd00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
