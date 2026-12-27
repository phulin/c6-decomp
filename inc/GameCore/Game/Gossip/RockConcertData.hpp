#pragma once

#include "Libraries.hpp"

#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RockBandResultTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::Game::Gossip {

struct RockConcertData {
    GameCore::PlayerTypes eBandPlayer;
    GameCore::IDType cityID;
    ::String::Basic szBandName;
    GameCore::RockBandResultTypes eResult;
};

} // namespace GameCore::Game::Gossip
