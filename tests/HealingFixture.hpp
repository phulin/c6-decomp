#pragma once

#include "GameCore/Unit/HealthModifiers.hpp"
#include "Simulation/Combat/MeleeUnit.hpp"

#include <stdexcept>
#include <string>

namespace healing_tests {
using namespace Simulation::Combat;

struct Log final : HealthEffects {
    std::string calls;
    int requested = 0, actual = 0;
    void Kill(MeleeUnit&, bool, int) override { throw std::runtime_error("unexpected kill"); }
    void DamageChanged(const MeleeUnit&, int, int, int) override { calls += 'D'; }
    bool HealOperationAtFront(const MeleeUnit&) override { calls += 'Q'; return true; }
    void ClearOperations(MeleeUnit&) override { calls += 'C'; }
    void UnitHealed(const MeleeUnit&, int amount, int change) override {
        requested = amount;
        actual = change;
        calls += 'H';
    }
};
} // namespace healing_tests
