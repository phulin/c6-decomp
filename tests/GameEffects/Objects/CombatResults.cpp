#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/Requirements/Combat.hpp"
#include "EffectOwnerFixture.hpp"

int main() {
    OwnerFixture f;
    GameCore::Combat::Results results;
    f.gameplay.Reset(321);
    GameCore::Random expected = f.gameplay;
    GameEffects::Objects::CombatResults object(f.objects, &results);
    for (int i = 0; i < 3; ++i) check(object.GetRandomValue(i) == expected.Get(100), "combat roll order");
    check(object.GetRandomValue(-1) == 100 && object.GetRandomValue(3) == 100 &&
          f.gameplay.calls == 3 && f.gameplay == expected, "combat roll bounds");
    check(object.GetCombatResults() == &results && !object.GeometryPlot() && object.GetPlotIndex() == -1 &&
          object.GetPlotLocation() == PlotCoord::Default(), "unplaced combat");
    results.SetLocation(f.p.location);
    check(object.GetPlotLocation() == f.p.location && object.GeometryPlot() == &f.p &&
          object.GetPlotIndex() == f.p.index && object.IsFixedLocation(), "borrowed live position");
    check(object.GetTypeId().bytes.front() == 0x72 && object.IsTemporary() && object.temporary,
          "temporary combat identity");
    GameEffects::Objects::CombatResults empty(f.objects, nullptr);
    check(!empty.GetCombatResults() && f.gameplay.calls == 6 && empty.Equal(object), "unassigned instance IDs");
    auto first = ev::MakeObject(f.objects, &results);
    check(first->GetTypeName() == "LOC_MODIFIER_OBJECT_COMBAT_RESULTS" && first->GetName() == "CombatResults",
          "factory object labels");
    auto second = ev::MakeObject(f.objects, &results);
    check(first != second && second->GetInstanceId() < first->GetInstanceId() && first->GetInstanceId() < 0 &&
          second->Less(*first) && !first->Equal(*second) && f.gameplay.calls == 12, "distinct temporary IDs");

    Requirements::PlotConditions plots{f.b, {}};
    Requirements::UnitConditions units{plots};
    Requirements::CombatConditions conditions{units, {}};
    ev::BindCombatResults(f.objects, conditions);
    auto collision = std::make_shared<Requirements::ModifierObject>(first->GetInstanceId());
    check(conditions.results(first) == &results && !conditions.results(collision) &&
          !conditions.results({}) && !conditions.results(f.objects.MakeObject(&f.unit)), "pool identity checks");
    results.attack.SetID({GameCore::PlayerTypes(0), 42, GameCore::Player::ComponentID::UNIT});
    results.attack.SetMaxHitPoints(100);
    results.attack.SetFinalDamageTo(100);
    GameEffects::Requirements::CombatResultsUnitDied leaf;
    Modifiers::EffectBindings bindings;
    bindings.objects = &f.objects;
    GameEffects::Instance effects{f.objects.pool, std::move(bindings)};
    check(leaf.Initialize({effects, std::make_shared<GameEffects::SimpleRequirementDefinition>(), collision, first}) &&
          leaf.GetState() == GameEffects::RequirementState::AlwaysMet, "combat requirement reads borrowed record");
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments = {{"OnlyBarbs", "1"}};
    check(leaf.Initialize({effects, def, {}, first}) && !leaf.IsMet(), "major death outside player context");
    f.config.slots[0].level = init::barbarian;
    check(leaf.Initialize({effects, def, {}, first}) && leaf.IsMet(), "bound game resolves recorded owner");
    check(object.QueryInterface(GameEffects::ICombatResultsInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::ICombatResultsInterface*>(&object), "CombatResults interface");
    check(object.QueryInterface(GameEffects::IPlotInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IPlotInterface*>(&object), "Plot interface");
    check(object.QueryInterface(GameEffects::IRandomInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IRandomInterface*>(&object), "Random interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported interface details");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
    GameEffects::Objects::Team team(f.objects, 0);
    check(!object.Equal(team) && object.Less(team) == (team.GetTypeId() < object.GetTypeId()), "other type");
}

// XP2 test 0x2372df0 CombatResults::ToString
