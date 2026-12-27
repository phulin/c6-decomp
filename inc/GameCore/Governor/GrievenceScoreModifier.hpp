#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Governor {

struct GrievenceScoreModifier {
    int m_iScore;
    int m_iTurns;
    AutoVariableString toString() const;
};

} // namespace GameCore::Governor
