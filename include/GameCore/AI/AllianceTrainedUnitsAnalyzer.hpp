#pragma once

#include "GameCore/AI/GameCollectionAnalysis.hpp"

namespace GameCore::AI {

class AllianceTrainedUnitsAnalyzer : public GameCollectionAnalysis {
public:
    void Reset(GameModifierAnalysis& analysis) const override;
    bool GetNext(GameModifierAnalysis& analysis) const override;
    void ClearCollection(GameModifierAnalysis& analysis) const override;
};

} // namespace GameCore::AI
