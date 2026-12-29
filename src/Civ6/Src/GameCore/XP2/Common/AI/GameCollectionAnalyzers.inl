#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
namespace GameCore::AI {
inline void AlliancePlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}
}

namespace GameCore::AI {
inline void AllianceTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}
}

namespace GameCore::AI {
inline void AllianceTradeRoutesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}
}

namespace GameCore::AI {
inline void CityTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}
}

namespace GameCore::AI {
inline void OwnerAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {}
}

namespace GameCore::AI {
inline void PlayerPlotYieldsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}
}

namespace GameCore::AI {
inline void SinglePlotYieldsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}
}
