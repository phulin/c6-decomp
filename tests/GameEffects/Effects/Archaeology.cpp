#include "GameCore/Game/Archaeology.hpp"
#include "GameEffects/Effects/Archaeology.hpp"

#include <stdexcept>

int main() {
    Simulation::Archaeology::Unit unit;
    GameEffects::Effects::AdjustUnitExtractSeaArtifacts effect;
    if (!(effect.Initialize(true) && effect.Apply(unit) && unit.IsCanExtractSeaArtifacts() &&
          effect.Remove(unit) && !unit.IsCanExtractSeaArtifacts()))
        throw std::runtime_error("remove writes inverse");
    if (!(effect.Initialize({}) && effect.Apply(unit) && !unit.IsCanExtractSeaArtifacts() &&
          effect.Remove(unit) && unit.IsCanExtractSeaArtifacts()))
        throw std::runtime_error("missing Extract defaults false");
}

// XP2 test 0x24b8d10 AdjustUnitExtractSeaArtifacts::AdjustUnitExtractSeaArtifacts
