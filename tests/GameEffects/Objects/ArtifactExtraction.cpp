#include "ModifierObjectViews.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "EffectOwnerFixture.hpp"

int main() {
    OwnerFixture f;
    f.gameplay.Reset(987);
    GameCore::Random expected = f.gameplay;
    const PlotCoord raw{32, 6};
    GameEffects::Objects::ArtifactExtraction object(f.objects, raw, -2);
    check(object.GetRandomValue(0) == expected.Get(100) && object.GetRandomValue(-1) == 100 &&
          object.GetRandomValue(1) == 100 && f.gameplay.calls == 1 && f.gameplay == expected, "single saved roll");
    check(object.GetPlotLocation() == raw && object.GeometryPlot() == &f.p && object.GetPlotIndex() == f.p.index &&
          object.IsFixedLocation(), "stored coordinate survives horizontal wrap");
    check(!object.IsTemporary() && !object.temporary && object.GetTypeId().bytes.front() == 0x5c &&
          Simulation::Test::UsesCurrentGame(object) && object.GetInitializer() == &f.game, "extraction owner");
    GameEffects::Objects::ArtifactExtraction missing(f.objects, {1, -1}, -2), later(f.objects, raw, 1);
    check(!missing.GeometryPlot() && missing.GetPlotIndex() == -1 && !object.Equal(missing) && !object.Equal(later) &&
          object.Less(later) && !later.Less(object), "missing plot, turn and location identity");
    check(object.Less(missing) == std::less<>{}(&object, &missing) && !object.Less(object),
          "same turn compares coordinate addresses");
    auto first = ev::MakeObject(f.objects, raw, -2);
    check(first->GetTypeName() == "LOC_MODIFIER_OBJECT_ARTIFACT_EXTRACTION" && first->GetName() == "Artifact Extraction",
          "factory object labels");
    auto same = ev::MakeObject(f.objects, raw, -2);
    check(first == same && first->Equal(object) && first->GetInstanceId() > 0 && f.gameplay.calls == 5,
          "duplicate extraction rolls before sharing");
    check(object.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IGameInterface*>(&object), "Game interface");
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

// XP2 test 0x2372650 ArtifactExtraction::ToString
