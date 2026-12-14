#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class GameCollectionAnalysis {
public:
    virtual void Reset(GameModifierAnalysis& analysis) const = 0;
    virtual bool GetNext(GameModifierAnalysis& analysis) const = 0;
    virtual void ClearCollection(GameModifierAnalysis& analysis) const = 0;
};

} // namespace GameCore::AI
