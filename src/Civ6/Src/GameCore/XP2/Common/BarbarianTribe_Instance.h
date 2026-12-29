#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::Barbarian { class ClansManager; }
namespace GameCore::Barbarian { class Manager; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class BarbarianAttackForce; }
namespace GameCore::Definition { class BarbarianTribeName; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Barbarian::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Barbarian::Instance &);
}

namespace GameCore::Barbarian {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Barbarian::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Barbarian::Instance &);
    friend class Manager;
    friend class ClansManager;
public:
    struct ClanPlayerStats;
private:
    using ClanPlayerStatArray = eastl::vector<GameCore::Barbarian::Instance::ClanPlayerStats, eastl::allocator>;
public:
    struct ClanPlayerStats {
        int m_iRaidCount;
        int m_iHireCount;
        int m_iBribeCount;
        int m_iInciteCount;
        int m_iRansomCount;
        int m_iLastTurnRaided;
        int m_iLastTurnHired;
        int m_iLastTurnBribed;
        int m_iLastTurnIncited;
        int m_iLastTurnRansomed;
        eastl::vector<GameCore::UnitTypes, eastl::allocator> m_aUnitTypesHired;
        // XP2 declaration 0x28289b0
        void AddHiredUnit(GameCore::UnitTypes eUnitType);
        // XP2 declaration 0x2829cf0
        AutoVariableString toString() const;
        // XP2 declaration 0x282b3b0
        ClanPlayerStats();
    };
private:
    GameCore::Player::Instance * m_player;
    GameCore::BarbarianNameTypes m_tribeName;
    int m_tribeIndex;
    GameCore::PlotCoord m_campLocation;
    bool m_living;
    GameCore::PlayerTypes m_rampageTarget;
    int m_boldness;
    int m_maxNumScouts;
    int m_curNumScouts;
    int m_turnsSinceScoutDeath;
    int m_maxStandardMilitaryUnits;
    int m_numStandardMilitaryUnits;
    GameCore::IDType m_scoutingBehaviorTree;
    GameCore::IDType m_raidingBehaviorTree;
    GameCore::IDType m_cityAttackBehaviorTree;
    ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> > m_scoutedCities;
    ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> > m_raidedCities;
    int m_raidingScore;
    int m_turnsInEnemyTerritory;
    int m_turnsSinceLastWarriorSpawn;
    int m_percentRangedUnits;
    int m_turnsBetweenWarriorSpawn;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_neededUnitTags;
    int m_requiredMeleeSpawn;
    int m_requiredRangedSpawn;
    int m_requiredSiegeSpawn;
    int m_requiredSupportSpawn;
    ::Data::TypedVariantMap m_kProperties;
    eastl::vector<GameCore::TechTypes, eastl::allocator> m_clanTechs;
    int m_iTechStealTurnsCooldown;
    int m_iConversionPoints;
    eastl::vector<int, eastl::allocator> m_aPlayerBribeTurnsRemaining;
    GameCore::Barbarian::Instance::ClanPlayerStatArray m_aClanPlayerStats;
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> m_aInciteTargets;
    int m_iLocalFoodYield;
public:
    // XP2 declaration 0x28255d0
    Instance();
    // XP2 declaration 0x28256e0
    void Initialize(GameCore::Player::Instance * player, int index, GameCore::BarbarianNameTypes tribeType, const GameCore::PlotCoord & campLocation);
    // XP2 declaration 0x2825e70
    void Reset();
    // XP2 declaration 0x2825f10
    void Uninitialize();
    // XP2 declaration 0x2708f30
    GameCore::BarbarianNameTypes GetTribeNameType() const;
    // XP2 declaration 0x2825f50
    GameCore::BarbarianTribeTypes GetTribeType() const;
    // XP2 declaration 0x2825f90
    const GameCore::Definition::BarbarianTribeName * GetTribeNameReference() const;
    // XP2 declaration 0x263ce50
    int GetTribeIndex() const;
    // XP2 declaration 0x263d420
    bool IsAlive() const;
    // XP2 declaration 0x20a8e70
    GameCore::PlotCoord GetCampLocation() const;
    // XP2 declaration 0x2825fb0
    GameCore::UnitTypes FindBestAvailableUnit(const char * pTag) const;
    // XP2 declaration 0x28281c0
    void SetRampageTarget(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x263e070
    int GetLocalFoodYield() const;
    // XP2 declaration 0x28267b0
    bool IsConversionEnabled() const;
    // XP2 declaration 0x28281d0
    void SetConversionEnabled(bool bEnable);
    // XP2 declaration 0x26a4d50
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x263e010
    const ::Data::TypedVariantMap & GetDynamicProperties() const;
    // XP2 declaration 0x2827970
    const GameCore::City::Instance * GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner) const;
    // XP2 declaration 0x2827ba0
    void ExpelForeignUnitsFromCamp();
    // XP2 declaration 0x2827f60
    void ExpelTribeUnitsFromPlayerTerritory(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2825470
    AutoVariableString toString() const;
    // XP2 declaration 0x28282c0
    const GameCore::Barbarian::Instance::ClanPlayerStats & GetStats(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x28282d0
    GameCore::Barbarian::Instance::ClanPlayerStats & EditStats(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x28282e0
    bool HasClanTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2828330
    void SetHasClanTech(GameCore::TechTypes eTech, bool bAdd);
    // XP2 declaration 0x28267c0
    void StealTech(GameCore::TechTypes eTech);
    // XP2 declaration 0x263d630
    const eastl::vector<GameCore::TechTypes, eastl::allocator> GetStolenTechs() const;
    // XP2 declaration 0x263ce60
    int GetConversionPoints() const;
    // XP2 declaration 0x2828420
    void SetConversionPoints(int iValue);
    // XP2 declaration 0x2828470
    void ChangeConversionPoints(int iDelta);
    // XP2 declaration 0x28284b0
    int GetConversionPercent() const;
    // XP2 declaration 0x2827220
    int GetPlayerBribeTurnsRemaining(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2828500
    void SetPlayerBribeTurnsRemaining(GameCore::PlayerTypes ePlayer, int iTurns);
    // XP2 declaration 0x28286b0
    void ChangePlayerBribeTurnsRemaining(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x28285b0
    GameCore::PlayerTypes GetRaidingTarget() const;
    // XP2 declaration 0x2828630
    GameCore::PlayerTypes GetAttackTarget() const;
    // XP2 declaration 0x2828710
    GameCore::Unit::Instance * FindFirstRansomUnit(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2828810
    void AddInciteTarget(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2708fc0
    const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> GetInciteTargets() const;
    // XP2 declaration 0x2828880
    const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> GetAvailableInciteTargetsForPlayer(GameCore::PlayerTypes eForPlayer) const;
    // XP2 declaration 0x2828950
    GameCore::PlayerTypes SelectInciteTarget(GameCore::PlayerTypes eByPlayer) const;
private:
    // XP2 declaration 0x2825220
    void InitializeSignals();
    // XP2 declaration 0x2832c90
    void SetAlive(bool living);
    // XP2 declaration 0x2826130
    void OnTurnActivate();
    // XP2 declaration 0x2826f00
    void OnBehaviorTreeNotice(GameCore::IDType treeId);
    // XP2 declaration 0x2827260
    void OnCitySpotted(const GameCore::Unit::Instance * unit, const GameCore::City::Instance * city);
    // XP2 declaration 0x2827500
    void OnUnitDied(const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x2827580
    void SetRequiredSpawn(const ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & neededUnitTags);
    // XP2 declaration 0x2827590
    void AdjustForceNeeded(uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    // XP2 declaration 0x2825a00
    bool CreateDefender(const GameCore::PlotCoord & location);
    // XP2 declaration 0x2826980
    bool CreateMeleeUnit(const GameCore::PlotCoord & location, int range);
    // XP2 declaration 0x2826a20
    bool CreateRangedUnit(const GameCore::PlotCoord & location, int range);
    // XP2 declaration 0x2826ac0
    bool CreateSiegeUnit(const GameCore::PlotCoord & location, int range);
    // XP2 declaration 0x2826b60
    bool CreateSupportUnit(const GameCore::PlotCoord & location, int range);
    // XP2 declaration 0x2825bc0
    bool CreateScouts(const GameCore::PlotCoord & location, int range, int num);
    // XP2 declaration 0x2825cd0
    bool CreateBonusUnits(const GameCore::PlotCoord & location, int range);
    // XP2 declaration 0x28326f0
    GameCore::PlayerTypes GetRampageTarget() const;
    // XP2 declaration 0x2826d80
    bool StartRaidingBehaviorTree(const GameCore::AI::GameModifierAnalysis & trigger);
    // XP2 declaration 0x2826c10
    bool StartCityAttackBehaviorTree(const GameCore::AI::GameModifierAnalysis & trigger);
    // XP2 declaration 0x2825950
    void SetWarriorSpawnRate(int rate);
    // XP2 declaration 0x2829930
    void ResetRaidScore();
    // XP2 declaration 0x28326e0
    int GetRaidScore() const;
    // XP2 declaration 0x28276a0
    const GameCore::Definition::BarbarianAttackForce * GetAttackForceForTribe(GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
    // XP2 declaration 0x2827830
    bool HasUnit(const char * tag) const;
    // XP2 declaration 0x2826820
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > CreateUnits(const char * tag, const GameCore::PlotCoord & location, int range, int numUnits, bool bUnitTypeNotTag);
    // XP2 declaration 0x2825de0
    void RecalculateLocalFoodYield();
};

} // namespace GameCore::Barbarian

namespace Serialization {

// XP2 declaration 0x2825230
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Barbarian::Instance::ClanPlayerStats & readFrom);
// XP2 declaration 0x28252e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Barbarian::Instance::ClanPlayerStats & writeTo);

} // namespace Serialization

// Linux XP2 RVA 0x28326f0
inline GameCore::PlayerTypes GameCore::Barbarian::Instance::GetRampageTarget() const { return m_rampageTarget; }

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263ce50
inline int Instance::GetTribeIndex() const { return m_tribeIndex; }

// Linux XP2 RVA 0x263ce60
inline int Instance::GetConversionPoints() const { return m_iConversionPoints; }

// Linux XP2 RVA 0x263d420
inline bool Instance::IsAlive() const { return m_living; }

// Linux XP2 RVA 0x2708f30
inline GameCore::BarbarianNameTypes Instance::GetTribeNameType() const { return m_tribeName; }

// Linux XP2 RVA 0x263e070
inline int Instance::GetLocalFoodYield() const { return m_iLocalFoodYield; }

// Linux XP2 RVA 0x263e010
inline const ::Data::TypedVariantMap & Instance::GetDynamicProperties() const { return m_kProperties; }

} // namespace GameCore::Barbarian

inline ::Data::TypedVariantMap & GameCore::Barbarian::Instance::EditDynamicProperties() { return m_kProperties; }

inline void GameCore::Barbarian::Instance::SetAlive(bool value) { this->m_living = value; }

namespace GameCore::Barbarian {

inline PlotCoord Instance::GetCampLocation() const {
    return m_campLocation;
}

inline const eastl::vector<TechTypes, eastl::allocator> Instance::GetStolenTechs() const {
    return m_clanTechs;
}

inline const Utilities::WeightedVector<PlayerTypes, 1> Instance::GetInciteTargets() const {
    return m_aInciteTargets;
}

inline void Instance::ResetRaidScore() {
    m_raidingScore = 0;
}

} // namespace GameCore::Barbarian

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28326e0
inline int Instance::GetRaidScore() const {
    return int(unsigned(m_raidingScore) + unsigned(m_turnsInEnemyTerritory));
}

// Linux XP2 RVA 0x282b3b0
inline Instance::ClanPlayerStats::ClanPlayerStats()
    : m_iRaidCount(0), m_iHireCount(0), m_iBribeCount(0), m_iInciteCount(0), m_iRansomCount(0),
      m_iLastTurnRaided(-1), m_iLastTurnHired(-1), m_iLastTurnBribed(-1),
      m_iLastTurnIncited(-1), m_iLastTurnRansomed(-1) {}

} // namespace GameCore::Barbarian
