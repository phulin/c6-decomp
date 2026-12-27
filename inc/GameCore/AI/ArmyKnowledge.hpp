#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { struct UnitInfo; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/IDType.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class ArmyKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::ArmyKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::ArmyKnowledge &);
}

namespace GameCore::AI {

class ArmyKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::ArmyKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::ArmyKnowledge &);
    using UnitInfoList = ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> >;
    using ArmyInfoList = ::Types::Vector<::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    GameCore::AI::ArmyKnowledge::ArmyInfoList m_armySize;
public:
    // XP2 declaration 0x1ffec30
    ArmyKnowledge() = default;
    // XP2 declaration 0x1ffec40
    ~ArmyKnowledge() = default;
    // XP2 declaration 0x1ffec50
    void Initialize();
    // XP2 declaration 0x1ffec70
    void Uninitialize();
    // XP2 declaration 0x1ffec80
    void IncrementTurn();
    // XP2 declaration 0x1ffed10
    void AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord & location, uint damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId);
    // XP2 declaration 0x1ffeee0
    int operator[](uint index) const;
    // XP2 declaration 0x1ffef20
    GameCore::IDType GetUnit(uint unitType, uint index) const;
    // XP2 declaration 0x1ffef80
    int At(uint index, const GameCore::PlotCoord & loc, uint range, uint numTurns) const;
    // XP2 declaration 0x1fff030
    int UnitsAt(uint index, const GameCore::PlotCoord & loc, uint range, GameCore::AI::ArmyKnowledge::UnitInfoList & info, uint numTurns) const;
    // XP2 declaration 0x1fff100
    int UnitsIn(uint index, GameCore::IDType area, GameCore::IDType region, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const;
    // XP2 declaration 0x1fff1a0
    int Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const;
    // XP2 declaration 0x1fff230
    void Reset();
    GameCore::AI::ArmyKnowledge::iterator begin();
    // XP2 declaration 0x20f3390
    GameCore::AI::ArmyKnowledge::const_iterator begin() const;
    GameCore::AI::ArmyKnowledge::iterator end();
    // XP2 declaration 0x20f33a0
    GameCore::AI::ArmyKnowledge::const_iterator end() const;
    // XP2 declaration 0x20bcfb0
    uint size() const;
    // XP2 declaration 0x1ffd7c0
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff270
    void LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
};

} // namespace GameCore::AI
