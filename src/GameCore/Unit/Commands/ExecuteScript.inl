#pragma once

#include "GameCore/Unit/Commands/ExecuteScript.hpp"
#include "GameCore/SharedParameters/Instance.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2702e90
inline ExecuteScript::ClassParameters * ExecuteScript::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters *>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
