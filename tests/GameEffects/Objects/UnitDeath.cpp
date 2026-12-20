#include "GameEffects/DefaultMakeObject.hpp"
#include "ModifierObjectViews.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "CombatEventFixture.hpp"

int main() {
    OwnerFixture f;
    f.gameplay.Reset(456);
    GameCore::Random expected = f.gameplay;
    GameEffects::Objects::UnitDeath empty(f.objects, nullptr, -1);
    check(!f.gameplay.calls && !empty.GeometryPlot() && empty.GetPlotIndex() == -1 &&
          empty.GetPlotLocation() == PlotCoord::Default() && empty.GetTurnOfDeath() == -1 &&
          empty.GetVictimPlayerType() == GameCore::PlayerTypes(-1) && empty.GetVictimUnitType() == GameCore::UnitTypes(-1), "null results skip rolls");
    GameCore::Unit::Instance other{2, 17, 9};
    Participant attacker(f, f.unit), defender(f, other);
    GameCore::Combat::Results results(&attacker.actor, &defender.actor, nullptr, f.p.location);
    GameEffects::Objects::UnitDeath surviving(f.objects, &results, 0);
    check(surviving.GetTurnOfDeath() == -1 && !surviving.GeometryPlot() && surviving.GetKillerPlayerType() == GameCore::PlayerTypes(-1) &&
          f.gameplay.calls == 3, "no delayed death still consumes rolls");
    for (int i = 0; i < 3; ++i) check(surviving.GetRandomValue(i) == expected.Get(100), "survivor rolls");

    f.processor.turn = 68;
    other.operations.delayed_death = true;
    GameEffects::Objects::UnitDeath object(f.objects, &results, 7);
    for (int i = 0; i < 3; ++i) check(object.GetRandomValue(i) == expected.Get(100), "death roll order");
    check(object.GetRandomValue(-1) == 100 && object.GetRandomValue(3) == 100 &&
          f.gameplay.calls == 6 && f.gameplay == expected, "saved roll bounds");
    f.processor.turn = 69;
    results.SetLocation({2, 3});
    f.unit.operations.delayed_death = true;
    check(Simulation::Test::UsesCurrentGame(object) && object.GetInitializer() == &f.game && object.GetTurnOfDeath() == 68 &&
          object.GetPlotLocation() == f.p.location && object.GeometryPlot() == &f.p &&
          object.GetPlotIndex() == f.p.index && object.IsFixedLocation(), "snapshot retains turn and location");
    check(object.GetVictimUnitType() == GameCore::UnitTypes(17) && object.GetVictimPlayerType() == GameCore::PlayerTypes(2) &&
          object.GetKillerUnitType() == GameCore::UnitTypes(3) && object.GetKillerPlayerType() == GameCore::PlayerTypes(0) &&
          object.GetKillerDistrictType() == GameCore::DistrictTypes(-1), "defender killed by attacking unit");
    check(!object.IsTemporary() && !object.temporary && object.GetTypeId().bytes.front() == 0x40 &&
          empty.Less(surviving) && !object.Less(empty) && !empty.Equal(object), "signed death ID");
    auto first = ev::MakeObject(f.objects, &results, 7);
    check(first->GetTypeName() == "LOC_MODIFIER_OBJECT_UNIT_DEATH" && first->GetName() == "UnitDeath",
          "factory object labels");
    auto* both = dynamic_cast<GameEffects::Objects::UnitDeath*>(first.get());
    check(both && both->GetVictimUnitType() == GameCore::UnitTypes(3) && both->GetKillerUnitType() == GameCore::UnitTypes(17) &&
          both->GetTurnOfDeath() == 69 && both->Equal(object), "attacker death takes precedence");
    results.SetUnit(RangedOperations::Slot::defender, nullptr);
    auto same = ev::MakeObject(f.objects, &results, 7);
    check(same == first && first->GetInstanceId() > 0 && f.gameplay.calls == 12, "rolls precede ID sharing");
    GameEffects::Objects::UnitDeath alone(f.objects, &results, 8);
    check(alone.GetVictimPlayerType() == GameCore::PlayerTypes(0) && alone.GetKillerPlayerType() == GameCore::PlayerTypes(-1) &&
          alone.GetKillerUnitType() == GameCore::UnitTypes(-1) && alone.GetKillerDistrictType() == GameCore::DistrictTypes(-1), "absent killer");

    DistrictEffects effects;
    int hp = 0, wall = 0;
    TurnDistrict damage{f.district.id, hp, wall};
    RangedOperations::Site site{0};
    RangedOperations::District district{site, damage, effects};
    results.SetDistrict(RangedOperations::Slot::defender, &district);
    {
        auto other_world = std::make_unique<OwnerFixture>();
        ev::ObjectScope outer(other_world->objects);
        const GameCore::Combat::Results* input = &results;
        auto direct = DefaultMakeObject<GameEffects::Objects::UnitDeath>(input, 9);
        check(direct->GetInstanceId() == 1 && direct->shared_from_this() == direct &&
              other_world->objects.pool.FindObject(1) == direct, "typed factory owns a pooled instance");
        const auto next = f.objects.pool.GetNextInstanceId();
        const auto lookup = std::exchange(f.objects.district, {});
        bool failed = false;
        try {
            ev::MakeObject(f.objects, input, 9);
        } catch (const std::logic_error&) {
            failed = true;
        }
        f.objects.district = lookup;
        check(failed && f.objects.pool.GetNextInstanceId() == next && !f.objects.pool.FindObject(next),
              "failed construction does not publish or reserve an ID");
        auto same_owner = DefaultMakeObject<GameEffects::Objects::UnitDeath>(input, 9);
        check(same_owner == direct && direct.use_count() == 2 && other_world->objects.pool.GetNextInstanceId() == 2,
              "unwinding restores the outer simulation and shares its owner");
        std::weak_ptr<GameEffects::IModifierObject> weak = direct;
        direct.reset();
        same_owner.reset();
        check(weak.expired() && !other_world->objects.pool.FindObject(1), "pool keeps only weak references");
    }
    GameEffects::Objects::UnitDeath defense(f.objects, &results, 9);
    check(defense.GetKillerDistrictType() == GameCore::DistrictTypes(5) && defense.GetKillerPlayerType() == GameCore::PlayerTypes(0) &&
          defense.GetKillerUnitType() == GameCore::UnitTypes(-1), "defending district");
    results.SetUnit(RangedOperations::Slot::attacker, nullptr);
    results.SetDistrict(RangedOperations::Slot::attacker, &district);
    results.SetUnit(RangedOperations::Slot::defender, &defender.actor);
    GameEffects::Objects::UnitDeath strike(f.objects, &results, 10);
    check(strike.GetKillerDistrictType() == GameCore::DistrictTypes(5) && strike.GetVictimUnitType() == GameCore::UnitTypes(17) &&
          strike.GetKillerPlayerType() == GameCore::PlayerTypes(0) && strike.GetVictimPlayerType() == GameCore::PlayerTypes(2), "attacking district");
    check(object.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IGameInterface*>(&object), "Game interface");
    check(object.QueryInterface(GameEffects::IPlotInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IPlotInterface*>(&object), "Plot interface");
    check(object.QueryInterface(GameEffects::IRandomInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IRandomInterface*>(&object), "Random interface");
    check(object.QueryInterface(GameEffects::IUnitDeathInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IUnitDeathInterface*>(&object), "UnitDeath interface");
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

// XP2 test 0x2373650 UnitDeath::ToString
