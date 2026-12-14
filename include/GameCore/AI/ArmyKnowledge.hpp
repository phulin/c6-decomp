#pragma once

#include "GameCore/AI/UnitInfo.hpp"
#include "Types/Vector.hpp"
#include <vector>

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class ArmyKnowledge {
public:
    using UnitInfoList = ::Types::Vector<UnitInfo, ::Types::LinearAlloc::Default<1, 0>>;
    using ArmyInfoList = ::Types::Vector<UnitInfoList, ::Types::LinearAlloc::Default<1, 0>>;
    using const_iterator = ArmyInfoList::const_iterator;
    // XP2 declaration 0x1ffd7c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    ArmyKnowledge();
    ~ArmyKnowledge();
    void Initialize();
    void Uninitialize();
    void IncrementTurn();
    void AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord & location, unsigned int damage, GameCore::MilitaryFormationTypes formation, unsigned int unitId);
    int operator[](unsigned int index) const;
    unsigned int GetUnit(unsigned int unitType, unsigned int index) const;
    int At(unsigned int index, const GameCore::PlotCoord & loc, unsigned int range, unsigned int numTurns) const;
    // DWARF: int UnitsAt(uint index, const GameCore::PlotCoord & loc, uint range, GameCore::AI::ArmyKnowledge::UnitInfoList & info, uint numTurns) const;
    int UnitsAt(unsigned index, const Simulation::PlotCoord& loc, unsigned range, std::vector<UnitInfo>& info, unsigned numTurns, const GameCore::Map::IInstance& map) const;
    // DWARF: int UnitsIn(uint index, GameCore::IDType area, GameCore::IDType region, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const;
    int UnitsIn(unsigned int index, unsigned int area, unsigned int region, UnitInfoList & info) const;
    // DWARF: int Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const;
    int Units(unsigned int index, UnitInfoList & info) const;
    void Reset();
    // XP2 declaration 0x1fff270
    void LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    unsigned int size() const;
    // DWARF: GameCore::AI::ArmyKnowledge::const_iterator begin() const;
    const_iterator begin() const;
    // DWARF: GameCore::AI::ArmyKnowledge::const_iterator end() const;
    const_iterator end() const;
    GameCore::AI::ArmyKnowledge & operator=(const GameCore::AI::ArmyKnowledge &);
    ArmyInfoList m_armySize;  // 0x0
};

} // namespace GameCore::AI
