#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore {

class NationalParkID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2764800
    GameCore::NationalParkID & operator=(GameCore::NationalParkID &&);
    // XP2 declaration 0x2764b20
    GameCore::NationalParkID & operator=(const GameCore::NationalParkID &);
    // XP2 declaration 0x2764c90
    NationalParkID(const GameCore::NationalParkID &);
    // XP2 declaration 0x2765120
    NationalParkID(GameCore::NationalParkID &&);
    // XP2 declaration 0x2765280
    NationalParkID();
    // Linux XP2 RVA 0x2a08fa0
    NationalParkID(GameCore::PlayerTypes playerID, unsigned int objectID)
        : ComponentID{static_cast<std::int16_t>(playerID), 0x48, objectID} {}
};

} // namespace GameCore
