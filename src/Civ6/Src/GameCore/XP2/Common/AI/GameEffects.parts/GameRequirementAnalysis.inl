#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

namespace GameCore::AI {

// GameEffects.h:134 spans columns 29–31. A null statement accounts
// for the vptr store that Clang 6 omits for an empty body.
// Linux XP2 RVA 0x20f38e0
// Linux XP2 RVA 0x20f39b0
inline GameRequirementAnalysis::AnalysisData::~AnalysisData() {;}

} // namespace GameCore::AI
