#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

namespace GameCore::AI {

// GameEffects.h:110 spans columns 29–31. A null statement accounts
// for the vptr store that Clang 6 omits for an empty body.
// Linux XP2 RVA 0x20e0c40
// Linux XP2 RVA 0x20e2340
inline GameEffectAnalysis::AnalysisData::~AnalysisData() {;}

} // namespace GameCore::AI
