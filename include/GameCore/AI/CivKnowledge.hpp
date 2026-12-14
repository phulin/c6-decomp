#pragma once

#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/TradeKnowledge.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/ArmyKnowledge.hpp"
#include <array>

namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Game { class GlobalParameters; }

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include <vector>

namespace GameCore {
template<class T>
using UnitIndexList = IndexList<T, Definition::UnitCollection, &Definitions::GetUnitDefinitions>;
}

namespace GameCore::AI {

class CivKnowledge {
public:
    class ArmyUnitInfo;
    using ArmyInfo = ::Types::Vector<ArmyUnitInfo, ::Types::LinearAlloc::Default<1, 0>>;
    using CityKnowledgeList = ::Types::Vector<CityKnowledge, ::Types::LinearAlloc::Default<1, 0>>;
    using BarbarianKnowledgeList = ::Types::Vector<BarbarianKnowledge, ::Types::LinearAlloc::Default<1, 0>>;
    using PlayerKnowledgeList = ::Types::Vector<PlayerKnowledge, ::Types::LinearAlloc::Default<1, 0>>;
    using WarKnowledgeList = ::Types::Vector<WarKnowledge, ::Types::LinearAlloc::Default<1, 0>>;
    // XP2 declaration 0x1fcd160
    unsigned int NumKnownCamps() const;
    unsigned int NumKnownCities() const;
    // XP2 declaration 0x1fe5730
    GameCore::FixedPoint GetAverageYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x1fe5760
    GameCore::FixedPoint GetYieldError(GameCore::YieldTypes yield) const;
private:
    // XP2 declaration 0x1ffd320
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1ffd430
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x1ffdbe0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CivKnowledge();
    ~CivKnowledge();
    void Uninitialize();
    // XP2 declaration 0x20006c0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2000840
    void InitLogging();
    const GameCore::AI::CityKnowledge * GetKnownCity(GameCore::Player::CityID id) const;
    // XP2 declaration 0x2000920
    void IncrementTurn();
private:
    // XP2 declaration 0x2000e90
    void GenerateCalculatedValues();
public:
    // XP2 declaration 0x2000fb0
    void DestroyCity(const GameCore::Player::ComponentID & id);
    void UpdateCity(const GameCore::Player::ComponentID & id, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength);
    // XP2 declaration 0x2001130
    void UpdateWonder(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location);
    // XP2 declaration 0x2001230
    void UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit, const GameCore::PlotCoord & location, unsigned int damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId);
    // XP2 declaration 0x20012b0
    void UpdateBarbarianCamp(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x2001370
    void IntroducePlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x20013a0
    void RemovePlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x2001490
    bool IsAnyoneBuilding(GameCore::BuildingTypes building, bool onlyConsiderOthers) const;
    // XP2 declaration 0x2001520
    int GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const;
    // DWARF: int GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, int referenceStrength, uint turnsSinceSeen, bool includeCityAttacks) const;
    int GetArmyAt(GameCore::PlayerTypes player, const Simulation::PlotCoord& location, unsigned range, std::vector<CivKnowledge::ArmyUnitInfo>& info, int referenceStrength, unsigned int turnsSinceSeen, bool includeCityAttacks) const;
    // XP2 declaration 0x2001890
    // DWARF: bool GetFullArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const;
    bool GetFullArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, unsigned int range, ArmyInfo & info, unsigned int turnsSinceSeen) const;
    // XP2 declaration 0x20019e0
    // DWARF: bool GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const;
    bool GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, ArmyInfo & info, unsigned int turnsSinceSeen) const;
    // XP2 declaration 0x2001b60
    int GetArmyStrength(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, unsigned int turnsSinceSeen) const;
    // XP2 declaration 0x2001d20
    // DWARF: void GetUnseenUnits(GameCore::PlayerTypes playerId, GameCore::AI::CivKnowledge::ArmyInfo & info, int turnsSinceSeen, int allowedRange) const;
    void GetUnseenUnits(GameCore::PlayerTypes playerId, ArmyInfo & info, int turnsSinceSeen, int allowedRange) const;
    // XP2 declaration 0x2001ed0
    void StartWar(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore);
    // XP2 declaration 0x2001f20
    void UnitKilledBy(const GameCore::Unit::Instance * unit, GameCore::PlayerTypes player);
    // XP2 declaration 0x2001fb0
    void InitializePlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x2002030
    const GameCore::AI::PlayerKnowledge & GetPlayerKnowledge(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2002070
    void LogCivKnowledge() const;
    // XP2 declaration 0x20039c0
    // DWARF: const GameCore::AI::CivKnowledge::CityKnowledgeList & GetKnownCities() const;
    const CityKnowledgeList & GetKnownCities() const;
    // XP2 declaration 0x2004220
    const GameCore::AI::ArmyKnowledge & GetArmyKnowledge(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x206dfa0
    const GameCore::AI::WarKnowledge & GetWarKnowledge(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x20bd100
    int GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2167530
    // DWARF: const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & GetKnownBarbCamps() const;
    const BarbarianKnowledgeList & GetKnownBarbCamps() const;
    const GameCore::AI::CityKnowledge & GetKnownCity(unsigned int i) const;
    // XP2 declaration 0x21aca50
    GameCore::AI::WarKnowledge & EditWarKnowledge(GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21b0ed0
    GameCore::AI::CivKnowledge & operator=(const GameCore::AI::CivKnowledge &);
    // XP2 declaration 0x21d6870
    const GameCore::AI::TradeKnowledge & GetTradeKnowledge() const;
private:
    static const unsigned int AI_CIV_KNOWLEDGE = 387014210U;
public:
    // Game services are borrowed from the host that supplies observations.
    const Simulation::Initialization::Initializer* game{};
    const Game::GlobalParameters* parameters{};
    std::vector<CityKnowledge> m_knownCities;  // 0x0
    std::array<ArmyKnowledge, 64> m_playerArmies;  // 0x18
    GameCore::UnitIndexList<int> m_totalHostileArmiesOfType;  // 0x618
    BarbarianKnowledgeList m_barbarians;  // 0x638
    PlayerKnowledgeList m_playerKnowledge;  // 0x650
    WarKnowledgeList m_warKnowledge;  // 0x668
    GameCore::AI::TradeKnowledge m_tradeKnowledge;  // 0x680
    GameCore::PlayerTypes m_owner;  // 0x6e8
    std::vector<FixedPointT<8>> m_yieldAverage;  // 0x6f0
    std::vector<FixedPointT<8>> m_yieldError;  // 0x708
};

class CivKnowledge::ArmyUnitInfo {
public:
    ArmyUnitInfo(GameCore::UnitTypes unit, unsigned int num);
    // XP2 declaration 0x20045e0
    ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location);
    ArmyUnitInfo(CivKnowledge::ArmyUnitInfo &&);
    ArmyUnitInfo(const CivKnowledge::ArmyUnitInfo &);
    GameCore::UnitTypes UnitType;  // 0x0
    unsigned int Num;  // 0x4
    Simulation::PlotCoord Location = Simulation::PlotCoord::Default();  // 0x8
};

} // namespace GameCore::AI
