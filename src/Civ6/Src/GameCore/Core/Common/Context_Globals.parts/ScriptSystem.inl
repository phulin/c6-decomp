#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x2171660
inline GameCore::Interfaces::IScriptSystem1 * Globals::GetScriptSystem() {
    return ms_pkScriptSystem;
}

} // namespace GameCore::Context
