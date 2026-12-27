#pragma once

#include "Libraries.hpp"

#include "GameCore/Events/EventData.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

namespace GameCore::Events {

struct EventData1 : public GameCore::Events::EventData {
    enum Types { Type = 1682424637, };
    uint hSubType;
    GameCore::Player::UnitID kUnit1;
    GameCore::Player::UnitID kUnit2;
    GameCore::Player::CityID kCity1;
    GameCore::Player::CityID kCity2;
    GameCore::Player::DistrictID kDistrict1;
    GameCore::Player::DistrictID kDistrict2;
    GameCore::Player::ComponentID kComponentID1;
    GameCore::Player::ComponentID kComponentID2;
    GameCore::PlotCoord kLocation;
    int iData1;
    int iData2;
    int iData3;
    float fData1;
    float fData2;
    float fData3;
    const char * pszMessage;
    // XP2 declaration 0x2724670
    EventData1();
};

} // namespace GameCore::Events
