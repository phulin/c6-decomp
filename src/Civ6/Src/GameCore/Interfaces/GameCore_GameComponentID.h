#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore {

class NationalParkID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2765280
    NationalParkID();
    // XP2 declaration 0x2a08fa0
    NationalParkID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore

namespace GameCore {

class StormID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2973f20
    StormID();
    // XP2 declaration 0x2730490
    StormID(uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore

namespace GameCore {

class DroughtID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2973ff0
    DroughtID();
    // XP2 declaration 0x27306a0
    DroughtID(uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore

namespace GameCore {

class OneOffID : public GameCore::Player::ComponentID {
public:
    OneOffID();
    // XP2 declaration 0x2973d80
    OneOffID(uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore
