#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder {

struct WorkingNodeCacheData {
    using FriendlyUnitsOfTypeType = unsigned short;
    bool bInitialized : 1;
    bool bPlotVisibleToTeam : 1;
    bool bIsMountain : 1;
    bool bIsCanyon : 1;
    bool bIsWater : 1;
    bool bLastRevealedIsWater : 1;
    bool bCanEnterTerrain : 1;
    bool bCanEndTurnOnTerrain : 1;
    bool bIsRevealedToTeam : 1;
    bool bContainsVisibleOtherFriendlyTeamCity : 1;
    bool bContainsVisibleEnemyCity : 1;
    bool bContainsVisibleOtherFriendlyTeamOutpost : 1;
    bool bContainsVisibleEnemyOutpost : 1;
    bool bContainsVisibleEnemy : 1;
    bool bContainsVisibleEnemyDefender : 1;
    bool bIsAtFriendlyLimit : 1;
    bool bBlockEntry : 1;
protected:
    GameCore::Pathfinder::WorkingNodeCacheData::FriendlyUnitsOfTypeType uiNumFriendlyUnitsOfType;
public:
    // XP2 declaration 0x294a940
    unsigned int GetNumFriendlyUnitsOfType() const;
    // XP2 declaration 0x294ad40
    void SetNumFriendlyUnitsOfType(unsigned int uiCount);
};

} // namespace GameCore::Pathfinder
