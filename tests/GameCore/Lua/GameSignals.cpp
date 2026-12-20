#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include <stdexcept>

void checkGameSignals(const std::vector<std::string>& calls, const std::vector<int>& args,
                      const std::string& trace, GameCore::Unit::Operations::Manager& manager) {
    std::size_t index = calls.size();
    auto expect = [&](const char* name, std::vector<int> expected, int bools = 0) {
        const auto mask = std::string(expected.size() - bools, 'I') + std::string(bools, 'B');
        if (!trace.ends_with("C" + mask + "?-H+D")) throw std::logic_error("script argument types");
        if (calls.size() != ++index || calls.back() != name || args != expected)
            throw std::logic_error(name);
    };
    GameCore::Player::Instance player;
    player.id = 4;
    GameCore::Player::Religion owner{3};
    GameCore::City::Instance city{{3, 44}, owner};
    city.identity.location = {7, 9};
    GameCore::Unit::Instance unit{2, 1, 0xfffffffeu}, trader{5, 1, 20};
    using GameCore::Lua::GameSignals;
    auto fixture = std::make_unique<Fixture>();
    auto& signals = fixture->game.GetSignals();
    GameSignals::Subscribe(nullptr);
    GameSignals::Unsubscribe();
    GameSignals::Subscribe(&fixture->game);
    signals.turn_started.Emit(0xfffffffeu);
    expect("OnGameTurnStarted", {-2});
    signals.turn_ended.Emit(9);
    expect("OnGameTurnEnded", {9});
    signals.player_turn_start.Emit(8);
    expect("PlayerTurnStarted", {8});
    signals.player_turn_initialization_complete.Emit(&player);
    expect("PlayerTurnStartComplete", {4});
    signals.city_built.Emit(&city, true);
    expect("CityBuilt", {3, 44, 7, 9});
    signals.city_conquered.Emit(5, &city);
    expect("CityConquered", {3, 5, 44, 7, 9});
    signals.great_person_activated.Emit(&unit, 7);
    expect("OnGreatPersonActivated", {2, -2, 7, static_cast<int>(unit.GetGreatPerson().GetClass())});
    signals.unit_pillaged.Emit(&unit, 1, -1, 6, 40);
    expect("OnPillage", {2, -2, 1, -1, 6, 40});
    signals.city_population_changed.Emit(&city, 6);
    expect("OnCityPopulationChanged", {3, 44, 6});
    signals.new_majority_religion.Emit(3, 22);
    expect("OnNewMajorityReligion", {3, 22});
    signals.unit_created.Emit(&unit, &city);
    expect("UnitCreated", {2, -2, 3, 44});
    signals.unit_initialized.Emit(&unit, nullptr);
    expect("UnitInitialized", {2, -2});
    signals.unit_retreated.Emit(&unit);
    expect("OnUnitRetreated", {2, -2});
    signals.tech_researched.Emit(2, 54);
    expect("OnTechnologyResearched", {2, 54});
    signals.civic_culturevated.Emit(1, 87);
    expect("OnCivicCulturevated", {1, 87});
    signals.plot_property_changed.Emit({5, 9}, 0xffffffffu, 2);
    expect("PlotPropertyChanged", {5, 9, -1, 2});
    signals.wmd_count_changed.Emit(&player, 7, -3);
    expect("OnWMDCountChanged", {4, 7, -3});
    signals.unit_moved.Emit(&unit, {1, 2}, {3, 4});
    expect("OnUnitMoved", {2, -2, 1, 2, 3, 4});
    signals.unit_trigger_goody_hut.Emit(&unit, 20);
    expect("UnitTriggerGoodyHut", {2, -2, 20});
    signals.post_unit_promotion_earned.Emit(&unit, 27);
    expect("PostUnitPromotionEarned", {2, -2, 27});
    signals.trade_route_plundered.Emit(&unit, &trader, {7, 8});
    expect("TradeRoutePlundered", {2, -2, 5, 20, 7, 8});

    signals.faith_earned.Emit(7, -257);
    expect("OnFaithEarned", {7, -2});
    Simulation::PlotYield::DistrictState state{};
    Simulation::DistrictWork district{state, 1};
    district.SetType(6);
    district.SetLocation(fixture->map, 1, 0);
    fixture->yields.plots.at(1).owner = 2;
    signals.district_constructed.Emit(&district, true);
    expect("OnDistrictConstructed", {2, 6, 1, 0, 1}, 1);
    signals.gave_influence_token.Emit(7, 4, 2, -1, true);
    expect("OnPlayerGaveInfluenceToken", {7, 4, 2, -1, 1}, 1);
    signals.building_pillage_changed.Emit(&city, 8, false);
    expect("BuildingPillageStateChanged", {3, 44, 8, 0}, 1);
    signals.building_constructed.Emit(&city, 6, 11, true);
    expect("BuildingConstructed", {3, 44, 6, 11, 1}, 1);
    signals.policy_enacted.Emit(&player, 9);
    expect("PolicyChanged", {4, 9, 1, 0}, 2);
    signals.policy_retracted.Emit(&player, 9);
    expect("PolicyChanged", {4, 9, 0, 0}, 2);
    signals.policy_obsoleted.Emit(&player, 9);
    expect("PolicyChanged", {4, 9, 0, 1}, 2);
    signals.nuke_used.Emit(3, {11, 2}, 8);
    expect("OnNuclearWeaponDetonated", {3, 11, 2, 8});
    Simulation::TurnUnit turn{manager.unit, unit.health, unit.operations};
    Simulation::UnitMaintenance maintenance{turn};
    Simulation::PlayerPromotions promotions{fixture->gameplay, 5, {}, {}};
    bool promote = false, notice = false;
    GameCore::Unit::Experience xp{unit, unit.health, promotions, promote, notice};
    Simulation::RangedOperations::Actor actor{manager, maintenance, {xp}};
    GameCore::Combat::Results combat;
    combat.SetUnit(Simulation::RangedOperations::Slot::attacker, &actor);
    signals.combat_occurred.Emit(combat);
    expect("OnCombatOccurred", {2, -2, -1, -1});
    combat.SetUnit(Simulation::RangedOperations::Slot::attacker, nullptr);
    combat.SetUnit(Simulation::RangedOperations::Slot::defender, &actor);
    signals.combat_occurred.Emit(combat);
    expect("OnCombatOccurred", {-1, -1, 2, -2});
    signals.improvement_pillaged.Emit(nullptr, 7);
    expect("OnImprovementPillaged", {-1, 7});
    signals.improvement_pillaged.Emit(fixture->map.GetPlot({1, 0}), 4);
    expect("OnImprovementPillaged", {1, 4});
    signals.player_turn_ended.Emit(&player);
    expect("OnPlayerTurnEnded", {4});
    GameSignals::Unsubscribe();
    GameSignals::Unsubscribe();
    if (!signals.turn_started.Empty() || !signals.turn_ended.Empty())
        throw std::logic_error("dangling turn callback");
    signals.turn_started.Emit(7);
    signals.unit_created.Emit(&unit, nullptr);
    if (index != calls.size()) throw std::logic_error("callbacks after unsubscribe");
}
