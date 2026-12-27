#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class BarbarianKnowledge; }
namespace GameCore::AI { class CityKnowledge; }
namespace GameCore::AI { class PlayerKnowledge; }
namespace GameCore::AI { class WarKnowledge; }
namespace GameCore::Definition { class Unit; }
namespace GameCore::Map::Area { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Region { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/AI/TradeKnowledge.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class CivKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CivKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CivKnowledge &);
}

namespace GameCore::AI {

class CivKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CivKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CivKnowledge &);
public:
    struct ArmyUnitInfo;
    using CityKnowledgeList = ::Types::Vector<GameCore::AI::CityKnowledge, ::Types::LinearAlloc::Default<1, 0> >;
private:
    using BarbarianKnowledgeList = ::Types::Vector<GameCore::AI::BarbarianKnowledge, ::Types::LinearAlloc::Default<1, 0> >;
    using PlayerKnowledgeList = ::Types::Vector<GameCore::AI::PlayerKnowledge, ::Types::LinearAlloc::Default<1, 0> >;
    using WarKnowledgeList = ::Types::Vector<GameCore::AI::WarKnowledge, ::Types::LinearAlloc::Default<1, 0> >;
public:
    using ArmyInfo = ::Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, ::Types::LinearAlloc::Default<1, 0> >;
    struct ArmyUnitInfo {
        GameCore::UnitTypes UnitType;
        uint Num;
        GameCore::PlotCoord Location;
        // XP2 declaration 0x2004570
        ArmyUnitInfo(GameCore::UnitTypes unit, uint num);
        // XP2 declaration 0x20045e0
        ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location);
    };
    static const uint AI_CIV_KNOWLEDGE = 387014210;
private:
    GameCore::AI::CivKnowledge::CityKnowledgeList m_knownCities;
    GameCore::AI::ArmyKnowledge m_playerArmies[64];
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> m_totalHostileArmiesOfType;
    GameCore::AI::CivKnowledge::BarbarianKnowledgeList m_barbarians;
    GameCore::AI::CivKnowledge::PlayerKnowledgeList m_playerKnowledge;
    GameCore::AI::CivKnowledge::WarKnowledgeList m_warKnowledge;
    GameCore::AI::TradeKnowledge m_tradeKnowledge;
    GameCore::PlayerTypes m_owner;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_yieldAverage;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_yieldError;
public:
    // XP2 declaration 0x2000370
    CivKnowledge();
    // XP2 declaration 0x20004f0
    ~CivKnowledge();
    // XP2 declaration 0x20006c0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2000600
    void Uninitialize();
    // XP2 declaration 0x2000840
    void InitLogging();
    // XP2 declaration 0x1fe5710
    uint NumKnownCities() const;
    // XP2 declaration 0x2167550
    const GameCore::AI::CityKnowledge & GetKnownCity(uint i) const;
    // XP2 declaration 0x20008a0
    const GameCore::AI::CityKnowledge * GetKnownCity(GameCore::Player::CityID id) const;
    // XP2 declaration 0x20039c0
    const GameCore::AI::CivKnowledge::CityKnowledgeList & GetKnownCities() const;
    // XP2 declaration 0x2000920
    void IncrementTurn();
    // XP2 declaration 0x2000fb0
    void DestroyCity(const GameCore::Player::ComponentID & id);
    // XP2 declaration 0x2001030
    void UpdateCity(const GameCore::Player::ComponentID & id);
    // XP2 declaration 0x2001130
    void UpdateWonder(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location);
    // XP2 declaration 0x2001230
    void UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit, const GameCore::PlotCoord & location, uint damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId);
    // XP2 declaration 0x20012b0
    void UpdateBarbarianCamp(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x2001370
    void IntroducePlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x20013a0
    void RemovePlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fe5730
    GameCore::FixedPoint GetAverageYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x1fe5760
    GameCore::FixedPoint GetYieldError(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2001490
    bool IsAnyoneBuilding(GameCore::BuildingTypes building, bool onlyConsiderOthers) const;
    // XP2 declaration 0x2001520
    int GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const;
    // XP2 declaration 0x2001540
    int GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, int referenceStrength, uint turnsSinceSeen, bool includeCityAttacks) const;
    // XP2 declaration 0x2001890
    bool GetFullArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const;
    // XP2 declaration 0x20019e0
    bool GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const;
    // XP2 declaration 0x2001b60
    int GetArmyStrength(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, uint turnsSinceSeen) const;
    // XP2 declaration 0x2001d20
    void GetUnseenUnits(GameCore::PlayerTypes playerId, GameCore::AI::CivKnowledge::ArmyInfo & info, int turnsSinceSeen, int allowedRange) const;
    // XP2 declaration 0x2004220
    const GameCore::AI::ArmyKnowledge & GetArmyKnowledge(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x20bd100
    int GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2001ed0
    void StartWar(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore);
    // XP2 declaration 0x2001f20
    void UnitKilledBy(const GameCore::Unit::Instance * unit, GameCore::PlayerTypes player);
    // XP2 declaration 0x206dfa0
    const GameCore::AI::WarKnowledge & GetWarKnowledge(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x21aca50
    GameCore::AI::WarKnowledge & EditWarKnowledge(GameCore::PlayerTypes opponent);
    // XP2 declaration 0x2001fb0
    void InitializePlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x2002030
    const GameCore::AI::PlayerKnowledge & GetPlayerKnowledge(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x1fcd160
    uint NumKnownCamps() const;
    // XP2 declaration 0x2167530
    const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & GetKnownBarbCamps() const;
    // XP2 declaration 0x21d6870
    const GameCore::AI::TradeKnowledge & GetTradeKnowledge() const;
    // XP2 declaration 0x1ffdbe0
    AutoVariableString toString() const;
    // XP2 declaration 0x2002070
    void LogCivKnowledge() const;
private:
    // XP2 declaration 0x1ffd430
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x1ffd320
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x2000e90
    void GenerateCalculatedValues();
};

} // namespace GameCore::AI
