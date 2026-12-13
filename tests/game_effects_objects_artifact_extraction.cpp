#include "c6/game_effects_objects_artifact_extraction.hpp"
#include "effect_owner_fixture.hpp"

int main() {
    OwnerFixture f;
    f.gameplay.Reset(987);
    Random expected = f.gameplay;
    const PlotCoord raw{32, 6};
    ev::ArtifactExtractionObject object(f.objects, raw, -2);
    check(object.GetRandomValue(0) == expected.Get(100) && object.GetRandomValue(-1) == 100 &&
          object.GetRandomValue(1) == 100 && f.gameplay.calls == 1 && f.gameplay == expected, "single saved roll");
    check(object.GetPlotLocation() == raw && object.GetPlot() == &f.p && object.GetPlotIndex() == f.p.index &&
          object.IsFixedLocation(), "stored coordinate survives horizontal wrap");
    check(!object.IsTemporary() && !object.temporary && object.GetTypeId().bytes.front() == 0x5c &&
          object.GetGame() == &f.game && object.EditGame() == &f.game, "extraction owner");
    ev::ArtifactExtractionObject missing(f.objects, {1, -1}, -2), later(f.objects, raw, 1);
    check(!missing.GetPlot() && missing.GetPlotIndex() == -1 && !object.Equal(missing) && !object.Equal(later) &&
          object.Less(later) && !later.Less(object), "missing plot, turn and location identity");
    check(object.Less(missing) == std::less<>{}(&object, &missing) && !object.Less(object),
          "same turn compares coordinate addresses");
    auto first = ev::MakeObject(f.objects, raw, -2);
    auto same = ev::MakeObject(f.objects, raw, -2);
    check(first == same && first->Equal(object) && first->GetInstanceId() > 0 && f.gameplay.calls == 5,
          "duplicate extraction rolls before sharing");
    check(object.QueryInterface(ev::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::GameInterface*>(&object), "Game interface");
    check(object.QueryInterface(ev::IPlotInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::PlotInterface*>(&object), "Plot interface");
    check(object.QueryInterface(ev::IRandomInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::RandomInterface*>(&object), "Random interface");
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
// GameEffects::Objects::ArtifactExtraction
// XP2 test 0x23724a0
void test_0x23724a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23724a0";
}
// XP2 test 0x2372650
void test_0x2372650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2372650";
}
// XP2 test 0x23724e0
void test_0x23724e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23724e0";
}
// XP2 test 0x2372520
void test_0x2372520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2372520";
}
#endif // XP2 scaffold
