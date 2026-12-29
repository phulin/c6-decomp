#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/Moment.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.inl"

namespace Serialization {

static const int CurrentVersion = 8;

// Linux XP2 RVA 0x29df6f0
OStream& operator<<(OStream& stream, const GameCore::Game::History::Moment& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_eTypeHash);
    stream << value.m_iTurn;
    stream << value.m_kActionPlot;
    stream << value.m_eActingPlayerID;
    stream << value.m_iID;
    stream << value.m_bHasEverBeenCommemorated;
    stream << value.m_eGameEra;
    stream << value.m_vExtraData;
    stream << value.m_kCityName;
    stream << value.m_kUnitCitizenName;
    stream << value.m_kOtherCityName;
    stream << value.m_iEraScore;
    return stream;
}

// Linux XP2 RVA 0x29df7b0
IStream& operator>>(IStream& stream, GameCore::Game::History::Moment& value) {
    int iVersion;
    stream >> iVersion;
    GameCore::EraTypes eOldActingPlayerEra = static_cast<GameCore::EraTypes>(-1);
    GameCore::PlayerTypes eOldTargetPlayer = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::EraTypes eOldTargetPlayerEra = static_cast<GameCore::EraTypes>(-1);
    EnumFromStream(stream, value.m_eTypeHash);
    stream >> value.m_iTurn;
    stream >> value.m_kActionPlot;
    stream >> value.m_eActingPlayerID;

    if (iVersion <= 3) {
        stream >> eOldActingPlayerEra;
        stream >> eOldTargetPlayer;
        stream >> eOldTargetPlayerEra;
    }

    ReadVersioned(stream, value.m_iID, iVersion, 2, -1);
    ReadVersioned(stream, value.m_bHasEverBeenCommemorated, iVersion, 5, false);
    ReadVersioned(stream, value.m_eGameEra, iVersion, 3,
                  static_cast<GameCore::EraTypes>(-1));
    ReadVersioned(stream, value.m_vExtraData, iVersion, 4, value.m_vExtraData);
    ReadVersioned(stream, value.m_kCityName, iVersion, 6, value.m_kCityName);
    ReadVersioned(stream, value.m_kUnitCitizenName, iVersion, 6,
                  value.m_kUnitCitizenName);
    ReadVersioned(stream, value.m_kOtherCityName, iVersion, 7,
                  value.m_kOtherCityName);
    ReadVersioned(stream, value.m_iEraScore, iVersion, 8, 0);

    if (eOldActingPlayerEra != static_cast<GameCore::EraTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                           static_cast<int>(eOldActingPlayerEra));
    if (eOldTargetPlayer != static_cast<GameCore::PlayerTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                           static_cast<int>(eOldTargetPlayer));
    if (eOldTargetPlayerEra != static_cast<GameCore::EraTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                           static_cast<int>(eOldTargetPlayerEra));

    if (iVersion <= 7) {
        const GameCore::Definition::Moment* const pkMomentInfo =
            GameCore::Definitions::GetMomentDefinitions().Find(
                static_cast<unsigned int>(value.m_eTypeHash));
        if (pkMomentInfo && pkMomentInfo->GetEraScore().IsValid())
            value.m_iEraScore = pkMomentInfo->GetEraScore().Get();
    }
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CivicCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DiplomaticVPChanged.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/EmergencyEndedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GameEraChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TechCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionBidSuccessful.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "EASTL/algorithm.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29dfa60
Moment::Moment()
    : m_eTypeHash(static_cast<GameCore::MomentTypes>(-1)),
      m_eActingPlayerID(static_cast<GameCore::PlayerTypes>(-1)),
      m_kActionPlot(), m_iTurn(-1), m_eGameEra(EraTypes::NO_ERA), m_iID(-1),
      m_iEraScore(0),
      m_bHasEverBeenCommemorated(false) {}

// Linux XP2 RVA 0x29dfb00
Moment::Moment(MomentTypes eTypeHash, PlayerTypes eActingPlayerID, PlotCoord kActionPlot)
    : m_eTypeHash(eTypeHash), m_eActingPlayerID(eActingPlayerID), m_kActionPlot(kActionPlot),
      m_iTurn(-1), m_eGameEra(EraTypes::NO_ERA), m_iID(-1), m_iEraScore(0),
      m_bHasEverBeenCommemorated(false) {}

// Linux XP2 RVA 0x29dfd30
void Moment::SetGameData(const GameCore::Game::Instance * pkGame) {
    if (!pkGame) return;
    m_iTurn = pkGame->GetCurrentGameTurn();
    m_eGameEra = Eras::Get().GetCurrentEra();
}

// Linux XP2 RVA 0x29dfd60
void Moment::SetID(int iID) {
    m_iID = iID;
}

// Linux XP2 RVA 0x29dfd90
int Moment::GetExtraData(GameCore::MomentDataTypes eDataType) const {
    const auto it = eastl::find_if(m_vExtraData.begin(), m_vExtraData.end(),
        [eDataType](const eastl::pair<GameCore::MomentDataTypes, int>& item) {
            return item.first == eDataType;
        });
    if (it && it != m_vExtraData.end()) return it->second;
    return -1;
}

// Linux XP2 RVA 0x29dfa10
void Moment::SetExtraData(GameCore::MomentDataTypes eDataType, int iData) {
    if (eDataType != static_cast<MomentDataTypes>(-1) && GetExtraData(eDataType) == -1)
        m_vExtraData.push_back(eastl::make_pair(eDataType, iData));
}

// Linux XP2 RVA 0x29dfe40
void Moment::SetCityName(const GameCore::LocalizationString & kData) {
    m_kCityName = kData;
}

// Linux XP2 RVA 0x29dfe50
void Moment::SetOtherCityName(const GameCore::LocalizationString & kData) {
    m_kOtherCityName = kData;
}

// Linux XP2 RVA 0x29dfe60
void Moment::SetUnitCitizenName(const GameCore::Unit::Experience::NameString & kData) {
    m_kUnitCitizenName = kData;
}

// Linux XP2 RVA 0x29dfe70
Localization::String Moment::GenerateInstanceDescription() const {
    const auto* const pkMomentInfo = Definitions::GetMomentDefinitions().Find(static_cast<uint>(GetType()));
    if (!pkMomentInfo) return Localization::String("");
    if (!pkMomentInfo->GetInstanceDescription()) return Localization::Lookup(pkMomentInfo->GetDescription());

    auto kDescription = Localization::Lookup(pkMomentInfo->GetInstanceDescription());
    const auto* const pkActingPlayer = Player::Manager::GetInstance().GetValidPlayer(GetActingPlayerID());
    if (pkActingPlayer) {
        kDescription << pkActingPlayer->GetName();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "ActingPlayerLeaderName");
        const auto& kActingPlayerConfig = pkActingPlayer->GetConfiguration();
        kDescription << kActingPlayerConfig.GetCivilizationShortDescription();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "ActingPlayerCivName");
    }
    if (m_kCityName.Compare("") != 0) {
        kDescription << m_kCityName.c_str();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "CityName");
    }
    if (m_kOtherCityName.Compare("") != 0) {
        kDescription << m_kOtherCityName.c_str();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "OtherCityName");
    }
    if (m_kUnitCitizenName.Compare("") != 0) {
        kDescription << m_kUnitCitizenName.c_str();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "UnitCitizenName");
    }

    for (const auto kExtraDataPair : m_vExtraData) {
        if (kExtraDataPair.second == -1) continue;
        switch (kExtraDataPair.first) {
        case MomentDataTypes::MOMENT_DATA_BELIEF: {
            if (const auto* pkInfo = Definitions::GetBeliefDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "BeliefType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_BUILDING: {
            if (const auto* pkInfo = Definitions::GetBuildingDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "BuildingType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER: {
            if (const auto* pkPlayer = Player::Manager::GetInstance().GetValidPlayer(
                    static_cast<PlayerTypes>(kExtraDataPair.second))) {
                kDescription << pkPlayer->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "CityStatePlayerLeaderName");
                const auto& kPlayerConfig = pkPlayer->GetConfiguration();
                kDescription << kPlayerConfig.GetCivilizationShortDescription();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "CityStatePlayerCivName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_CIVIC: {
            if (const auto* pkInfo = Definitions::GetCivicDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "CivicType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_CONTINENT: {
            if (const auto* pkInfo = Definitions::GetContinentDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetDescription();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ContinentName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_DISTRICT: {
            if (const auto* pkInfo = Definitions::GetDistrictDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "DistrictType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_EMERGENCY: {
            if (const auto* pkInfo = Definitions::GetEmergencyAllianceDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "EmergencyType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_FEATURE: {
            if (const auto* pkInfo = Definitions::GetFeatureDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "FeatureType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GOVERNMENT: {
            if (const auto* pkInfo = Definitions::GetGovernmentDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GovernmentType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GOVERNOR: {
            if (const auto* pkInfo = Definitions::GetGovernorDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GovernorName");
                kDescription << pkInfo->GetShortTitle();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GovernorShortTitle");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL: {
            if (const auto* pkInfo = Definitions::GetGreatPersonIndividualDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GreatPersonIndividualName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GREAT_WORK: {
            if (const auto* pkInfo = Definitions::GetGreatWorkDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GreatWorkName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_IMPROVEMENT: {
            if (const auto* pkInfo = Definitions::GetImprovementDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ImprovementType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_NAMED_RIVER: {
            if (const auto* pkInfo = Definitions::GetNamedRiverDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "RiverName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_NAMED_VOLCANO: {
            if (const auto* pkInfo = Definitions::GetNamedVolcanoDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "VolcanoName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_OLD_RELIGION: {
            if (Context::Globals::GetGame()) {
                if (const auto* pkReligion = Religion::Get().GetReligion(
                        static_cast<ReligionTypes>(kExtraDataPair.second))) {
                    kDescription << pkReligion->GetName().c_str();
                    kDescription.NameArgument(kDescription.GetArgumentCount(), "OldReligionName");
                }
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_PLAYER_ERA: {
            if (const auto* pkInfo = Definitions::GetEraDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "PlayerEraType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_PROJECT: {
            if (const auto* pkInfo = Definitions::GetProjectDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetShortName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ProjectShortName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RANDOM_EVENT: {
            if (const auto* pkInfo = Definitions::GetRandomEventDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ClimateChangeName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RELIGION: {
            if (Context::Globals::GetGame()) {
                if (const auto* pkReligion = Religion::Get().GetReligion(
                        static_cast<ReligionTypes>(kExtraDataPair.second))) {
                    kDescription << pkReligion->GetName().c_str();
                    kDescription.NameArgument(kDescription.GetArgumentCount(), "ReligionName");
                }
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RESOLUTION: {
            if (const auto* pkInfo = Definitions::GetResolutionDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ResolutionType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RESOURCE: {
            if (const auto* pkInfo = Definitions::GetResourceDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ResourceType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_TARGET_PLAYER: {
            if (const auto* pkPlayer = Player::Manager::GetInstance().GetValidPlayer(
                    static_cast<PlayerTypes>(kExtraDataPair.second))) {
                kDescription << pkPlayer->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TargetPlayerLeaderName");
                const auto& kPlayerConfig = pkPlayer->GetConfiguration();
                kDescription << kPlayerConfig.GetCivilizationShortDescription();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TargetPlayerCivName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA: {
            if (const auto* pkInfo = Definitions::GetEraDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TargetPlayerEraType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_TECHNOLOGY: {
            if (const auto* pkInfo = Definitions::GetTechnologyDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TechnologyType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_UNIT: {
            if (const auto* pkInfo = Definitions::GetUnitDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "UnitType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_WAR: {
            const auto eWar = static_cast<WarTypes>(Types::GetHash(static_cast<WarTypes>(kExtraDataPair.second)));
            Localization::String kWarName;
            switch (eWar) {
            case WarTypes::SURPRISE_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_SURPRISE_WAR");
                break;
            case WarTypes::FORMAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_FORMAL_WAR");
                break;
            case WarTypes::HOLY_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_HOLY_WAR");
                break;
            case WarTypes::RECONQUEST_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_RECONQUEST_WAR");
                break;
            case WarTypes::LIBERATION_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_LIBERATION_WAR");
                break;
            case WarTypes::DEFENSIVE_PACT:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_DEFENSIVE_PACT");
                break;
            case WarTypes::JOINT_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_JOINT_WAR");
                break;
            case WarTypes::SUZERAIN_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_SUZERAIN_WAR");
                break;
            case WarTypes::PROTECTORATE_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_PROTECTORATE_WAR");
                break;
            case WarTypes::COLONIAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_COLONIAL_WAR");
                break;
            case WarTypes::TERRITORIAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_TERRITORIAL_WAR");
                break;
            case WarTypes::GOLDEN_AGE_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_GOLDEN_AGE_WAR");
                break;
            case WarTypes::EMERGENCY_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_EMERGENCY_WAR");
                break;
            case WarTypes::WAR_OF_RETRIBUTION:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_WAR_OF_RETRIBUTION");
                break;
            case WarTypes::IDEOLOGICAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_IDEOLOGICAL_WAR");
                break;
            default:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_SURPRISE_WAR");
                break;
            }
            kDescription << kWarName;
            kDescription.NameArgument(kDescription.GetArgumentCount(), "WarType");
            break;
        }
        case MomentDataTypes::MOMENT_DATA_HERO_CLASS: {
            if (const auto* pkInfo = Definitions::GetHeroClassDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "HeroClassName");
            }
            break;
        }
        default:
            break;
        }
    }

    if (!kDescription.Compose(1))
        kDescription = Localization::Lookup(pkMomentInfo->GetDescription());
    return kDescription;
}

} // namespace GameCore::Game::History

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29dfba0
AutoVariableString Moment::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTypeHash = %i, m_eActingPlayerID = %i, m_kActionPlot.x = %i, m_kActionPlot.y = %i, m_iTurn = %i, m_eGameEra = %i, m_iID = %i, m_iEraScore = %i, m_bHasEverBeenCommemorated = %d, m_kCityName = %s, m_kOtherCityName = %s, m_kUnitCitizenName = %s, ",
        m_eTypeHash, m_eActingPlayerID, m_kActionPlot.x, m_kActionPlot.y, m_iTurn, m_eGameEra,
        m_iID, m_iEraScore, m_bHasEverBeenCommemorated, m_kCityName.c_str(),
        m_kOtherCityName.c_str(), m_kUnitCitizenName.c_str());
    text.append("m_vExtraData={");
    for (auto it = m_vExtraData.begin(); it != m_vExtraData.end(); ++it) {
        if (it != m_vExtraData.begin()) text.append(",");
        text.append_sprintf("(%d,%d)", it->first, it->second);
    }
    text.append("}");
    return text;
}

} // namespace GameCore::Game::History

// Linux XP2 RVA 0x29e10c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::History::Moment & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

using StringAllocator = Platform::StaticHeapAllocator<5, 0>;
template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::ASCII>&);
template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::UTF8>&);
template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::ASCII>&);
template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::UTF8>&);

} // namespace Serialization

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29dfd70
void Moment::SetEraScore(int iEraScore) {
    m_iEraScore = iEraScore;
}

} // namespace GameCore::Game::History

// Linux XP2 RVA 0x29dfd80
void GameCore::Game::History::Moment::SetHasEverBeenCommemorated(bool bEverCommemorated) {
    this->m_bHasEverBeenCommemorated = bEverCommemorated;
}
