#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Configuration {

class MapParameterID : public GameCore::Player::ComponentID {
public:
    MapParameterID();
    // XP2 declaration 0x2d5dcb0
    MapParameterID(uint objectID);
    MapParameterID(GameCore::PlayerTypes, uint);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore::Configuration

namespace GameCore::Configuration {
inline MapParameterID::MapParameterID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, MAP_CONFIGURATION) {}
}
