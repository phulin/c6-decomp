#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include <cstdlib>
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.parts/Happiness.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.parts/TurnSegment.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"

// Linux XP2 RVA 0x2d4e340
::Serialization::OStream& operator<<(::Serialization::OStream& saveTo, const GameAttribute& readFrom) {
    readFrom.save(saveTo);
    return saveTo;
}

// Linux XP2 RVA 0x2d4e360
::Serialization::IStream& operator>>(::Serialization::IStream& loadFrom, GameAttribute& writeTo) {
    writeTo.load(loadFrom);
    return loadFrom;
}

// Linux XP2 RVA 0x2d4e380
::Serialization::OStream& operator<<(::Serialization::OStream& saveTo, const TrackedValue& readFrom) {
    readFrom.save(saveTo);
    return saveTo;
}

// Linux XP2 RVA 0x2d4e3a0
::Serialization::IStream& operator>>(::Serialization::IStream& loadFrom, TrackedValue& writeTo) {
    writeTo.load(loadFrom);
    return loadFrom;
}

namespace Serialization {

// Linux XP2 RVA 0x2d4e3c0
OStream& operator<<(OStream& saveTo, const Localization::String& readFrom) {
    saveTo << static_cast<unsigned int>(-1);
    saveTo << static_cast<unsigned char>(1);
    unsigned int uiBaseStringLength = 0;
    const char* szBaseString = readFrom.GetBaseString(uiBaseStringLength);
    if (!szBaseString) uiBaseStringLength = 0;
    saveTo << static_cast<unsigned int>(uiBaseStringLength);
    if (uiBaseStringLength) saveTo.Write(szBaseString, uiBaseStringLength);

    {
        const unsigned int uiArgumentCount = readFrom.GetArgumentCount();
        saveTo << static_cast<unsigned char>(uiArgumentCount);
        for (unsigned int i = 0; i < uiArgumentCount; ++i) {
            const Localization::ParameterArgument* pArgument = readFrom.GetArgument(i);
            if (pArgument) {
                switch (pArgument->m_type) {
                case 0:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    break;
                case 1:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.i;
                    break;
                case 2:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.i64;
                    break;
                case 3:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.f;
                    break;
                case 4:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.d;
                    break;
                case 5:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    operator<<(saveTo, *pArgument->m_str);
                    break;
                default:
                    saveTo << static_cast<unsigned char>(1);
                    saveTo << 0;
                    break;
                }
            } else {
                saveTo << static_cast<unsigned char>(1);
                saveTo << 0;
            }
        }
    }

    const unsigned int uiArgumentCount = readFrom.GetArgumentCount();
    unsigned int uiAliasCount = 0;
    for (unsigned int i = 0; i < uiArgumentCount; ++i) {
        const Localization::ParameterArgument* pArgument = readFrom.GetArgument(i);
        if (pArgument) {
            if (!pArgument->m_Name.empty()) ++uiAliasCount;
        }
    }
    saveTo << static_cast<unsigned char>(uiAliasCount);
    for (unsigned int i = 0; i < uiArgumentCount; ++i) {
        const Localization::ParameterArgument* pArgument = readFrom.GetArgument(i);
        if (!pArgument) continue;
        if (!pArgument->m_Name.empty()) {
            saveTo << static_cast<unsigned int>(i);
            saveTo << static_cast<unsigned char>(1);
            saveTo << static_cast<unsigned int>(pArgument->m_Name.size());
            saveTo.Write(pArgument->m_Name.c_str(), pArgument->m_Name.size());
        }
    }
    return saveTo;
}

// Linux XP2 RVA 0x2d4e6e0
IStream& operator>>(IStream& loadFrom, Localization::String& writeTo) {
    unsigned int uiSize;
    loadFrom >> uiSize;
    if (uiSize) {
        if (uiSize == static_cast<unsigned int>(-1)) {
            unsigned char uiVersion = 0;
            loadFrom >> uiVersion;
            unsigned int uiBaseStringLength = 0;
            loadFrom >> uiBaseStringLength;
            char* szBaseString = static_cast<char*>(std::malloc(uiBaseStringLength + 1));
            loadFrom.Read(IStream::ReadRequest(uiBaseStringLength, 16),
                          szBaseString, uiBaseStringLength);
            loadFrom.Block();
            szBaseString[uiBaseStringLength] = 0;
            writeTo = Localization::String::Empty;
            writeTo = szBaseString;
            std::free(szBaseString);

            unsigned char uiArgumentCount = 0;
            loadFrom >> uiArgumentCount;
            for (unsigned char i = 0; i < uiArgumentCount; ++i) {
                unsigned char uiArgumentType = 0;
                loadFrom >> uiArgumentType;
                if (uiArgumentType == 5) {
                    Localization::String argument;
                    operator>>(loadFrom, argument);
                    writeTo.PushArgument(argument);
                } else {
                    int32_t i = 0;
                    int64_t i64 = 0;
                    float f = 0.0f;
                    double d = 0.0;
                    switch (uiArgumentType) {
                    case 0:
                        break;
                    case 1:
                        loadFrom >> i;
                        writeTo.PushArgument(i);
                        break;
                    case 2:
                        loadFrom >> i64;
                        writeTo.PushArgument(i64);
                        break;
                    case 3:
                        loadFrom >> f;
                        writeTo.PushArgument(f);
                        break;
                    case 4:
                        loadFrom >> d;
                        writeTo.PushArgument(d);
                        break;
                    default:
                        writeTo.PushArgument(0);
                        break;
                    }
                }
            }

            unsigned char uiAliasCount = 0;
            loadFrom >> uiAliasCount;
            for (unsigned char i = 0; i < uiAliasCount; ++i) {
                unsigned int uiParameterIndex = 0;
                unsigned char uiParameterAliasCount = 0;
                loadFrom >> uiParameterIndex;
                loadFrom >> uiParameterAliasCount;
                for (unsigned char j = 0; j < uiParameterAliasCount; ++j) {
                    unsigned int uiAliasLength = 0;
                    loadFrom >> uiAliasLength;
                    char* szAlias = static_cast<char*>(std::malloc(uiAliasLength + 1));
                    loadFrom.Read(IStream::ReadRequest(uiAliasLength, 16),
                                  szAlias, uiAliasLength);
                    loadFrom.Block();
                    szAlias[uiAliasLength] = 0;
                    writeTo.NameArgument(uiParameterIndex + 1, szAlias);
                    std::free(szAlias);
                }
            }
        } else {
            const unsigned int MAX_STACK_BUFFER = 0xfff;
            char* pszBuffer;
            if (uiSize + 1 <= MAX_STACK_BUFFER) {
                pszBuffer = static_cast<char*>(__builtin_alloca(uiSize + 1));
            } else {
                pszBuffer = static_cast<char*>(std::malloc(uiSize + 1));
            }
            loadFrom.Read(IStream::ReadRequest(uiSize, 16), pszBuffer, uiSize);
            loadFrom.Block();
            pszBuffer[uiSize] = 0;
            writeTo = pszBuffer;
            if (uiSize + 1 > MAX_STACK_BUFFER) std::free(pszBuffer);
        }
    }
    return loadFrom;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d4eb00
OStream& operator<<(OStream& stream, const GameCore::AgendaTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetAgendaDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eb30
IStream& operator>>(IStream& stream, GameCore::AgendaTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::AgendaTypes>(HashToIndex(hash, GameCore::Definitions::GetAgendaDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4eb70
OStream& operator<<(OStream& stream, const GameCore::CivicTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCivicDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eba0
IStream& operator>>(IStream& stream, GameCore::CivicTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CivicTypes>(HashToIndex(hash, GameCore::Definitions::GetCivicDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4ebe0
OStream& operator<<(OStream& stream, const GameCore::DistrictTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDistrictDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ec10
IStream& operator>>(IStream& stream, GameCore::DistrictTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DistrictTypes>(HashToIndex(hash, GameCore::Definitions::GetDistrictDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4ec50
OStream& operator<<(OStream& stream, const GameCore::UnitTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ec80
IStream& operator>>(IStream& stream, GameCore::UnitTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4ecc0
OStream& operator<<(OStream& stream, const GameCore::UnitPromotionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitPromotionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ecf0
IStream& operator>>(IStream& stream, GameCore::UnitPromotionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitPromotionTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitPromotionDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4ed30
OStream& operator<<(OStream& stream, const GameCore::BuildingTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetBuildingDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ed60
IStream& operator>>(IStream& stream, GameCore::BuildingTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::BuildingTypes>(HashToIndex(hash, GameCore::Definitions::GetBuildingDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4eda0
OStream& operator<<(OStream& stream, const GameCore::EraTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetEraDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4edd0
IStream& operator>>(IStream& stream, GameCore::EraTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::EraTypes>(HashToIndex(hash, GameCore::Definitions::GetEraDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4ee10
OStream& operator<<(OStream& stream, const GameCore::ImprovementTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetImprovementDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ee40
IStream& operator>>(IStream& stream, GameCore::ImprovementTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ImprovementTypes>(HashToIndex(hash, GameCore::Definitions::GetImprovementDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4ee80
OStream& operator<<(OStream& stream, const GameCore::ResourceTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eeb0
IStream& operator>>(IStream& stream, GameCore::ResourceTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ResourceTypes>(HashToIndex(hash, GameCore::Definitions::GetResourceDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4eef0
OStream& operator<<(OStream& stream, const GameCore::TechTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTechnologyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ef20
IStream& operator>>(IStream& stream, GameCore::TechTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TechTypes>(HashToIndex(hash, GameCore::Definitions::GetTechnologyDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4ef60
OStream& operator<<(OStream& stream, const GameCore::MapSizeTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetMapDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ef90
IStream& operator>>(IStream& stream, GameCore::MapSizeTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::MapSizeTypes>(HashToIndex(hash, GameCore::Definitions::GetMapDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4efd0
OStream& operator<<(OStream& stream, const GameCore::ContinentTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetContinentDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f000
IStream& operator>>(IStream& stream, GameCore::ContinentTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ContinentTypes>(HashToIndex(hash, GameCore::Definitions::GetContinentDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f040
OStream& operator<<(OStream& stream, const GameCore::TerrainTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTerrainDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f070
IStream& operator>>(IStream& stream, GameCore::TerrainTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TerrainTypes>(HashToIndex(hash, GameCore::Definitions::GetTerrainDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f0b0
OStream& operator<<(OStream& stream, const GameCore::TerrainClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTerrainClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f0e0
IStream& operator>>(IStream& stream, GameCore::TerrainClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TerrainClassTypes>(HashToIndex(hash, GameCore::Definitions::GetTerrainClassDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f120
OStream& operator<<(OStream& stream, const GameCore::FeatureTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetFeatureDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f150
IStream& operator>>(IStream& stream, GameCore::FeatureTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::FeatureTypes>(HashToIndex(hash, GameCore::Definitions::GetFeatureDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d4f190
OStream& operator<<(OStream& stream, const GameCore::GovernmentTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGovernmentDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f1c0
IStream& operator>>(IStream& stream, GameCore::GovernmentTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GovernmentTypes>(HashToIndex(hash, GameCore::Definitions::GetGovernmentDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f200
OStream& operator<<(OStream& stream, const GameCore::PolicyTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetPolicyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f230
IStream& operator>>(IStream& stream, GameCore::PolicyTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::PolicyTypes>(HashToIndex(hash, GameCore::Definitions::GetPolicyDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f270
OStream& operator<<(OStream& stream, const GameCore::DomainTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4f2a0
IStream& operator>>(IStream& stream, GameCore::DomainTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DomainTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d4f2d0
OStream& operator<<(OStream& stream, const GameCore::UnitAbilityTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitAbilityDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f300
IStream& operator>>(IStream& stream, GameCore::UnitAbilityTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitAbilityTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitAbilityDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f340
OStream& operator<<(OStream& stream, const GameCore::GreatPersonClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatPersonClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f370
IStream& operator>>(IStream& stream, GameCore::GreatPersonClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatPersonClassTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatPersonClassDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d4f3b0
OStream& operator<<(OStream& stream, const GameCore::GreatPersonIndividualTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatPersonIndividualDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f3e0
IStream& operator>>(IStream& stream, GameCore::GreatPersonIndividualTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatPersonIndividualTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatPersonIndividualDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d4f420
OStream& operator<<(OStream& stream, const GameCore::GreatWorkTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatWorkDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f450
IStream& operator>>(IStream& stream, GameCore::GreatWorkTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatWorkTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatWorkDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f490
OStream& operator<<(OStream& stream, const GameCore::QuestTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetQuestDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f4c0
IStream& operator>>(IStream& stream, GameCore::QuestTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::QuestTypes>(HashToIndex(hash, GameCore::Definitions::GetQuestDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f500
OStream& operator<<(OStream& stream, const GameCore::ProjectTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetProjectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f530
IStream& operator>>(IStream& stream, GameCore::ProjectTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ProjectTypes>(HashToIndex(hash, GameCore::Definitions::GetProjectDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f570
OStream& operator<<(OStream& stream, const GameCore::HandicapTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDifficultyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f5a0
IStream& operator>>(IStream& stream, GameCore::HandicapTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::HandicapTypes>(HashToIndex(hash, GameCore::Definitions::GetDifficultyDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f5e0
OStream& operator<<(OStream& stream, const GameCore::RouteTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetRouteDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f610
IStream& operator>>(IStream& stream, GameCore::RouteTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::RouteTypes>(HashToIndex(hash, GameCore::Definitions::GetRouteDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f650
OStream& operator<<(OStream& stream, const GameCore::WMDTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetWMDDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f680
IStream& operator>>(IStream& stream, GameCore::WMDTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::WMDTypes>(HashToIndex(hash, GameCore::Definitions::GetWMDDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f6c0
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticActions& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDiplomaticActionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f6f0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticActions& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::AI::DiplomaticActions>(HashToIndex(hash, GameCore::Definitions::GetDiplomaticActionDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f730
OStream& operator<<(OStream& stream, const GameCore::ReligionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetReligionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f760
IStream& operator>>(IStream& stream, GameCore::ReligionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ReligionTypes>(HashToIndex(hash, GameCore::Definitions::GetReligionDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f7a0
OStream& operator<<(OStream& stream, const GameCore::BeliefTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetBeliefDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f7d0
IStream& operator>>(IStream& stream, GameCore::BeliefTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::BeliefTypes>(HashToIndex(hash, GameCore::Definitions::GetBeliefDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f810
OStream& operator<<(OStream& stream, const GameCore::HappinessTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetHappinessDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f840
IStream& operator>>(IStream& stream, GameCore::HappinessTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::HappinessTypes>(HashToIndex(hash, GameCore::Definitions::GetHappinessDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f880
OStream& operator<<(OStream& stream, const GameCore::UnitOperationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitOperationDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f8b0
IStream& operator>>(IStream& stream, GameCore::UnitOperationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitOperationTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitOperationDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f8f0
OStream& operator<<(OStream& stream, const GameCore::DiplomaticVisibilitySources& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f920
IStream& operator>>(IStream& stream, GameCore::DiplomaticVisibilitySources& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DiplomaticVisibilitySources>(HashToIndex(hash, GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f960
OStream& operator<<(OStream& stream, const GameCore::CivilizationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCivilizationDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f990
IStream& operator>>(IStream& stream, GameCore::CivilizationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CivilizationTypes>(HashToIndex(hash, GameCore::Definitions::GetCivilizationDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4f9d0
OStream& operator<<(OStream& stream, const GameCore::TurnSegmentTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTurnSegmentDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4fa00
IStream& operator>>(IStream& stream, GameCore::TurnSegmentTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TurnSegmentTypes>(HashToIndex(hash, GameCore::Definitions::GetTurnSegmentDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d4fab0
OStream& operator<<(OStream& stream, const GameCore::PlunderTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fae0
IStream& operator>>(IStream& stream, GameCore::PlunderTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::PlunderTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d502f0
OStream& operator<<(OStream& stream, const GameCore::UnitPromotionClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitPromotionClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d50320
IStream& operator>>(IStream& stream, GameCore::UnitPromotionClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitPromotionClassTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitPromotionClassDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2d50360
OStream& operator<<(OStream& stream, const GameCore::WarTypes& value) {
    stream << ValidateHash(static_cast<uint>(value), GameCore::Definitions::GetWarDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d503a0
IStream& operator>>(IStream& stream, GameCore::WarTypes& value) {
    uint hash;
    stream >> hash;
    value = static_cast<GameCore::WarTypes>(ValidateHash(hash, GameCore::Definitions::GetWarDefinitions()));
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace Serialization {

// XP2 has separate overloads for each primitive type. Keep the read and
// write paths together so all five types use the same on-disk format.
#define READ_PRIMITIVE_ARRAY(T) \
int ReadArray(IStream& in, T* values, size_t capacity) { \
    uint32 count; \
    in >> count; \
    in.Block(); \
    const uint32 limit = static_cast<uint32>(capacity); \
    const uint32 kept = count < limit ? count : limit; \
    if (kept) { \
        in.Read(IStream::ReadRequest(kept * sizeof(T), 16), values, kept * sizeof(T)); \
        in.Block(); \
    } \
    if (count > kept) { \
        uint32 extra = static_cast<uint32>((count - kept) * sizeof(T)); \
        while (extra--) { \
            uchar discarded; \
            in >> discarded; \
        } \
    } \
    return static_cast<int>(count); \
}

// Linux XP2 RVA 0x2d503e0
READ_PRIMITIVE_ARRAY(uint32)
// Linux XP2 RVA 0x2d504c0
READ_PRIMITIVE_ARRAY(int32)
// Linux XP2 RVA 0x2d505a0
READ_PRIMITIVE_ARRAY(uint16)
// Linux XP2 RVA 0x2d50680
READ_PRIMITIVE_ARRAY(int16)
// Linux XP2 RVA 0x2d50760
READ_PRIMITIVE_ARRAY(bool)

#undef READ_PRIMITIVE_ARRAY

#define WRITE_PRIMITIVE_ARRAY(T) \
bool WriteArray(OStream& out, const T* values, size_t count) { \
    out << static_cast<uint32>(count); \
    if (count) out.Write(values, static_cast<uint32>(count * sizeof(T))); \
    return true; \
}

// Linux XP2 RVA 0x2d50830
WRITE_PRIMITIVE_ARRAY(uint32)
// Linux XP2 RVA 0x2d50880
WRITE_PRIMITIVE_ARRAY(int32)
// Linux XP2 RVA 0x2d508d0
WRITE_PRIMITIVE_ARRAY(uint16)
// Linux XP2 RVA 0x2d50920
WRITE_PRIMITIVE_ARRAY(int16)
// Linux XP2 RVA 0x2d50970
WRITE_PRIMITIVE_ARRAY(bool)

#undef WRITE_PRIMITIVE_ARRAY

// Linux XP2 RVA 0x2d4fbd0
OStream& operator<<(OStream& stream, const GameCore::BeliefYieldTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fc00
IStream& operator>>(IStream& stream, GameCore::BeliefYieldTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::BeliefYieldTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d50050
OStream& operator<<(OStream& stream, const GameCore::CityOperationTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50080
IStream& operator>>(IStream& stream, GameCore::CityOperationTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::CityOperationTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fd50
OStream& operator<<(OStream& stream, const GameCore::CityTransferTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fd80
IStream& operator>>(IStream& stream, GameCore::CityTransferTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::CityTransferTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d501d0
OStream& operator<<(OStream& stream, const GameCore::DiplomaticYieldSources& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50200
IStream& operator>>(IStream& stream, GameCore::DiplomaticYieldSources& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::DiplomaticYieldSources>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fcf0
OStream& operator<<(OStream& stream, const GameCore::DirectionTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fd20
IStream& operator>>(IStream& stream, GameCore::DirectionTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DirectionTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d50230
OStream& operator<<(OStream& stream, const GameCore::FreePowerSourceTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50260
IStream& operator>>(IStream& stream, GameCore::FreePowerSourceTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::FreePowerSourceTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d50110
OStream& operator<<(OStream& stream, const GameCore::GossipTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50140
IStream& operator>>(IStream& stream, GameCore::GossipTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::GossipTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d4fff0
OStream& operator<<(OStream& stream, const GameCore::GreatWorkListIndex& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50020
IStream& operator>>(IStream& stream, GameCore::GreatWorkListIndex& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkListIndex>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4ff90
OStream& operator<<(OStream& stream, const GameCore::GreatWorkObjectTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ffc0
IStream& operator>>(IStream& stream, GameCore::GreatWorkObjectTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkObjectTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4ff30
OStream& operator<<(OStream& stream, const GameCore::GreatWorkSlotTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ff60
IStream& operator>>(IStream& stream, GameCore::GreatWorkSlotTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkSlotTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fe70
OStream& operator<<(OStream& stream, const GameCore::HiddenVisibilityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fea0
IStream& operator>>(IStream& stream, GameCore::HiddenVisibilityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::HiddenVisibilityTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d4fc90
OStream& operator<<(OStream& stream, const GameCore::MilitaryFormationTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fcc0
IStream& operator>>(IStream& stream, GameCore::MilitaryFormationTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::MilitaryFormationTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d500b0
OStream& operator<<(OStream& stream, const GameCore::OrderTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d500e0
IStream& operator>>(IStream& stream, GameCore::OrderTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::OrderTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d50170
OStream& operator<<(OStream& stream, const GameCore::PromiseTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d501a0
IStream& operator>>(IStream& stream, GameCore::PromiseTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::PromiseTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fc30
OStream& operator<<(OStream& stream, const GameCore::UnitAITypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fc60
IStream& operator>>(IStream& stream, GameCore::UnitAITypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitAITypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fdb0
OStream& operator<<(OStream& stream, const GameCore::UnitActivityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fde0
IStream& operator>>(IStream& stream, GameCore::UnitActivityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitActivityTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fe10
OStream& operator<<(OStream& stream, const GameCore::UnitAutomateTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fe40
IStream& operator>>(IStream& stream, GameCore::UnitAutomateTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitAutomateTypes>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fed0
OStream& operator<<(OStream& stream, const GameCore::UnitOperationDirective& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ff00
IStream& operator>>(IStream& stream, GameCore::UnitOperationDirective& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitOperationDirective>(raw);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d4fb70
OStream& operator<<(OStream& stream, const GameCore::YieldTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fba0
IStream& operator>>(IStream& stream, GameCore::YieldTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::YieldTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d4fb10
OStream& operator<<(OStream& stream, const GameCore::AI::Control::ControlPriority& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fb40
IStream& operator>>(IStream& stream, GameCore::AI::Control::ControlPriority& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::AI::Control::ControlPriority>(raw);
    return stream;
}

} // namespace Serialization
