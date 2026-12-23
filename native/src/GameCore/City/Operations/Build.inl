#pragma once

#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Operation.hpp"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x1fe4b40
inline const GameCore::City::Operations::Build::ClassParameters * Build::GetParameters(
    const GameCore::City::Operations::Operation & kOperation) {
    return static_cast<const ClassParameters *>(kOperation.pkParameters.get());
}

} // namespace GameCore::City::Operations
