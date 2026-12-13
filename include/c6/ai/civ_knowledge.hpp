#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::ArmyKnowledge
namespace GameCore::AI {
class ArmyKnowledge {
public:
    // XP2 declaration 0x21b1010
    GameCore::AI::ArmyKnowledge & operator=(const GameCore::AI::ArmyKnowledge &);
    // XP2 declaration 0x1ffec30
    ArmyKnowledge();
    // XP2 declaration 0x1ffec40
    ~ArmyKnowledge();
private:
    using UnitInfoList = Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1, 0> >;
public:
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
private:
    using ArmyInfoList = Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >;
    using iterator = Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // No separate body
    GameCore::AI::ArmyKnowledge::iterator begin();
    // XP2 declaration 0x20f3390
    GameCore::AI::ArmyKnowledge::const_iterator begin() const;
    // No separate body
    GameCore::AI::ArmyKnowledge::iterator end();
    // XP2 declaration 0x20f33a0
    GameCore::AI::ArmyKnowledge::const_iterator end() const;
    // XP2 declaration 0x20bcfb0
    uint size() const;
    // XP2 declaration 0x1ffd7c0
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff270
    void LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
private:
    GameCore::AI::ArmyKnowledge::ArmyInfoList m_armySize;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BarbarianKnowledge
namespace GameCore::AI {
class BarbarianKnowledge {
public:
    // XP2 declaration 0x2008550
    BarbarianKnowledge(const GameCore::AI::BarbarianKnowledge &);
    // XP2 declaration 0x1fff470
    BarbarianKnowledge();
    // XP2 declaration 0x1fff490
    BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x20043a0
    ~BarbarianKnowledge();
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
private:
    GameCore::PlotCoord m_campLocation;  // offset 0x0
    int m_turnsSinceObservation;  // offset 0x8
    GameCore::UnitTypes m_guard;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityKnowledge
namespace GameCore::AI {
class CityKnowledge {
public:
    // XP2 declaration 0x20042e0
    ~CityKnowledge();
    // XP2 declaration 0x20079d0
    CityKnowledge(GameCore::AI::CityKnowledge &&);
    // XP2 declaration 0x2008390
    GameCore::AI::CityKnowledge & operator=(GameCore::AI::CityKnowledge &&);
    // XP2 declaration 0x216f8e0
    CityKnowledge(const GameCore::AI::CityKnowledge &);
    // XP2 declaration 0x1ffdeb0
    CityKnowledge();
    // XP2 declaration 0x1ffe090
    CityKnowledge(const GameCore::Player::CityID & id);
private:
    using ResourceIndexList<int> = GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>;
public:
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
    // No separate body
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
    const Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > & GetCityGreatWorks() const;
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
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x1ffc7e0
    void Write(Serialization::OStream & stream) const;
    GameCore::Player::CityID m_id;  // offset 0x0
    GameCore::PlotCoord m_location;  // offset 0x8
    GameCore::IDType m_region;  // offset 0x10
    bool m_isOriginalCapital;  // offset 0x14
    bool m_isCapital;  // offset 0x15
    bool m_isOccupied;  // offset 0x16
    int m_turnsSinceObservation;  // offset 0x18
    int m_population;  // offset 0x1c
    GameCore::FixedPoint m_currentLoyalty;  // offset 0x20
    GameCore::FixedPoint m_loyaltyChangePerTurn;  // offset 0x24
    GameCore::PlayerTypes m_nextCivIdentity;  // offset 0x28
    GameCore::ReligionTypes m_cityReligion;  // offset 0x2c
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_expectedYield;  // offset 0x30
    Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1, 0> > m_cityDefenses;  // offset 0x48
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_cityDistricts;  // offset 0x60
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_hasBuildings;  // offset 0x78
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_buildingsInProgress;  // offset 0x90
    Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > m_greatWorksInCity;  // offset 0xa8
    GameCore::AI::CityKnowledge::ResourceIndexList<int> m_ownedResources;  // offset 0xc0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityTradeInfo
namespace GameCore::AI {
class CityTradeInfo {
public:
    // XP2 declaration 0x2003920
    ~CityTradeInfo();
    // XP2 declaration 0x2003a70
    GameCore::AI::CityTradeInfo & operator=(GameCore::AI::CityTradeInfo &&);
    // XP2 declaration 0x21b1330
    GameCore::AI::CityTradeInfo & operator=(const GameCore::AI::CityTradeInfo &);
    // XP2 declaration 0x20038b0
    CityTradeInfo();
    GameCore::Player::CityID m_kFromCity;  // offset 0x0
    GameCore::Player::CityID m_kToCity;  // offset 0x8
private:
    using YieldTradeValueList = eastl::vector<FixedPointT<8>, eastl::allocator>;
public:
    GameCore::AI::CityTradeInfo::YieldTradeValueList m_kTradeYieldValuesForOriginCity;  // offset 0x10
    GameCore::AI::CityTradeInfo::YieldTradeValueList m_kTradeYieldValuesForDestinationCity;  // offset 0x30
    GameCore::YieldTypes m_eBestYieldForOriginCity;  // offset 0x50
    GameCore::YieldTypes m_eBestYieldForDestinationCity;  // offset 0x54
    GameCore::FixedPoint m_xTotalValue;  // offset 0x58
    // XP2 declaration 0x1fffbe0
    void Clear();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivKnowledge
namespace GameCore::AI {
class CivKnowledge {
public:
    // XP2 declaration 0x21b0ed0
    GameCore::AI::CivKnowledge & operator=(const GameCore::AI::CivKnowledge &);
private:
    using CityKnowledgeList = Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1, 0> >;
    using BarbarianKnowledgeList = Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1, 0> >;
    using PlayerKnowledgeList = Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1, 0> >;
    using WarKnowledgeList = Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1, 0> >;
    struct ArmyUnitInfo;
    using ArmyInfo = Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1, 0> >;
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
    static const uint AI_CIV_KNOWLEDGE = 387014210;
private:
    // XP2 declaration 0x1ffd430
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x1ffd320
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2000e90
    void GenerateCalculatedValues();
    GameCore::AI::CivKnowledge::CityKnowledgeList m_knownCities;  // offset 0x0
    GameCore::AI::ArmyKnowledge m_playerArmies[64];  // offset 0x18
    GameCore::UnitIndexList<int> m_totalHostileArmiesOfType;  // offset 0x618
    GameCore::AI::CivKnowledge::BarbarianKnowledgeList m_barbarians;  // offset 0x638
    GameCore::AI::CivKnowledge::PlayerKnowledgeList m_playerKnowledge;  // offset 0x650
    GameCore::AI::CivKnowledge::WarKnowledgeList m_warKnowledge;  // offset 0x668
    GameCore::AI::TradeKnowledge m_tradeKnowledge;  // offset 0x680
    GameCore::PlayerTypes m_owner;  // offset 0x6e8
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_yieldAverage;  // offset 0x6f0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_yieldError;  // offset 0x708
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivKnowledge::ArmyUnitInfo
namespace GameCore::AI {
struct CivKnowledge::ArmyUnitInfo {
public:
    // XP2 declaration 0x20086c0
    ArmyUnitInfo(GameCore::AI::CivKnowledge::ArmyUnitInfo &&);
    // XP2 declaration 0x216fc90
    ArmyUnitInfo(const GameCore::AI::CivKnowledge::ArmyUnitInfo &);
    GameCore::UnitTypes UnitType;  // offset 0x0
    uint Num;  // offset 0x4
    GameCore::PlotCoord Location;  // offset 0x8
    // XP2 declaration 0x2004570
    ArmyUnitInfo(GameCore::UnitTypes unit, uint num);
    // XP2 declaration 0x20045e0
    ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DistrictDefenses
namespace GameCore::AI {
struct DistrictDefenses {
public:
    // XP2 declaration 0x2006820
    DistrictDefenses();
    // XP2 declaration 0x20068e0
    DistrictDefenses(GameCore::AI::DistrictDefenses &&);
    // XP2 declaration 0x216fb20
    DistrictDefenses(const GameCore::AI::DistrictDefenses &);
    GameCore::Player::ComponentID DistrictId;  // offset 0x0
    GameCore::DistrictTypes District;  // offset 0x8
    GameCore::PlotCoord Location;  // offset 0xc
    GameCore::FixedPoint GarrisonDefense;  // offset 0x14
    GameCore::FixedPoint OuterDefense;  // offset 0x18
    GameCore::FixedPoint AttackStrength;  // offset 0x1c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerKnowledge
namespace GameCore::AI {
class PlayerKnowledge {
public:
    // XP2 declaration 0x20081e0
    PlayerKnowledge(GameCore::AI::PlayerKnowledge &&);
    // XP2 declaration 0x2008c40
    PlayerKnowledge(const GameCore::AI::PlayerKnowledge &);
    // XP2 declaration 0x1fffab0
    PlayerKnowledge();
    // XP2 declaration 0x2003e10
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fffad0
    void Update();
    // XP2 declaration 0x20046c0
    GameCore::FixedPoint VictoryProgress() const;
private:
    GameCore::PlayerTypes m_playerId;  // offset 0x0
    GameCore::FixedPoint m_victoryProgress;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TradeKnowledge
namespace GameCore::AI {
class TradeKnowledge {
public:
    // XP2 declaration 0x21b1070
    GameCore::AI::TradeKnowledge & operator=(const GameCore::AI::TradeKnowledge &);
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
    GameCore::AI::CityTradeInfo m_bestTradeCity;  // offset 0x0
    GameCore::PlayerTypes m_owner;  // offset 0x60
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitInfo
namespace GameCore::AI {
struct UnitInfo {
public:
    // XP2 declaration 0x20045b0
    UnitInfo(const GameCore::AI::UnitInfo &);
    // XP2 declaration 0x2005c20
    UnitInfo(GameCore::AI::UnitInfo &&);
    // XP2 declaration 0x2007160
    UnitInfo();
    GameCore::IDType UnitId;  // offset 0x0
    int KnownDamage;  // offset 0x4
    GameCore::MilitaryFormationTypes MilitaryFormation;  // offset 0x8
    uint TurnsSinceObservation;  // offset 0xc
    GameCore::PlotCoord Location;  // offset 0x10
    GameCore::IDType AreaId;  // offset 0x18
    GameCore::IDType RegionId;  // offset 0x1c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::WarKnowledge
namespace GameCore::AI {
class WarKnowledge {
public:
    // XP2 declaration 0x2008350
    WarKnowledge(GameCore::AI::WarKnowledge &&);
    // XP2 declaration 0x2008fc0
    WarKnowledge(const GameCore::AI::WarKnowledge &);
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
    // No separate body
    bool ReachedGoal() const;
    // XP2 declaration 0x1ffde30
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff9f0
    void LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
private:
    GameCore::PlayerTypes m_opponent;  // offset 0x0
    bool m_isActive;  // offset 0x4
    GameCore::FixedPoint m_goalScore;  // offset 0x8
    GameCore::FixedPoint m_currentTally;  // offset 0xc
};
}
#endif // XP2 scaffold
