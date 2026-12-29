#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/Hash.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "au/Serialization/GameCore/Unit/Instance.cpp.h"

namespace Serialization {

static const int HealthModifiers_CurrentVersion = 2;
static const int HealthReligionModifiers_CurrentVersion = 1;
static const int MovementModifiers_CurrentVersion = 8;
static const int SightModifiers_CurrentVersion = 1;
static const int AttackRangeModifiers_CurrentVersion = 1;
static const int CurrentVersion_Unit_Instance = 28;

template<class T>
OStream& operator<<(OStream&, const ::Types::HashTable<T, 1, 0>&);
template<class T>
IStream& operator>>(IStream&, ::Types::HashTable<T, 1, 0>&);

// Linux XP2 RVA 0x2c241d0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthModifiers& value) {
    stream << HealthModifiers_CurrentVersion;
    stream << value.m_iExtraEnemyHeal;
    stream << value.m_iExtraNeutralHeal;
    stream << value.m_iExtraFriendlyHeal;
    stream << value.m_bCanHealAfterAction;
    return stream;
}

// Linux XP2 RVA 0x2c242a0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthReligionModifiers& value) {
    stream << HealthReligionModifiers_CurrentVersion;
    stream << value.m_iExtraEnemyHealReligion;
    stream << value.m_iExtraNeutralHealReligion;
    stream << value.m_iExtraFriendlyHealReligion;
    stream << value.m_bCanHealAfterActionReligion;
    return stream;
}

// Linux XP2 RVA 0x2c24bd0
OStream& operator<<(OStream& stream, const GameCore::Unit::MovementModifiers& value) {
    stream << MovementModifiers_CurrentVersion;
    stream << value.m_iExtraMoves;
    stream << value.m_iClearTerrainStartMovement;
    stream << value.m_bEnterForeignLands;
    stream << value.m_bIgnoreRivers;
    stream << value.m_bIgnoreCliffs;
    stream << value.m_bIgnoreShores;
    stream << value.m_bEscortMobility;
    stream << value.m_iFriendlyTerritoryStartMovement;
    stream << value.m_iEnemyTerritoryStartMovement;
    stream << value.m_bCanParadrop;
    stream << value.m_iJumpRange;
    return stream;
}

// Linux XP2 RVA 0x2c24e30
OStream& operator<<(OStream& stream, const GameCore::Unit::SightModifiers& value) {
    stream << SightModifiers_CurrentVersion;
    stream << value.m_iSightRange;
    stream << value.m_eCanSeeHiddenType;
    return stream;
}

// Linux XP2 RVA 0x2c24e70
IStream& operator>>(IStream& stream, GameCore::Unit::SightModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iSightRange;
    stream >> value.m_eCanSeeHiddenType;
    return stream;
}

// Linux XP2 RVA 0x2c24eb0
OStream& operator<<(OStream& stream, const GameCore::Unit::AttackRangeModifiers& value) {
    stream << AttackRangeModifiers_CurrentVersion;
    stream << value.m_iAttackRange;
    return stream;
}

// Linux XP2 RVA 0x2c24ee0
IStream& operator>>(IStream& stream, GameCore::Unit::AttackRangeModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iAttackRange;
    return stream;
}

// Linux XP2 RVA 0x2c22d00
OStream& operator<<(OStream& stream, const GameCore::Unit::Instance& value) {
    stream << CurrentVersion_Unit_Instance;
    stream << value.m_id;
    stream << value.m_eTypeIndex;
    stream << value.m_eAIType;
    stream << value.m_aiController;
    stream << value.m_aiGoal;
    stream << value.m_kLocation;
    stream << value.m_eFacingDirection;
    stream << value.m_eOwner;
    stream << value.m_eOriginalOwner;
    stream << value.m_bIsLevied;
    stream << value.m_formationID;
    stream << value.m_eMilitaryFormation;
    stream << value.m_eAutomation;
    stream << value.m_eActivity;
    stream << value.m_iDamage;
    stream << value.m_iFortifyTurns;
    stream << value.m_iUpgradeDiscount;
    stream << value.m_xMovesRemaining;
    stream << value.m_iAttacksRemaining;
    stream << value.m_iOperationTimer;
    stream << value.m_iBuildCharges;
    stream << value.m_iParkCharges;
    stream << value.m_iActionCharges;
    stream << value.m_iAirSlotModifier;
    stream << value.m_bDominantConquer;
    stream << value.m_iBarbarianTribeIndex;
    EnumToStream(stream, value.m_eBarbarianPlayerTarget);
    stream << value.m_iDisasterCharges;
    stream << value.m_iEraStrengthModifier;
    stream << value.m_bEmbarked;
    stream << value.m_bDelayedDeath;
    stream << value.m_bImmobile;
    stream << value.m_bProcessedTurn;
    stream << value.m_bNeedsMovementCompletion;
    stream << value.m_bEligibleToHeal;
    stream << value.m_bHasHiddenVisibility;
    stream << value.m_bHiddenVisibilityForfeited;
    stream << value.m_bIgnoreTerrainCost;
    stream << value.m_bIgnoreZOC;
    stream << value.m_bExertZOC;
    stream << value.m_bCanSeeThroughFeatures;
    stream << value.m_bCanSeeThroughTerrain;
    stream << value.m_bAttackAfterMoving;
    stream << value.m_iMoveAfterAttacking;
    stream << value.m_bNeedsAttention;
    stream << value.m_bIgnoreResourceMaintenance;
    stream << value.m_kHealthModifiers;
    stream << value.m_kHealthReligionModifiers;
    stream << value.m_kCombatModifers;
    stream << value.m_kMovementModifiers;
    stream << value.m_kSightModifiers;
    stream << value.m_kAttackRangeModifiers;
    stream << value.m_kSightPlots;

    WriteIndexHashArray(stream, &value.m_aiAbilitiesPossessed.get().front(),
                        GameCore::Definitions::GetUnitAbilityDefinitions());
    WriteIndexHashArray(stream, &value.m_abInvalidTerrainTypes.get().front(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, &value.m_abIgnoreTerrainTypes.get().front(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, &value.m_abIgnoreFeatureTypes.get().front(),
                        GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexHashArray(stream, &value.m_aiBonusPointsPerKill.get().front(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, &value.m_aiBonusPointsPerKillStrength.get().front(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_aiBypassWallsPromotionClass.get();
    stream << value.m_aiEnableWallAttackPromotionClass.get();
    stream << value.m_kExperience;
    stream << value.m_kGreatPerson;
    stream << value.m_kReligion;
    stream << value.m_kRockBand;
    stream << value.m_kTrade;
    stream << value.m_kArchaeology;
    stream << value.m_kEspionage;
    stream << value.m_kAttributes;
    stream << value.m_kOperations;
    stream << value.m_kOperationsDisabled;
    stream << value.m_kHero;
    value.m_kProperties.get().Serialize(stream, Data::VariantSerializationOptions(1));
    return stream;
}

// Linux XP2 RVA 0x2c231f0
IStream& operator>>(IStream& stream, GameCore::Unit::Instance& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();

    stream >> value.m_id;
    stream >> value.m_eTypeIndex;
    const auto* unitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned int>(value.m_eTypeIndex.get()));
    stream >> value.m_eAIType;
    stream >> value.m_aiController;
    stream >> value.m_aiGoal;
    stream >> value.m_kLocation;
    stream >> value.m_eFacingDirection;
    stream >> value.m_eOwner;
    stream >> value.m_eOriginalOwner;
    ReadVersioned(stream, value.m_bIsLevied, iVersion, 9,
                  value.m_eOwner != value.m_eOriginalOwner.get());
    stream >> value.m_formationID;
    value.m_pkFormation = GameCore::Context::Globals::GetPlayer(value.m_eOwner.get())
                              .GetFormations().Find(value.m_formationID.get());
    stream >> value.m_eMilitaryFormation;
    stream >> value.m_eAutomation;
    stream >> value.m_eActivity;
    stream >> value.m_iDamage;
    stream >> value.m_iFortifyTurns;
    stream >> value.m_iUpgradeDiscount;
    stream >> value.m_xMovesRemaining;
    ReadVersioned(stream, value.m_iAttacksRemaining.edit(), iVersion, 8, 1);
    stream >> value.m_iOperationTimer;
    stream >> value.m_iBuildCharges;
    ReadVersioned(stream, value.m_iParkCharges.edit(), iVersion, 16, 0);
    ReadVersioned(stream, value.m_iActionCharges.edit(), iVersion, 25, 0);
    ReadVersioned(stream, value.m_iAirSlotModifier.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_bDominantConquer.edit(), iVersion, 6, false);
    stream >> value.m_iBarbarianTribeIndex;
    ReadVersioned(stream, value.m_eBarbarianPlayerTarget, iVersion, 12,
                  static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_iDisasterCharges.edit(), iVersion, 23,
                  value.m_iDisasterCharges);
    ReadVersioned(stream, value.m_iEraStrengthModifier.edit(), iVersion, 24, 0);

    stream >> value.m_bEmbarked;
    stream >> value.m_bDelayedDeath;
    stream >> value.m_bImmobile;
    stream >> value.m_bProcessedTurn;
    stream >> value.m_bNeedsMovementCompletion;
    stream >> value.m_bEligibleToHeal;
    stream >> value.m_bHasHiddenVisibility;
    ReadVersioned(stream, value.m_bHiddenVisibilityForfeited, iVersion, 15, false);
    stream >> value.m_bIgnoreTerrainCost;
    stream >> value.m_bIgnoreZOC;
    ReadVersioned(stream, value.m_bExertZOC.edit(), iVersion, 2,
                  unitDefinition && unitDefinition->IsZoneOfControl());
    stream >> value.m_bCanSeeThroughFeatures;
    ReadVersioned(stream, value.m_bCanSeeThroughTerrain.edit(), iVersion, 18, false);
    stream >> value.m_bAttackAfterMoving;
    if (iVersion >= 28) {
        stream >> value.m_iMoveAfterAttacking;
    } else if (iVersion >= 3) {
        bool tempBool;
        stream >> tempBool;
        value.m_iMoveAfterAttacking = static_cast<int>(tempBool);
    }
    ReadVersioned(stream, value.m_bNeedsAttention.edit(), iVersion, 11, false);
    ReadVersioned(stream, value.m_bIgnoreResourceMaintenance.edit(), iVersion, 22, false);

    stream >> value.m_kHealthModifiers;
    ReadVersioned(stream, value.m_kHealthReligionModifiers.edit(), iVersion, 14,
                  value.m_kHealthReligionModifiers.edit());
    stream >> value.m_kCombatModifers;
    stream >> value.m_kMovementModifiers;
    stream >> value.m_kSightModifiers;
    stream >> value.m_kAttackRangeModifiers;
    if (iVersion >= 10) {
        stream >> value.m_kSightPlots;
    }

    const auto& rAbilityDefinitions = GameCore::Definitions::GetUnitAbilityDefinitions();
    const auto& rTerrainDefinitions = GameCore::Definitions::GetTerrainDefinitions();
    const auto& rFeatureDefinitions = GameCore::Definitions::GetFeatureDefinitions();
    const auto& rGreatPersonClassDefinitions =
        GameCore::Definitions::GetGreatPersonClassDefinitions();
    const auto& rPromotionClassDefinitions =
        GameCore::Definitions::GetUnitPromotionClassDefinitions();

    value.m_aiAbilitiesPossessed.edit().resize(rAbilityDefinitions.GetCount());
    if (iVersion >= 13) {
        ReadIndexHashArray(stream, &value.m_aiAbilitiesPossessed.edit().front(),
                           rAbilityDefinitions);
    } else {
        Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > abilitiesPossessed;
        abilitiesPossessed.resize(rAbilityDefinitions.GetCount());
        ReadIndexHashArray(stream, &abilitiesPossessed.front(), rAbilityDefinitions);
        for (uint index = 0; index < rAbilityDefinitions.GetCount(); ++index) {
            value.m_aiAbilitiesPossessed.edit()[index] = abilitiesPossessed[index];
        }
    }

    value.m_abInvalidTerrainTypes.edit().resize(rTerrainDefinitions.GetCount());
    ReadIndexHashArray(stream, &value.m_abInvalidTerrainTypes.edit().front(), rTerrainDefinitions);
    value.m_abIgnoreTerrainTypes.edit().resize(rTerrainDefinitions.GetCount());
    value.m_abIgnoreFeatureTypes.edit().resize(rFeatureDefinitions.GetCount());
    value.m_aiBonusPointsPerKill.edit().resize(rGreatPersonClassDefinitions.GetCount());
    value.m_aiBonusPointsPerKillStrength.edit().resize(rGreatPersonClassDefinitions.GetCount());
    ReadIndexHashArrayVersioned(stream, &value.m_abIgnoreTerrainTypes.edit().front(),
                                rTerrainDefinitions, iVersion, 2, false);
    ReadIndexHashArrayVersioned(stream, &value.m_abIgnoreFeatureTypes.edit().front(),
                                rFeatureDefinitions, iVersion, 2, false);
    ReadIndexHashArrayVersioned(stream, &value.m_aiBonusPointsPerKill.edit().front(),
                                rGreatPersonClassDefinitions, iVersion, 7, 0);
    ReadIndexHashArrayVersioned(stream, &value.m_aiBonusPointsPerKillStrength.edit().front(),
                                rGreatPersonClassDefinitions, iVersion, 27, 0);

    if (iVersion >= 21) {
        stream >> value.m_aiBypassWallsPromotionClass.edit();
        stream >> value.m_aiEnableWallAttackPromotionClass.edit();
    } else {
        const unsigned int count = rPromotionClassDefinitions.GetCount();
        Types::Vector<int, Types::LinearAlloc::Default<1, 0> > old_aiBypassWallsPromotionClass(count);
        Types::Vector<int, Types::LinearAlloc::Default<1, 0> > old_m_aiEnableWallAttackPromotionClass(count);
        ReadIndexHashArrayVersioned(stream, &old_aiBypassWallsPromotionClass.front(),
                                    rPromotionClassDefinitions, iVersion, 19, 0);
        ReadIndexHashArrayVersioned(stream, &old_m_aiEnableWallAttackPromotionClass.front(),
                                    rPromotionClassDefinitions, iVersion, 19, 0);
        for (uint32_t i = 0; i < count; ++i) {
            if (old_aiBypassWallsPromotionClass[i] > 0) {
                value.AddBypassWallsPromotionClass(
                    static_cast<GameCore::UnitPromotionClassTypes>(i));
            }
            if (old_m_aiEnableWallAttackPromotionClass[i] > 0) {
                value.AddEnableWallAttackPromotionClass(
                    static_cast<GameCore::UnitPromotionClassTypes>(i));
            }
        }
    }

    stream >> value.m_kExperience;
    stream >> value.m_kGreatPerson;
    stream >> value.m_kReligion;
    ReadVersioned(stream, value.m_kRockBand, iVersion, 17, value.m_kRockBand);
    stream >> value.m_kTrade;
    ReadVersioned(stream, value.m_kArchaeology, iVersion, 4, value.m_kArchaeology);
    ReadVersioned(stream, value.m_kEspionage, iVersion, 5, value.m_kEspionage);
    stream >> value.m_kAttributes;
    stream >> value.m_kOperations;
    ReadVersioned(stream, value.m_kOperationsDisabled, iVersion, 20,
                  value.m_kOperationsDisabled);
    ReadVersioned(stream, value.m_kHero, iVersion, 26, value.m_kHero);
    value.m_kProperties.edit().Unserialize(stream, nullptr);
    value.m_aiPlanner = nullptr;
    value.m_syncArchive.SetID(value.GetComponentID().GetBits());
    value.InitializePostLoad();
    return stream;
}

} // namespace Serialization
