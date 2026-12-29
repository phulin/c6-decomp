#pragma once
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
namespace GameCore::Barbarian {
inline CampLocationEvaluation::CampLocationEvaluation() : Score(-1) {}
}
namespace GameCore::Barbarian {
inline bool CampLocationEvaluation::operator<(const GameCore::Barbarian::CampLocationEvaluation & other) const {
    return Score < other.Score;
}
}
