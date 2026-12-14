#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <stdexcept>

namespace c6::test {
inline void CheckFreshRequirement(const GameEffects::IRequirement& leaf) {
    if (leaf.GetInstanceId() != -1 || leaf.IsActive() || leaf.GetDefinition() ||
        leaf.GetContext() || leaf.GetSubject())
        throw std::runtime_error("requirement bound before initialization");
}
} // namespace c6::test
