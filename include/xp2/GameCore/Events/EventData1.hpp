#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Events/EventData.hpp"

namespace xp2::GameCore::Events {

class EventData1 : public GameCore::Events::EventData {
public:
    // XP2 declaration 0x2724670
    EventData1();
private:
    unsigned int hSubType;  // 0x4
    xp2::Type<"GameCore::Player::UnitID"> kUnit1;  // 0x8
    xp2::Type<"GameCore::Player::UnitID"> kUnit2;  // 0x10
    xp2::Type<"GameCore::Player::CityID"> kCity1;  // 0x18
    xp2::Type<"GameCore::Player::CityID"> kCity2;  // 0x20
    xp2::Type<"GameCore::Player::DistrictID"> kDistrict1;  // 0x28
    xp2::Type<"GameCore::Player::DistrictID"> kDistrict2;  // 0x30
    xp2::Type<"GameCore::Player::ComponentID"> kComponentID1;  // 0x38
    xp2::Type<"GameCore::Player::ComponentID"> kComponentID2;  // 0x40
    GameCore::PlotCoord kLocation;  // 0x48
    int iData1;  // 0x50
    int iData2;  // 0x54
    int iData3;  // 0x58
    float fData1;  // 0x5c
    float fData2;  // 0x60
    float fData3;  // 0x64
    const char * pszMessage;  // 0x68
};

} // namespace xp2::GameCore::Events
