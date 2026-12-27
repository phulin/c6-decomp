#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Pathfinder { class WorkingNode; }
namespace GameCore { struct PlotCoord; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"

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
