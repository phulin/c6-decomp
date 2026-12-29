#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::AI {

struct DistrictDefenses {
    GameCore::Player::ComponentID DistrictId;
    GameCore::DistrictTypes District;
    GameCore::PlotCoord Location;
    GameCore::FixedPoint GarrisonDefense;
    GameCore::FixedPoint OuterDefense;
    GameCore::FixedPoint AttackStrength;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { class CivKnowledge; }
namespace GameCore::AI { struct DistrictDefenses; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::District { class Instance; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class CityKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CityKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CityKnowledge &);
}

namespace GameCore::AI {

class CityKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CityKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CityKnowledge &);
    friend class CivKnowledge;
    template<class MethodT0>
    using ResourceIndexList = GameCore::IndexList<MethodT0, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>;
    GameCore::Player::CityID m_id;
    GameCore::PlotCoord m_location;
    GameCore::IDType m_region;
    bool m_isOriginalCapital;
    bool m_isCapital;
    bool m_isOccupied;
    int m_turnsSinceObservation;
    int m_population;
    GameCore::FixedPoint m_currentLoyalty;
    GameCore::FixedPoint m_loyaltyChangePerTurn;
    GameCore::PlayerTypes m_nextCivIdentity;
    GameCore::ReligionTypes m_cityReligion;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_expectedYield;
    ::Types::Vector<GameCore::AI::DistrictDefenses, ::Types::LinearAlloc::Default<1, 0> > m_cityDefenses;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_cityDistricts;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_hasBuildings;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_buildingsInProgress;
    ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > m_greatWorksInCity;
    GameCore::AI::CityKnowledge::ResourceIndexList<int> m_ownedResources;
public:
    // XP2 declaration 0x1ffdeb0
    CityKnowledge();
    // XP2 declaration 0x1ffe090
    CityKnowledge(const GameCore::Player::CityID & id);
    // XP2 declaration 0x1ffe270
    void IncrementTurn();
    // XP2 declaration 0x1ffe3f0
    void Update(const GameCore::District::Instance & district);
    // XP2 declaration 0x1ffe710
    void Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location);
    // XP2 declaration 0x2003a00
    GameCore::Player::CityID GetId() const;
    // XP2 declaration 0x2003a10
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2004110
    bool OwnedBy(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x21d6670
    bool IsOriginalCapitalCity() const;
    // XP2 declaration 0x21d6680
    bool IsCapitalCity() const;
    // XP2 declaration 0x206f300
    bool IsOccupied() const;
    bool IsInRegion(GameCore::IDType) const;
    // XP2 declaration 0x20def20
    int TimeSinceSeen() const;
    // XP2 declaration 0x21d6690
    int GetExpectedYield(GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2004100
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x21b6ec0
    int GetPopulation() const;
    // XP2 declaration 0x20def30
    GameCore::ReligionTypes GetReligion() const;
    // XP2 declaration 0x1ffe870
    int GetNumDistricts() const;
    // XP2 declaration 0x1ffe8c0
    int GetNumWonders() const;
    // XP2 declaration 0x20b3e70
    GameCore::FixedPoint GetLoyalty() const;
    // XP2 declaration 0x20b3e40
    GameCore::FixedPoint GetLoyaltyChange() const;
    // XP2 declaration 0x20b3e60
    GameCore::PlayerTypes GetNextHighestIdentity() const;
    // XP2 declaration 0x21d66c0
    const ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > & GetCityGreatWorks() const;
    // XP2 declaration 0x21d66d0
    const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GetOwnedResources() const;
    // XP2 declaration 0x2002e00
    int GetNumDefensiveDistricts() const;
    // XP2 declaration 0x1ffe7c0
    int GetNumDefenses() const;
    // XP2 declaration 0x1ffe960
    int GetDefense(bool fullValue) const;
    // XP2 declaration 0x1ffd9d0
    AutoVariableString toString() const;
    // XP2 declaration 0x1ffeab0
    void LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
private:
    // XP2 declaration 0x1ffe280
    void Update(const GameCore::City::Instance & city);
    // XP2 declaration 0x1ffc990
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x1ffc7e0
    void Write(::Serialization::OStream & stream) const;
};

struct UnitInfo {
    GameCore::IDType UnitId;
    int KnownDamage;
    GameCore::MilitaryFormationTypes MilitaryFormation;
    uint TurnsSinceObservation;
    GameCore::PlotCoord Location;
    GameCore::IDType AreaId;
    GameCore::IDType RegionId;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { struct UnitInfo; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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
    ~ArmyKnowledge();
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

class AutoVariableString;
namespace GameCore::AI { class CivKnowledge; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class BarbarianKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BarbarianKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BarbarianKnowledge &);
}

namespace GameCore::AI {

class BarbarianKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BarbarianKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BarbarianKnowledge &);
    friend class CivKnowledge;
    GameCore::PlotCoord m_campLocation;
    int m_turnsSinceObservation;
    GameCore::UnitTypes m_guard;
public:
    // XP2 declaration 0x1fff470
    BarbarianKnowledge();
    // XP2 declaration 0x1fff490
    BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x20043a0
    ~BarbarianKnowledge() = default;
    // XP2 declaration 0x1fff4b0
    void IncrementTurn();
    // XP2 declaration 0x1fff4c0
    void UpdateCamp(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x2167540
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x1ffd930
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff520
    void LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { class CityKnowledge; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class WarKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::WarKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::WarKnowledge &);
}

namespace GameCore::AI {

class WarKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::WarKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::WarKnowledge &);
    GameCore::PlayerTypes m_opponent;
    bool m_isActive;
    GameCore::FixedPoint m_goalScore;
    GameCore::FixedPoint m_currentTally;
public:
    // XP2 declaration 0x1fff550
    WarKnowledge();
    // XP2 declaration 0x1fff580
    void Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore);
    // XP2 declaration 0x1fff5b0
    void DecayScore();
    // XP2 declaration 0x1fff690
    void CaptureUnit(GameCore::UnitTypes capturedUnit, GameCore::FixedPoint unitValue);
    // XP2 declaration 0x1fff6a0
    void CaptureCity(GameCore::Player::CityID city);
    // XP2 declaration 0x1fff6b0
    void EnemyKilledMyUnit(const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x1fff720
    void KilledEnemyUnit(const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x1fff790
    void ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine);
    // XP2 declaration 0x1fff7d0
    void BuildingPillaged(GameCore::BuildingTypes building, bool mine);
    // XP2 declaration 0x1fff840
    void DistrictPillaged(GameCore::DistrictTypes district, bool mine);
    // XP2 declaration 0x1fff8b0
    void CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine);
    // XP2 declaration 0x1fff950
    void LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity);
    // XP2 declaration 0x2003ff0
    GameCore::PlayerTypes Opponent() const;
    // XP2 declaration 0x2004700
    GameCore::FixedPoint CurrentWarScore() const;
    // XP2 declaration 0x2004720
    GameCore::FixedPoint Goal() const;
    bool ReachedGoal() const;
    // XP2 declaration 0x1ffde30
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff9f0
    void LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
};

} // namespace GameCore::AI

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class PlayerKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::PlayerKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::PlayerKnowledge &);
}

namespace GameCore::AI {

class PlayerKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::PlayerKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::PlayerKnowledge &);
    GameCore::PlayerTypes m_playerId;
    GameCore::FixedPoint m_victoryProgress;
public:
    // XP2 declaration 0x1fffab0
    PlayerKnowledge();
    // XP2 declaration 0x2003e10
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fffad0
    void Update();
    // XP2 declaration 0x20046c0
    GameCore::FixedPoint VictoryProgress() const;
};

class CityTradeInfo {
    using YieldTradeValueList = eastl::vector<FixedPointT<8>, eastl::allocator>;
public:
    GameCore::Player::CityID m_kFromCity;
    GameCore::Player::CityID m_kToCity;
    GameCore::AI::CityTradeInfo::YieldTradeValueList m_kTradeYieldValuesForOriginCity;
    GameCore::AI::CityTradeInfo::YieldTradeValueList m_kTradeYieldValuesForDestinationCity;
    GameCore::YieldTypes m_eBestYieldForOriginCity;
    GameCore::YieldTypes m_eBestYieldForDestinationCity;
    GameCore::FixedPoint m_xTotalValue;
    // XP2 declaration 0x20038b0
    CityTradeInfo();
    // XP2 declaration 0x1fffbe0
    void Clear();
};

} // namespace GameCore::AI

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class TradeKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::TradeKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::TradeKnowledge &);
}

namespace GameCore::AI {

class TradeKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::TradeKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::TradeKnowledge &);
    GameCore::AI::CityTradeInfo m_bestTradeCity;
    GameCore::PlayerTypes m_owner;
public:
    // XP2 declaration 0x1fffc90
    TradeKnowledge();
    // XP2 declaration 0x1fffcb0
    ~TradeKnowledge();
    // XP2 declaration 0x1fffcc0
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fffcd0
    void Uninitialize();
    // XP2 declaration 0x1fffce0
    void IncrementTurn();
    // XP2 declaration 0x2000340
    void DoTurnActivate();
    // XP2 declaration 0x2000350
    void Reset();
    // XP2 declaration 0x2004750
    const GameCore::AI::CityTradeInfo & GetBestTradeCity() const;
    // XP2 declaration 0x2000360
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x1fffcf0
    void CalculateBestTradeRouteValue();
};

} // namespace GameCore::AI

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

#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"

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

// Linux XP2 RVA 0x2004100
inline const GameCore::PlotCoord & CityKnowledge::GetLocation() const {
    return m_location;
}

// Linux XP2 RVA 0x20def20
inline int CityKnowledge::TimeSinceSeen() const {
    return m_turnsSinceObservation;
}

} // namespace GameCore::AI

inline bool GameCore::AI::CityKnowledge::IsOccupied() const {
    return m_isOccupied;
}
inline int GameCore::AI::CityKnowledge::GetPopulation() const {
    return m_population;
}
inline bool GameCore::AI::CityKnowledge::IsOriginalCapitalCity() const {
    return m_isOriginalCapital;
}
inline bool GameCore::AI::CityKnowledge::IsCapitalCity() const {
    return m_isCapital;
}

namespace GameCore::AI {
inline int CityKnowledge::GetNumDefensiveDistricts() const {
    return int(m_cityDefenses.size());
}
}
namespace GameCore::AI {
inline GameCore::Player::CityID CityKnowledge::GetId() const {
    return m_id;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CityKnowledge::GetLoyaltyChange() const {
    return m_loyaltyChangePerTurn;
}
}
namespace GameCore::AI {
inline GameCore::PlayerTypes CityKnowledge::GetNextHighestIdentity() const {
    return m_nextCivIdentity;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CityKnowledge::GetLoyalty() const {
    return m_currentLoyalty;
}
}
namespace GameCore::AI {
inline GameCore::ReligionTypes CityKnowledge::GetReligion() const {
    return m_cityReligion;
}
}
namespace GameCore::AI {
inline int CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    return m_expectedYield[int(yieldType)];
}
}
inline const ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CityKnowledge::GetCityGreatWorks() const { return m_greatWorksInCity; }
inline const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GameCore::AI::CityKnowledge::GetOwnedResources() const { return m_ownedResources; }

// Linux XP2 RVA 0x2003a10
inline GameCore::PlayerTypes GameCore::AI::CityKnowledge::GetOwner() const {
    return PlayerTypes(m_id.GetOwner());
}

// Linux XP2 RVA 0x2004110
inline bool GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    return m_id.GetPlayer() == player;
}

namespace GameCore::AI {
inline uint ArmyKnowledge::size() const {
    return m_armySize.size();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::begin() const {
    return m_armySize.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::end() const {
    return m_armySize.end();
}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2167540
inline const GameCore::PlotCoord & BarbarianKnowledge::GetLocation() const {
    return m_campLocation;
}

inline BarbarianKnowledge::BarbarianKnowledge()
    : m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}
}

namespace GameCore::AI {
inline BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot)
    : m_campLocation(plot.GetLocation()), m_turnsSinceObservation(0), m_guard(UnitTypes::NO_UNIT) {}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2003ff0
inline GameCore::PlayerTypes WarKnowledge::Opponent() const { return m_opponent; }

inline WarKnowledge::WarKnowledge()
    : m_opponent(static_cast<decltype(m_opponent)>(-1)), m_isActive(false), m_goalScore(static_cast<decltype(m_goalScore)>(0)), m_currentTally(static_cast<decltype(m_currentTally)>(0)) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint WarKnowledge::CurrentWarScore() const {
    return m_currentTally;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint WarKnowledge::Goal() const {
    return m_goalScore;
}
}

namespace GameCore::AI {
inline PlayerKnowledge::PlayerKnowledge()
    : m_playerId(static_cast<decltype(m_playerId)>(-1)), m_victoryProgress(0) {}
}
namespace GameCore::AI {
inline void PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_playerId = player;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint PlayerKnowledge::VictoryProgress() const {
    return m_victoryProgress;
}
}

namespace GameCore::AI {
inline CityTradeInfo::CityTradeInfo() {
    Clear();
}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2004750
inline const GameCore::AI::CityTradeInfo & TradeKnowledge::GetBestTradeCity() const {
    return m_bestTradeCity;
}

// Linux XP2 RVA 0x2004220
inline const GameCore::AI::ArmyKnowledge & CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes player) const {
    return m_playerArmies[int(player)];
}

inline const GameCore::AI::WarKnowledge & CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    return m_warKnowledge[int(opponent)];
}
}
namespace GameCore::AI {
inline GameCore::AI::WarKnowledge & CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    return m_warKnowledge[int(opponent)];
}
}
namespace GameCore::AI {
inline uint CivKnowledge::NumKnownCamps() const {
    return m_barbarians.size();
}
}
namespace GameCore::AI {
inline uint CivKnowledge::NumKnownCities() const {
    return unsigned(m_knownCities.size());
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivKnowledge::GetAverageYield(GameCore::YieldTypes yield) const {
    return m_yieldAverage[int(yield)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivKnowledge::GetYieldError(GameCore::YieldTypes yield) const {
    return m_yieldError[int(yield)];
}
}

namespace GameCore::AI {
inline int CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    return m_totalHostileArmiesOfType[int(eUnitType)];
}
}
namespace GameCore::AI {
inline const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & CivKnowledge::GetKnownBarbCamps() const {
    return m_barbarians;
}
}
namespace GameCore::AI {
inline const GameCore::AI::TradeKnowledge & CivKnowledge::GetTradeKnowledge() const {
    return m_tradeKnowledge;
}
}

namespace GameCore::AI {
inline const GameCore::AI::CityKnowledge & CivKnowledge::GetKnownCity(uint i) const {
    return m_knownCities[i];
}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20039c0
inline const GameCore::AI::CivKnowledge::CityKnowledgeList & CivKnowledge::GetKnownCities() const {
    return m_knownCities;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2004570
inline CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, uint num)
    : UnitType(unit), Num(num) {}

// Linux XP2 RVA 0x20045e0
inline CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location)
    : UnitType(unit), Num(1), Location(location) {}

} // namespace GameCore::AI
