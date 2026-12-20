#pragma once

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace GameCore::Diplomacy::Statement { struct FirstMeeting; }
namespace GameCore::City { struct Instance; }

namespace Simulation::Contact {

using Diplomacy::Id;
using Diplomacy::Int;
inline constexpr Id minor = 0xc2577075;

// Reference fields are true when the definition resolves. The trading post
// trait comes from the XP1 extension with the same type hash.
struct VisibilitySource {
    Int index;
    bool tech = false, trader = false, delegate = false, trait = false;
    bool ally = false, spy = false, great_person = false, trade_post_trait = false;
    Int level_required = 0;
};

struct FirstMeeting {
    static GameCore::Diplomacy::Statement::FirstMeeting Create(Id type, Int from, Int to);
    static void SetHospitalityCityLocation(GameCore::Diplomacy::Statement::Instance&, PlotCoord location);
};

bool HasTradingPostInOpponentCity(const GameCore::Trade::Manager&, Int player, Int other, bool active_only);

struct Manager {
    Initialization::Initializer& game;
    GameCore::Game::DiplomaticRelations& relations;
    GameCore::Diplomacy::Manager& sessions;
    Int hospitality_distance;
    const GameCore::Map::Player::Visibility::Manager* visibility = nullptr;
    std::function<Int(const GameCore::Map::IInstance::Plot&)> owner{};
    std::function<Id(const GameCore::Map::IInstance::Plot&)> owning_city{};
    std::vector<VisibilitySource> sources{};
    std::function<Int(Int player, Int target)> spying_level{};
    std::function<GameCore::Unit::Operations::Manager*(GameCore::Player::ComponentID)> edit_unit{};
    std::function<void(Id event, GameCore::Player::ComponentID, Int first, Int second)> report{};
    std::function<void(Id type, Int recipient, Int other, PlotCoord)> notify{};
    std::function<void(Int first, Int second)> players_met{};

    void CompleteMovement(GameCore::Player::ComponentID source) const;
    [[nodiscard]] const GameCore::City::Instance* FindClosest(Int player, const GameCore::Map::IInstance::Plot&,
                                                      bool prefer_owner, Int expected_owner) const;
    void Meet(Int first, Int second, const GameCore::Map::IInstance::Plot* plot, GameCore::Player::ComponentID source);
    void ViewPlot(Int viewer, const GameCore::Map::IInstance::Plot*, Int origin, bool flag, Visibility::State, GameCore::Player::ComponentID);
    void ViewUnit(Int viewer, const TurnUnit*, const GameCore::Map::IInstance::Plot*, Int origin, bool flag, GameCore::Player::ComponentID);
    void UnitMoved(const TurnUnit&, PlotCoord previous);
};

} // namespace Simulation::Contact
