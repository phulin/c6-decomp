#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/GameCore/Governor/GrievanceScores.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/GovernorID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"

namespace Serialization {

static const int CurrentVersion = 16;

// Linux XP2 RVA 0x2a36430
OStream& operator<<(OStream& stream, const GameCore::Governor::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_iGovernorID;
    stream << value.m_eGovernorType;
    stream << value.m_sGovernorName;
    stream << value.m_AssignedCityID;
    stream << value.m_eOwningPlayer;
    stream << value.m_iTurnsOnSite;
    stream << value.m_iCulturalPressure;
    stream << value.m_iDomesticIdentityPressure;
    stream << value.m_iForeignIdentityPressure;
    stream << value.m_iDomesticIdentityPressureOncePerCity;
    stream << value.m_iForeignIdentityPressureOncePerCity;
    stream << value.m_bIsEstablished;
    stream << value.m_iNeutralizedTurns;
    stream << value.m_iNeutralizedIndefinitely;
    stream << value.m_iIdentityPerTitle;
    stream << value.m_iAlliancePoints;
    stream << value.m_iIgnoreIdentityPressure;
    stream << value.m_iFeatureNoImprovementAppealModifier;
    stream << value.m_iPreventStructuralDamage;
    stream << value.m_bAssignToMajor;
    stream << value.m_iResourcePowerProvidedChange;
    stream << value.m_iFaithPurchaseDistricts;
    stream << value.m_iExtraHeal;

    const auto& establishedCities = value.m_EstablishedCities;
    stream << static_cast<uint>(establishedCities.size());
    for (const auto& it : establishedCities) {
        stream << it.first;
        stream << it.second;
    }

    WriteIndexHashArray(stream, &value.m_abPromotionsEarned.front(),
                        GameCore::Definitions::GetGovernorPromotionDefinitions());
    stream << value.m_bGovernCityState;
    stream << value.m_aGrievanceScore;
    return stream;
}

// Linux XP2 RVA 0x2a36660
IStream& operator>>(IStream& stream, GameCore::Governor::Instance& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_iGovernorID;
    stream >> value.m_eGovernorType;
    stream >> value.m_sGovernorName;
    stream >> value.m_AssignedCityID;
    stream >> value.m_eOwningPlayer;
    stream >> value.m_iTurnsOnSite;
    stream >> value.m_iCulturalPressure;
    ReadVersioned(stream, value.m_iDomesticIdentityPressure, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iForeignIdentityPressure, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iDomesticIdentityPressureOncePerCity, iVersion, 16, 0);
    ReadVersioned(stream, value.m_iForeignIdentityPressureOncePerCity, iVersion, 16, 0);
    ReadVersioned(stream, value.m_bIsEstablished, iVersion, 2, false);
    ReadVersioned(stream, value.m_iNeutralizedTurns, iVersion, 6, 0);
    ReadVersioned(stream, value.m_iNeutralizedIndefinitely, iVersion, 15, 0);
    ReadVersioned(stream, value.m_iIdentityPerTitle, iVersion, 7, 0);
    ReadVersioned(stream, value.m_iAlliancePoints, iVersion, 9, 0);
    ReadVersioned(stream, value.m_iIgnoreIdentityPressure, iVersion, 9, 0);
    ReadVersioned(stream, value.m_iFeatureNoImprovementAppealModifier, iVersion, 10, 0);
    ReadVersioned(stream, value.m_iPreventStructuralDamage, iVersion, 11, 0);
    ReadVersioned(stream, value.m_bAssignToMajor, iVersion, 8, false);
    ReadVersioned(stream, value.m_iResourcePowerProvidedChange, iVersion, 12, 0);
    ReadVersioned(stream, value.m_iFaithPurchaseDistricts, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iExtraHeal, iVersion, 14, 0);

    if (iVersion >= 3) {
        int iCityListSize;
        stream >> iCityListSize;
        for (int i = 0; i < iCityListSize; ++i) {
            GameCore::Player::CityID cityID;
            stream >> cityID;
            int iTurnsOnSite;
            stream >> iTurnsOnSite;
            value.m_EstablishedCities[cityID] = iTurnsOnSite;
        }
    }

    ReadIndexHashArrayVersioned(stream, &value.m_abPromotionsEarned.front(),
                                GameCore::Definitions::GetGovernorPromotionDefinitions(),
                                iVersion, 4, false);
    ReadVersioned(stream, value.m_bGovernCityState, iVersion, 4, false);
    ReadVersioned(stream, value.m_aGrievanceScore, iVersion, 9, value.m_aGrievanceScore);
    return stream;
}

static const int CurrentGrievenceScoreModifierListVersion = 1;

// Linux XP2 RVA 0x2a36ab0
OStream& operator<<(OStream& stream, const GameCore::Governor::GrievenceScoreModifier& value) {
    stream << CurrentGrievenceScoreModifierListVersion;
    stream << value.m_iScore;
    stream << value.m_iTurns;
    return stream;
}

// Linux XP2 RVA 0x2a36af0
IStream& operator>>(IStream& stream, GameCore::Governor::GrievenceScoreModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_iScore;
    stream >> value.m_iTurns;
    return stream;
}

} // namespace Serialization

namespace GameCore::Governor {

// Linux XP2 RVA 0x2a375f0
void Instance::AddModifiedGrievancePoints(int iDelta, int iTurns) {
    const GrievenceScoreModifier entry{iDelta, iTurns};
    m_aGrievanceScore.push_back(entry);
}

// Linux XP2 RVA 0x2a37610
void Instance::RemoveModifiedGrievancePoints(int iDelta, int iTurns) {
    Detail::RemoveGrievances(m_aGrievanceScore, iDelta, iTurns);
}

// Linux XP2 RVA 0x2a375b0
void Instance::ChangeIdentityPerTitle(int iDelta) {
    m_iIdentityPerTitle += iDelta;
    const int owner = static_cast<int>(GetOwner());
    const int type = static_cast<int>(GetType());
    Reporting::Event::Send(0xcb6c9e05u, owner, type);
}

// Linux XP2 RVA 0x2a36b30
Instance::Instance()
    : m_iGovernorID(-1),
      m_eGovernorType(static_cast<GameCore::GovernorTypes>(-1)),
      m_sGovernorName(),
      m_AssignedCityID(),
      m_eOwningPlayer(static_cast<GameCore::PlayerTypes>(-1)),
      m_iTurnsOnSite(0),
      m_iCulturalPressure(0),
      m_iDomesticIdentityPressure(0),
      m_iForeignIdentityPressure(0),
      m_iDomesticIdentityPressureOncePerCity(0),
      m_iForeignIdentityPressureOncePerCity(0),
      m_bIsEstablished(false),
      m_EstablishedCities(eastl::allocator("EASTL map")),
      m_abPromotionsEarned(),
      m_bGovernCityState(false),
      m_iNeutralizedTurns(0),
      m_iNeutralizedIndefinitely(0),
      m_iIdentityPerTitle(0),
      m_iAlliancePoints(0),
      m_bAssignToMajor(false),
      m_aGrievanceScore(),
      m_iIgnoreIdentityPressure(0),
      m_iFeatureNoImprovementAppealModifier(0),
      m_iPreventStructuralDamage(0),
      m_iResourcePowerProvidedChange(0),
      m_iFaithPurchaseDistricts(0),
      m_iExtraHeal(0) {
    Initialize();
}

// Linux XP2 RVA 0x2a36c30
void Instance::Initialize() {
    m_abPromotionsEarned.clear();
    const uint promotionCount =
        GameCore::Definitions::GetGovernorPromotionDefinitions().GetCount();
    const bool earned = false;
    m_abPromotionsEarned.resize(promotionCount, earned);
    m_uiPromotionArraySize = m_abPromotionsEarned.size();
    m_aGrievanceScore.clear();
}

// Linux XP2 RVA 0x2a36cf0
const GameCore::City::Instance* Instance::GetAssignedCity() const {
    if (m_AssignedCityID.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        const auto& player = GameCore::Context::Globals::GetPlayer(m_AssignedCityID.GetOwner());
        return player.GetCities().Find(m_AssignedCityID.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a36d50
GameCore::City::Instance* Instance::EditAssignedCity() {
    if (m_AssignedCityID.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        auto& player = GameCore::Context::Globals::GetPlayer(m_AssignedCityID.GetOwner());
        return player.GetCities().Find(m_AssignedCityID.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a36db0
const int Instance::GetIdentityPressure() const {
    return m_iCulturalPressure + GetIdentityPerTitle() * GetNumTitles();
}

// Linux XP2 RVA 0x2a36de0
const int Instance::GetNumTitles() const {
    int titles = 0;
    for (size_t index = 0; index < m_abPromotionsEarned.size(); ++index)
        titles += m_abPromotionsEarned[index];
    return titles;
}

// Linux XP2 RVA 0x2a36e30
void Instance::SetEstablished(bool established) {
    if (m_bIsEstablished == established)
        return;
    m_bIsEstablished = established;
    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    if (!established)
        return;

    const GameCore::City::Instance* pkCity = GetAssignedCity();
    if (!pkCity)
        return;

    auto& governorEstablishedEvent = pGame->GetSignals().OnGovernorEstablished;
    governorEstablishedEvent.Dispatch(this, pkCity);
    const char* sCityName = pkCity->GetName();

    GameCore::Reporting::Event::Send(0xdb0807b6u,
                                     pkCity->GetComponentID(),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));

    Localization::String szMessage = Localization::Lookup(
        "LOC_NOTIFICATION_GOVERNOR_ESTABLISHED_IN_CITY_MESSAGE");
    szMessage << Localization::Lookup(sCityName);

    Localization::String szSummary = Localization::Lookup(
        "LOC_NOTIFICATION_GOVERNOR_ESTABLISHED_IN_CITY_SUMMARY");
    szSummary << Localization::Lookup(GetName().c_str());
    szSummary << Localization::Lookup(sCityName);

    GameCore::Reporting::Notification::Send(
        GetOwner(), 0x348a9494u,
        GetAssignedCity()->GetLocation(), szMessage, szSummary);

    auto& kPlayer = GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    auto& kPlayerGovernors = GameCore::Player::Governors::Edit(kPlayer);
    kPlayerGovernors.HandleLogging(String::Basic("Governor Established"), this,
                                   nullptr);
}

// Linux XP2 RVA 0x2a370f0
const int Instance::GetTurnsOnSite(const GameCore::Player::CityID cityID) const {
    if (!cityID.IsValid())
        return 0;
    const auto it = m_EstablishedCities.find(cityID);
    const auto end = m_EstablishedCities.end();
    if (it == end)
        return 0;
    return it->second;
}

// Linux XP2 RVA 0x2a37160
void Instance::EditTurnsOnSite(const GameCore::Player::CityID cityID, int delta) {
    const GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    const GameCore::Player::Governors& kPlayerGovernors =
        GameCore::Player::Governors::Get(kPlayer);

    bool bCityFound = false;
    auto itr = m_EstablishedCities.begin();
    while (itr != m_EstablishedCities.end()) {
        if (itr->first == cityID && cityID.IsValid()) {
            bCityFound = true;
            if (!IsEstablished()) {
                itr->second += delta;
                if (itr->second >= kPlayerGovernors.GetTurnsToEstablish(
                                       GameCore::HashID(
                                           GetDefinition()->GetGovernorTypeHash())))
                    SetEstablished(true);
            }
        } else if (itr->second > 0) {
            itr->second -= delta;
        } else {
            itr = m_EstablishedCities.erase(itr);
            continue;
        }
        ++itr;
    }

    if (!bCityFound)
        m_EstablishedCities[cityID] += delta;
}

// Linux XP2 RVA 0x2a37320
GameCore::Definition::GovernorReference Instance::GetDefinition() const {
    const auto governorType = GetType();
    const auto& definitions = GameCore::Definitions::GetGovernorDefinitions();
    return definitions.At(static_cast<uint32_t>(governorType));
}

// Linux XP2 RVA 0x2a373d0
const bool Instance::HasPromotion(GameCore::GovernorPromotionTypes promotion) const {
    return m_abPromotionsEarned[static_cast<size_t>(promotion)];
}

// Linux XP2 RVA 0x2a373f0
void Instance::ChangeNeutralizedTurns(int delta) {
    m_iNeutralizedTurns += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a37470
void Instance::EditIdentityPressure(int delta) {
    m_iCulturalPressure += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a374b0
void Instance::EditIdentityPressureDomestic(int delta) {
    m_iDomesticIdentityPressure += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a374f0
void Instance::EditIdentityPressureForeign(int delta) {
    m_iForeignIdentityPressure += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a376b0
int Instance::GetModifiedGrievancePointsCalculated() const {
    int total = 0;
    auto it = m_aGrievanceScore.begin();
    const auto end = m_aGrievanceScore.end();
    for (; it != end; ++it) {
        if (GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() % it->m_iTurns == 0)
            total += it->m_iScore;
    }
    return total;
}

Instance::~Instance() = default;
}

namespace GameCore::Governor {

const int Instance::GetNeutralizedTurns() const {
    auto& player = GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    const auto& governors = GameCore::Player::Governors::Edit(player);
    if (m_iNeutralizedTurns > 0)
        return m_iNeutralizedTurns;
    return governors.GetNeutralizedIndefinitely() ? 99 : 0;
}

// Linux XP2 RVA 0x2a36cc0
void Instance::Uninitialize() {
    m_EstablishedCities.clear();
    m_abPromotionsEarned.clear();
    m_aGrievanceScore.clear();
}

// Linux XP2 RVA 0x2a37340
void Instance::ResetTurnsOnSite(const GameCore::Player::CityID cityID) {
    if (!cityID.IsValid())
        return;
    auto it = m_EstablishedCities.find(cityID);
    const auto end = m_EstablishedCities.end();
    if (it == end)
        m_EstablishedCities[cityID] = 0;
    it->second = 0;
}

} // namespace GameCore::Governor
