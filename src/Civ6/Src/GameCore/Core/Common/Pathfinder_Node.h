#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Pathfinder {

enum class ListType : short { NO_CVASTARLIST = -1, CVASTARLIST_OPEN = 0, CVASTARLIST_CLOSED = 1, NUM_CVASTARLIST_TYPES = 2, };

} // namespace GameCore::Pathfinder

namespace GameCore { struct PlotCoord; }

namespace GameCore::Pathfinder {

struct PackedCoord {
    unsigned short m_data;
    PackedCoord();
    // XP2 declaration 0x2a52b30
    PackedCoord(unsigned int x, unsigned int y);
    // XP2 declaration 0x2a52ee0
    unsigned int GetX();
    // XP2 declaration 0x2a52ef0
    unsigned int GetY();
    // XP2 declaration 0x2a525a0
    GameCore::PlotCoord GetCoord();
};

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

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Pathfinder {

class WorkingNode {
public:
    GameCore::Pathfinder::WorkingNode * m_pParent;
    GameCore::Pathfinder::WorkingNode * m_pNext;
    GameCore::Pathfinder::WorkingNode * m_pPrev;
    GameCore::FixedPoint m_xTotalCost;
    GameCore::FixedPoint m_xKnownCost;
    GameCore::FixedPoint m_xExitCost;
    int m_iHeuristicCost;
    GameCore::FixedPoint m_xData1;
    int m_iData2;
    short m_iX;
    short m_iY;
    GameCore::Pathfinder::ListType m_eListType;
    GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, ::Types::LinearAlloc::Default<1, 0> > m_apChildren;
    GameCore::Pathfinder::WorkingNodeCacheData m_kCostCacheData;
    // XP2 declaration 0x2a520d0
    WorkingNode();
    // XP2 declaration 0x2a52210
    void Clear();
};

} // namespace GameCore::Pathfinder

class AutoVariableString;
namespace GameCore::Pathfinder { class WorkingNode; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::Pathfinder {

class ResultNode {
    enum Flags { PLOT_INVISIBLE = 1, PLOT_ADJACENT_INVISIBLE = 2, };
public:
    GameCore::FixedPoint m_xData1;
    int m_iData2;
    int m_iFlags;
    short m_iX;
    short m_iY;
    // XP2 declaration 0x26b17d0
    ResultNode();
    // XP2 declaration 0x26b17f0
    void Clear();
    // XP2 declaration 0x294ac10
    bool GetFlag(int eFlag) const;
    // XP2 declaration 0x294af90
    void SetFlag(int eFlag);
    void ClearFlag(int);
    // XP2 declaration 0x26b1010
    GameCore::PlotCoord GetLocation() const;
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x27b3af0
    int GetTurns() const;
    // XP2 declaration 0x2a539b0
    AutoVariableString toString() const;
    // XP2 declaration 0x2a52740
    GameCore::Pathfinder::ResultNode & operator=(const GameCore::Pathfinder::WorkingNode & rhs);
};

} // namespace GameCore::Pathfinder

class AutoVariableString;
namespace GameCore::Pathfinder { class ResultNode; }

namespace GameCore::Pathfinder {

class ResultNodeArray : public ::Types::Vector<GameCore::Pathfinder::ResultNode, ::Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x2a53a30
    AutoVariableString toString() const;
    // XP2 declaration 0x2a51d40
    const GameCore::Pathfinder::ResultNode * GetTurnDest(int iTurn) const;
};

} // namespace GameCore::Pathfinder

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Pathfinder {
inline PackedCoord::PackedCoord(unsigned x, unsigned y)
    : m_data(static_cast<unsigned short>((x << 8) | (y & 0xff))) {}
}
namespace GameCore::Pathfinder {
inline PlotCoord PackedCoord::GetCoord() {
    return {static_cast<int>(GetX()), static_cast<int>(GetY())};
}
}
namespace GameCore::Pathfinder {
inline unsigned PackedCoord::GetX() { return m_data >> 8; }
}
namespace GameCore::Pathfinder {
inline unsigned PackedCoord::GetY() { return m_data & 0xff; }
}

namespace GameCore::Pathfinder {
inline unsigned int WorkingNodeCacheData::GetNumFriendlyUnitsOfType() const {
    return uiNumFriendlyUnitsOfType;
}
}
namespace GameCore::Pathfinder {
inline void WorkingNodeCacheData::SetNumFriendlyUnitsOfType(unsigned int uiCount) {
    uiNumFriendlyUnitsOfType = static_cast<FriendlyUnitsOfTypeType>(uiCount);
}
}

namespace GameCore::Pathfinder {
inline WorkingNode::WorkingNode() {
    m_pParent = m_pNext = m_pPrev = nullptr;
    m_iX = m_iY = -1;
    m_xTotalCost = 0;
    m_xKnownCost = 0;
    m_xExitCost = 0;
    m_iHeuristicCost = 0;
    m_xData1 = 0;
    m_iData2 = 0;
    m_eListType = ListType::NO_CVASTARLIST;
    m_kCostCacheData.bInitialized = false;
}
}
namespace GameCore::Pathfinder {
inline void WorkingNode::Clear() {
    m_pParent = m_pNext = m_pPrev = nullptr;
    m_xTotalCost = 0;
    m_xKnownCost = 0;
    m_xExitCost = 0;
    m_iHeuristicCost = 0;
    m_xData1 = 0;
    m_iData2 = 0;
    m_eListType = ListType::NO_CVASTARLIST;
    m_apChildren.clear();
    m_kCostCacheData.bInitialized = false;
}
}

inline int GameCore::Pathfinder::ResultNode::GetTurns() const {
    return m_iData2;
}
namespace GameCore::Pathfinder {
inline bool ResultNode::GetFlag(int eFlag) const {
    return (m_iFlags & eFlag) != 0;
}
}
namespace GameCore::Pathfinder {
inline void ResultNode::SetFlag(int eFlag) {
    m_iFlags |= eFlag;
}
}
namespace GameCore::Pathfinder {
inline ResultNode::ResultNode() { Clear(); }
}
namespace GameCore::Pathfinder {
inline ResultNode &ResultNode::operator=(const WorkingNode &rhs) {
    m_iX = rhs.m_iX;
    m_iY = rhs.m_iY;
    m_xData1 = rhs.m_xData1;
    m_iData2 = rhs.m_iData2;
    m_iFlags = 0;
    return *this;
}
}
namespace GameCore::Pathfinder {
inline GameCore::PlotCoord ResultNode::GetLocation() const {
    return {m_iX, m_iY};
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Pathfinder {
inline void ResultNode::Clear() {
    m_iX = m_iY = -1;
    m_xData1 = 0;
    m_iData2 = m_iFlags = 0;
}
}
namespace GameCore::Pathfinder {
inline AutoVariableString ResultNode::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iX: %i, m_iY: %i, m_iFlags: %i, m_xData1: %.2f, m_iData2: %i",
        m_iX, m_iY, m_iFlags, m_xData1.AsFloat(), m_iData2);
    return text;
}
}

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

namespace GameCore::Pathfinder {

inline AutoVariableString ResultNodeArray::toString() const {
    AutoVariableString text;
    AutoVariable::toStringVec(text, *this);
    return text;
}

} // namespace GameCore::Pathfinder
