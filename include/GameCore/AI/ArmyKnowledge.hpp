#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class ArmyKnowledge {
public:
    // XP2 declaration 0x1ffd7c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x1ffec30
    ArmyKnowledge();
    // XP2 declaration 0x1ffec40
    ~ArmyKnowledge();
    // XP2 declaration 0x1ffec50
    void Initialize();
    // XP2 declaration 0x1ffec70
    void Uninitialize();
    // XP2 declaration 0x1ffec80
    void IncrementTurn();
    // XP2 declaration 0x1ffed10
    void AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord & location, unsigned int damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId);
    // XP2 declaration 0x1ffeee0
    int operator[](unsigned int index) const;
    // XP2 declaration 0x1ffef20
    GameCore::IDType GetUnit(unsigned int unitType, unsigned int index) const;
    // XP2 declaration 0x1ffef80
    int At(unsigned int index, const GameCore::PlotCoord & loc, unsigned int range, unsigned int numTurns) const;
    // XP2 declaration 0x1fff030
    // DWARF: int UnitsAt(uint index, const GameCore::PlotCoord & loc, uint range, GameCore::AI::ArmyKnowledge::UnitInfoList & info, uint numTurns) const;
    int UnitsAt(unsigned int index, const GameCore::PlotCoord & loc, unsigned int range, xp2::Type<"GameCore::AI::ArmyKnowledge::UnitInfoList"> & info, unsigned int numTurns) const;
    // XP2 declaration 0x1fff100
    // DWARF: int UnitsIn(uint index, GameCore::IDType area, GameCore::IDType region, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const;
    int UnitsIn(unsigned int index, GameCore::IDType area, GameCore::IDType region, xp2::Type<"GameCore::AI::ArmyKnowledge::UnitInfoList"> & info) const;
    // XP2 declaration 0x1fff1a0
    // DWARF: int Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const;
    int Units(unsigned int index, xp2::Type<"GameCore::AI::ArmyKnowledge::UnitInfoList"> & info) const;
    // XP2 declaration 0x1fff230
    void Reset();
    // XP2 declaration 0x1fff270
    void LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    // XP2 declaration 0x20bcfb0
    unsigned int size() const;
    // XP2 declaration 0x20f3390
    // DWARF: GameCore::AI::ArmyKnowledge::const_iterator begin() const;
    xp2::Type<"GameCore::AI::ArmyKnowledge::const_iterator"> begin() const;
    // XP2 declaration 0x20f33a0
    // DWARF: GameCore::AI::ArmyKnowledge::const_iterator end() const;
    xp2::Type<"GameCore::AI::ArmyKnowledge::const_iterator"> end() const;
    // XP2 declaration 0x21b1010
    GameCore::AI::ArmyKnowledge & operator=(const GameCore::AI::ArmyKnowledge &);
private:
    xp2::Type<"GameCore::AI::ArmyKnowledge::ArmyInfoList"> m_armySize;  // 0x0
};

} // namespace GameCore::AI
