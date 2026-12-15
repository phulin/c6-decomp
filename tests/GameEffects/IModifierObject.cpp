#include "EffectOwnerFixture.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/ProposedCombat.hpp"

namespace {

// A query may return a subobject of a different owner.
struct Delegate final : GameEffects::Objects::ModifierObject {
    GameEffects::IModifierObject* target = nullptr;
    GameEffects::ModifierObjectInterfaceTypeId id{};
    bool report = false;
    int calls = 0;

    GameEffects::IModifierObjectInterface* QueryInterface(
            const GameEffects::ModifierObjectInterfaceTypeId& type, bool required) override {
        ++calls;
        id = type;
        report = required;
        return target ? target->QueryInterface(type, required) : nullptr;
    }
};

template<class Interface, bool optional, class Owner>
Interface* query(Owner& owner) {
    static_assert(sizeof(Interface) == sizeof(void*));
    Delegate proxy;
    GameEffects::IModifierObject& source = proxy;
    auto* expected = static_cast<Interface*>(&owner);
    const auto id = Interface::GetInterfaceTypeId();
    proxy.target = &owner;
    check(source.QueryInterface<Interface>() == expected && proxy.calls == 1 &&
          proxy.report && proxy.id == id, "required query forwards exactly once");
    if constexpr (optional)
        check(source.TryQueryInterface<Interface>() == expected && proxy.calls == 2 &&
              !proxy.report && proxy.id == id, "optional query returns the same borrowed view");

    proxy.target = nullptr;
    proxy.calls = 0;
    check(!source.QueryInterface<Interface>() && proxy.calls == 1 && proxy.report && proxy.id == id,
          "missing required interface propagates null");
    if constexpr (optional)
        check(!source.TryQueryInterface<Interface>() && proxy.calls == 2 && !proxy.report && proxy.id == id,
              "missing optional interface propagates null");
    GameEffects::IModifierObject& direct = owner;
    auto* result = direct.QueryInterface<Interface>();
    check(result == expected, "concrete owner returns its interface subobject");
    return result;
}

void live_queries() {
    OwnerFixture f;
    GameCore::Map::Instance map(f.map, f.b);
    f.game.map_instance = &map;
    GameEffects::Objects::Alliance alliance(f.objects, {8, 2, 4});
    const auto [a, b, type] = query<GameEffects::IAllianceInterface, true>(alliance)->GetAlliance();
    check(int(a) == 2 && int(b) == 8 && int(type) == 4, "normalized alliance");
    Simulation::Congress::EmergencyStore events;
    GameEffects::Objects::Emergency emergency(f.objects, events, {map}, {1, 7, 55});
    const auto [target, kind, start] = query<GameEffects::IEmergencyInterface, true>(emergency)->GetEmergency();
    check(int(target) == 1 && int(kind) == 7 && start == 55, "emergency key");

    auto* game = query<GameEffects::IGameInterface, false>(alliance);
    GameCore::Game::Instance current;
    auto* saved = GameCore::Context::Globals::ms_pkCurrentGame;
    GameCore::Context::Globals::ms_pkCurrentGame = &current;
    check(game->GetGame() == &current && game->EditGame() == &current, "global game binding");
    GameCore::Context::Globals::ms_pkCurrentGame = nullptr;
    check(!game->GetGame() && !game->EditGame(), "game binding resolved on every access");
    GameCore::Context::Globals::ms_pkCurrentGame = saved;

    GameEffects::Objects::Belief belief(f.objects, {12, {1, 19}});
    const auto [value, religion] = query<GameEffects::IBeliefInterface, false>(belief)->GetBelief();
    check(int(value) == 12 && int(std::get<0>(religion)) == 1 && int(std::get<1>(religion)) == 19 &&
          query<GameEffects::IReligionInterface, true>(belief)->GetReligion() == religion, "belief founder and religion");

    GameCore::Trade::Manager routes(f.map);
    GameEffects::Objects::TradeRoute route(f.objects, routes, {0, 4}, {1, 9});
    auto* trade = query<GameEffects::ITradeRouteInterface, false>(route);
    check(trade->GetOriginCity().id == 4 && trade->GetDestinationCity().id == 9 &&
          !trade->GetRoute() && !trade->EditRoute(), "absent route keeps endpoint IDs");

    Simulation::Combat::MeleeUnit unit{};
    GameEffects::ProposedCombat info{unit, &f.p};
    GameEffects::Objects::ProposedCombat proposal(info, &f.objects);
    auto* proposed = query<GameEffects::IProposedCombatInterface, true>(proposal);
    proposed->EditCombat()->attack = 23;
    check(proposed->GetCombat() == proposal.EditCombat() && proposed->GetCombat()->attack == 23 &&
          info.attack == 0, "live proposal owns the edited record");

    GameCore::Combat::Results record;
    GameEffects::Objects::CombatResults results(f.objects, &record);
    const auto before = f.gameplay.calls;
    check(query<GameEffects::ICombatResultsInterface, true>(results)->GetCombatResults() == &record,
          "results retain the caller's record pointer");
    auto* random = query<GameEffects::IRandomInterface, false>(results);
    check(random->GetRandomValue(0) == results.GetRandomValue(0) && random->GetRandomValue(3) == 100 &&
          f.gameplay.calls == before, "queries and saved roll reads consume no RNG");
    GameEffects::Objects::UnitDeath death(f.objects, nullptr, 10);
    check(query<GameEffects::IUnitDeathInterface, true>(death)->GetVictimUnitType() == GameCore::UnitTypes(-1),
          "missing victim sentinel");

    auto yields = std::make_shared<GameEffects::Objects::PlotYields>(f.cities, f.p.index, &f.city, 3);
    std::weak_ptr<GameEffects::IModifierObject> weak = yields;
    auto* plot = query<GameEffects::IPlotInterface, true>(*yields);
    auto* data = query<GameEffects::IPlotYieldsInterface, true>(*yields);
    check(plot->GetPlot() && plot->GetPlot() == map.BorrowPlot(f.p.index) &&
          plot->GetPlotLocation() == f.p.location && plot->GetPlotIndex() == f.p.index &&
          plot->IsFixedLocation(), "terrain-backed plot with map lifetime");
    check(&data->EditPlotYields() == &yields->data && &data->GetPlotYields() == &yields->data &&
          data->GetPlotYields().GetPlot() == plot->GetPlot(), "yield storage belongs to the live object");
    auto delegated = std::make_shared<Delegate>();
    delegated->target = yields.get();
    GameEffects::Effects::AdjustPlotYield effect;
    const int amounts[]{512}, types[]{1};
    check(effect.Initialize(amounts, types) && effect.Apply(delegated, 4) &&
          data->GetPlotYields().GetPlotYield(GameCore::YieldTypes(1)) == 2 &&
          effect.Remove(delegated, 4) && !data->GetPlotYields().GetPlotYield(GameCore::YieldTypes(1)) &&
          delegated->id == GameEffects::IPlotYieldsInterface::GetInterfaceTypeId() &&
          delegated->calls == 2 && delegated->report, "yield changes follow the queried storage");
    delegated->target = nullptr;
    yields.reset();
    check(weak.expired(), "neither query retains the owner");

    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto id) {
        check(&owner == &alliance && id == GameEffects::IEmergencyInterface::GetInterfaceTypeId(),
              "unsupported interface identifies the queried owner and GUID");
        ++reports;
    };
    GameEffects::IModifierObject& source = alliance;
    check(!source.TryQueryInterface<GameEffects::IEmergencyInterface>() && !reports &&
          !source.QueryInterface<GameEffects::IEmergencyInterface>() && reports == 1,
          "only required misses report");
}
} // namespace

int main() {
    live_queries();
}
