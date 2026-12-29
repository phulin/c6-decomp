#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Advisor.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.parts/Happiness.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x284a770
std::string Advisor::GetAmenityAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_AMENITY_INTRO").toUTF8());
    std::string helpful;
    Localization::String text;
    helpful = GetHelpfulBuildings(pkCity, false, true);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CONSTRUCT");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulDistricts(pkCity, false, true);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_ZONE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_IMPROVE_LUXURIES");
    advice.append(text.toUTF8());
    helpful = GetHelpfulTechs(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_RESEARCH");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulCivics(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CULTUREVATE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    return advice;
}

// Linux XP2 RVA 0x284b190
std::string Advisor::GetHousingAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_HOUSING_INTRO").toUTF8());
    std::string helpful;
    Localization::String text;
    helpful = GetHelpfulBuildings(pkCity, true, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CONSTRUCT");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulDistricts(pkCity, true, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_ZONE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulImprovements(pkCity);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_BUILD");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulTechs(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_RESEARCH");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulCivics(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CULTUREVATE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    return advice;
}

// Linux XP2 RVA 0x284b810
std::string Advisor::GetHelpfulImprovements(const GameCore::City::Instance* pkCity) {
    std::string helpful("");
    int iCount = 0;
    const auto& improvements = Definitions::GetImprovementDefinitions();
    for (auto it = improvements.begin(); it != improvements.end(); ++it) {
        if (Map::Improvement::Builder::CanBuildImprovement(
                static_cast<ImprovementTypes>((*it)->GetCollectionIndex()), pkCity->GetOwner(), static_cast<UnitTypes>(-1),
                false) &&
            (*it)->GetHousing() > 0) {
            if (iCount > 0) {
                helpful.append(", ");
            }
            Localization::String name = Localization::Lookup((*it)->GetName());
            helpful.append(name.toUTF8());
            ++iCount;
        }
    }
    return helpful;
}

// Linux XP2 RVA 0x284b960
std::string Advisor::GetLoyaltyAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_LOYALTY_INTRO").toUTF8());
    const auto* pGame = Context::Globals::GetGame();
    if (!pkCity || !pGame || pkCity->GetOwner() == static_cast<PlayerTypes>(-1)) {
        return advice;
    }
    const auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
    if (pkCity->GetCulturalIdentity().GetIdentityPerTurnFromOccupation() != 0 &&
        pkCity->GetCulturalIdentity().GetIdentityPerTurnFromMartialLaw() == 0) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_MARTIAL_LAW").toUTF8());
    }
    if (!Player::Governors::Get(player).GetAssignedGovernor(pkCity)) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_GOVERNOR").toUTF8());
    }
    if (Game::Eras::Get().HasDarkAge(pkCity->GetOwner())) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_DARK_AGE").toUTF8());
    } else if (!Game::Eras::Get().HasGoldenAge(pkCity->GetOwner())) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_GOLDEN_AGE").toUTF8());
    }
    const HappinessTypes eHappiness = pkCity->GetGrowth().GetHappiness();
    const auto* pHappiness = Definitions::GetHappinessDefinitions().Find(static_cast<uint>(eHappiness));
    if (pHappiness && pHappiness->GetMaximumAmenityScore().IsValid()) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CITY_HAPPINESS").toUTF8());
    }
    if (pkCity->GetCulturalIdentity().GetIdentityPerTurnFromStarvation() != 0) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CITY_STARVATION").toUTF8());
    }
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CITY_PLACEMENT").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_BREAD_AND_CIRCUSES").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_RELIGIOUS_FOLLOWERS").toUTF8());
    const AllianceTypes eCultural = GameCore::Types::GetIndex(static_cast<AllianceTypes>(0x40c39831u));
    const auto& diplomacy = player.GetDiplomacy();
    if (diplomacy.GetPlayerWithAllianceType(eCultural) == static_cast<PlayerTypes>(-1)) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CULTURAL_ALLIANCE").toUTF8());
    }
    return advice;
}

// Linux XP2 RVA 0x284bdb0
std::string Advisor::GetPowerAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_POWER_INTRO").toUTF8());
    const auto* pGame = Context::Globals::GetGame();
    if (!pkCity || !pGame || pkCity->GetOwner() == static_cast<PlayerTypes>(-1)) {
        return advice;
    }
    const auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
    (void)player;
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_POWER_PLANTS").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_HYDROELECTRIC_DAM").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_RENEWABLE_ENERGY").toUTF8());
    return advice;
}

// Linux XP2 RVA 0x284ad20
std::string Advisor::GetHelpfulBuildings(const GameCore::City::Instance* pkCity, bool bHousing, bool bAmenities) {
    std::string helpful("");
    int iCount = 0;
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(); it != buildings.end(); ++it) {
        if (!pkCity->GetBuildings().HasBuilding(static_cast<BuildingTypes>((*it)->GetCollectionIndex())) &&
            pkCity->GetBuildQueue().CanConstruct(static_cast<BuildingTypes>((*it)->GetCollectionIndex()), true, PlotCoord(),
                                                  nullptr, false, false, false, false, false)) {
            if ((bHousing && (*it)->GetHousing() > 0) || (bAmenities && (*it)->GetEntertainment() > 0)) {
            if (iCount > 0) {
                helpful.append(", ");
            }
            Localization::String name = Localization::Lookup((*it)->GetName());
            helpful.append(name.toUTF8());
            ++iCount;
            }
        }
    }
    return helpful;
}

// Linux XP2 RVA 0x284af30
std::string Advisor::GetHelpfulDistricts(const GameCore::City::Instance* pkCity, bool bHousing, bool bAmenities) {
    std::string helpful("");
    int iCount = 0;
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (auto it = districts.begin(); it != districts.end(); ++it) {
        if (!pkCity->GetDistricts().HasDistrict(static_cast<DistrictTypes>((*it)->GetCollectionIndex()), true, false) &&
            pkCity->GetBuildQueue().CanZone(static_cast<DistrictTypes>((*it)->GetCollectionIndex()), true, PlotCoord(), nullptr)) {
            if ((bHousing && (*it)->GetHousing() > 0) || (bAmenities && (*it)->GetEntertainment() > 0)) {
            if (iCount > 0) {
                helpful.append(", ");
            }
            Localization::String name = Localization::Lookup((*it)->GetName());
            helpful.append(name.toUTF8());
            ++iCount;
            }
        }
    }
    return helpful;
}

// Linux XP2 RVA 0x284b110
std::string Advisor::GetHelpfulTechs(const GameCore::City::Instance*, bool, bool) {
    return "";
}

// Linux XP2 RVA 0x284b150
std::string Advisor::GetHelpfulCivics(const GameCore::City::Instance*, bool, bool) {
    return "";
}

} // namespace GameCore::City
