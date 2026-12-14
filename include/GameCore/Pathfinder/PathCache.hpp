#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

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

public:
    // XP2 declaration 0x26b0b90
    GameCore::Pathfinder::ResultNode & Assign(const GameCore::Pathfinder::ResultNode &);
    // XP2 declaration 0x26b17a0
    static void Construct(GameCore::Pathfinder::ResultNode &&);
    // XP2 declaration 0x2a539b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2c05060
    static void Construct(const GameCore::Pathfinder::ResultNode &);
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

public:
    // XP2 declaration 0x26b0da0
    static void Construct();
    // XP2 declaration 0x29436d0
    GameCore::Pathfinder::ResultNodeArray & Assign(GameCore::Pathfinder::ResultNodeArray &&);
    // XP2 declaration 0x2a53a30
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2c04f80
    static void Construct(const GameCore::Pathfinder::ResultNodeArray &);
};

} // namespace c6::skip_turn
