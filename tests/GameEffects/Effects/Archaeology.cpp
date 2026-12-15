#include "GameCore/Game/Archaeology.hpp"
#include "GameEffects/Effects/Archaeology.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "UnitOwnerFixture.hpp"

int main() {
    owner_tests::Fixture f;
    auto& actor = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Simulation::Test::UnitAmountFixture live{f.cities, actor};
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>(
        live, live.subject, "Extract", false, [&] { return actor.GetArchaeology().IsCanExtractSeaArtifacts(); });
    f.unchanged_rng();
}
