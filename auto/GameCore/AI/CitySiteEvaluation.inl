#pragma once
#include "GameCore/AI/CitySiteEvaluation.hpp"
namespace GameCore::AI {
inline void CitySiteEvaluation::Initialize(int i) {
    Condition = static_cast<CitySiteConditions>(i);
}
}
