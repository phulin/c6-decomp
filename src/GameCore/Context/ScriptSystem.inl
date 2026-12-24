#pragma once

#include "GameCore/Context/Globals.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x2171660
inline GameCore::Interfaces::IScriptSystem1 * Globals::GetScriptSystem() {
    return ms_pkScriptSystem;
}

} // namespace GameCore::Context
