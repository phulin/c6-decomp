#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
namespace GameCore::AI {
inline void CitySiteEvaluation::Initialize(int i) {
    Condition = static_cast<CitySiteConditions>(i);
}
}
