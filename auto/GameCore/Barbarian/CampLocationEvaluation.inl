#pragma once
#include "GameCore/Barbarian/CampLocationEvaluation.hpp"
namespace GameCore::Barbarian {
inline CampLocationEvaluation::CampLocationEvaluation() : Score(-1) {}
}
namespace GameCore::Barbarian {
inline bool CampLocationEvaluation::operator<(const GameCore::Barbarian::CampLocationEvaluation & other) const {
    return Score < other.Score;
}
}
