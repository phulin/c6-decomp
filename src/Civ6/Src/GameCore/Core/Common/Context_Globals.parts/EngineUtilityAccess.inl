#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x2103fb0
inline GameCore::Interfaces::IEngineUtility1 * Globals::GetEngineUtility() {
    return ms_pkEngineUtility;
}

} // namespace GameCore::Context
