#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

namespace GameCore::Pathfinder {

struct WorkingNode;

struct ResultNode {
    std::int32_t data1_q8, data2, flags;
    std::int16_t x, y;

    ResultNode();
    // Local constructor for supplying an already populated cache.
    ResultNode(std::int32_t moves, std::int32_t turns, std::int32_t mask,
             std::int16_t column, std::int16_t row)
        : data1_q8(moves), data2(turns), flags(mask), x(column), y(row) {}
    void Clear();
    ResultNode& operator=(const WorkingNode&);
    [[nodiscard]] Simulation::PlotCoord GetLocation() const;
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

struct ResultNodeArray {
    std::vector<ResultNode> path;
    Simulation::PlotCoord location{-9999, -9999};

    void ClearPathCache();
    void CopyPath(const WorkingNode* last);
    [[nodiscard]] const ResultNode* GetPathFirstNode() const;
    [[nodiscard]] const std::vector<ResultNode>& GetPathNodeArray() const;
    [[nodiscard]] const ResultNode* GetPathLastNode() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPathLastPlot(const GameCore::Map::IInstance&) const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPathFirstPlot(const GameCore::Map::IInstance&) const;
    [[nodiscard]] const ResultNode* GetTurnDest(std::int32_t turn) const;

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

} // namespace GameCore::Pathfinder
