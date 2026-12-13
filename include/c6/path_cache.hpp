#pragma once

#include "c6/geometry.hpp"

namespace c6::movement { struct PathNode; }

namespace c6::skip_turn {

struct PathNode {
    std::int32_t data1_q8, data2, flags;
    std::int16_t x, y;

    PathNode();
    // Local constructor for supplying an already populated cache.
    PathNode(std::int32_t moves, std::int32_t turns, std::int32_t mask,
             std::int16_t column, std::int16_t row)
        : data1_q8(moves), data2(turns), flags(mask), x(column), y(row) {}
    void Clear();
    PathNode& operator=(const movement::PathNode&);
    [[nodiscard]] PlotCoord GetLocation() const;
    [[nodiscard]] std::int32_t GetTurn() const;
    [[nodiscard]] std::int32_t GetTurns() const;
    [[nodiscard]] bool GetFlag(std::int32_t mask) const;
    void SetFlag(std::int32_t mask);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Formation::PathNode
public:
    // No separate body
    PathNode();
    // No separate body
    GameCore::FixedPoint GetMovesRemaining() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Pathfinder::ResultNode
public:
    // XP2 declaration 0x26b0b90
    GameCore::Pathfinder::ResultNode & operator=(const GameCore::Pathfinder::ResultNode &);
    // XP2 declaration 0x26b17a0
    PathNode(GameCore::Pathfinder::ResultNode &&);
    // XP2 declaration 0x2c05060
    PathNode(const GameCore::Pathfinder::ResultNode &);
    // No separate body
    void ClearFlag(int);
    // No separate body
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x2a539b0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct PathCache {
    std::vector<PathNode> path;
    PlotCoord location{-9999, -9999};

    void ClearPathCache();
    void CopyPath(const movement::PathNode* last);
    [[nodiscard]] const PathNode* GetPathFirstNode() const;
    [[nodiscard]] const std::vector<PathNode>& GetPathNodeArray() const;
    [[nodiscard]] const PathNode* GetPathLastNode() const;
    [[nodiscard]] const Map::Plot* GetPathLastPlot(const Map&) const;
    [[nodiscard]] const Map::Plot* GetPathFirstPlot(const Map&) const;
    [[nodiscard]] const PathNode* GetTurnDest(std::int32_t turn) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Pathfinder::ResultNodeArray
public:
    // XP2 declaration 0x26b0da0
    PathCache();
    // XP2 declaration 0x29436d0
    GameCore::Pathfinder::ResultNodeArray & operator=(GameCore::Pathfinder::ResultNodeArray &&);
    // XP2 declaration 0x2c04f80
    PathCache(const GameCore::Pathfinder::ResultNodeArray &);
    // XP2 declaration 0x2a53a30
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace c6::skip_turn
