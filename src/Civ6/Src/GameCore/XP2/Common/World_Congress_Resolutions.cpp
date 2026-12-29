#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/GameCore/Congress/ResolutionTargets.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVectorAccess.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Reconstruction/src/Types/StaticArrayIterators.inl"
#include <algorithm>
#include <cstring>
#include "Reconstruction/src/GameCore/Congress/TargetStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionPlayerTarget.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include <string>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionReligionTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionUnitPromotionTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionDistrictTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionPolicyTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionGovernmentTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionProjectTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionGreatWorkObjectTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionGreatPersonClassTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionMinorCivBonusTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionGovernorTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionYieldTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionBuildingTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionFeatureTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionUnitOperationTarget.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDiscussionDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionTarget.auto.inl"

namespace Serialization {

static const int CongressResolutionCurrentVersion = 7;

// Linux XP2 RVA 0x2c55a20
OStream& operator<<(OStream& stream, const GameCore::Congress::Resolution& value) {
    stream << CongressResolutionCurrentVersion;
    stream << value.iPlayerVotes;
    stream << value.eResolution;
    const unsigned hash = value.eResolution == static_cast<GameCore::ResolutionTypes>(-1)
        ? ~0u
        : GameCore::Definitions::GetResolutionDefinitions()
              .At(static_cast<unsigned>(value.eResolution))->GetTargetKindHash();
    stream << hash;
    stream << value.eWinningPlayer;
    stream << value.iSelectedOption;
    if (value.m_target) stream << *value.m_target;
    return stream;
}

// Linux XP2 RVA 0x2c55b00
IStream& operator>>(IStream& stream, GameCore::Congress::Resolution& value) {
    int iVersion;
    stream >> iVersion;
    if (iVersion <= 3) {
        int dummy;
        stream >> dummy;
    }
    if (iVersion <= 2) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> dummyVar;
        stream >> dummyVar;
    }

    ReadVersioned(stream, value.iPlayerVotes, iVersion, 3, value.iPlayerVotes);
    stream >> value.eResolution;
    unsigned targetHash;
    ReadVersioned(stream, targetHash, iVersion, 7, ~0u);
    if ((iVersion & ~1) == 2) {
        int dummy;
        stream >> dummy;
    }
    ReadVersioned(stream, value.eWinningPlayer, iVersion, 1,
                  static_cast<GameCore::PlayerTypes>(-1));
    if (iVersion <= 5) {
        int dummy;
        ReadVersioned(stream, dummy, iVersion, 1, 0);
    }
    ReadVersioned(stream, value.iSelectedOption, iVersion, 6,
                  value.iSelectedOption);
    value.InitializeTarget(targetHash);
    if (value.m_target && iVersion >= 5) stream >> *value.m_target;
    return stream;
}

} // namespace Serialization

#ifdef C6_NATIVE_SCRIPTS
#include "Host/Scripting/WorldCongress.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/src/GameCore/Utilities/WeightedVectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Reconstruction/auto/Data/TypedVariantVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/auto/Data/TypedVariantMap.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.auto.inl"
#endif

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c566d0
void Resolution::Copy(const GameCore::Congress::Resolution & other) {
    eResolution = other.eResolution;
    const auto* selectedOptions = &other.iSelectedOption;
    auto* selectedOptionCopy = &iSelectedOption;
    std::memcpy(selectedOptionCopy, selectedOptions, sizeof(iSelectedOption));
    const auto* playerVotes = &other.iPlayerVotes;
    auto* playerVoteCopy = &iPlayerVotes;
    std::memcpy(playerVoteCopy, playerVotes, sizeof(iPlayerVotes));
    eWinningPlayer = other.eWinningPlayer;
    m_target = other.m_target;
}

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

// Linux XP2 RVA 0x2c56520
Resolution::Resolution() {
    eResolution = ResolutionTypes::NO_RESOLUTION;
    for (int& option : iSelectedOption) option = -1;
    for (int& votes : iPlayerVotes) votes = 0;
    eWinningPlayer = PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2c565d0
Resolution::Resolution(ResolutionTypes resolution) {
    eResolution = resolution;
    for (int& option : iSelectedOption) option = -1;
    for (int& votes : iPlayerVotes) votes = 0;
    eWinningPlayer = PlayerTypes::NO_PLAYER;
    InitializeTarget(resolution == ResolutionTypes::NO_RESOLUTION ? UINT32_MAX
        : Definitions::GetResolutionDefinitions().At(static_cast<uint>(resolution))->GetTargetKindHash());
}

// Linux XP2 RVA 0x2c55c90
void Resolution::InitializeTarget(uint hash) {
    if (hash == UINT32_MAX) {
        if (eResolution == ResolutionTypes::NO_RESOLUTION) return;
        hash = Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetTargetKindHash();
    }
    const char* const source = C6_SRC_XP2_COMMON("World_Congress_Resolutions.cpp");
    switch (hash) {
    case 0x971e421c: m_target.reset(new (Platform::GetMemBlockType(), source, 0xb5, 51, 0) ResolutionPlayerTarget()); break;
    case 0x2999974a: m_target.reset(new (Platform::GetMemBlockType(), source, 0xb8, 51, 0) ResolutionReligionTarget()); break;
    case 0x855d97a5: m_target.reset(new (Platform::GetMemBlockType(), source, 0xbb, 51, 0) ResolutionResourceTarget()); break;
    case 0x3fb57bdb: m_target.reset(new (Platform::GetMemBlockType(), source, 0xbe, 51, 0) ResolutionUnitPromotionTarget()); break;
    case 0x080d3734: m_target.reset(new (Platform::GetMemBlockType(), source, 0xc1, 51, 0) ResolutionDistrictTarget()); break;
    case 0xff7a3d6f: m_target.reset(new (Platform::GetMemBlockType(), source, 0xc4, 51, 0) ResolutionPolicyTarget()); break;
    case 0x5f149060: m_target.reset(new (Platform::GetMemBlockType(), source, 0xc7, 51, 0) ResolutionGovernmentTarget()); break;
    case 0xef09d10b: m_target.reset(new (Platform::GetMemBlockType(), source, 0xca, 51, 0) ResolutionProjectTarget()); break;
    case 0x9ecbb9d8: m_target.reset(new (Platform::GetMemBlockType(), source, 0xcd, 51, 0) ResolutionGreatWorkObjectTarget()); break;
    case 0xa0ac91ec: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd0, 51, 0) ResolutionGreatPersonClassTarget()); break;
    case 0x12739664: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd3, 51, 0) ResolutionMinorCivBonusTarget()); break;
    case 0xa886d6d0: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd6, 51, 0) ResolutionGovernorTarget()); break;
    case 0xb1ee7844: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd9, 51, 0) ResolutionYieldTarget()); break;
    case 0xd8a30267: m_target.reset(new (Platform::GetMemBlockType(), source, 0xdc, 51, 0) ResolutionBuildingTarget()); break;
    case 0xdf6d7483: m_target.reset(new (Platform::GetMemBlockType(), source, 0xdf, 51, 0) ResolutionFeatureTarget()); break;
    case 0x9bccf485: m_target.reset(new (Platform::GetMemBlockType(), source, 0xe2, 51, 0) ResolutionUnitOperationTarget()); break;
    }
}
// Linux XP2 RVA 0x2c58360
void Resolution::Reset(bool forBidding) {
    std::fill(iPlayerVotes.begin(), iPlayerVotes.end(), -static_cast<int>(forBidding));
}

// Linux XP2 RVA 0x2c56cf0
int Resolution::GetPlayerVotes(PlayerTypes voter) const {
    return static_cast<uint>(voter) <= 63 ? iPlayerVotes[static_cast<int>(voter)] : 0;
}

// Linux XP2 RVA 0x2c56d10
bool Resolution::SetPlayerVotes(PlayerTypes voter, int votes) {
    if (static_cast<uint>(voter) >= 64) return false;
    iPlayerVotes[static_cast<int>(voter)] = votes < 0 ? 0 : votes;
    return true;
}

// Linux XP2 RVA 0x2c583c0
bool Resolution::DidPlayerChooseWinningTarget(PlayerTypes player) const {
    if (m_target && static_cast<uint>(player) <= 63) {
        ::Types::StaticArray<uint, 64> hashes;
        m_target->GetChosenTargetIndices(hashes);
        if (m_target->GetFinalTargetIndex() == hashes[static_cast<int>(player)]) return true;
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2c58340
bool Resolution::IsVotingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1);
}

// Linux XP2 RVA 0x2c58440
void Resolution::GetResolutionTargetsForUI(PlayerTypes player, TargetVector<String::Basic>& output) const {
    if (static_cast<uint>(player) < 64 && m_target)
        m_target->GetPossibleResolutionTargetStringsForUI(player, output);
}

// Linux XP2 RVA 0x204bb00
template void Resolution::GetResolutionTargets<DistrictTypes>(PlayerTypes, TargetVector<DistrictTypes>&) const;

// Linux XP2 RVA 0x204c170
template void Resolution::GetResolutionTargets<FeatureTypes>(PlayerTypes, TargetVector<FeatureTypes>&) const;

// Linux XP2 RVA 0x204c660
template void Resolution::GetResolutionTargets<GovernmentTypes>(PlayerTypes, TargetVector<GovernmentTypes>&) const;

// Linux XP2 RVA 0x204c9b0
template void Resolution::GetResolutionTargets<GreatPersonClassTypes>(PlayerTypes, TargetVector<GreatPersonClassTypes>&) const;

// Linux XP2 RVA 0x204cf70
template void Resolution::GetResolutionTargets<GreatWorkObjectTypes>(PlayerTypes, TargetVector<GreatWorkObjectTypes>&) const;

// Linux XP2 RVA 0x204d530
template void Resolution::GetResolutionTargets<MinorCivBonusTypes>(PlayerTypes, TargetVector<MinorCivBonusTypes>&) const;

// Linux XP2 RVA 0x204da20
template void Resolution::GetResolutionTargets<PlayerTypes>(PlayerTypes, TargetVector<PlayerTypes>&) const;

// Linux XP2 RVA 0x204df70
template void Resolution::GetResolutionTargets<PolicyTypes>(PlayerTypes, TargetVector<PolicyTypes>&) const;

// Linux XP2 RVA 0x204e2c0
template void Resolution::GetResolutionTargets<ProjectTypes>(PlayerTypes, TargetVector<ProjectTypes>&) const;

// Linux XP2 RVA 0x204e880
template void Resolution::GetResolutionTargets<ReligionTypes>(PlayerTypes, TargetVector<ReligionTypes>&) const;

// Linux XP2 RVA 0x204ee40
template void Resolution::GetResolutionTargets<ResourceTypes>(PlayerTypes, TargetVector<ResourceTypes>&) const;

// Linux XP2 RVA 0x204f400
template void Resolution::GetResolutionTargets<YieldTypes>(PlayerTypes, TargetVector<YieldTypes>&) const;

// Linux XP2 RVA 0x204f9b0
template void Resolution::GetResolutionTargets<UnitPromotionClassTypes>(PlayerTypes, TargetVector<UnitPromotionClassTypes>&) const;

// Linux XP2 RVA 0x204ffe0
template void Resolution::GetResolutionTargets<BuildingTypes>(PlayerTypes, TargetVector<BuildingTypes>&) const;

// Linux XP2 RVA 0x2050560
template void Resolution::GetResolutionTargets<GovernorTypes>(PlayerTypes, TargetVector<GovernorTypes>&) const;

// Linux XP2 RVA 0x2050c90
template void Resolution::GetResolutionTargets<UnitOperationTypes>(PlayerTypes, TargetVector<UnitOperationTypes>&) const;

// Linux XP2 RVA 0x204be50
template void Resolution::SubmitTargetAndOption<DistrictTypes>(PlayerTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x204c430
template void Resolution::SubmitTargetAndOption<FeatureTypes>(PlayerTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x204c6b0
template void Resolution::SubmitTargetAndOption<GovernmentTypes>(PlayerTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x204cc70
template void Resolution::SubmitTargetAndOption<GreatPersonClassTypes>(PlayerTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x204d230
template void Resolution::SubmitTargetAndOption<GreatWorkObjectTypes>(PlayerTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x204d7f0
template void Resolution::SubmitTargetAndOption<MinorCivBonusTypes>(PlayerTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x204dd40
template void Resolution::SubmitTargetAndOption<PlayerTypes>(PlayerTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x204dfc0
template void Resolution::SubmitTargetAndOption<PolicyTypes>(PlayerTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x204e580
template void Resolution::SubmitTargetAndOption<ProjectTypes>(PlayerTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x204eb40
template void Resolution::SubmitTargetAndOption<ReligionTypes>(PlayerTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x204f100
template void Resolution::SubmitTargetAndOption<ResourceTypes>(PlayerTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x204f6c0
template void Resolution::SubmitTargetAndOption<YieldTypes>(PlayerTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x204fc70
template void Resolution::SubmitTargetAndOption<UnitPromotionClassTypes>(PlayerTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x2050260
template void Resolution::SubmitTargetAndOption<BuildingTypes>(PlayerTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x2050820
template void Resolution::SubmitTargetAndOption<GovernorTypes>(PlayerTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x2050f50
template void Resolution::SubmitTargetAndOption<UnitOperationTypes>(PlayerTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2c58420
template void Resolution::GetResolutionTargets<String::Basic>(PlayerTypes, TargetVector<String::Basic>&) const;

// Linux XP2 RVA 0x2c56970
void Resolution::FindResolutionOptions() {
    if (m_target) m_target->FindResolutionOptions();

    const GameCore::Definition::Resolution* const& resDef =
        Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution));
    if (!resDef->GetValidationLua()) return;

    for (const PlayerTypes& aliveId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        Data::TypedVariantMap map;
        unsigned int key = map.GetManager()->RegisterKey("ResolutionOptions");
        Data::TypedVariant kVariant;
        Data::TypedVariantVector* values = map.GetManager()->CreateVariantVector(kVariant);
        map.SetVariant(key, std::move(kVariant));
        values->BeginChanges();

        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> targetHashes;
        m_target->GetPossibleResolutionTargetHashesFor(aliveId, targetHashes);
        for (const unsigned int& hash : targetHashes) values->AddVariant(hash);
        values->EndChanges();

#ifdef C6_NATIVE_SCRIPTS
        // The C++ WorldCongress.lua in place of CallProcessor. As there, a
        // handler that leaves the options unchanged still stores them.
        auto* script = Host::Scripting::WorldCongress::Get();
        const char* szLua = resDef->GetValidationLua();
        if (script && Host::Scripting::WorldCongress::Script::Handles(szLua)) {
            const Host::Scripting::WorldCongress::Hashes input(targetHashes.begin(), targetHashes.end());
            const auto result = script->Call(szLua, static_cast<int>(aliveId), input);
            targetHashes.clear();
            for (unsigned int hash : result ? *result : input) targetHashes.push_back(hash);
            m_target->SetPossibleResolutionTargetsByHashFor(aliveId, targetHashes);
        }
#else
        GameCore::Interfaces::IScriptSystem1* scriptSystem = Context::Globals::GetScriptSystem();
        GameCore::Lua::Args::Handle args;
        const char* szResolutionType = resDef->GetResolutionType();
        args->Push(szResolutionType, std::strlen(szResolutionType));
        args->Push(static_cast<int>(aliveId));
        const char* szLua = resDef->GetValidationLua();
        if (GameCore::Lua::Utility::CallProcessor(scriptSystem, szLua, args.get(), map)) {
            targetHashes.clear();
            const Data::TypedVariant* pValuesVariant = map.FindVariant(key);
            if (pValuesVariant) {
                const Data::TypedVariantMap* pValuesVector = *pValuesVariant;
                if (pValuesVector) {
                    for (const auto& value : *pValuesVector) {
                        targetHashes.push_back(value.second);
                    }
                }
            }
            m_target->SetPossibleResolutionTargetsByHashFor(aliveId, targetHashes);
        }
#endif
    }
}

// Linux XP2 RVA 0x2c56d90
PlayerTypes Resolution::CalculateWinningPlayer() {
    eWinningPlayer = PlayerTypes::NO_PLAYER;

    for (PlayerTypes ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (iPlayerVotes[static_cast<size_t>(ePlayer)] != 0) continue;
        iPlayerVotes[static_cast<size_t>(ePlayer)] = 1;
        iSelectedOption[static_cast<size_t>(ePlayer)] = 1;
        m_target->SetPlayerChoiceToDefault(ePlayer);
    }

    TargetVector<PlayerTypes> option1Players;
    TargetVector<PlayerTypes> option2Players;
    int twoOptions[2] = {0, 0};
    int fi = 0;
    for (int iChoice : iSelectedOption) {
        if (iChoice == 1 || iChoice == 2) {
            twoOptions[iChoice - 1] += iPlayerVotes[static_cast<size_t>(fi)];
            if (iChoice == 1) option1Players.push_back(static_cast<PlayerTypes>(fi));
            else option2Players.push_back(static_cast<PlayerTypes>(fi));
        }
        ++fi;
    }

    ::Types::StaticArray<uint, 64> targetIndices;
    int iCollectionSize;
    iCollectionSize = m_target->GetChosenTargetIndices(targetIndices);
    TargetVector<int> vCollectionVotesOption1;
    vCollectionVotesOption1.resize(iCollectionSize, 0);
    TargetVector<int> vCollectionVotesOption2;
    vCollectionVotesOption2.resize(iCollectionSize, 0);
    for (PlayerTypes ePlayer : option1Players) {
        vCollectionVotesOption1[targetIndices[static_cast<size_t>(ePlayer)]] +=
            iPlayerVotes[static_cast<size_t>(ePlayer)];
    }
    for (PlayerTypes ePlayer : option2Players) {
        vCollectionVotesOption2[targetIndices[static_cast<size_t>(ePlayer)]] +=
            iPlayerVotes[static_cast<size_t>(ePlayer)];
    }

    int maxVotesOption1 = *std::max_element(vCollectionVotesOption1.begin(), vCollectionVotesOption1.end());
    int maxVotesOption2 = *std::max_element(vCollectionVotesOption2.begin(), vCollectionVotesOption2.end());
    TargetVector<uint> winningTargetsOption1;
    TargetVector<uint> winningTargetsOption2;
    for (uint iTarget = 0; iTarget < vCollectionVotesOption1.size(); ++iTarget) {
        if (vCollectionVotesOption1[iTarget] == maxVotesOption1) winningTargetsOption1.push_back(iTarget);
    }
    for (uint iTarget = 0; iTarget < vCollectionVotesOption2.size(); ++iTarget) {
        if (vCollectionVotesOption2[iTarget] == maxVotesOption2) winningTargetsOption2.push_back(iTarget);
    }

    int trueWinnerOption1 = -1;
    int trueWinnerOption2 = -1;
    if (winningTargetsOption1.size() == 1 && maxVotesOption1 != 0)
        trueWinnerOption1 = static_cast<int>(winningTargetsOption1[0]);
    if (winningTargetsOption2.size() == 1 && maxVotesOption2 != 0)
        trueWinnerOption2 = static_cast<int>(winningTargetsOption2[0]);

    if (maxVotesOption1 != 0 && trueWinnerOption1 == -1) {
        TargetVector<uint> vWinnerTemp;
        TargetVector<TargetVector<PlayerTypes>> votingPlayers;
        votingPlayers.resize(static_cast<size_t>(iCollectionSize));
        for (PlayerTypes ePlayer : option1Players) {
            votingPlayers[targetIndices[static_cast<size_t>(ePlayer)]].push_back(ePlayer);
        }
        TargetVector<int> vPlayerSpentFavor;
        vPlayerSpentFavor.resize(iCollectionSize, 0);
        TargetVector<int> vPlayerTotalFavor;
        vPlayerTotalFavor.resize(iCollectionSize, 0);
        for (uint winningTarget : winningTargetsOption1) {
            for (PlayerTypes ePlayer : votingPlayers[winningTarget]) {
                int iThisPlayerVote = iPlayerVotes[static_cast<size_t>(ePlayer)];
                vPlayerSpentFavor[winningTarget] +=
                    Rules::Economic::Get().GetFavorCostOfVotes(iThisPlayerVote);
                vPlayerTotalFavor[winningTarget] += vPlayerSpentFavor[winningTarget] +
                    Player::Congress::Get(ePlayer).GetDiplomaticFavor();
            }
        }
        TargetVector<float> vPlayerFavorPercentages;
        vPlayerFavorPercentages.resize(iCollectionSize, 0.0f);
        float winningPercent;
        for (uint winningTarget : winningTargetsOption1) {
            if (vPlayerTotalFavor[winningTarget] != 0) {
                winningPercent = static_cast<float>(vPlayerSpentFavor[winningTarget]) /
                    static_cast<float>(vPlayerTotalFavor[winningTarget]);
            } else {
                winningPercent = 0.0f;
            }
            vPlayerFavorPercentages[winningTarget] = winningPercent;
        }
        vWinnerTemp.clear();
        winningPercent = *std::max_element(vPlayerFavorPercentages.begin(), vPlayerFavorPercentages.end());
        for (uint winningTarget : winningTargetsOption1) {
            if (vPlayerFavorPercentages[winningTarget] == winningPercent)
                vWinnerTemp.push_back(winningTarget);
            else
                vPlayerSpentFavor[winningTarget] = 0;
        }
        winningTargetsOption1 = vWinnerTemp;
        if (winningTargetsOption1.size() >= 2) {
            vWinnerTemp.clear();
            int highestFavor = *std::max_element(vPlayerSpentFavor.begin(), vPlayerSpentFavor.end());
            for (uint winningTarget : winningTargetsOption1) {
                if (vPlayerSpentFavor[winningTarget] == highestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption1 = vWinnerTemp;
        }
        if (winningTargetsOption1.size() >= 2) {
            vWinnerTemp.clear();
            TargetVector<int> vSpecialTotalFavor;
            for (uint winningTarget : winningTargetsOption1)
                vSpecialTotalFavor.push_back(vPlayerTotalFavor[winningTarget]);
            int lowestFavor = *std::min_element(vSpecialTotalFavor.begin(), vSpecialTotalFavor.end());
            for (uint winningTarget : winningTargetsOption1) {
                if (vPlayerTotalFavor[winningTarget] == lowestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption1 = vWinnerTemp;
        }
        trueWinnerOption1 = static_cast<int>(winningTargetsOption1[0]);
    }

    if (maxVotesOption2 != 0 && trueWinnerOption2 == -1) {
        TargetVector<uint> vWinnerTemp;
        TargetVector<TargetVector<PlayerTypes>> votingPlayers;
        votingPlayers.resize(static_cast<size_t>(iCollectionSize));
        for (PlayerTypes ePlayer : option1Players) {
            votingPlayers[targetIndices[static_cast<size_t>(ePlayer)]].push_back(ePlayer);
        }
        TargetVector<int> vPlayerSpentFavor;
        vPlayerSpentFavor.resize(iCollectionSize, 0);
        TargetVector<int> vPlayerTotalFavor;
        vPlayerTotalFavor.resize(iCollectionSize, 0);
        for (uint winningTarget : winningTargetsOption2) {
            for (PlayerTypes ePlayer : votingPlayers[winningTarget]) {
                int iThisPlayerVote = iPlayerVotes[static_cast<size_t>(ePlayer)];
                vPlayerSpentFavor[winningTarget] +=
                    Rules::Economic::Get().GetFavorCostOfVotes(iThisPlayerVote);
                vPlayerTotalFavor[winningTarget] += vPlayerSpentFavor[winningTarget] +
                    Player::Congress::Get(ePlayer).GetDiplomaticFavor();
            }
        }
        TargetVector<float> vPlayerFavorPercentages;
        vPlayerFavorPercentages.resize(iCollectionSize, 0.0f);
        float winningPercent;
        for (uint winningTarget : winningTargetsOption2) {
            if (vPlayerTotalFavor[winningTarget] != 0) {
                winningPercent = static_cast<float>(vPlayerSpentFavor[winningTarget]) /
                    static_cast<float>(vPlayerTotalFavor[winningTarget]);
            } else {
                winningPercent = 0.0f;
            }
            vPlayerFavorPercentages[winningTarget] = winningPercent;
        }
        vWinnerTemp.clear();
        winningPercent = *std::max_element(vPlayerFavorPercentages.begin(), vPlayerFavorPercentages.end());
        for (uint winningTarget : winningTargetsOption2) {
            if (vPlayerFavorPercentages[winningTarget] == winningPercent)
                vWinnerTemp.push_back(winningTarget);
            else
                vPlayerSpentFavor[winningTarget] = 0;
        }
        winningTargetsOption2 = vWinnerTemp;
        if (winningTargetsOption2.size() >= 2) {
            vWinnerTemp.clear();
            int highestFavor = *std::max_element(vPlayerSpentFavor.begin(), vPlayerSpentFavor.end());
            for (uint winningTarget : winningTargetsOption2) {
                if (vPlayerSpentFavor[winningTarget] == highestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption2 = vWinnerTemp;
        }
        if (winningTargetsOption2.size() >= 2) {
            vWinnerTemp.clear();
            TargetVector<int> vSpecialTotalFavor;
            for (uint winningTarget : winningTargetsOption2)
                vSpecialTotalFavor.push_back(vPlayerTotalFavor[winningTarget]);
            int lowestFavor = *std::min_element(vSpecialTotalFavor.begin(), vSpecialTotalFavor.end());
            for (uint winningTarget : winningTargetsOption2) {
                if (vPlayerTotalFavor[winningTarget] == lowestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption2 = vWinnerTemp;
        }
        trueWinnerOption2 = static_cast<int>(winningTargetsOption2[0]);
    }

    if (twoOptions[0] == twoOptions[1]) {
        if (maxVotesOption1 > maxVotesOption2) {
            eWinningPlayer = option1Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption1));
        } else if (maxVotesOption2 > maxVotesOption1) {
            eWinningPlayer = option2Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption2));
        } else if (option1Players[0] < option2Players[0]) {
            eWinningPlayer = option1Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption1));
        } else {
            eWinningPlayer = option2Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption2));
        }
    } else if (twoOptions[0] > twoOptions[1]) {
        eWinningPlayer = option1Players[0];
        m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption1));
    } else {
        eWinningPlayer = option2Players[0];
        m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption2));
    }

    GameCore::Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
    if (log && log->IsEnabled()) {
        log->Message("%d, RESOLUTION DECIDED, %s, , %d, %d",
            Game::GetInstance().GetCurrentGameTurn(),
            Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetResolutionType(),
            GetSelectedOption(), m_target->GetFinalTargetIndex());
    }
    return eWinningPlayer;
}

// Linux XP2 RVA 0x2c56780
void Resolution::LogVotes(Interfaces::ILogFile1* log, PlayerTypes player, int votes) {
    if (log && log->IsEnabled())
        log->Message("%d, VOTES, %s, %d, %d", Game::GetInstance().GetCurrentGameTurn(),
                     Definitions::GetResolutionDefinitions().At(uint(eResolution))->GetResolutionType(), player, votes);
}

// Linux XP2 RVA 0x2c568c0
void Resolution::LogOptionsChosen(PlayerTypes player, int option, int target) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xab763662u);
    if (log && log->IsEnabled())
        log->Message("%d, OPTIONS, %s, %d, %d, %d", Game::GetInstance().GetCurrentGameTurn(),
                     Definitions::GetResolutionDefinitions().At(uint(eResolution))->GetResolutionType(), player, option,
                     target);
}

// Linux XP2 RVA 0x2c58460
void Resolution::GetChosenTargetsForUI(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const {
    m_target->GetChosenTargetNames(output);
}

} // namespace GameCore::Congress

#ifdef _MSC_VER

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4f950
String::Basic Resolution::GetTargetTypeString() const {
    return m_target ? m_target->GetTargetTypeString() : String::Basic();
}

String::Basic Resolution::GetTargetStringForUI() const {
    return m_target ? m_target->GetTargetStringForUI() : String::Basic();
}

} // namespace GameCore::Congress
#endif

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c58480
const char * ResolutionPlayerTarget::GetResolutionTypeString() const { return "PlayerType"; }

// Linux XP2 RVA 0x2c58490
::String::Basic ResolutionPlayerTarget::GetTargetTypeString() const {
    return String::Basic(std::to_string(static_cast<int>(m_player)).c_str());
}

// Linux XP2 RVA 0x2c584f0
::String::Basic ResolutionPlayerTarget::GetTargetStringForUI() const {
    return String::Basic(std::to_string(static_cast<int>(m_player)).c_str());
}

// Linux XP2 RVA 0x2c58550
void ResolutionPlayerTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        auto option = players.begin();
        const auto optionsEnd = players.end();
        for (; option != optionsEnd; ++option)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(*option);
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<PlayerTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c58620
void ResolutionPlayerTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& targets = m_possibleTargets[static_cast<size_t>(player)];
    auto value = targets.begin();
    const auto targetsEnd = targets.end();
    for (; targetsEnd != value; ++value)
        output.push_back(String::Basic(Player::Manager::GetInstance().GetCivilizationName(*value)));
}

// Linux XP2 RVA 0x2c586e0
void ResolutionPlayerTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& targets = m_possibleTargets[static_cast<size_t>(player)];
    auto value = targets.begin();
    const auto targetsEnd = targets.end();
    for (; value != targetsEnd; ++value) {
        String::Basic text;
        text.Format("%u", static_cast<uint>(*value));
        output.push_back(text);
    }
}

// Linux XP2 RVA 0x2c587a0
void ResolutionPlayerTarget::SetFinalTarget(uint eCollectionIndex) {
    m_player = static_cast<PlayerTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c587b0
void ResolutionPlayerTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c587f0
void ResolutionPlayerTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        hashes.push_back(static_cast<uint>(value));
    }
}

// Linux XP2 RVA 0x2c58880
void ResolutionPlayerTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    m_possibleTargets[static_cast<size_t>(player)].clear();
    auto hash = hashes.begin();
    const auto hashesEnd = hashes.end();
    for (; hash != hashesEnd; ++hash)
        m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<PlayerTypes>(*hash));
}

// Linux XP2 RVA 0x2c58910
void ResolutionPlayerTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (m_chosenTargets[i] == PlayerTypes::NO_PLAYER) output[i].Empty();
        else {
            String::Basic text;
            text.Format("%u", static_cast<uint>(m_chosenTargets[i]));
            output[i] = text;
        }
    }
}

// Linux XP2 RVA 0x2c58a00
int ResolutionPlayerTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return 64;
}

// Linux XP2 RVA 0x2c58a60
::Serialization::OStream& ResolutionPlayerTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 2;
    saveTo << m_player;
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c58ac0
::Serialization::IStream& ResolutionPlayerTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_player;
    loadFrom >> m_possibleTargets;
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c58b20
const char * ResolutionReligionTarget::GetResolutionTypeString() const { return "ReligionType"; }

// Linux XP2 RVA 0x2c58b30
::String::Basic ResolutionReligionTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetReligionDefinitions().Find(static_cast<uint>(m_religion));
    if (row) return String::Basic(row->GetReligionType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c58b80
::String::Basic ResolutionReligionTarget::GetTargetStringForUI() const {
    const auto* religion = Game::Religion::Get().GetReligion(m_religion);
    if (religion) return religion->GetName();
    return String::Basic();
}

// Linux XP2 RVA 0x2c58bc0
void ResolutionReligionTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Game::Religion::Get().GetReligions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(option.m_eReligion);
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<ReligionTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c58ca0
void ResolutionReligionTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Game::Religion::Get();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* religion = definitions.GetReligion(value))
            output.push_back(religion->GetName());
    }
}

// Linux XP2 RVA 0x2c58d60
void ResolutionReligionTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Game::Religion::Get();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* religion = definitions.GetReligion(value))
            output.push_back(religion->GetName());
    }
}

// Linux XP2 RVA 0x2c58e20
void ResolutionReligionTarget::SetFinalTarget(uint eCollectionIndex) {
    m_religion = static_cast<ReligionTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c58e30
void ResolutionReligionTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c58e70
void ResolutionReligionTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetReligionDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetReligionTypeHash());
    }
}

// Linux XP2 RVA 0x2c58f10
void ResolutionReligionTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetReligionDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<ReligionTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c58fd0
void ResolutionReligionTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Game::Religion::Get();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.GetReligion(m_chosenTargets[i])) output[i] = row->GetName().c_str();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c590c0
int ResolutionReligionTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetReligionDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c59130
::Serialization::OStream& ResolutionReligionTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 2;
    saveTo << m_religion;
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c59190
::Serialization::IStream& ResolutionReligionTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_religion;
    loadFrom >> m_possibleTargets;
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/ResolutionResourceTarget.auto.inl"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c591f0
const char * ResolutionResourceTarget::GetResolutionTypeString() const { return "ResourceType"; }

// Linux XP2 RVA 0x2c59200
::String::Basic ResolutionResourceTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetResourceDefinitions().Find(static_cast<uint>(m_resource));
    if (row) return String::Basic(row->GetResourceType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c59250
::String::Basic ResolutionResourceTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetResourceDefinitions().Find(static_cast<uint>(m_resource));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c592a0
void ResolutionResourceTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetResourceDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<ResourceTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<ResourceTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c593b0
void ResolutionResourceTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetResourceDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c59470
void ResolutionResourceTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetResourceDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c59530
void ResolutionResourceTarget::SetFinalTarget(uint eCollectionIndex) {
    m_resource = static_cast<ResourceTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c59540
void ResolutionResourceTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c59580
void ResolutionResourceTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetResourceDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetResourceTypeHash());
    }
}

// Linux XP2 RVA 0x2c59620
void ResolutionResourceTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetResourceDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<ResourceTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c596e0
void ResolutionResourceTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetResourceDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c59790
int ResolutionResourceTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetResourceDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c59800
::Serialization::OStream& ResolutionResourceTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 2;
    saveTo << m_resource;
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c59860
::Serialization::IStream& ResolutionResourceTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_resource;
    loadFrom >> m_possibleTargets;
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c598c0
const char * ResolutionUnitPromotionTarget::GetResolutionTypeString() const { return "UnitPromotionClass"; }

// Linux XP2 RVA 0x2c598d0
::String::Basic ResolutionUnitPromotionTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(m_promotionClass));
    if (row) return String::Basic(row->GetPromotionClassType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c59920
::String::Basic ResolutionUnitPromotionTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(m_promotionClass));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c59970
void ResolutionUnitPromotionTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetUnitPromotionClassDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<UnitPromotionClassTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<UnitPromotionClassTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c59a80
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetPromotionClassType()));
    }
}

// Linux XP2 RVA 0x2c59b40
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c59c00
void ResolutionUnitPromotionTarget::SetFinalTarget(uint eCollectionIndex) {
    m_promotionClass = static_cast<UnitPromotionClassTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c59c10
void ResolutionUnitPromotionTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c59c50
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetPromotionClassTypeHash());
    }
}

// Linux XP2 RVA 0x2c59cf0
void ResolutionUnitPromotionTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<UnitPromotionClassTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c59db0
void ResolutionUnitPromotionTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c59e60
int ResolutionUnitPromotionTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetUnitPromotionClassDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c59ed0
::Serialization::OStream& ResolutionUnitPromotionTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_promotionClass), Definitions::GetUnitPromotionClassDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c59f30
::Serialization::IStream& ResolutionUnitPromotionTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_promotionClass = static_cast<UnitPromotionClassTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetUnitPromotionClassDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c59fb0
const char * ResolutionDistrictTarget::GetResolutionTypeString() const { return "DistrictType"; }

// Linux XP2 RVA 0x2c59fc0
::String::Basic ResolutionDistrictTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(m_district));
    if (row) return String::Basic(row->GetDistrictType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5a010
::String::Basic ResolutionDistrictTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(m_district));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5a060
void ResolutionDistrictTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetDistrictDefinitions();
    auto player = players.begin();
    const auto playerEnd = players.end();
    for (; player != playerEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<DistrictTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<DistrictTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5a170
void ResolutionDistrictTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetDistrictDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetDistrictType()));
    }
}

// Linux XP2 RVA 0x2c5a230
void ResolutionDistrictTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetDistrictDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5a2f0
void ResolutionDistrictTarget::SetFinalTarget(uint eCollectionIndex) {
    m_district = static_cast<DistrictTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5a300
void ResolutionDistrictTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5a340
void ResolutionDistrictTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetDistrictTypeHash());
    }
}

// Linux XP2 RVA 0x2c5a3e0
void ResolutionDistrictTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<DistrictTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5a4a0
void ResolutionDistrictTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    for (uint i = 0; m_chosenTargets.size() > i; ++i) {
        const auto* row = static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX ? nullptr
            : definitions.At(static_cast<uint>(m_chosenTargets[i]));
        if (row) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5a550
int ResolutionDistrictTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetDistrictDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5a5c0
::Serialization::OStream& ResolutionDistrictTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_district), Definitions::GetDistrictDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5a620
::Serialization::IStream& ResolutionDistrictTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_district = static_cast<DistrictTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetDistrictDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5a6a0
const char * ResolutionPolicyTarget::GetResolutionTypeString() const { return "PolicyType"; }

// Linux XP2 RVA 0x2c5a6b0
::String::Basic ResolutionPolicyTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(m_policy));
    if (row) return String::Basic(row->GetPolicyType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5a700
::String::Basic ResolutionPolicyTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(m_policy));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5a750
void ResolutionPolicyTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetPolicyDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<PolicyTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<PolicyTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5a860
void ResolutionPolicyTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetPolicyDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetPolicyType()));
    }
}

// Linux XP2 RVA 0x2c5a920
void ResolutionPolicyTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetPolicyDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5a9e0
void ResolutionPolicyTarget::SetFinalTarget(uint eCollectionIndex) {
    m_policy = static_cast<PolicyTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5a9f0
void ResolutionPolicyTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] =
        m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5aa30
void ResolutionPolicyTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetPolicyDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetPolicyTypeHash());
    }
}

// Linux XP2 RVA 0x2c5aad0
void ResolutionPolicyTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetPolicyDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<PolicyTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5ab90
void ResolutionPolicyTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetPolicyDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5ac40
int ResolutionPolicyTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetPolicyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5acb0
::Serialization::OStream& ResolutionPolicyTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_policy), Definitions::GetPolicyDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5ad10
::Serialization::IStream& ResolutionPolicyTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_policy = static_cast<PolicyTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetPolicyDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5ad90
const char * ResolutionGovernmentTarget::GetResolutionTypeString() const { return "GovernmentType"; }

// Linux XP2 RVA 0x2c5ada0
::String::Basic ResolutionGovernmentTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGovernmentDefinitions().Find(static_cast<uint>(m_government));
    if (row) return String::Basic(row->GetGovernmentType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5adf0
::String::Basic ResolutionGovernmentTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGovernmentDefinitions().Find(static_cast<uint>(m_government));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5ae40
void ResolutionGovernmentTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGovernmentDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GovernmentTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GovernmentTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5af50
void ResolutionGovernmentTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGovernmentType()));
    }
}

// Linux XP2 RVA 0x2c5b010
void ResolutionGovernmentTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5b0d0
void ResolutionGovernmentTarget::SetFinalTarget(uint eCollectionIndex) {
    m_government = static_cast<GovernmentTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5b0e0
void ResolutionGovernmentTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5b120
void ResolutionGovernmentTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGovernmentTypeHash());
    }
}

// Linux XP2 RVA 0x2c5b1c0
void ResolutionGovernmentTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GovernmentTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5b280
void ResolutionGovernmentTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5b330
int ResolutionGovernmentTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGovernmentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5b3a0
::Serialization::OStream& ResolutionGovernmentTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_government), Definitions::GetGovernmentDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5b400
::Serialization::IStream& ResolutionGovernmentTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_government = static_cast<GovernmentTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGovernmentDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5b480
const char * ResolutionProjectTarget::GetResolutionTypeString() const { return "ProjectType"; }

// Linux XP2 RVA 0x2c5b490
::String::Basic ResolutionProjectTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetProjectDefinitions().Find(static_cast<uint>(m_project));
    if (row) return String::Basic(row->GetProjectType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5b4e0
::String::Basic ResolutionProjectTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetProjectDefinitions().Find(static_cast<uint>(m_project));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5b530
void ResolutionProjectTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetProjectDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<ProjectTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<ProjectTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5b640
void ResolutionProjectTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetProjectDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetProjectType()));
    }
}

// Linux XP2 RVA 0x2c5b700
void ResolutionProjectTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetProjectDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5b7c0
void ResolutionProjectTarget::SetFinalTarget(uint eCollectionIndex) {
    m_project = static_cast<ProjectTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5b7d0
void ResolutionProjectTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5b810
void ResolutionProjectTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetProjectDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetProjectTypeHash());
    }
}

// Linux XP2 RVA 0x2c5b8b0
void ResolutionProjectTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetProjectDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<ProjectTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5b970
void ResolutionProjectTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetProjectDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5ba20
int ResolutionProjectTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetProjectDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5ba90
::Serialization::OStream& ResolutionProjectTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_project), Definitions::GetProjectDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5baf0
::Serialization::IStream& ResolutionProjectTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_project = static_cast<ProjectTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetProjectDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5bb70
const char * ResolutionGreatWorkObjectTarget::GetResolutionTypeString() const { return "GreatWorkObjectType"; }

// Linux XP2 RVA 0x2c5bb80
::String::Basic ResolutionGreatWorkObjectTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGreatWorkObjectTypeDefinitions().Find(static_cast<uint>(m_greatWorkObject));
    if (row) return String::Basic(row->GetGreatWorkObjectType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5bbd0
::String::Basic ResolutionGreatWorkObjectTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGreatWorkObjectTypeDefinitions().Find(static_cast<uint>(m_greatWorkObject));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5bc20
void ResolutionGreatWorkObjectTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGreatWorkObjectTypeDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GreatWorkObjectTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GreatWorkObjectTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5bd30
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGreatWorkObjectType()));
    }
}

// Linux XP2 RVA 0x2c5bdf0
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5beb0
void ResolutionGreatWorkObjectTarget::SetFinalTarget(uint eCollectionIndex) {
    m_greatWorkObject = static_cast<GreatWorkObjectTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5bec0
void ResolutionGreatWorkObjectTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5bf00
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGreatWorkObjectTypeHash());
    }
}

// Linux XP2 RVA 0x2c5bfa0
void ResolutionGreatWorkObjectTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GreatWorkObjectTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5c060
void ResolutionGreatWorkObjectTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5c110
int ResolutionGreatWorkObjectTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGreatWorkObjectTypeDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5c180
::Serialization::OStream& ResolutionGreatWorkObjectTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_greatWorkObject), Definitions::GetGreatWorkObjectTypeDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5c1e0
::Serialization::IStream& ResolutionGreatWorkObjectTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_greatWorkObject = static_cast<GreatWorkObjectTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGreatWorkObjectTypeDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5c260
const char * ResolutionGreatPersonClassTarget::GetResolutionTypeString() const { return "GreatPersonClassType"; }

// Linux XP2 RVA 0x2c5c270
::String::Basic ResolutionGreatPersonClassTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGreatPersonClassDefinitions().Find(static_cast<uint>(m_greatPersonClass));
    if (row) return String::Basic(row->GetGreatPersonClassType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5c2c0
::String::Basic ResolutionGreatPersonClassTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGreatPersonClassDefinitions().Find(static_cast<uint>(m_greatPersonClass));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5c310
void ResolutionGreatPersonClassTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGreatPersonClassDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GreatPersonClassTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GreatPersonClassTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5c420
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGreatPersonClassType()));
    }
}

// Linux XP2 RVA 0x2c5c4e0
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5c5a0
void ResolutionGreatPersonClassTarget::SetFinalTarget(uint eCollectionIndex) {
    m_greatPersonClass = static_cast<GreatPersonClassTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5c5b0
void ResolutionGreatPersonClassTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5c5f0
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGreatPersonClassTypeHash());
    }
}

// Linux XP2 RVA 0x2c5c690
void ResolutionGreatPersonClassTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GreatPersonClassTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5c750
void ResolutionGreatPersonClassTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5c800
int ResolutionGreatPersonClassTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGreatPersonClassDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5c870
::Serialization::OStream& ResolutionGreatPersonClassTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_greatPersonClass), Definitions::GetGreatPersonClassDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5c8d0
::Serialization::IStream& ResolutionGreatPersonClassTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_greatPersonClass = static_cast<GreatPersonClassTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGreatPersonClassDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5c950
const char * ResolutionMinorCivBonusTarget::GetResolutionTypeString() const { return "MinorCivBonusType"; }

// Linux XP2 RVA 0x2c5c960
::String::Basic ResolutionMinorCivBonusTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetMinorCivBonusDefinitions().Find(static_cast<uint>(m_minorCivBonus));
    if (row) return String::Basic(row->GetMinorCivBonusType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5c9b0
::String::Basic ResolutionMinorCivBonusTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetMinorCivBonusDefinitions().Find(static_cast<uint>(m_minorCivBonus));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5ca00
void ResolutionMinorCivBonusTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetMinorCivBonusDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<MinorCivBonusTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<MinorCivBonusTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5cb10
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetMinorCivBonusType()));
    }
}

// Linux XP2 RVA 0x2c5cbd0
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5cc90
void ResolutionMinorCivBonusTarget::SetFinalTarget(uint eCollectionIndex) {
    m_minorCivBonus = static_cast<MinorCivBonusTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5cca0
void ResolutionMinorCivBonusTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5cce0
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetMinorCivBonusTypeHash());
    }
}

// Linux XP2 RVA 0x2c5cd80
void ResolutionMinorCivBonusTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<MinorCivBonusTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5ce40
void ResolutionMinorCivBonusTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5cef0
int ResolutionMinorCivBonusTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetMinorCivBonusDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5cf60
::Serialization::OStream& ResolutionMinorCivBonusTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_minorCivBonus), Definitions::GetMinorCivBonusDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5cfc0
::Serialization::IStream& ResolutionMinorCivBonusTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_minorCivBonus = static_cast<MinorCivBonusTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetMinorCivBonusDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5d040
const char * ResolutionGovernorTarget::GetResolutionTypeString() const { return "GovernorType"; }

// Linux XP2 RVA 0x2c5d050
::String::Basic ResolutionGovernorTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(m_governor));
    if (row) return String::Basic(row->GetGovernorType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5d0a0
::String::Basic ResolutionGovernorTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(m_governor));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5d0f0
void ResolutionGovernorTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGovernorDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GovernorTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GovernorTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5d200
void ResolutionGovernorTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernorDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGovernorType()));
    }
}

// Linux XP2 RVA 0x2c5d2c0
void ResolutionGovernorTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernorDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5d380
void ResolutionGovernorTarget::SetFinalTarget(uint eCollectionIndex) {
    m_governor = static_cast<GovernorTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5d390
void ResolutionGovernorTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5d3d0
void ResolutionGovernorTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernorDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGovernorTypeHash());
    }
}

// Linux XP2 RVA 0x2c5d470
void ResolutionGovernorTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernorDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GovernorTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5d530
void ResolutionGovernorTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGovernorDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5d5e0
int ResolutionGovernorTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGovernorDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5d650
::Serialization::OStream& ResolutionGovernorTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_governor), Definitions::GetGovernorDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5d6b0
::Serialization::IStream& ResolutionGovernorTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_governor = static_cast<GovernorTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGovernorDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5d730
const char * ResolutionYieldTarget::GetResolutionTypeString() const { return "YieldType"; }

// Linux XP2 RVA 0x2c5d740
::String::Basic ResolutionYieldTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetYieldDefinitions().Find(static_cast<uint>(m_yield));
    if (row) return String::Basic(row->GetYieldType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5d790
::String::Basic ResolutionYieldTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetYieldDefinitions().Find(static_cast<uint>(m_yield));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5d7e0
void ResolutionYieldTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetYieldDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<YieldTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<YieldTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5d8f0
void ResolutionYieldTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetYieldDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetYieldType()));
    }
}

// Linux XP2 RVA 0x2c5d9b0
void ResolutionYieldTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetYieldDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5da70
void ResolutionYieldTarget::SetFinalTarget(uint eCollectionIndex) {
    m_yield = static_cast<YieldTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5da80
void ResolutionYieldTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5dac0
void ResolutionYieldTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetYieldDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetYieldTypeHash());
    }
}

// Linux XP2 RVA 0x2c5db60
void ResolutionYieldTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetYieldDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<YieldTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5dc20
void ResolutionYieldTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetYieldDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5dcd0
int ResolutionYieldTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetYieldDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5dd40
::Serialization::OStream& ResolutionYieldTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_yield), Definitions::GetYieldDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5dda0
::Serialization::IStream& ResolutionYieldTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_yield = static_cast<YieldTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetYieldDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5de20
const char * ResolutionBuildingTarget::GetResolutionTypeString() const { return "BuildingType"; }

// Linux XP2 RVA 0x2c5de30
::String::Basic ResolutionBuildingTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(m_building));
    if (row) return String::Basic(row->GetBuildingType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5de80
::String::Basic ResolutionBuildingTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(m_building));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5ded0
void ResolutionBuildingTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetBuildingDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<BuildingTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<BuildingTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5dfe0
void ResolutionBuildingTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetBuildingType()));
    }
}

// Linux XP2 RVA 0x2c5e0a0
void ResolutionBuildingTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5e160
void ResolutionBuildingTarget::SetFinalTarget(uint eCollectionIndex) {
    m_building = static_cast<BuildingTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5e170
void ResolutionBuildingTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5e1b0
void ResolutionBuildingTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetBuildingTypeHash());
    }
}

// Linux XP2 RVA 0x2c5e250
void ResolutionBuildingTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<BuildingTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5e310
void ResolutionBuildingTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5e3c0
int ResolutionBuildingTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetBuildingDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5e430
::Serialization::OStream& ResolutionBuildingTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_building), Definitions::GetBuildingDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5e490
::Serialization::IStream& ResolutionBuildingTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_building = static_cast<BuildingTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetBuildingDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5e510
const char * ResolutionFeatureTarget::GetResolutionTypeString() const { return "FeatureType"; }

// Linux XP2 RVA 0x2c5e520
::String::Basic ResolutionFeatureTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(m_Feature));
    if (row) return String::Basic(row->GetFeatureType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5e570
::String::Basic ResolutionFeatureTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(m_Feature));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5e5c0
void ResolutionFeatureTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetFeatureDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<FeatureTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<FeatureTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5e6d0
void ResolutionFeatureTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetFeatureDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetFeatureType()));
    }
}

// Linux XP2 RVA 0x2c5e790
void ResolutionFeatureTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetFeatureDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c5e850
void ResolutionFeatureTarget::SetFinalTarget(uint eCollectionIndex) {
    m_Feature = static_cast<FeatureTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5e860
void ResolutionFeatureTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5e8a0
void ResolutionFeatureTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetFeatureDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetFeatureTypeHash());
    }
}

// Linux XP2 RVA 0x2c5e940
void ResolutionFeatureTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetFeatureDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<FeatureTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5ea00
void ResolutionFeatureTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetFeatureDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5eab0
int ResolutionFeatureTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetFeatureDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5eb20
::Serialization::OStream& ResolutionFeatureTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_Feature), Definitions::GetFeatureDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5eb80
::Serialization::IStream& ResolutionFeatureTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_Feature = static_cast<FeatureTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetFeatureDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

// Linux XP2 RVA 0x2c5ec00
const char * ResolutionUnitOperationTarget::GetResolutionTypeString() const { return "OperationType"; }

// Linux XP2 RVA 0x2c5ec10
::String::Basic ResolutionUnitOperationTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(m_Operation));
    if (row) return String::Basic(row->GetOperationType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5ec60
::String::Basic ResolutionUnitOperationTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(m_Operation));
    if (row) return String::Basic(row->GetDescription());
    return String::Basic();
}

// Linux XP2 RVA 0x2c5ecb0
void ResolutionUnitOperationTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetUnitOperationDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<UnitOperationTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<UnitOperationTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5edc0
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetOperationType()));
    }
}

// Linux XP2 RVA 0x2c5ee80
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetDescription()));
    }
}

// Linux XP2 RVA 0x2c5ef40
void ResolutionUnitOperationTarget::SetFinalTarget(uint eCollectionIndex) {
    m_Operation = static_cast<UnitOperationTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5ef50
void ResolutionUnitOperationTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5ef90
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetOperationTypeHash());
    }
}

// Linux XP2 RVA 0x2c5f030
void ResolutionUnitOperationTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<UnitOperationTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5f0f0
void ResolutionUnitOperationTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetDescription();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5f1a0
int ResolutionUnitOperationTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetUnitOperationDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c5f210
::Serialization::OStream& ResolutionUnitOperationTarget::Write(::Serialization::OStream& saveTo) const {
    const int version = 3;
    saveTo << version;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_Operation), Definitions::GetUnitDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5f270
::Serialization::IStream& ResolutionUnitOperationTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_Operation = static_cast<UnitOperationTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetUnitDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::BuildingTypes&);
IStream& operator>>(IStream&, GameCore::BuildingTypes&);
OStream& operator<<(OStream&, const GameCore::DistrictTypes&);
IStream& operator>>(IStream&, GameCore::DistrictTypes&);
OStream& operator<<(OStream&, const GameCore::FeatureTypes&);
IStream& operator>>(IStream&, GameCore::FeatureTypes&);
OStream& operator<<(OStream&, const GameCore::GovernmentTypes&);
IStream& operator>>(IStream&, GameCore::GovernmentTypes&);
OStream& operator<<(OStream&, const GameCore::GovernorTypes&);
IStream& operator>>(IStream&, GameCore::GovernorTypes&);
OStream& operator<<(OStream&, const GameCore::GreatPersonClassTypes&);
IStream& operator>>(IStream&, GameCore::GreatPersonClassTypes&);
OStream& operator<<(OStream&, const GameCore::GreatWorkObjectTypes&);
IStream& operator>>(IStream&, GameCore::GreatWorkObjectTypes&);
OStream& operator<<(OStream&, const GameCore::MinorCivBonusTypes&);
IStream& operator>>(IStream&, GameCore::MinorCivBonusTypes&);
OStream& operator<<(OStream&, const GameCore::Player::CasusBelliData&);
IStream& operator>>(IStream&, GameCore::Player::CasusBelliData&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::PolicyTypes&);
IStream& operator>>(IStream&, GameCore::PolicyTypes&);
OStream& operator<<(OStream&, const GameCore::ProjectTypes&);
IStream& operator>>(IStream&, GameCore::ProjectTypes&);
OStream& operator<<(OStream&, const GameCore::ReligionTypes&);
IStream& operator>>(IStream&, GameCore::ReligionTypes&);
OStream& operator<<(OStream&, const GameCore::ResourceTypes&);
IStream& operator>>(IStream&, GameCore::ResourceTypes&);
OStream& operator<<(OStream&, const GameCore::UnitOperationTypes&);
IStream& operator>>(IStream&, GameCore::UnitOperationTypes&);
OStream& operator<<(OStream&, const GameCore::UnitPromotionClassTypes&);
IStream& operator>>(IStream&, GameCore::UnitPromotionClassTypes&);
OStream& operator<<(OStream&, const GameCore::YieldTypes&);
IStream& operator>>(IStream&, GameCore::YieldTypes&);
} // namespace Serialization

// Linux XP2 RVA 0x2c60c90
template Serialization::OStream& Serialization::operator<< <GameCore::BuildingTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fe80
template Serialization::OStream& Serialization::operator<< <GameCore::DistrictTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60e30
template Serialization::OStream& Serialization::operator<< <GameCore::FeatureTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60180
template Serialization::OStream& Serialization::operator<< <GameCore::GovernmentTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul> const&);
// Linux XP2 RVA 0x2c609e0
template Serialization::OStream& Serialization::operator<< <GameCore::GovernorTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60620
template Serialization::OStream& Serialization::operator<< <GameCore::GreatPersonClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60480
template Serialization::OStream& Serialization::operator<< <GameCore::GreatWorkObjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul> const&);
// Linux XP2 RVA 0x2ad60f0
template Serialization::OStream& Serialization::operator<< <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul> const&);
// Linux XP2 RVA 0x2c60810
template Serialization::OStream& Serialization::operator<< <GameCore::MinorCivBonusTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul> const&);
// Linux XP2 RVA 0x2acc300
template Serialization::OStream& Serialization::operator<< <GameCore::Player::CasusBelliData, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::Player::CasusBelliData, 64ul> const&);
// Linux XP2 RVA 0x2c5f860
template Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60000
template Serialization::OStream& Serialization::operator<< <GameCore::PolicyTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60330
template Serialization::OStream& Serialization::operator<< <GameCore::ProjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fa10
template Serialization::OStream& Serialization::operator<< <GameCore::ReligionTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fb70
template Serialization::OStream& Serialization::operator<< <GameCore::ResourceTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60fe0
template Serialization::OStream& Serialization::operator<< <GameCore::UnitOperationTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fd20
template Serialization::OStream& Serialization::operator<< <GameCore::UnitPromotionClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60b60
template Serialization::OStream& Serialization::operator<< <GameCore::YieldTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::YieldTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60c50
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5fe40
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60df0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60140
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c609a0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c605e0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60440
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c607d0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5f820
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5ffc0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c602f0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5f9d0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5fb30
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60fa0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5fce0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60b20
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2ac0e60
template Serialization::OStream& Serialization::operator<< <bool, 64ul>(Serialization::OStream&, Types::StaticArray<bool, 64ul> const&);
// Linux XP2 RVA 0x2c48940
template Serialization::OStream& Serialization::operator<< <int, 5ul>(Serialization::OStream&, Types::StaticArray<int, 5ul> const&);
// Linux XP2 RVA 0x2adda40
template Serialization::OStream& Serialization::operator<< <unsigned int, 64ul>(Serialization::OStream&, Types::StaticArray<unsigned int, 64ul> const&);
// Linux XP2 RVA 0x2c60d00
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::BuildingTypes, 64ul>, Types::StaticArray<GameCore::BuildingTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fef0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::DistrictTypes, 64ul>, Types::StaticArray<GameCore::DistrictTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&);
// Linux XP2 RVA 0x2c60ea0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::FeatureTypes, 64ul>, Types::StaticArray<GameCore::FeatureTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&);
// Linux XP2 RVA 0x2c60220
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernmentTypes, 64ul>, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&);
// Linux XP2 RVA 0x2c60a80
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernorTypes, 64ul>, Types::StaticArray<GameCore::GovernorTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&);
// Linux XP2 RVA 0x2c606c0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&);
// Linux XP2 RVA 0x2c604f0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&);
// Linux XP2 RVA 0x2c608b0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&);
// Linux XP2 RVA 0x2c5f8e0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PlayerTypes, 64ul>, Types::StaticArray<GameCore::PlayerTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&);
// Linux XP2 RVA 0x2c60070
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PolicyTypes, 64ul>, Types::StaticArray<GameCore::PolicyTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&);
// Linux XP2 RVA 0x2c603a0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ProjectTypes, 64ul>, Types::StaticArray<GameCore::ProjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fa90
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ReligionTypes, 64ul>, Types::StaticArray<GameCore::ReligionTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fbf0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ResourceTypes, 64ul>, Types::StaticArray<GameCore::ResourceTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&);
// Linux XP2 RVA 0x2c61050
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitOperationTypes, 64ul>, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fdc0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&);
// Linux XP2 RVA 0x2c60bd0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::YieldTypes, 64ul>, Types::StaticArray<GameCore::YieldTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::YieldTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::YieldTypes, 64ul>&);
// Linux XP2 RVA 0x2c60cd0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fec0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60e70
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c601f0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60a50
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60690
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c604c0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60880
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60040
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60370
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c61020
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fd90
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60ba0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2ab4f40
template Serialization::IStream& Serialization::operator>><GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>(Serialization::IStream&, Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>&);
// Linux XP2 RVA 0x2ab9710
template Serialization::IStream& Serialization::operator>><GameCore::Player::CasusBelliData, 64ul>(Serialization::IStream&, Types::StaticArray<GameCore::Player::CasusBelliData, 64ul>&);
// Linux XP2 RVA 0x2c5f8a0
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fa50
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fbb0
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2ab4440
template Serialization::IStream& Serialization::operator>><bool, 64ul>(Serialization::IStream&, Types::StaticArray<bool, 64ul>&);
// Linux XP2 RVA 0x2c48980
template Serialization::IStream& Serialization::operator>><int, 5ul>(Serialization::IStream&, Types::StaticArray<int, 5ul>&);
// Linux XP2 RVA 0x2ade3b0
template Serialization::IStream& Serialization::operator>><unsigned int, 64ul>(Serialization::IStream&, Types::StaticArray<unsigned int, 64ul>&);

namespace GameCore::Congress {

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

template<class T>
void ResolutionTarget::SubmitTarget(PlayerTypes, const T&) {}

// Linux XP2 RVA 0x2c614b0
const TargetVector<PlayerTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PlayerTypes value) {
    return GetPossibleResolutionTargetsFor<PlayerTypes>(player, value);
}

// Linux XP2 RVA 0x2c61380
const TargetVector<ReligionTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ReligionTypes value) {
    return GetPossibleResolutionTargetsFor<ReligionTypes>(player, value);
}

// Linux XP2 RVA 0x2c61390
const TargetVector<ResourceTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ResourceTypes value) {
    return GetPossibleResolutionTargetsFor<ResourceTypes>(player, value);
}

// Linux XP2 RVA 0x2c613a0
const TargetVector<UnitPromotionClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitPromotionClassTypes value) {
    return GetPossibleResolutionTargetsFor<UnitPromotionClassTypes>(player, value);
}

// Linux XP2 RVA 0x2c613b0
const TargetVector<DistrictTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, DistrictTypes value) {
    return GetPossibleResolutionTargetsFor<DistrictTypes>(player, value);
}

// Linux XP2 RVA 0x2c613c0
const TargetVector<PolicyTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PolicyTypes value) {
    return GetPossibleResolutionTargetsFor<PolicyTypes>(player, value);
}

// Linux XP2 RVA 0x2c613d0
const TargetVector<GovernmentTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernmentTypes value) {
    return GetPossibleResolutionTargetsFor<GovernmentTypes>(player, value);
}

// Linux XP2 RVA 0x2c613e0
const TargetVector<ProjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ProjectTypes value) {
    return GetPossibleResolutionTargetsFor<ProjectTypes>(player, value);
}

// Linux XP2 RVA 0x2c613f0
const TargetVector<GreatWorkObjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatWorkObjectTypes value) {
    return GetPossibleResolutionTargetsFor<GreatWorkObjectTypes>(player, value);
}

// Linux XP2 RVA 0x2c61400
const TargetVector<GreatPersonClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatPersonClassTypes value) {
    return GetPossibleResolutionTargetsFor<GreatPersonClassTypes>(player, value);
}

// Linux XP2 RVA 0x2c61410
const TargetVector<MinorCivBonusTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, MinorCivBonusTypes value) {
    return GetPossibleResolutionTargetsFor<MinorCivBonusTypes>(player, value);
}

// Linux XP2 RVA 0x2c61420
const TargetVector<GovernorTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernorTypes value) {
    return GetPossibleResolutionTargetsFor<GovernorTypes>(player, value);
}

// Linux XP2 RVA 0x2c61430
const TargetVector<YieldTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, YieldTypes value) {
    return GetPossibleResolutionTargetsFor<YieldTypes>(player, value);
}

// Linux XP2 RVA 0x2c61440
const TargetVector<BuildingTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, BuildingTypes value) {
    return GetPossibleResolutionTargetsFor<BuildingTypes>(player, value);
}

// Linux XP2 RVA 0x2c61450
const TargetVector<FeatureTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, FeatureTypes value) {
    return GetPossibleResolutionTargetsFor<FeatureTypes>(player, value);
}

// Linux XP2 RVA 0x2c61460
const TargetVector<UnitOperationTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitOperationTypes value) {
    return GetPossibleResolutionTargetsFor<UnitOperationTypes>(player, value);
}

// Linux XP2 RVA 0x2c61e70
template void ResolutionTarget::SubmitTarget<ReligionTypes>(PlayerTypes, const ReligionTypes&);

// Linux XP2 RVA 0x2c61e80
template void ResolutionTarget::SubmitTarget<ResourceTypes>(PlayerTypes, const ResourceTypes&);

// Linux XP2 RVA 0x2c61e90
template void ResolutionTarget::SubmitTarget<UnitPromotionClassTypes>(PlayerTypes, const UnitPromotionClassTypes&);

// Linux XP2 RVA 0x2c61ea0
template void ResolutionTarget::SubmitTarget<DistrictTypes>(PlayerTypes, const DistrictTypes&);

// Linux XP2 RVA 0x2c61eb0
template void ResolutionTarget::SubmitTarget<PolicyTypes>(PlayerTypes, const PolicyTypes&);

// Linux XP2 RVA 0x2c61ec0
template void ResolutionTarget::SubmitTarget<GovernmentTypes>(PlayerTypes, const GovernmentTypes&);

// Linux XP2 RVA 0x2c61ed0
template void ResolutionTarget::SubmitTarget<ProjectTypes>(PlayerTypes, const ProjectTypes&);

// Linux XP2 RVA 0x2c61ee0
template void ResolutionTarget::SubmitTarget<GreatWorkObjectTypes>(PlayerTypes, const GreatWorkObjectTypes&);

// Linux XP2 RVA 0x2c61ef0
template void ResolutionTarget::SubmitTarget<GreatPersonClassTypes>(PlayerTypes, const GreatPersonClassTypes&);

// Linux XP2 RVA 0x2c61f00
template void ResolutionTarget::SubmitTarget<MinorCivBonusTypes>(PlayerTypes, const MinorCivBonusTypes&);

// Linux XP2 RVA 0x2c61f10
template void ResolutionTarget::SubmitTarget<GovernorTypes>(PlayerTypes, const GovernorTypes&);

// Linux XP2 RVA 0x2c61f20
template void ResolutionTarget::SubmitTarget<YieldTypes>(PlayerTypes, const YieldTypes&);

// Linux XP2 RVA 0x2c61f30
template void ResolutionTarget::SubmitTarget<BuildingTypes>(PlayerTypes, const BuildingTypes&);

// Linux XP2 RVA 0x2c61f40
template void ResolutionTarget::SubmitTarget<FeatureTypes>(PlayerTypes, const FeatureTypes&);

// Linux XP2 RVA 0x2c61f50
template void ResolutionTarget::SubmitTarget<UnitOperationTypes>(PlayerTypes, const UnitOperationTypes&);

// Linux XP2 RVA 0x2c626e0
template void ResolutionTarget::SubmitTarget<PlayerTypes>(PlayerTypes, const PlayerTypes&);

template<class T>
const TargetVector<T>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes, T) {
    static const TargetVector<T> kEmptyVector;
    return kEmptyVector;
}

// Linux XP2 RVA 0x2c61f60
template const TargetVector<ReligionTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<ReligionTypes>(PlayerTypes, ReligionTypes);

// Linux XP2 RVA 0x2c61fe0
template const TargetVector<ResourceTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<ResourceTypes>(PlayerTypes, ResourceTypes);

// Linux XP2 RVA 0x2c62060
template const TargetVector<UnitPromotionClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<UnitPromotionClassTypes>(PlayerTypes, UnitPromotionClassTypes);

// Linux XP2 RVA 0x2c620e0
template const TargetVector<DistrictTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<DistrictTypes>(PlayerTypes, DistrictTypes);

// Linux XP2 RVA 0x2c62160
template const TargetVector<PolicyTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<PolicyTypes>(PlayerTypes, PolicyTypes);

// Linux XP2 RVA 0x2c621e0
template const TargetVector<GovernmentTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GovernmentTypes>(PlayerTypes, GovernmentTypes);

// Linux XP2 RVA 0x2c62260
template const TargetVector<ProjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<ProjectTypes>(PlayerTypes, ProjectTypes);

// Linux XP2 RVA 0x2c622e0
template const TargetVector<GreatWorkObjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GreatWorkObjectTypes>(PlayerTypes, GreatWorkObjectTypes);

// Linux XP2 RVA 0x2c62360
template const TargetVector<GreatPersonClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GreatPersonClassTypes>(PlayerTypes, GreatPersonClassTypes);

// Linux XP2 RVA 0x2c623e0
template const TargetVector<MinorCivBonusTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<MinorCivBonusTypes>(PlayerTypes, MinorCivBonusTypes);

// Linux XP2 RVA 0x2c62460
template const TargetVector<GovernorTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GovernorTypes>(PlayerTypes, GovernorTypes);

// Linux XP2 RVA 0x2c624e0
template const TargetVector<YieldTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<YieldTypes>(PlayerTypes, YieldTypes);

// Linux XP2 RVA 0x2c62560
template const TargetVector<BuildingTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<BuildingTypes>(PlayerTypes, BuildingTypes);

// Linux XP2 RVA 0x2c625e0
template const TargetVector<FeatureTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<FeatureTypes>(PlayerTypes, FeatureTypes);

// Linux XP2 RVA 0x2c62660
template const TargetVector<UnitOperationTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<UnitOperationTypes>(PlayerTypes, UnitOperationTypes);

// Linux XP2 RVA 0x2c626f0
template const TargetVector<PlayerTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<PlayerTypes>(PlayerTypes, PlayerTypes);

} // namespace GameCore::Congress

namespace Serialization {

// Linux XP2 RVA 0x2c564f0
IStream& operator>>(IStream& stream, GameCore::Congress::ResolutionTarget& value) {
    int version;
    stream >> version;
    return value.Read(stream);
}

} // namespace Serialization

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c56d40
int Resolution::GetTotalVotes() const {
    unsigned total = 0;
    for (int votes : iPlayerVotes) total += static_cast<unsigned>(votes);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2c58350
bool Resolution::IsBiddingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

} // namespace GameCore::Congress
