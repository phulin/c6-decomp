#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Unit/Experience.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"

namespace GameCore::Lua {
namespace {
struct Services final : Host {
    Interfaces::IScriptSystem1& GetScriptSystem() override { return *Context::Globals::GetScriptSystem(); }
    Interfaces::IEngineUtility1& GetEngineUtility() override { return *Context::Globals::GetEngineUtility(); }
};

struct Subscription {
    std::shared_ptr<Message::ISignal> endpoint;
    Message::Handle handle;
};
// XP2 stores one handle per subscription, in file scope. Keep the local
// signal endpoint alive until the handle is cleared, even across map reset.
Subscription subscriptions[33];

void callHook(const char* name, auto push) {
    Services services;
    auto& scripts = services.GetScriptSystem();
    auto* args = scripts.CreateArgs();
    push(*args);
    bool result = false;
    Utility::CallHook(services, scripts, name, args, result);
    scripts.DestroyArgs(args);
}

void pushIdentity(Interfaces::IScriptSystemArgs1& args, const auto* object) {
    args.Push(object->GetOwner());
    args.Push(static_cast<int>(object->GetID()));
}

// Linux XP2 RVA 0x2c9c5b0
void onGameTurnStarted(unsigned int turn) {
    callHook("OnGameTurnStarted", [&](auto& args) {
        args.Push(static_cast<int>(turn));
    });
}

// Linux XP2 RVA 0x2c9c6c0
void onGameTurnEnded(unsigned int turn) {
    callHook("OnGameTurnEnded", [&](auto& args) {
        args.Push(static_cast<int>(turn));
    });
}

// Linux XP2 RVA 0x2c9c7d0
void playerTurnStarted(int player) {
    callHook("PlayerTurnStarted", [&](auto& args) {
        args.Push(player);
    });
}

// Linux XP2 RVA 0x2c9c8f0
void playerTurnStartComplete(Player::Instance* player) {
    callHook("PlayerTurnStartComplete", [&](auto& args) {
        args.Push(player->GetID());
    });
}

// Linux XP2 RVA 0x2c9ca10
void cityBuilt(City::Instance* city, bool) {
    callHook("CityBuilt", [&](auto& args) {
        pushIdentity(args, city);
        args.Push(city->GetX());
        args.Push(city->GetY());
    });
}

// Linux XP2 RVA 0x2c9cb70
void cityConquered(int previous, const City::Instance* city) {
    callHook("CityConquered", [&](auto& args) {
        args.Push(city->GetOwner());
        args.Push(previous);
        args.Push(static_cast<int>(city->GetID()));
        args.Push(city->GetX());
        args.Push(city->GetY());
    });
}

// Linux XP2 RVA 0x2c9cce0
void onGreatPersonActivated(const Unit::Instance* unit, int individual) {
    callHook("OnGreatPersonActivated", [&](auto& args) {
        pushIdentity(args, unit);
        args.Push(individual);
        args.Push(static_cast<int>(unit->GetGreatPerson().GetClass()));
    });
}

// Linux XP2 RVA 0x2c9ce60
void onPillage(const Unit::Instance* unit, int improvement, int building, int district, int amount) {
    callHook("OnPillage", [&](auto& args) {
        pushIdentity(args, unit);
        args.Push(improvement);
        args.Push(building);
        args.Push(district);
        args.Push(amount);
    });
}

// Linux XP2 RVA 0x2c9cfe0
void onCityPopulationChanged(const City::Instance* city, int population) {
    callHook("OnCityPopulationChanged", [&](auto& args) {
        pushIdentity(args, city);
        args.Push(population);
    });
}

// Linux XP2 RVA 0x2c9d130
void onNewMajorityReligion(int player, int religion) {
    callHook("OnNewMajorityReligion", [&](auto& args) {
        args.Push(player);
        args.Push(religion);
    });
}

// Linux XP2 RVA 0x2c9d3a0
void unitCreated(Unit::Instance* unit, const City::Instance* city) {
    callHook("UnitCreated", [&](auto& args) {
        pushIdentity(args, unit);
        if (city) pushIdentity(args, city);
    });
}

// Linux XP2 RVA 0x2c9d510
void unitInitialized(Unit::Instance* unit, const City::Instance* city) {
    callHook("UnitInitialized", [&](auto& args) {
        pushIdentity(args, unit);
        if (city) pushIdentity(args, city);
    });
}

// Linux XP2 RVA 0x2c9d680
void onUnitRetreated(const Unit::Instance* unit) {
    callHook("OnUnitRetreated", [&](auto& args) {
        pushIdentity(args, unit);
    });
}

// Linux XP2 RVA 0x2c9d940
void onTechnologyResearched(int player, int tech) {
    callHook("OnTechnologyResearched", [&](auto& args) {
        args.Push(player);
        args.Push(tech);
    });
}

// Linux XP2 RVA 0x2c9da70
void onCivicCulturevated(int player, int civic) {
    callHook("OnCivicCulturevated", [&](auto& args) {
        args.Push(player);
        args.Push(civic);
    });
}

// Linux XP2 RVA 0x2c9e410
void plotPropertyChanged(PlotCoord plot, unsigned int key, int change) {
    callHook("PlotPropertyChanged", [&](auto& args) {
        args.Push(plot.x);
        args.Push(plot.y);
        args.Push(static_cast<int>(key));
        args.Push(change);
    });
}

// Linux XP2 RVA 0x2c9e6a0
void onWMDCountChanged(const Player::Instance* player, int first, int second) {
    callHook("OnWMDCountChanged", [&](auto& args) {
        args.Push(player->GetID());
        args.Push(first);
        args.Push(second);
    });
}

// Linux XP2 RVA 0x2c9e7e0
void onUnitMoved(const Unit::Instance* unit, const PlotCoord& from, const PlotCoord& to) {
    callHook("OnUnitMoved", [&](auto& args) {
        pushIdentity(args, unit);
        args.Push(from.x);
        args.Push(from.y);
        args.Push(to.x);
        args.Push(to.y);
    });
}

// Linux XP2 RVA 0x2c9e950
void unitTriggerGoodyHut(const Unit::Instance* unit, int hut) {
    callHook("UnitTriggerGoodyHut", [&](auto& args) {
        pushIdentity(args, unit);
        args.Push(hut);
    });
}

// Linux XP2 RVA 0x2c9eaa0
void postUnitPromotionEarned(const Unit::Instance* unit, int promotion) {
    callHook("PostUnitPromotionEarned", [&](auto& args) {
        pushIdentity(args, unit);
        args.Push(promotion);
    });
}

// Linux XP2 RVA 0x2c9edd0
void tradeRoutePlundered(const Unit::Instance* first, const Unit::Instance* second, PlotCoord location) {
    callHook("TradeRoutePlundered", [&](auto& args) {
        pushIdentity(args, first);
        pushIdentity(args, second);
        args.Push(location.x);
        args.Push(location.y);
    });
}

// Linux XP2 RVA 0x2c9f080
void onPlayerTurnEnded(const Player::Instance* player) {
    callHook("OnPlayerTurnEnded", [&](auto& args) {
        args.Push(player->GetID());
    });
}

// Linux XP2 RVA 0x2c9d270
void onFaithEarned(int player, int raw) {
    callHook("OnFaithEarned", [&](auto& args) {
        args.Push(player);
        args.Push(FixedPointT<8>::FromRaw(raw).AsInt());
    });
}

// Linux XP2 RVA 0x2c9d7c0
void onDistrictConstructed(const Simulation::DistrictWork* district, bool notify, const Map::Instance& map) {
    callHook("OnDistrictConstructed", [&](auto& args) {
        args.Push(district->GetOwner(map.build.yields));
        args.Push(district->GetType());
        args.Push(district->GetX(map));
        args.Push(district->GetY(map));
        args.Push(notify);
    });
}

// Linux XP2 RVA 0x2c9dbb0
void onPlayerGaveInfluenceToken(int giver, int recipient, int amount, int previous, bool flag) {
    callHook("OnPlayerGaveInfluenceToken", [&](auto& args) {
        args.Push(giver);
        args.Push(recipient);
        args.Push(amount);
        args.Push(previous);
        args.Push(flag);
    });
}

// Linux XP2 RVA 0x2c9dd20
void buildingPillageStateChanged(const City::Instance* city, int building, bool pillaged) {
    callHook("BuildingPillageStateChanged", [&](auto& args) {
        pushIdentity(args, city);
        args.Push(building);
        args.Push(pillaged);
    });
}

// Linux XP2 RVA 0x2c9de80
void buildingConstructed(City::Instance* city, int building, int plot, bool notify) {
    callHook("BuildingConstructed", [&](auto& args) {
        pushIdentity(args, city);
        args.Push(building);
        args.Push(plot);
        args.Push(notify);
    });
}

void policyChanged(const Player::Instance* player, int policy, bool enacted, bool obsolete) {
    callHook("PolicyChanged", [&](auto& args) {
        args.Push(player->GetID());
        args.Push(policy);
        args.Push(enacted);
        args.Push(obsolete);
    });
}

// Linux XP2 RVA 0x2c9dff0
void policyEnacted(const Player::Instance* player, int policy) { policyChanged(player, policy, true, false); }

// Linux XP2 RVA 0x2c9e140
void policyRetracted(const Player::Instance* player, int policy) { policyChanged(player, policy, false, false); }

// Linux XP2 RVA 0x2c9e290
void policyObsoleted(const Player::Instance* player, int policy) { policyChanged(player, policy, false, true); }

// Linux XP2 RVA 0x2c9e550
void onNuclearWeaponDetonated(int player, const PlotCoord& location, int type) {
    callHook("OnNuclearWeaponDetonated", [&](auto& args) {
        args.Push(player);
        args.Push(location.x);
        args.Push(location.y);
        args.Push(type);
    });
}

// Linux XP2 RVA 0x2c9ebf0
void onCombatOccurred(const Combat::Results& results) {
    callHook("OnCombatOccurred", [&](auto& args) {
        using Simulation::RangedOperations::Slot;
        auto identity = [&](Slot slot) -> std::pair<int, int> {
            if (auto* actor = results.GetUnit(slot)) {
                auto& unit = actor->xp.state.unit;
                return {unit.GetOwner(), static_cast<int>(unit.GetID())};
            }
            return {-1, -1};
        };
        const auto attacker = identity(Slot::attacker);
        const auto defender = identity(Slot::defender);
        args.Push(attacker.first);
        args.Push(attacker.second);
        args.Push(defender.first);
        args.Push(defender.second);
    });
}

// Linux XP2 RVA 0x2c9ef50
void onImprovementPillaged(const Map::IInstance::Plot* plot, int type) {
    callHook("OnImprovementPillaged", [&](auto& args) {
        args.Push(plot ? plot->index : -1);
        args.Push(type);
    });
}

} // namespace

// Linux XP2 RVA 0x2c9b320
void GameSignals::Subscribe(Simulation::Initialization::Initializer* game) {
    if (!game) return;
    auto& signals = game->GetSignals();
    auto bind = [](int index, auto& signal, auto fn) {
        auto& slot = subscriptions[index];
        slot.handle = signal.SubscribeHandle(fn, &slot.endpoint);
    };
    bind(0, signals.turn_started, onGameTurnStarted);
    bind(1, signals.turn_ended, onGameTurnEnded);
    bind(2, signals.player_turn_start, playerTurnStarted);
    bind(3, signals.player_turn_initialization_complete, playerTurnStartComplete);
    bind(4, signals.city_built, cityBuilt);
    bind(5, signals.city_conquered, cityConquered);
    bind(6, signals.great_person_activated, onGreatPersonActivated);
    bind(7, signals.unit_pillaged, onPillage);
    bind(8, signals.city_population_changed, onCityPopulationChanged);
    bind(9, signals.new_majority_religion, onNewMajorityReligion);
    bind(10, signals.faith_earned, onFaithEarned);
    bind(11, signals.unit_created, unitCreated);
    bind(12, signals.unit_initialized, unitInitialized);
    bind(13, signals.unit_retreated, onUnitRetreated);
    bind(14, signals.district_constructed, [game](auto* district, bool notify) {
        onDistrictConstructed(district, notify, *game->GetMap());
    });
    bind(15, signals.tech_researched, onTechnologyResearched);
    bind(16, signals.civic_culturevated, onCivicCulturevated);
    bind(17, signals.gave_influence_token, onPlayerGaveInfluenceToken);
    bind(18, signals.building_pillage_changed, buildingPillageStateChanged);
    bind(19, signals.building_constructed, buildingConstructed);
    bind(20, signals.policy_enacted, policyEnacted);
    bind(21, signals.policy_retracted, policyRetracted);
    bind(22, signals.policy_obsoleted, policyObsoleted);
    bind(23, signals.plot_property_changed, plotPropertyChanged);
    bind(24, signals.nuke_used, onNuclearWeaponDetonated);
    bind(25, signals.wmd_count_changed, onWMDCountChanged);
    bind(26, signals.unit_moved, onUnitMoved);
    bind(27, signals.unit_trigger_goody_hut, unitTriggerGoodyHut);
    bind(28, signals.post_unit_promotion_earned, postUnitPromotionEarned);
    bind(29, signals.combat_occurred, onCombatOccurred);
    bind(30, signals.trade_route_plundered, tradeRoutePlundered);
    bind(31, signals.improvement_pillaged, onImprovementPillaged);
    bind(32, signals.player_turn_ended, onPlayerTurnEnded);
}

// Linux XP2 RVA 0x2c9c370
void GameSignals::Unsubscribe() {
    // XP2 removes the civic listener before technology.
    for (int i = 0; i < 33; ++i) {
        auto& slot = subscriptions[i == 15 ? 16 : i == 16 ? 15 : i];
        slot.handle.Unsubscribe();
        slot.endpoint.reset();
    }
}

} // namespace GameCore::Lua
