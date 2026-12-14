#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"

namespace GameCore::WorldBuilder::City {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d58520
    BaseCommand();
    // XP2 declaration 0x2d58560
    BaseCommand(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d585d0
    BaseCommand(GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2d58620
    bool IsValidID() const;
    // XP2 declaration 0x2d58680
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d586b0
    GameCore::Player::Instance * GetPlayer();
    // XP2 declaration 0x2d58700
    GameCore::Player::Cities * GetPlayerCities();
    // XP2 declaration 0x2d58720
    GameCore::City::Instance * GetCity();
    // XP2 declaration 0x2d5a970
    virtual ~BaseCommand();
private:
    GameCore::Player::CityID m_eID;  // 0x8
};

} // namespace GameCore::WorldBuilder::City
