#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Map/UnitLayers.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"

namespace GameCore::Rules::Placement {

struct ExpelOptions {
    enum FailureAction { KEEP_ON_FAILURE = 0, KILL_ON_FAILURE = 1, };
    using ExpelFailedHandlerFunc = std::function<GameCore::Rules::Placement::ExpelOptions::FailureAction (GameCore::Unit::Instance *, GameCore::PlotCoord, GameCore::Rules::Placement::ExpelOptions *)>;
    using ExpelTerrioryCheckFunction = std::function<bool (GameCore::Rules::Placement::ExpelOptions *, const GameCore::Map::Plot::Instance *, const GameCore::Unit::Instance *, const GameCore::Definition::Unit *)>;
    using ExpelReason = GameCore::Player::Diplomacy::ExpelReason;
    GameCore::Rules::Placement::ExpelOptions::ExpelFailedHandlerFunc ExpelFailedHandler;
    GameCore::Rules::Placement::ExpelOptions::ExpelTerrioryCheckFunction ExpelTerrioryCheckHandler;
    GameCore::Rules::Placement::ExpelOptions::FailureAction eOnFailureAction;
    GameCore::Map::UnitLayers eMapLayer;
    GameCore::Rules::Placement::ExpelOptions::ExpelReason eReason;
    GameCore::Player::ComponentID kExpeller;
    GameCore::Player::ComponentID kExpellee;
    // XP2 declaration 0x2882f20
    ExpelOptions();
    ExpelOptions(GameCore::Rules::Placement::ExpelOptions::FailureAction);
    // XP2 declaration 0x2bef010
    void Clear();
    // XP2 declaration 0x2bf1080
    void SetExpeller(GameCore::Player::ComponentID kSetTo);
    void SetExpellee(GameCore::Player::ComponentID);
    void SetReason(GameCore::Rules::Placement::ExpelOptions::ExpelReason);
    // XP2 declaration 0x2bf1090
    void SetFailureAction(GameCore::Rules::Placement::ExpelOptions::FailureAction eSetTo);
};

} // namespace GameCore::Rules::Placement
