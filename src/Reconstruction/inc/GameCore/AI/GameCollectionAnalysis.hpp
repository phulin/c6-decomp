#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI {

struct GameModifierAnalysis;

// XP2 only forward declares the base. All 28 derived records agree
// on these signatures and slot indices, starting at 0. Pure status
// and access follow include/GameCore/AI/GameCollectionAnalysis.hpp.
class GameCollectionAnalysis {
public:
    virtual void Reset(GameModifierAnalysis& analysis) const = 0;
    virtual bool GetNext(GameModifierAnalysis& analysis) const = 0;
    virtual void ClearCollection(GameModifierAnalysis& analysis) const = 0;
};

} // namespace GameCore::AI
