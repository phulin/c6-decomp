#include "c6/game_effects_objects_unit_death.hpp"
#include "c6/ranged_operations.hpp"
#include "effect_owner_fixture.hpp"

namespace {
namespace ops = skip_turn;

struct Participant : ops::Effects {
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void Send(int, movement::Id, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}

    movement::Unit mover{};
    ops::Context context{};
    ops::Manager orders;
    TurnUnit turn;
    UnitMaintenance maintenance{turn};
    bool promote = false, notice = false;
    PlayerPromotions promotions;
    UnitExperience xp;
    ranged_operations::Actor actor{orders, maintenance, {xp}};

    Participant(OwnerFixture& f, init::StartingUnit& unit)
        : orders{mover, unit.operations, nullptr, context, *this},
          turn{mover, unit.health, unit.operations}, promotions{f.gameplay, 5, {}, {}},
          xp{unit, unit.health, promotions, promote, notice} {}
};

struct DistrictEffects : CityEndEffects {
    void StartDestroy(Id, int) override {}
    std::span<const Id> DistrictOrder(Id) const override { return {}; }
    TurnDistrict* FindDistrict(int, Id) override { return nullptr; }
    void SignalBesieged(Id) override {}
    void NotifyBesieged(int, Id, Id) override {}
    int GarrisonHeal() const override { return 0; }
    bool IsMajor(int) const override { return false; }
    bool CanRaze(Id, int) const override { return false; }
    void ReportDamage(Id, Id, int, int) override {}
};
} // namespace

int main() {
    OwnerFixture f;
    f.gameplay.Reset(456);
    Random expected = f.gameplay;
    ev::UnitDeathObject empty(f.objects, nullptr, -1);
    check(!f.gameplay.calls && !empty.GetPlot() && empty.GetPlotIndex() == -1 &&
          empty.GetPlotLocation() == PlotCoord::Default() && empty.GetTurnOfDeath() == -1 &&
          empty.GetVictimPlayerType() == -1 && empty.GetVictimUnitType() == -1, "null results skip rolls");
    init::StartingUnit other{2, 17, 9};
    Participant attacker(f, f.unit), defender(f, other);
    ranged_operations::Results results(&attacker.actor, &defender.actor, nullptr, f.p.location);
    ev::UnitDeathObject surviving(f.objects, &results, 0);
    check(surviving.GetTurnOfDeath() == -1 && !surviving.GetPlot() && surviving.GetKillerPlayerType() == -1 &&
          f.gameplay.calls == 3, "no delayed death still consumes rolls");
    for (int i = 0; i < 3; ++i) check(surviving.GetRandomValue(i) == expected.Get(100), "survivor rolls");

    f.processor.turn = 68;
    other.operations.delayed_death = true;
    ev::UnitDeathObject object(f.objects, &results, 7);
    for (int i = 0; i < 3; ++i) check(object.GetRandomValue(i) == expected.Get(100), "death roll order");
    check(object.GetRandomValue(-1) == 100 && object.GetRandomValue(3) == 100 &&
          f.gameplay.calls == 6 && f.gameplay == expected, "saved roll bounds");
    f.processor.turn = 69;
    results.SetLocation({2, 3});
    f.unit.operations.delayed_death = true;
    check(object.GetGame() == &f.game && object.EditGame() == &f.game && object.GetTurnOfDeath() == 68 &&
          object.GetPlotLocation() == f.p.location && object.GetPlot() == &f.p &&
          object.GetPlotIndex() == f.p.index && object.IsFixedLocation(), "snapshot retains turn and location");
    check(object.GetVictimUnitType() == 17 && object.GetVictimPlayerType() == 2 &&
          object.GetKillerUnitType() == 3 && object.GetKillerPlayerType() == 0 &&
          object.GetKillerDistrictType() == -1, "defender killed by attacking unit");
    check(!object.IsTemporary() && !object.temporary && object.GetTypeId().bytes.front() == 0x40 &&
          empty.Less(surviving) && !object.Less(empty) && !empty.Equal(object), "signed death ID");
    auto first = ev::MakeObject(f.objects, &results, 7);
    auto* both = dynamic_cast<ev::UnitDeathObject*>(first.get());
    check(both && both->GetVictimUnitType() == 3 && both->GetKillerUnitType() == 17 &&
          both->GetTurnOfDeath() == 69 && both->Equal(object), "attacker death takes precedence");
    results.SetUnit(ranged_operations::Slot::defender, nullptr);
    auto same = ev::MakeObject(f.objects, &results, 7);
    check(same == first && first->GetInstanceId() > 0 && f.gameplay.calls == 12, "rolls precede ID sharing");
    ev::UnitDeathObject alone(f.objects, &results, 8);
    check(alone.GetVictimPlayerType() == 0 && alone.GetKillerPlayerType() == -1 &&
          alone.GetKillerUnitType() == -1 && alone.GetKillerDistrictType() == -1, "absent killer");

    DistrictEffects effects;
    int hp = 0, wall = 0;
    TurnDistrict damage{f.district.id, hp, wall};
    ranged_operations::Site site{0};
    ranged_operations::District district{site, damage, effects};
    results.SetDistrict(ranged_operations::Slot::defender, &district);
    ev::UnitDeathObject defense(f.objects, &results, 9);
    check(defense.GetKillerDistrictType() == 5 && defense.GetKillerPlayerType() == 0 &&
          defense.GetKillerUnitType() == -1, "defending district");
    results.SetUnit(ranged_operations::Slot::attacker, nullptr);
    results.SetDistrict(ranged_operations::Slot::attacker, &district);
    results.SetUnit(ranged_operations::Slot::defender, &defender.actor);
    ev::UnitDeathObject strike(f.objects, &results, 10);
    check(strike.GetKillerDistrictType() == 5 && strike.GetVictimUnitType() == 17 &&
          strike.GetKillerPlayerType() == 0 && strike.GetVictimPlayerType() == 2, "attacking district");
    check(object.QueryInterface(ev::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::GameInterface*>(&object), "Game interface");
    check(object.QueryInterface(ev::IPlotInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::PlotInterface*>(&object), "Plot interface");
    check(object.QueryInterface(ev::IRandomInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::RandomInterface*>(&object), "Random interface");
    check(object.QueryInterface(ev::IUnitDeathInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::UnitDeathInterface*>(&object), "UnitDeath interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported interface details");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
    ev::TeamObject team(f.objects, 0);
    check(!object.Equal(team) && object.Less(team) == (team.GetTypeId() < object.GetTypeId()), "other type");
}

#if 0 // XP2 scaffold
// GameEffects::Objects::UnitDeath
// XP2 test 0x2373470
void test_0x2373470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2373470";
}
// XP2 test 0x2373650
void test_0x2373650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2373650";
}
// XP2 test 0x23734b0
void test_0x23734b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23734b0";
}
// XP2 test 0x23734f0
void test_0x23734f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23734f0";
}
#endif // XP2 scaffold
