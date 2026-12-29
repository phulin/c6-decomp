#pragma once
namespace GameCore::Exports { class Unit; }

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace Data { class VariantMap; }
class FAutoArchive;
class FAutoVariableBase;
namespace GameCore::AI::Planning { class Instance; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Definition { class UnitOperation; }
namespace GameCore::Formation { class Instance; }
namespace GameCore::Player { class Units; }
namespace GameCore::Unit { struct InitializationParameters; }
namespace GameCore::Unit { class Manager; }
namespace GameCore::Unit::Operations { class Manager; }
namespace GameCore::Unit::Sight { class Manager; }
namespace GameCore::Unit::Sight { class PlotEntry; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Instance &);
}

namespace GameCore::Unit {

class Instance : public GameCore::Unit::CInstance {
    friend class ::GameCore::Exports::Unit;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Instance &);
    using CInstance::Initialize;
    friend class GameCore::Cache::Unit::Instance;
    friend class GameCore::Player::Units;
    friend class GameCore::Unit::Sight::Manager;
    friend class Manager;
    friend class GameCore::Unit::Operations::Manager;
    using TerrainTypesVector = ::Types::Vector<GameCore::TerrainTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using UnitAbilitiesTypesVector = ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    FAutoVariable<unsigned int, GameCore::Unit::Instance> m_aiController;
    FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance> m_aiGoal;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIsLevied;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_aiAbilitiesPossessed;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_abInvalidTerrainTypes;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_abIgnoreTerrainTypes;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_abIgnoreFeatureTypes;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_aiBonusPointsPerKill;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_aiBonusPointsPerKillStrength;
    FAutoVariable<::Types::HashTable<unsigned char, 1, 0>, GameCore::Unit::Instance> m_aiBypassWallsPromotionClass;
    FAutoVariable<::Types::HashTable<unsigned char, 1, 0>, GameCore::Unit::Instance> m_aiEnableWallAttackPromotionClass;
    FAutoVariable<GameCore::MilitaryFormationTypes, GameCore::Unit::Instance> m_eMilitaryFormation;
    FAutoVariable<int, GameCore::Unit::Instance> m_iDamage;
    FAutoVariable<int, GameCore::Unit::Instance> m_iFortifyTurns;
    FAutoVariable<FixedPointT<8>, GameCore::Unit::Instance> m_xMovesRemaining;
    FAutoVariable<int, GameCore::Unit::Instance> m_iAttacksRemaining;
    FAutoVariable<int, GameCore::Unit::Instance> m_iOperationTimer;
    FAutoVariable<int, GameCore::Unit::Instance> m_iBuildCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iParkCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iActionCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iAirSlotModifier;
    FAutoVariable<bool, GameCore::Unit::Religion> m_bDominantConquer;
    FAutoVariable<int, GameCore::Unit::Instance> m_iUpgradeDiscount;
    FAutoVariable<int, GameCore::Unit::Instance> m_iDisasterCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iEraStrengthModifier;
    FAutoVariable<int, GameCore::Unit::Instance> m_iBarbarianTribeIndex;
    FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::Instance> m_eBarbarianPlayerTarget;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bAttackAfterMoving;
    FAutoVariable<int, GameCore::Unit::Instance> m_iMoveAfterAttacking;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIgnoreTerrainCost;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIgnoreZOC;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bExertZOC;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bCanSeeThroughFeatures;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bCanSeeThroughTerrain;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bNeedsMovementCompletion;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bEligibleToHeal;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bHasHiddenVisibility;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bHiddenVisibilityForfeited;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bNeedsAttention;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIgnoreResourceMaintenance;
    FAutoVariable<GameCore::Unit::HealthModifiers, GameCore::Unit::Instance> m_kHealthModifiers;
    FAutoVariable<GameCore::Unit::HealthReligionModifiers, GameCore::Unit::Instance> m_kHealthReligionModifiers;
    FAutoVariable<GameCore::Unit::CombatModifiers, GameCore::Unit::Instance> m_kCombatModifers;
    FAutoVariable<GameCore::Unit::MovementModifiers, GameCore::Unit::Instance> m_kMovementModifiers;
    FAutoVariable<GameCore::Unit::SightModifiers, GameCore::Unit::Instance> m_kSightModifiers;
    FAutoVariable<GameCore::Unit::AttackRangeModifiers, GameCore::Unit::Instance> m_kAttackRangeModifiers;
    FAutoVariable<GameCore::Unit::Archaeology, GameCore::Unit::Instance> m_kArchaeology;
    FAutoVariable<GameCore::Unit::Espionage, GameCore::Unit::Instance> m_kEspionage;
    FAutoVariable<GameCore::Unit::Experience, GameCore::Unit::Instance> m_kExperience;
    FAutoVariable<GameCore::Unit::GreatPerson, GameCore::Unit::Instance> m_kGreatPerson;
    FAutoVariable<GameCore::Unit::Religion, GameCore::Unit::Instance> m_kReligion;
    FAutoVariable<GameCore::Unit::RockBand, GameCore::Unit::Instance> m_kRockBand;
    FAutoVariable<GameCore::Unit::Trade, GameCore::Unit::Instance> m_kTrade;
    FAutoVariable<::Types::Vector<GameCore::Unit::Sight::PlotEntry, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_kSightPlots;
    FAutoVariable<unsigned int, GameCore::Unit::Instance> m_formationID;
    GameCore::Formation::Instance * m_pkFormation;
    GameCore::AI::Planning::Instance * m_aiPlanner;
    FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>, GameCore::Unit::Instance> m_kOperationsDisabled;
    FAutoVariable<GameCore::Unit::Operations::OperationQueue, GameCore::Unit::Instance> m_kOperations;
    FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance> m_kHero;
    GameEffects::ModifierObjectReference m_ModifierObject;
public:
    // XP2 declaration 0x2c24f10
    Instance();
    // XP2 declaration 0x2c263f0
    // XP2 declaration 0x2c26a70
    virtual ~Instance();
    // XP2 declaration 0x2c26a90
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2c26aa0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x1fe4e10
    void SetAIType(GameCore::UnitAITypes aiType);
    // XP2 declaration 0x1fe4f00
    GameCore::IDType GetAiController() const;
    // XP2 declaration 0x1fe5c10
    void SetAiController(GameCore::IDType controller);
    // XP2 declaration 0x26d75c0
    GameCore::PlotCoord GetAiGoal() const;
    // XP2 declaration 0x26d74f0
    void SetAiGoal(const GameCore::PlotCoord & goal);
    // XP2 declaration 0x21b9e20
    void SetAiPlanner(GameCore::AI::Planning::Instance * planner);
    // XP2 declaration 0x213ca00
    const GameCore::AI::Planning::Instance * GetAiPlanner() const;
    // XP2 declaration 0x1fe4e30
    void SetBarbarianTribeIndex(int index);
    // XP2 declaration 0x1fe4df0
    int GetBarbarianTribeIndex() const;
    // XP2 declaration 0x28296f0
    void SetBarbarianTargetPlayer(GameCore::PlayerTypes index);
    // XP2 declaration 0x2805b90
    GameCore::PlayerTypes GetBarbarianTargetPlayer() const;
    // XP2 declaration 0x2c26ab0
    bool Initialize(const GameCore::Unit::InitializationParameters & kParams, bool bScratch);
    // XP2 declaration 0x2c23dc0
    void Reset();
    // XP2 declaration 0x2c29880
    bool RestoreVisualState();
    // XP2 declaration 0x2c299b0
    bool RestoreVisibility();
    // XP2 declaration 0x2c439a0
    void SetLocation(const GameCore::PlotCoord & newLocation);
    // XP2 declaration 0x263d9c0
    void SetOriginalOwner(GameCore::PlayerTypes owner);
    // XP2 declaration 0x24304b0
    bool IsLevied() const;
    // XP2 declaration 0x2c27390
    void SetLevied(bool bLevied);
    // XP2 declaration 0x2c273d0
    bool CanBeLevied(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x2c27420
    bool IsBarbarian() const;
    // XP2 declaration 0x21a36e0
    GameCore::MilitaryFormationTypes GetMilitaryFormation() const;
    // XP2 declaration 0x2c27440
    void SetMilitaryFormation(GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2c27370
    void SetImmobile(bool bValue);
    ::Data::VariantMap & EditAttributes();
    // XP2 declaration 0x2c2c2c0
    int GetOperationTimer() const;
    // XP2 declaration 0x20a8dc0
    bool IsDead() const;
    // XP2 declaration 0x2c27360
    bool IsBusy() const;
    // XP2 declaration 0x2b5cb10
    bool NeedsAttention() const;
    // XP2 declaration 0x293e9c0
    void SetNeedsAttention(bool bState);
    // XP2 declaration 0x2c27f70
    void SetProcessedTurn(bool bNewValue);
    void ChangeAllHealing(int);
    // XP2 declaration 0x2c27640
    void ChangeTerritoryHealing(GameCore::TerritoryTypes eTerritory, int iChange);
    void ChangeAllHealingReligion(int);
    // XP2 declaration 0x2c276c0
    void ChangeTerritoryHealingReligion(GameCore::TerritoryTypes eTerritory, int iChange);
    // XP2 declaration 0x20a9180
    int GetDamage() const;
    // XP2 declaration 0x2c27520
    void SetDamage(int iNewValue);
    // XP2 declaration 0x2c27630
    void ChangeDamage(int iChange);
    // XP2 declaration 0x2c27600
    int GetMaxDamage() const;
    // XP2 declaration 0x24228b0
    GameCore::Unit::Archaeology & EditArchaeology();
    // XP2 declaration 0x203b760
    const GameCore::Unit::Archaeology & GetArchaeology() const;
    // XP2 declaration 0x2421030
    GameCore::Unit::Espionage & EditEspionage();
    // XP2 declaration 0x206dfd0
    const GameCore::Unit::Espionage & GetEspionage() const;
    // XP2 declaration 0x213d020
    GameCore::Unit::Experience & EditExperience();
    // XP2 declaration 0x20037e0
    const GameCore::Unit::Experience & GetExperience() const;
    // XP2 declaration 0x241fee0
    GameCore::Unit::Religion & EditReligion();
    // XP2 declaration 0x20e0900
    const GameCore::Unit::Religion & GetReligion() const;
    // XP2 declaration 0x2423180
    GameCore::Unit::Trade & EditTrade();
    // XP2 declaration 0x21ac9e0
    const GameCore::Unit::Trade & GetTrade() const;
    // XP2 declaration 0x242cb80
    GameCore::Unit::RockBand & EditRockBand();
    // XP2 declaration 0x203efc0
    const GameCore::Unit::RockBand & GetRockBand() const;
    // XP2 declaration 0x2c28a70
    void SetEmbarked(bool bValue);
    // XP2 declaration 0x2c27a90
    bool CanEmbark() const;
    // XP2 declaration 0x2c43a70
    bool GetNeedsMovementCompletion() const;
    // XP2 declaration 0x2c439b0
    void SetNeedsMovementCompletion(bool newMoveComplete);
    // XP2 declaration 0x28e04f0
    bool IsCargo() const;
    // XP2 declaration 0x28e09a0
    bool IsSuicide() const;
    // XP2 declaration 0x213cc90
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x2c27740
    GameCore::FixedPoint GetMovementMovesRemaining() const;
    // XP2 declaration 0x2c277a0
    GameCore::FixedPoint GetFormationMovesRemaining() const;
    // XP2 declaration 0x2c277d0
    int GetFormationMaxMoves() const;
    // XP2 declaration 0x2c277f0
    bool ChangeMovesRemaining(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2c27930
    bool CanMove() const;
    // XP2 declaration 0x2c27780
    bool MovementDisabledThisTurn() const;
    // XP2 declaration 0x2c27990
    int GetBaseMoves(GameCore::DomainTypes eMovementDomain) const;
    // XP2 declaration 0x2c27180
    int GetMaxMoves() const;
    // XP2 declaration 0x2c27b50
    bool HasMoved() const;
    // XP2 declaration 0x2c27970
    bool HasAttacked() const;
    // XP2 declaration 0x2c27d40
    void FinishMoves();
    // XP2 declaration 0x2c27140
    int GetMaxNumAttacks() const;
    // XP2 declaration 0x26b0d90
    int GetAttacksRemaining() const;
    // XP2 declaration 0x2c27e40
    bool ChangeAttacksRemaining(int iDelta);
    // XP2 declaration 0x2c27eb0
    void SetAttacksRemaining(int iNewAttacksRemaining);
    // XP2 declaration 0x2c27f20
    bool GetCanAttackAfterMoving() const;
    // XP2 declaration 0x2422c90
    void SetCanAttackAfterMoving(bool bCanAttack);
    // XP2 declaration 0x2c27ba0
    GameCore::Unit::Instance::TerrainTypesVector GetInvalidTerrains() const;
    // XP2 declaration 0x2c27c30
    bool GetInvalidTerrain(GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2429090
    void SetInvalidTerrain(GameCore::TerrainTypes eTerrain);
    // XP2 declaration 0x2c27c70
    void RemoveInvalidTerrain(GameCore::TerrainTypes eTerrain);
    // XP2 declaration 0x293e9e0
    bool GetIgnoreTerrainCost() const;
    void SetIgnoreTerrainCost(bool);
    // XP2 declaration 0x2c27cc0
    bool GetIgnoreTerrain(GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2422af0
    void SetIgnoreTerrain(GameCore::TerrainTypes eTerrain, bool bIgnore);
    // XP2 declaration 0x2c27d00
    bool GetIgnoreFeature(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2422b20
    void SetIgnoreFeature(GameCore::FeatureTypes eFeature, bool bIgnore);
    // XP2 declaration 0x2420460
    void SetDominantOnConquer(bool bChange);
    // XP2 declaration 0x28bcef0
    bool IsDominantOnConquer() const;
    // XP2 declaration 0x2c29090
    int GetBonusPointsPerKill(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2c290d0
    void ChangeBonusPointsPerKill(GameCore::GreatPersonClassTypes eClass, int iChange);
    // XP2 declaration 0x2c29120
    int GetBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2c29160
    void ChangeBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass, int iChange);
    // XP2 declaration 0x24224d0
    GameCore::Unit::CombatModifiers & EditCombatModifiers();
    // XP2 declaration 0x213cea0
    const GameCore::Unit::CombatModifiers & GetCombatModifiers() const;
    // XP2 declaration 0x2422630
    GameCore::Unit::MovementModifiers & EditMovementModifiers();
    // XP2 declaration 0x2702c60
    const GameCore::Unit::MovementModifiers & GetMovementModifiers() const;
    // XP2 declaration 0x2423e60
    GameCore::Unit::HealthModifiers & EditHealthModifiers();
    // XP2 declaration 0x26b0c70
    const GameCore::Unit::HealthModifiers & GetHealthModifiers() const;
    GameCore::Unit::HealthReligionModifiers & EditHealthReligionModifiers();
    // XP2 declaration 0x2bf5630
    const GameCore::Unit::HealthReligionModifiers & GetHealthReligionModifiers() const;
    // XP2 declaration 0x2c2c540
    const GameCore::Unit::SightModifiers & GetSightModifiers() const;
    // XP2 declaration 0x20deef0
    int GetBuildCharges() const;
    // XP2 declaration 0x2c28ae0
    void ChangeBuildCharges(int iChange);
    // XP2 declaration 0x2d81920
    void SetBuildCharges(int iSetValue);
    // XP2 declaration 0x242ce30
    int GetDisasterCharges() const;
    // XP2 declaration 0x2c28c90
    void ChangeDisasterCharges(int iChange);
    void SetDisasterCharges(int);
    // XP2 declaration 0x1fe4e00
    int GetParkCharges() const;
    // XP2 declaration 0x2c28b70
    void ChangeParkCharges(int iChange);
    // XP2 declaration 0x2d81940
    void SetParkCharges(int iSetValue);
    // XP2 declaration 0x213ccd0
    int GetActionCharges() const;
    // XP2 declaration 0x2c28c00
    void ChangeActionCharges(int iDelta);
    // XP2 declaration 0x265b1c0
    void SetActionCharges(int iSetValue);
    // XP2 declaration 0x2c291b0
    int GetAirSlots() const;
    int GetAirSlotModifier() const;
    // XP2 declaration 0x2423ac0
    void ChangeAirSlotModifier(int iChange);
    // XP2 declaration 0x2c27ff0
    bool IsReadyToSelect() const;
    // XP2 declaration 0x2c28020
    bool IsReadyToMove() const;
    // XP2 declaration 0x2c280f0
    bool CanCyclePast() const;
    // XP2 declaration 0x2c28200
    bool HasAdjacentMove() const;
    // XP2 declaration 0x2c28320
    bool IsReadyToAutomate() const;
    // XP2 declaration 0x2bf5590
    bool IsEligibleToHeal() const;
    // XP2 declaration 0x26b0c90
    void SetEligibleToHeal(bool bValue);
    // XP2 declaration 0x20f33b0
    int GetFortifyTurns() const;
    // XP2 declaration 0x2c29020
    void SetFortifyTurns(int iTurns);
    // XP2 declaration 0x2c28da0
    bool IsFortifyable() const;
    // XP2 declaration 0x2c28db0
    bool IsEverFortifyable() const;
    // XP2 declaration 0x2c28df0
    bool NoDefensiveBonus() const;
    // XP2 declaration 0x2c28e00
    int GetNoDefensiveBonusCount() const;
    // XP2 declaration 0x21ac9a0
    bool HasHiddenVisibility() const;
    // XP2 declaration 0x28e0460
    void SetForfeitHiddenVisibility();
    // XP2 declaration 0x2423000
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x21a3c00
    GameCore::Formation::Instance * EditFormation();
    // XP2 declaration 0x20214e0
    const GameCore::Formation::Instance * GetFormation() const;
    // XP2 declaration 0x2c28340
    void SetFormation(GameCore::Formation::Instance * newFormation);
    // XP2 declaration 0x2c281e0
    int GetFormationUnitCount() const;
    // XP2 declaration 0x2c283a0
    int GetFormationID() const;
    // XP2 declaration 0x2c283c0
    void PostAutoArchiveCreate();
    // XP2 declaration 0x2c28450
    GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x2c285d0
    int GetCombat(bool bIgnoreEmbarked) const;
    // XP2 declaration 0x2c287f0
    int GetRangedCombat() const;
    // XP2 declaration 0x2c288d0
    int GetBombardCombat() const;
    // XP2 declaration 0x2c28960
    int GetAntiAirCombat() const;
    // XP2 declaration 0x2c289f0
    int GetRange() const;
    // XP2 declaration 0x2c28a00
    void ChangeAttackRange(int iDelta);
    // XP2 declaration 0x2c287a0
    int GetEraStrengthModifier() const;
    // XP2 declaration 0x24227f0
    void ChangeEraStrengthModifier(int iDelta);
    // XP2 declaration 0x20dee90
    bool IsCombat() const { return GetCombat(false) > 0 || GetRangedCombat() > 0 || GetBombardCombat() > 0; }
    // XP2 declaration 0x2182390
    bool CanAttack() const;
    // XP2 declaration 0x28e0800
    bool GetCanMoveAfterAttacking() const;
    // XP2 declaration 0x2c28a20
    void SetCanMoveAfterAttacking(int delta);
    // XP2 declaration 0x2422b80
    void SetIgnoreZOC(bool bIgnore);
    // XP2 declaration 0x20df190
    bool IgnoresZOC() const;
    // XP2 declaration 0x2422860
    void SetExertsZOC(bool bExertZOC);
    // XP2 declaration 0x2c28e10
    bool ExertsZOC() const;
    // XP2 declaration 0x2c28e30
    bool HasMovedIntoZOC() const;
    // XP2 declaration 0x2c28f40
    void SetCanSeeThroughFeatures(bool bCanSee);
    // XP2 declaration 0x2c48010
    bool CanSeeThroughFeatures() const;
    // XP2 declaration 0x2c28fb0
    void SetCanSeeThroughTerrain(bool bCanSee);
    // XP2 declaration 0x2c48020
    bool CanSeeThroughTerrain() const;
    // XP2 declaration 0x2422a80
    void SetIgnoreResourceMaintenance(bool bIgnore);
    // XP2 declaration 0x2bab290
    bool GetIgnoreResourceMaintenance();
    // XP2 declaration 0x20df400
    int GetSightRange() const;
    // XP2 declaration 0x2c28e50
    void ChangeSightRange(int iRangeDelta);
    // XP2 declaration 0x2c28ed0
    void SetSeeHiddenType(GameCore::HiddenVisibilityTypes eHiddenVisibilityType);
    // XP2 declaration 0x2b35a80
    const GameCore::Unit::Sight::PlotArray & GetSightPlots() const;
    // XP2 declaration 0x2c28d20
    virtual const char * GetName() const;
    // XP2 declaration 0x2c29040
    void ChangeUpgradeDiscount(int iDiscount);
    // XP2 declaration 0x2c49680
    int GetUpgradeDiscount() const;
    // XP2 declaration 0x2c291e0
    bool CanHaveAbility(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x2c29320
    GameCore::Unit::Instance::UnitAbilitiesTypesVector GetAbilities() const;
    // XP2 declaration 0x2c27260
    void AddInitialAbilities();
    // XP2 declaration 0x2c295a0
    bool AddAbilityCount(GameCore::UnitAbilityTypes eAbility);
    // XP2 declaration 0x2c29400
    bool RemoveAbilityCount(GameCore::UnitAbilityTypes eAbility);
    // XP2 declaration 0x2c29410
    bool ChangeAbilityCount(GameCore::UnitAbilityTypes eAbility, int iDelta);
    // XP2 declaration 0x2c295b0
    int GetAbilityCount(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x2c293b0
    bool HasAbility(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x2c240f0
    void AddBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c29600
    void RemoveBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c29680
    bool HasBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const;
    // XP2 declaration 0x2c296d0
    bool HasAnyBypassWallsPromotionClass() const;
    // XP2 declaration 0x2c24160
    void AddEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c296f0
    void RemoveEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c29770
    bool HasEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const;
    // XP2 declaration 0x2c297c0
    bool HasAnyEnableWallAttackPromotionClass() const;
    // XP2 declaration 0x213ccb0
    bool IsGreatPerson() const;
    // XP2 declaration 0x24229e0
    GameCore::Unit::GreatPerson & EditGreatPerson();
    // XP2 declaration 0x203b880
    const GameCore::Unit::GreatPerson & GetGreatPerson() const;
    // XP2 declaration 0x2c297e0
    bool IsOperationDisabled(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2c29830
    void SetOperationDisabled(GameCore::UnitOperationTypes eOperation, bool newValue);
    // XP2 declaration 0x20e0710
    const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & GetOperationQueue() const;
    // XP2 declaration 0x2702cd0
    bool HasPendingOperations() const;
    // XP2 declaration 0x265af30
    bool IsHero() const;
    // XP2 declaration 0x265ae50
    GameCore::Unit::Hero & EditHero();
    // XP2 declaration 0x265ae30
    const GameCore::Unit::Hero & GetHero() const;
    // XP2 declaration 0x26b0d10
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2c29b40
    GameEffects::ModifierObjectReference GetModifierObject() const;
    // XP2 declaration 0x2c26a20
    void SetModifierObject(GameEffects::ModifierObjectReference o) const;
protected:
    // XP2 declaration 0x2c263c0
    void OnFormationIDChanged(FAutoVariableBase * desyncedVariable);
    // XP2 declaration 0x2c28180
    bool IsFormationMemberReadyToMove(const GameCore::Unit::Instance * compUnit) const;
    // XP2 declaration 0x26b0cc0
    void SetHiddenVisibility(bool bIsHidden);
};

} // namespace GameCore::Unit
