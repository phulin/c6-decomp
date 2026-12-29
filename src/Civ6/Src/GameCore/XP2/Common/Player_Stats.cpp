#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace Serialization {

static const int CurrentVersion = 27;

// Linux XP2 RVA 0x2b7c710
OStream& operator<<(OStream& stream, const GameCore::Player::Stats& value) {
    stream << CurrentVersion;
    stream << value.m_iMaxMeleeStrengthTrained;
    stream << value.m_iMaxRangedStrengthTrained;
    stream << value.m_iMaxBombardStrengthTrained;
    stream << value.m_iMilitaryStrength;
    stream << value.m_iMilitaryStrengthFromGold;
    stream << value.m_iAirMilitaryStrength;
    stream << value.m_iLandMilitaryStrength;
    stream << value.m_iNavalMilitaryStrength;
    stream << value.m_iBarbariansKilled;
    stream << value.m_iBarbarianCampsCleared;
    stream << value.m_iTilesPillaged;
    stream << value.m_iWMDCityHits;
    stream << value.m_iCitiesRevolted;
    stream << value.m_iCitiesAnnexed;
    stream << value.m_iTotalCitiesLostToDisloyalty;
    stream << value.m_iTotalCitiesGainedFromDisloyalty;
    stream << value.m_iTotalNumberOfAlliancesFormed;
    stream << value.m_iTotalNumberOfEmergencyAlliancesFormed;
    stream << value.m_iGoldSpentLevying;
    stream << value.m_iEmergenciesJoined;
    stream << value.m_iTotalGovernorsAppointed;
    stream << value.m_iTotalGovernorAssignments;
    stream << value.m_iDiplomaticVictoryPoints;
    stream << value.m_iLastTurnFavor;
    stream << value.m_iCurrentTurnFavor;
    stream << value.m_iLifetimeFavor;
    stream << value.m_xScienceVictoryPoints;
    stream << value.m_xScienceVictoryPointsPerTurn;
    WriteIndexHashArray(stream, &value.m_aiNumUnitsConstructed.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_aiNumProjectsAdvanced.get().front(),
                        GameCore::Definitions::GetProjectDefinitions());
    stream << value.m_aiWondersLostPlots;
    WriteIndexHashArray(stream, &value.m_axCachedYields.get().front(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteArray(stream, value.m_aRemovedFeatureCounts.get().data(), 64);
    WriteArray(stream, value.m_aNationalParkCounts.get().data(), 64);
    WriteArray(stream, value.m_aPlacedForestCounts.get().data(), 64);
    WriteArray(stream, value.m_aKnownWMDCounts.get().data(), 64);
    WriteArray(stream, value.m_aClearedBanditCampCounts.get().data(), 64);
    WriteArray(stream, value.m_aCityStateWarCounts.get().data(), 64);
    WriteArray(stream, value.m_aPlayersRevived.get().data(), 64);
    stream << value.m_FertilityAddedByDroughts;
    stream << value.m_TilesDamagedByDroughts;
    stream << value.m_PopulationLostByDroughts;
    stream << value.m_UnitsKilledByDroughts;
    stream << value.m_FertilityAddedByFloods;
    stream << value.m_TilesDamagedByFloods;
    stream << value.m_PopulationLostByFloods;
    stream << value.m_UnitsKilledByFloods;
    stream << value.m_FertilityAddedByStorms;
    stream << value.m_TilesDamagedByStorms;
    stream << value.m_PopulationLostByStorms;
    stream << value.m_UnitsKilledByStorms;
    stream << value.m_FertilityAddedByVolcanos;
    stream << value.m_TilesDamagedByVolcanos;
    stream << value.m_PopulationLostByVolcanos;
    stream << value.m_UnitsKilledByVolcanos;
    return stream;
}

// Linux XP2 RVA 0x2b7cb00
IStream& operator>>(IStream& stream, GameCore::Player::Stats& value) {
    int version;
    stream >> version;
    value.Reset();
    stream >> value.m_iMaxMeleeStrengthTrained;
    stream >> value.m_iMaxRangedStrengthTrained;
    stream >> value.m_iMaxBombardStrengthTrained;
    stream >> value.m_iMilitaryStrength;
    ReadVersioned(stream, value.m_iMilitaryStrengthFromGold, version, 9, 0);
    ReadVersioned(stream, value.m_iAirMilitaryStrength, version, 8, 0);
    ReadVersioned(stream, value.m_iLandMilitaryStrength, version, 4, 0);
    ReadVersioned(stream, value.m_iNavalMilitaryStrength, version, 4, 0);
    ReadVersioned(stream, value.m_iBarbariansKilled, version, 2, 0);
    ReadVersioned(stream, value.m_iBarbarianCampsCleared, version, 15, 0);
    ReadVersioned(stream, value.m_iTilesPillaged, version, 6, 0);
    ReadVersioned(stream, value.m_iWMDCityHits, version, 5, 0);
    ReadVersioned(stream, value.m_iCitiesRevolted, version, 16, 0);
    ReadVersioned(stream, value.m_iCitiesAnnexed, version, 19, 0);
    ReadVersioned(stream, value.m_iTotalCitiesLostToDisloyalty, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalCitiesGainedFromDisloyalty, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalNumberOfAlliancesFormed, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalNumberOfEmergencyAlliancesFormed, version, 17, 0);
    ReadVersioned(stream, value.m_iGoldSpentLevying, version, 22, 0);
    ReadVersioned(stream, value.m_iEmergenciesJoined, version, 22, 0);
    ReadVersioned(stream, value.m_iTotalGovernorsAppointed, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalGovernorAssignments, version, 17, 0);
    if (version >= 20 && version <= 26) {
        int points;
        stream >> points;
        if (version <= 25) points <<= 1;
        value.m_iDiplomaticVictoryPoints.edit() =
            TrackedValue(true, FixedPointT<8>(points));
    } else {
        ReadVersioned(stream, value.m_iDiplomaticVictoryPoints, version, 27,
                      TrackedValue(true, FixedPointT<8>(0)));
    }
    ReadVersioned(stream, value.m_iLastTurnFavor, version, 23, 0);
    ReadVersioned(stream, value.m_iCurrentTurnFavor, version, 23, 0);
    ReadVersioned(stream, value.m_iLifetimeFavor, version, 25, 0);
    ReadVersioned(stream, value.m_xScienceVictoryPoints, version, 21, 0);
    ReadVersioned(stream, value.m_xScienceVictoryPointsPerTurn, version, 21, 0);
    ReadIndexHashArray(stream, &value.m_aiNumUnitsConstructed.edit().front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArrayVersioned(stream, &value.m_aiNumProjectsAdvanced.edit().front(),
                                GameCore::Definitions::GetProjectDefinitions(), version,
                                3, 0);
    ReadVersioned(stream, value.m_aiWondersLostPlots, version, 18,
                  value.m_aiWondersLostPlots);
    ReadIndexHashArrayVersioned(stream, &value.m_axCachedYields.edit().front(),
                                GameCore::Definitions::GetYieldDefinitions(), version,
                                7, FixedPointT<8>(0));
    value.m_aRemovedFeatureCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aRemovedFeatureCounts.edit(), version, 10,
                  value.m_aRemovedFeatureCounts.get());
    value.m_aNationalParkCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aNationalParkCounts.edit(), version, 10,
                  value.m_aNationalParkCounts.get());
    value.m_aPlacedForestCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aPlacedForestCounts.edit(), version, 11,
                  value.m_aPlacedForestCounts.get());
    value.m_aKnownWMDCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aKnownWMDCounts.edit(), version, 12,
                  value.m_aKnownWMDCounts.get());
    value.m_aClearedBanditCampCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aClearedBanditCampCounts.edit(), version, 13,
                  value.m_aClearedBanditCampCounts.get());
    value.m_aCityStateWarCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aCityStateWarCounts.edit(), version, 14,
                  value.m_aCityStateWarCounts.get());
    ReadVersioned(stream, value.m_aPlayersRevived.edit(), version, 26,
                  value.m_aPlayersRevived.get());
    ReadVersioned(stream, value.m_FertilityAddedByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_FertilityAddedByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_FertilityAddedByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_FertilityAddedByVolcanos, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByVolcanos, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByVolcanos, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByVolcanos, version, 24, 0);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include <algorithm>

// Both terrain bit accesses in GetNumDifferentTerrainTypesForCities can unwind.

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b7dbc0
Stats::Stats(const GameCore::Player::Instance* player)
    : m_syncArchive(*this, AutoVariableString("PlayerStats"), AutoVariable::GetSyncManager()),
      m_iMaxMeleeStrengthTrained("m_iMaxMeleeStrengthTrained", m_syncArchive),
      m_iMaxRangedStrengthTrained("m_iMaxRangedStrengthTrained", m_syncArchive),
      m_iMaxBombardStrengthTrained("m_iMaxBombardStrengthTrained", m_syncArchive),
      m_iMilitaryStrength("m_iMilitaryStrength", m_syncArchive),
      m_iAirMilitaryStrength("m_iAirMilitaryStrength", m_syncArchive),
      m_iLandMilitaryStrength("m_iLandMilitaryStrength", m_syncArchive),
      m_iNavalMilitaryStrength("m_iNavalMilitaryStrength", m_syncArchive),
      m_iMilitaryStrengthFromGold("m_iMilitaryStrengthFromGold", m_syncArchive, 0, false),
      m_iBarbariansKilled("m_iBarbariansKilled", m_syncArchive),
      m_iBarbarianCampsCleared("m_iBarbarianCampsCleared", m_syncArchive),
      m_iTilesPillaged("m_iTilesPillaged", m_syncArchive),
      m_iCitiesRevolted("m_iCitiesRevolted", m_syncArchive),
      m_iCitiesAnnexed("m_iCitiesAnnexed", m_syncArchive),
      m_iWMDCityHits("m_iWMDCityHits", m_syncArchive),
      m_iTotalCitiesLostToDisloyalty("m_iTotalCitiesLostToDisloyalty", m_syncArchive),
      m_iTotalCitiesGainedFromDisloyalty("m_iTotalCitiesGainedFromDisloyalty", m_syncArchive),
      m_iTotalNumberOfAlliancesFormed("m_iTotalNumberOfAlliancesFormed", m_syncArchive),
      m_iTotalNumberOfEmergencyAlliancesFormed("m_iTotalNumberOfEmergencyAlliancesFormed", m_syncArchive),
      m_iGoldSpentLevying("m_iGoldSpentLevying", m_syncArchive),
      m_iEmergenciesJoined("m_iEmergenciesJoined", m_syncArchive),
      m_iDiplomaticVictoryPoints("m_iDiplomaticVictoryPoints", m_syncArchive),
      m_iTotalGovernorsAppointed("m_iTotalGovernorsAppointed", m_syncArchive),
      m_iTotalGovernorAssignments("m_iTotalGovernorAssignments", m_syncArchive),
      m_iLifetimeFavor("m_iLifetimeFavor", m_syncArchive),
      m_iCurrentTurnFavor("m_iCurrentTurnFavor", m_syncArchive),
      m_iLastTurnFavor("m_iLastTurnFavor", m_syncArchive),
      m_xScienceVictoryPoints("m_xScienceVictoryPoints", m_syncArchive),
      m_xScienceVictoryPointsPerTurn("m_xScienceVictoryPointsPerTurn", m_syncArchive),
      m_aiNumUnitsConstructed("m_aiNumUnitsConstructed", m_syncArchive),
      m_aiNumProjectsAdvanced("m_aiNumProjectsAdvanced", m_syncArchive),
      m_aiWondersLostPlots("m_aiWondersLostPlots", m_syncArchive),
      m_axCachedYields("m_axCachedYields", m_syncArchive),
      m_aRemovedFeatureCounts("m_aRemovedFeatureCounts", m_syncArchive),
      m_aNationalParkCounts("m_aNationalParkCounts", m_syncArchive),
      m_aPlacedForestCounts("m_aPlacedForestCounts", m_syncArchive),
      m_aKnownWMDCounts("m_aKnownWMDCounts", m_syncArchive),
      m_aClearedBanditCampCounts("m_aClearedBanditCampCounts", m_syncArchive),
      m_aCityStateWarCounts("m_aCityStateWarCounts", m_syncArchive),
      m_aPlayersRevived("m_aPlayersRevived", m_syncArchive),
      m_FertilityAddedByDroughts("m_FertilityAddedByDroughts", m_syncArchive),
      m_TilesDamagedByDroughts("m_TilesDamagedByDroughts", m_syncArchive),
      m_PopulationLostByDroughts("m_PopulationLostByDroughts", m_syncArchive),
      m_UnitsKilledByDroughts("m_UnitsKilledByDroughts", m_syncArchive),
      m_FertilityAddedByFloods("m_FertilityAddedByFloods", m_syncArchive),
      m_TilesDamagedByFloods("m_TilesDamagedByFloods", m_syncArchive),
      m_PopulationLostByFloods("m_PopulationLostByFloods", m_syncArchive),
      m_UnitsKilledByFloods("m_UnitsKilledByFloods", m_syncArchive),
      m_FertilityAddedByStorms("m_FertilityAddedByStorms", m_syncArchive),
      m_TilesDamagedByStorms("m_TilesDamagedByStorms", m_syncArchive),
      m_PopulationLostByStorms("m_PopulationLostByStorms", m_syncArchive),
      m_UnitsKilledByStorms("m_UnitsKilledByStorms", m_syncArchive),
      m_FertilityAddedByVolcanos("m_FertilityAddedByVolcanos", m_syncArchive),
      m_TilesDamagedByVolcanos("m_TilesDamagedByVolcanos", m_syncArchive),
      m_PopulationLostByVolcanos("m_PopulationLostByVolcanos", m_syncArchive),
      m_UnitsKilledByVolcanos("m_UnitsKilledByVolcanos", m_syncArchive),
      m_pPlayer(player) {}

// Linux XP2 RVA 0x2b7f6a0
void Stats::Initialize(GameCore::Player::Instance* pkPlayer) {
    m_pPlayer = pkPlayer;
    if (!pkPlayer->IsScratch()) {
        const ComponentID id(GetPlayer().GetID(), 0, ComponentID::PLAYER_STATS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
    m_aRemovedFeatureCounts.edit().assign(64, 0);
    m_aNationalParkCounts.edit().assign(64, 0);
    m_aPlacedForestCounts.edit().assign(64, 0);
    m_aKnownWMDCounts.edit().assign(64, 0);
    m_aClearedBanditCampCounts.edit().assign(64, 0);
    m_aCityStateWarCounts.edit().assign(64, 0);
    m_aPlayersRevived.edit().assign(64, 0);
    auto& signals = Context::Globals::GetGame()->GetSignals();
    m_onCityTransferred = signals.OnCityTransferred.Subscribe(
        Message::Slot(this, &Stats::OnCityTransferred));
    if (!pkPlayer->IsScratch()) {
        m_OnRandomEventDamageEventHandle = signals.OnRandomEventDamage.Subscribe(
            Message::Slot(this, &Stats::OnRandomEventDamage));
    }
    Reset();
}

// Linux XP2 RVA 0x2b7f910
void Stats::OnCityTransferred(const GameCore::City::Instance* city, GameCore::PlayerTypes toPlayer,
    GameCore::CityTransferTypes reason) {
    if (reason != GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) return;
    if (city->GetOwner() == m_pPlayer->GetID()) {
        ++m_iCitiesRevolted;
    } else if (toPlayer == m_pPlayer->GetID()) {
        ++m_iCitiesAnnexed;
    }
}

// Linux XP2 RVA 0x2b7f9c0
void Stats::OnRandomEventDamage(GameCore::RandomEventTypes eEvent,
    const GameCore::Game::PlayerRandomDamageArray& damages) {
    if (!GetPlayer().WasEverAlive() || GetPlayer().IsScratch()) return;
    const auto playerID = GetPlayer().GetID();
    const auto& defs_ = Definitions::GetRandomEventDefinitions();
    const auto* event = defs_.Find(static_cast<uint>(eEvent));
    if (!event) return;

    switch (event->GetEffectOperatorTypeHash()) {
    case 0x949223bau:
        m_FertilityAddedByDroughts.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByDroughts.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByDroughts.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByDroughts.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    case 0x4916dab4u:
        m_FertilityAddedByFloods.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByFloods.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByFloods.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByFloods.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    case 0xf927ed0au:
        m_FertilityAddedByStorms.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByStorms.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByStorms.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByStorms.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    case 0x31fbdf53u:
        m_FertilityAddedByVolcanos.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByVolcanos.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByVolcanos.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByVolcanos.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    }
}

// Linux XP2 RVA 0x2b7d5b0
void Stats::Reset() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_aiNumUnitsConstructed.edit().clear();
    m_aiNumUnitsConstructed.edit().resize(units.GetCount(), 0);
    const auto& projects = Definitions::GetProjectDefinitions();
    m_aiNumProjectsAdvanced.edit().clear();
    m_aiNumProjectsAdvanced.edit().resize(projects.GetCount(), 0);
    m_aiWondersLostPlots.edit().clear();
    m_axCachedYields.edit().clear();
    auto& cachedYields = m_axCachedYields.edit();
    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    cachedYields.resize(yieldCount, GameCore::FixedPoint(0));
    m_iMaxMeleeStrengthTrained = 0;
    m_iMaxRangedStrengthTrained = 0;
    m_iMaxBombardStrengthTrained = 0;
    m_iMilitaryStrength = 0;
    m_iMilitaryStrengthFromGold = 0;
    m_iAirMilitaryStrength = 0;
    m_iLandMilitaryStrength = 0;
    m_iNavalMilitaryStrength = 0;
    m_iBarbariansKilled = 0;
    m_iBarbarianCampsCleared = 0;
    m_iTilesPillaged = 0;
    m_iWMDCityHits = 0;
    m_iCitiesRevolted = 0;
    m_iCitiesAnnexed = 0;
    m_iTotalCitiesLostToDisloyalty = 0;
    m_iTotalCitiesGainedFromDisloyalty = 0;
    m_iTotalNumberOfAlliancesFormed = 0;
    m_iTotalNumberOfEmergencyAlliancesFormed = 0;
    m_iGoldSpentLevying = 0;
    m_iEmergenciesJoined = 0;
    m_iTotalGovernorsAppointed = 0;
    m_iTotalGovernorAssignments = 0;
    m_iDiplomaticVictoryPoints.edit() = TrackedValue(true, GameCore::FixedPoint(0));
    m_iLastTurnFavor = 0;
    m_iLifetimeFavor = 0;
    m_iCurrentTurnFavor = 0;
    m_xScienceVictoryPoints = GameCore::FixedPoint(0);
    m_xScienceVictoryPointsPerTurn = GameCore::FixedPoint(0);
    m_aRemovedFeatureCounts.edit().assign(64, 0);
    m_aNationalParkCounts.edit().assign(64, 0);
    m_aPlacedForestCounts.edit().assign(64, 0);
    m_aKnownWMDCounts.edit().assign(64, 0);
    m_aClearedBanditCampCounts.edit().assign(64, 0);
    m_aCityStateWarCounts.edit().assign(64, 0);
    m_aPlayersRevived.edit().assign(64, 0);
    m_FertilityAddedByDroughts = 0;
    m_TilesDamagedByDroughts = 0;
    m_PopulationLostByDroughts = 0;
    m_UnitsKilledByDroughts = 0;
    m_FertilityAddedByFloods = 0;
    m_TilesDamagedByFloods = 0;
    m_PopulationLostByFloods = 0;
    m_UnitsKilledByFloods = 0;
    m_FertilityAddedByStorms = 0;
    m_TilesDamagedByStorms = 0;
    m_PopulationLostByStorms = 0;
    m_UnitsKilledByStorms = 0;
    m_FertilityAddedByVolcanos = 0;
    m_TilesDamagedByVolcanos = 0;
    m_PopulationLostByVolcanos = 0;
    m_UnitsKilledByVolcanos = 0;
}

// Linux XP2 RVA 0x2b7f0e0
Stats::~Stats() {
    Uninitialize();
}

// Linux XP2 RVA 0x2b83690
TrackedValue & Stats::ChangeDiplomaticVictoryPoints() {
    return m_iDiplomaticVictoryPoints.edit();
}

// Linux XP2 RVA 0x2b801c0
GameCore::FixedPoint Stats::GetScienceVictoryPointsPerTurn() const {
    return m_xScienceVictoryPointsPerTurn.get();
}

// Linux XP2 RVA 0x2b81a70
int Stats::GetMaxMeleeStrengthTrained() const {
    return m_iMaxMeleeStrengthTrained.get();
}

// Linux XP2 RVA 0x2b835d0
int Stats::GetTotalCitiesLostToDisloyalty() const {
    return m_iTotalCitiesLostToDisloyalty.get();
}

// Linux XP2 RVA 0x2b835e0
int Stats::GetTotalCitiesGainedFromDisloyalty() const {
    return m_iTotalCitiesGainedFromDisloyalty.get();
}

// Linux XP2 RVA 0x2b835f0
int Stats::GetTotalNumberOfAlliancesFormed() const {
    return m_iTotalNumberOfAlliancesFormed.get();
}

// Linux XP2 RVA 0x2b83600
int Stats::GetTotalNumberOfEmergencyAlliancesFormed() const {
    return m_iTotalNumberOfEmergencyAlliancesFormed.get();
}

// Linux XP2 RVA 0x2b83610
int Stats::GetGoldSpentLevying() const {
    return m_iGoldSpentLevying.get();
}

// Linux XP2 RVA 0x2b83620
void Stats::ChangeGoldSpentLevying(int iDelta) {
    m_iGoldSpentLevying += iDelta;
}

// Linux XP2 RVA 0x2b83640
int Stats::GetEmergenciesJoined() const {
    return m_iEmergenciesJoined.get();
}

// Linux XP2 RVA 0x2b83650
void Stats::ChangeEmergenciesJoined(int iDelta) {
    m_iEmergenciesJoined += iDelta;
}

// Linux XP2 RVA 0x2b83680
const TrackedValue & Stats::GetDiplomaticVictoryPoints() const {
    return m_iDiplomaticVictoryPoints.get();
}

// Linux XP2 RVA 0x2b837f0
GameCore::FixedPoint Stats::GetScienceVictoryPoints() const {
    return m_xScienceVictoryPoints.get();
}

// Linux XP2 RVA 0x2b83810
void Stats::ChangeScienceVictoryPointsPerTurn(GameCore::FixedPoint xDelta) {
    m_xScienceVictoryPointsPerTurn += xDelta;
}

// Linux XP2 RVA 0x2b838c0
int Stats::GetTotalGovernorsAppointed() const {
    return m_iTotalGovernorsAppointed.get();
}

// Linux XP2 RVA 0x2b838d0
int Stats::GetTotalGovernorAssignments() const {
    return m_iTotalGovernorAssignments.get();
}

// Linux XP2 RVA 0x2b838e0
int Stats::GetFertilityAddedByDroughts() const {
    return m_FertilityAddedByDroughts.get();
}

// Linux XP2 RVA 0x2b838f0
int Stats::GetTilesDamagedByDroughts() const {
    return m_TilesDamagedByDroughts.get();
}

// Linux XP2 RVA 0x2b83900
int Stats::GetPopulationLostByDroughts() const {
    return m_PopulationLostByDroughts.get();
}

// Linux XP2 RVA 0x2b83910
int Stats::GetUnitsKilledByDroughts() const {
    return m_UnitsKilledByDroughts.get();
}

// Linux XP2 RVA 0x2b83920
int Stats::GetFertilityAddedByFloods() const {
    return m_FertilityAddedByFloods.get();
}

// Linux XP2 RVA 0x2b83930
int Stats::GetTilesDamagedByFloods() const {
    return m_TilesDamagedByFloods.get();
}

// Linux XP2 RVA 0x2b83940
int Stats::GetPopulationLostByFloods() const {
    return m_PopulationLostByFloods.get();
}

// Linux XP2 RVA 0x2b83950
int Stats::GetUnitsKilledByFloods() const {
    return m_UnitsKilledByFloods.get();
}

// Linux XP2 RVA 0x2b83960
int Stats::GetFertilityAddedByStorms() const {
    return m_FertilityAddedByStorms.get();
}

// Linux XP2 RVA 0x2b83970
int Stats::GetTilesDamagedByStorms() const {
    return m_TilesDamagedByStorms.get();
}

// Linux XP2 RVA 0x2b83980
int Stats::GetPopulationLostByStorms() const {
    return m_PopulationLostByStorms.get();
}

// Linux XP2 RVA 0x2b83990
int Stats::GetUnitsKilledByStorms() const {
    return m_UnitsKilledByStorms.get();
}

// Linux XP2 RVA 0x2b839a0
int Stats::GetFertilityAddedByVolcanos() const {
    return m_FertilityAddedByVolcanos.get();
}

// Linux XP2 RVA 0x2b839b0
int Stats::GetTilesDamagedByVolcanos() const {
    return m_TilesDamagedByVolcanos.get();
}

// Linux XP2 RVA 0x2b839c0
int Stats::GetPopulationLostByVolcanos() const {
    return m_PopulationLostByVolcanos.get();
}

// Linux XP2 RVA 0x2b839d0
int Stats::GetUnitsKilledByVolcanos() const {
    return m_UnitsKilledByVolcanos.get();
}

// Linux XP2 RVA 0x2b848a0
int Stats::GetMetOtherPlayerPlotFeatureRemovedCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aRemovedFeatureCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84920
int Stats::GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aNationalParkCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b849e0
int Stats::GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aPlacedForestCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84a90
int Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aKnownWMDCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84b60
int Stats::GetMetOtherPlayerClearedBanditCampCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aClearedBanditCampCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84b80
void Stats::AddWonderLostPlot(int iPlotIndex) {
    m_aiWondersLostPlots.edit().push_back(iPlotIndex);
}

// Linux XP2 RVA 0x2b7f670
void Stats::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_onCityTransferred.Unsubscribe();
    m_OnRandomEventDamageEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2b80b90
int Stats::GetNumBuildingsOfType(GameCore::BuildingTypes eBuilding) const {
    return GetPlayer().GetCities().GetNumBuildings(eBuilding);
}

// Linux XP2 RVA 0x2b81a80
int Stats::GetMaxRangedStrengthTrained() const {
    const int minimum = Context::Globals::GetParameters()->COMBAT_MINIMUM_CITY_STRIKE_STRENGTH();
    const int strength = m_iMaxRangedStrengthTrained.get();
    if (strength < minimum) return minimum;
    return strength;
}

// Linux XP2 RVA 0x2b81c30
void Stats::UpdateMaxBombardStrengthTrained(int iNewUnitStrength) {
    if (iNewUnitStrength > m_iMaxBombardStrengthTrained.get()) m_iMaxBombardStrengthTrained = iNewUnitStrength;
}

// Linux XP2 RVA 0x2b83670
int Stats::GetNewFavor() const {
    return m_iCurrentTurnFavor.get() - m_iLastTurnFavor.get();
}

// Linux XP2 RVA 0x2b84ba0
bool Stats::IsWonderLostPlot(int iPlotIndex) const {
    const auto& entries = m_aiWondersLostPlots.get();
    return eastl::find(entries.begin(), entries.end(), iPlotIndex) != entries.end();
}

// Linux XP2 RVA 0x2b80280
int Stats::GetNumCities() const {
    return GetPlayer().GetCities().GetList().Size();
}

// Linux XP2 RVA 0x2b802a0
int Stats::GetPopulation() const {
    uint total = 0;
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        total += it->GetPopulation();
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2b80a10
int Stats::GetNumCivicsCulturevated() const {
    return !m_pPlayer ? 0 : GetPlayer().GetCulture().GetNumCivicsCompleted(false);
}

// Linux XP2 RVA 0x2b80ad0
int Stats::GetNumTechsResearched() const {
    return !m_pPlayer ? 0 : GetPlayer().GetTechs().GetNumTechsResearched(false);
}

// Linux XP2 RVA 0x2b81ab0
int Stats::GetMilitaryStrength(DomainTypes eDomain, bool includeGold) const {
    if (eDomain == DomainTypes::DOMAIN_SEA) {
        return m_iNavalMilitaryStrength.get();
    } else {
        if (eDomain == DomainTypes::DOMAIN_AIR) {
            return m_iAirMilitaryStrength.get();
        } else {
            if (eDomain == DomainTypes::DOMAIN_LAND) return m_iLandMilitaryStrength.get();
        }
    }
    uint strengthFromGold = (!includeGold) ? static_cast<uint>(m_iMilitaryStrengthFromGold.get()) : 0;
    return static_cast<int>(static_cast<uint>(m_iMilitaryStrength.get()) - strengthFromGold);
}

// Linux XP2 RVA 0x2b81bf0
void Stats::UpdateMaxMeleeStrengthTrained(int iNewUnitStrength) {
    if (iNewUnitStrength > m_iMaxMeleeStrengthTrained.get()) m_iMaxMeleeStrengthTrained = iNewUnitStrength;
}

// Linux XP2 RVA 0x2b81c10
void Stats::UpdateMaxRangedStrengthTrained(int iNewUnitStrength) {
    if (iNewUnitStrength > m_iMaxRangedStrengthTrained.get()) m_iMaxRangedStrengthTrained = iNewUnitStrength;
}

// Linux XP2 RVA 0x2b826f0
void Stats::ProjectAdvanced(ProjectTypes eProject) {
    IncrementNumProjectsAdvanced(eProject);
}

// Linux XP2 RVA 0x2b83580
FixedPoint Stats::GetTourism() const {
    return CalculateTourism(false).Value();
}

// Linux XP2 RVA 0x2b81d00
int Stats::GetNumUnitsConstructed(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    int count = 0;
    if (index >= 0) {
        if (index < static_cast<int>(m_aiNumUnitsConstructed.get().size())) count = m_aiNumUnitsConstructed.get()[static_cast<uint>(index)];
    }
    return count;
}

// Linux XP2 RVA 0x2b82740
int Stats::GetNumProjectsAdvanced(ProjectTypes eProject) const {
    const int index = static_cast<int>(eProject);
    int count = 0;
    if (index >= 0) {
        if (index < static_cast<int>(m_aiNumProjectsAdvanced.get().size())) count = m_aiNumProjectsAdvanced.get()[static_cast<uint>(index)];
    }
    return count;
}

// Linux XP2 RVA 0x2b80880
int Stats::GetOverallHappiness() const {
    uint total = 0;
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        total += static_cast<uint>(it->GetGrowth().GetHappiness());
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2b80bb0
int Stats::GetNumBuildingsCompleted() const {
    uint total = 0;
    for (const auto* building : Definitions::GetBuildingDefinitions()) {
        const auto type = BuildingTypes(building->GetCollectionIndex());
        total += std::max(GetPlayer().GetCities().GetNumBuildings(type), 0);
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2b813c0
int Stats::GetNumReligiousUnits(bool includeHealers) const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetReligion().GetSpreadCharges() > 0 && !it->IsDelayedDeath()) {
            ++count;
        } else if (includeHealers && it->GetReligion().GetReligiousHealCharges() > 0 && !it->IsDelayedDeath()) {
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b83210
int Stats::GetNumGreatPeopleEarned() const {
    return Game::GreatPeople::Get().GetNumPeopleReceived(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b811e0
int Stats::GetNumCombatUnits() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b812c0
int Stats::GetNumLandUnits() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_LAND) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81970
int Stats::GetNumNavalUnits() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_SEA) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b814f0
int Stats::GetNumCorps() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_LAND) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::CORPS_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81610
int Stats::GetNumArmy() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_LAND) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::ARMY_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81850
int Stats::GetNumArmada() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_SEA) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::ARMY_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81af0
void Stats::UnitConstructed(Unit::Instance * pkUnit) {
    if (IsUnitAffectMaxStrengthStats(pkUnit->GetType())) {
        UpdateMaxMeleeStrengthTrained(pkUnit->GetCombat(false));
        UpdateMaxRangedStrengthTrained(pkUnit->GetRangedCombat());
        UpdateMaxBombardStrengthTrained(pkUnit->GetBombardCombat());
    }
    IncrementNumUnitsConstructed(pkUnit->GetType());
}

// Linux XP2 RVA 0x2b81c90
void Stats::UnitUpgraded(Unit::Instance * pkUnit) {
    if (!IsUnitAffectMaxStrengthStats(pkUnit->GetType())) return;
    UpdateMaxMeleeStrengthTrained(pkUnit->GetCombat(false));
    UpdateMaxRangedStrengthTrained(pkUnit->GetRangedCombat());
    UpdateMaxBombardStrengthTrained(pkUnit->GetBombardCombat());

}

// Linux XP2 RVA 0x2b82050
int Stats::GetNumWMDsOfType(GameCore::WMDTypes eWMD) const {
    (void)Definitions::GetWMDDefinitions();
    return GetPlayer().GetWMDs().GetWMDs()[int(eWMD)];
}

// Linux XP2 RVA 0x2b820a0
void Stats::ChangeWMDCityHits(int iDelta) {
    m_iWMDCityHits = int(unsigned(m_iWMDCityHits.get()) + unsigned(iDelta));
    Context::Globals::GetGame()->GetSignals().OnWMDCityHitsChanged.Dispatch(&GetPlayer(), m_iWMDCityHits.get());
}

// Linux XP2 RVA 0x2b837a0
void Stats::SendDiploVPSignal(int iChangeAmount, bool bFromResolution) {
    Context::Globals::GetGame()->GetSignals().OnDiplomaticVPChanged.Dispatch(
        GetPlayer().GetID(), iChangeAmount, bFromResolution);
}

// Linux XP2 RVA 0x2b80080
GameCore::FixedPoint Stats::GetYield(GameCore::YieldTypes eYield, bool useChachedValue) const {
    if (useChachedValue) return m_axCachedYields.get().at(static_cast<size_t>(eYield));

    GameCore::FixedPoint value(0);
    if (int(eYield) != -1) {
        for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
            value = value + city->GetYield(eYield);
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b801e0
void Stats::ChangeScienceVictoryPoints(GameCore::FixedPoint xDelta) {
    m_xScienceVictoryPoints += xDelta;
    GameCore::FixedPoint zero(0);
    if (xDelta != zero) {
        Context::Globals::GetGame()->GetSignals().OnScienceVPChanged.Dispatch(GetPlayer().GetID());
    }
}

// Linux XP2 RVA 0x2b836a0
void Stats::ChangeDiplomaticVictoryPointsBasedOnTooltip(std::string sTooltip, int iChangeAmount) {
    const auto id = GameCore::Utilities::MakeHash(sTooltip.c_str());
    const auto prior = m_iDiplomaticVictoryPoints.edit().DeleteSteps(id, false);
    m_iDiplomaticVictoryPoints.edit().AddStep(
        prior + GameCore::FixedPoint(iChangeAmount), id, 0, sTooltip.c_str(),
        (prior + GameCore::FixedPoint(iChangeAmount)).AsInt());
    SendDiploVPSignal(iChangeAmount, false);
}

// Linux XP2 RVA 0x2b83350
GameAttribute Stats::CalculateTourism(bool bIncludeSteps) const {
    GameAttribute tourism(bIncludeSteps, GameCore::FixedPoint(0), GameCore::FixedPoint(0));
    TrackedValue fromCities(false, GameCore::FixedPoint(0));
    const auto& kPlayerCities = GetPlayer().GetCities();
    for (auto city = kPlayerCities.Begin(); city != kPlayerCities.End(); ++city) {
        if (!city->IsDelayedDeath()) {
            fromCities.AddStep(GameCore::FixedPoint(city->GetCulture().GetTourism()), city->GetName());
        }
    }
    tourism.Base().AddStep(std::move(fromCities), "LOC_PLAYER_YIELD_CULTURE_FROM_CITIES");
    if (tourism.Value() != GameCore::FixedPoint(0)) {
        tourism.Modifier().AddStep(
            GameCore::FixedPoint(100) * GetPlayer().GetDiplomacy().GetTourismFromAlliances() / tourism.Value(),
            "LOC_PLAYER_YIELD_CULTURE_FROM_ALLIANCES");
    }
    return tourism;
}

// Linux XP2 RVA 0x2b80370
int Stats::GetNumImprovedTiles() const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (plot->GetOwner() != GetPlayer().GetID()) continue;
        if (int(plot->GetCityAttributes().GetDistrictType()) != -1) continue;
        const auto camp = map->GetImprovementBuilder().GetBarbarianCampImprovement();
        const auto improvement = plot->GetImprovementType();
        if (improvement != ImprovementTypes::NO_IMPROVEMENT
            && plot->GetImprovementType() != camp && !plot->IsImprovementPillaged()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80470
int Stats::GetNumDifferentTerrainTypesForCities() const {
    int iReturnValue = 0;
    const int iTerrainClassCount = Definitions::GetTerrainClassDefinitions().GetCount();
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> aTerrainClasses;
    aTerrainClasses.resize(static_cast<uint>(iTerrainClassCount), false);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        if (it->GetPlot() != nullptr) {
            const TerrainTypes eTerrain = it->GetPlot()->GetTerrainType();
            const auto& terrains = Definitions::GetTerrainDefinitions();
            const auto* terrain = terrains.Find(static_cast<uint>(eTerrain));
            if (terrain) {
                const auto& terrainClasses = terrain->GetTerrainClasses();
                for (const auto& terrainClass : terrainClasses) {
                    const int iIndex = static_cast<int>(terrainClass->GetCollectionIndex());
                    aTerrainClasses[static_cast<size_t>(iIndex)] = true;
                }
            }
        }
    }
    for (int i = 0; i < iTerrainClassCount; ++i) {
        if (aTerrainClasses[static_cast<size_t>(i)]) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b80770
int Stats::GetNumOwnedTiles() const {
    int iReturnValue = 0;
    const auto* pMap = Context::Globals::GetMap();
    const int plotCount = pMap->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* pPlot = pMap->GetPlotUnchecked(i);
        if (pPlot->GetOwner() == GetPlayer().GetID()) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b80640
int Stats::GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const {
    int count = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        const PlotCoord location = city->GetLocation();
        const auto* plot = Map::GetInstance().GetPlot(location);
        const auto* landmass = plot->GetLandmass();
        if (landmass->GetPlotCount() < iMinSize) continue;
        if (landmass->GetPlotCount() <= iMaxSize) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b807f0
int Stats::GetNumOwnedCoastalLandTiles() const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (plot->GetOwner() == GetPlayer().GetID() && plot->IsCoastalLand(-1)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80950
int Stats::GetNumUnpillagedImprovements() const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    auto improvementPlots = GetPlayer().GetImprovements().GetImprovementPlots();
    for (auto plot = improvementPlots.begin(); plot != improvementPlots.end(); ++plot) {
        if (!map->GetPlot(*plot)->IsImprovementPillaged()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82640
int Stats::GetNumImprovementsOfType(GameCore::ImprovementTypes eImprovement) const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (plot->GetOwner() != GetPlayer().GetID()) continue;
        if (plot->GetImprovementType() != eImprovement) continue;
        if (!plot->IsImprovementPillaged()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82100
int Stats::GetNumDistrictsOfType(GameCore::DistrictTypes eDistrict, bool bIncludeUnderConstruction,
    bool bIncludeCivUnique, bool bIsIncludePillaged) const {
    int iReturnValue = 0;
    const auto& districts = GetPlayer().GetDistricts().GetList();
    for (auto it = districts.Begin(); it != districts.End(); it++) {
        if (it->GetType() != eDistrict) {
            if (!bIncludeCivUnique) continue;
            const DistrictTypes districtType = it->GetType();
            if (districtType != GetPlayer().GetDistricts().GetBuildDistrict(eDistrict)) continue;
        }
        if (it->IsComplete() || bIncludeUnderConstruction) {
            if (!it->IsPillaged() || bIsIncludePillaged) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82250
int Stats::GetNumDistrictsCompleted(bool bSpecialtyDistrictsOnly, bool bIncludeCivUnique) const {
    int iReturnValue = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (bSpecialtyDistrictsOnly && !Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        const int iNumCreated = GetNumDistrictsOfType(type, false, bIncludeCivUnique, true);
        iReturnValue += std::max(0, iNumCreated);
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82300
int Stats::GetNumDistrictsPossible() const {
    int count = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        count += city->GetDistricts().GetNumAllowedDistricts();
    }
    return count;
}

// Linux XP2 RVA 0x2b823d0
int Stats::GetNumUniqueDistrictsCompleted(bool bSpecialtyDistrictsOnly) const {
    int count = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (bSpecialtyDistrictsOnly && !Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        if (GetNumDistrictsOfType(type, false, false, true) > 0) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82470
int Stats::GetNumUniqueDistrictsAvailable(bool bSpecialtyDistrictsOnly) const {
    int iReturnValue = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (bSpecialtyDistrictsOnly && !Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        if (GetPlayer().GetDistricts().HaveTechAndCivicToZone(type, nullptr)
            && GetPlayer().GetDistricts().CanEverZone(type)) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82780
int Stats::GetNumCitiesFollowingReligion(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b828b0
int Stats::GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const {
    int count = 0;
    if (int(eReligion) != -1) {
        for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b829a0
int Stats::GetNumFollowers(bool bMustHaveFoundedReligion, bool bMustHaveMajorityReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) {
                iReturnValue += city->GetReligion().GetNumFollowers(eReligion);
            } else if (bMustHaveMajorityReligion) {
                iReturnValue += city->GetReligion().GetNumFollowers(eReligion);
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82b40
int Stats::GetNumForeignCitiesFollowingReligion(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        if (player->GetID() == GetPlayer().GetID()) continue;
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82cd0
int Stats::GetNumForeignFollowers(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        if (player->GetID() == GetPlayer().GetID()) continue;
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            iReturnValue += city->GetReligion().GetNumFollowers(eReligion);
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82e60
int Stats::GetNumBeliefsInReligion() const {
    const auto* religion = GetPlayer().GetReligion().GetReligionCreated();
    return religion ? static_cast<int>(religion->m_Beliefs.size()) : 0;
}

// Linux XP2 RVA 0x2b82e90
int Stats::GetNumDistrictsFollowingReligion(GameCore::DistrictTypes eDistrict, bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() != eReligion) continue;
            iReturnValue += city->GetDistricts().GetNumDistrictsOfType(eDistrict, true, true);
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82ff0
int Stats::GetNumCitiesFollowingReligionWithWonder(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion && city->GetBuildings().HasAnyWonders()) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b83140
int Stats::GetNumHolySitesFollowingReligion(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        const auto* city = player->GetReligion().GetHolyCity();
        if (city && city->GetReligion().GetMajorityReligion() == eReligion) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b83240
int Stats::GetNumGreatWorks() const {
    int iReturnValue = 0;
    const auto& kPlayerCities = GetPlayer().GetCities();
    for (auto cityIt = kPlayerCities.Begin(); cityIt != kPlayerCities.End(); ++cityIt) {
        ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0>> kList;
        Context::Globals::GetPlayer(GetPlayer().GetID()).GetCulture().GetGreatWorksInCity(cityIt->GetID(), kList);
        iReturnValue += static_cast<int>(kList.size());
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b84830
void Stats::OnPlayerRemovedPlotFeature(GameCore::Map::Plot::Instance* pPlot, GameCore::FeatureTypes) {
    const GameCore::PlayerTypes owner = pPlot->GetOwner();
    if (GetPlayer().GetID() == owner) return;
    if (!GetPlayer().GetDiplomacy().HasMet(owner)) return;
    ++m_aRemovedFeatureCounts.edit()[static_cast<size_t>(owner)];
}

// Linux XP2 RVA 0x2b848c0
void Stats::OnNationalParkConstructed(GameCore::PlayerTypes constructingPlayer, GameCore::PlotCoord) {
    if (GetPlayer().GetID() == constructingPlayer) return;
    if (!GetPlayer().GetDiplomacy().HasMet(constructingPlayer)) return;
    ++m_aNationalParkCounts.edit()[static_cast<size_t>(constructingPlayer)];
}

// Linux XP2 RVA 0x2b84950
void Stats::OnPlayerPlacedForest(GameCore::Map::Plot::Instance* pPlot, GameCore::FeatureTypes placedFeatureType) {
    const auto* forest = Definitions::GetFeatureDefinitions().Find(0x0a220944u);
    if (static_cast<int>(placedFeatureType) != static_cast<int>(forest->GetCollectionIndex())) return;
    const GameCore::PlayerTypes owner = pPlot->GetOwner();
    if (GetPlayer().GetID() == owner) return;
    if (!GetPlayer().GetDiplomacy().HasMet(owner)) return;
    ++m_aPlacedForestCounts.edit()[static_cast<size_t>(owner)];
}

// Linux XP2 RVA 0x2b84ab0
void Stats::OnPlayerClearedBanditCamp(GameCore::ImprovementTypes impType, const GameCore::Unit::Instance* pUnit) {
    if (GetPlayer().GetID() == pUnit->GetOwner()) return;
    const auto camp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (camp == GameCore::ImprovementTypes(-1) || impType != camp) return;
    if (!GetPlayer().GetDiplomacy().HasMet(pUnit->GetOwner())) return;
    ++m_aClearedBanditCampCounts.edit()[static_cast<size_t>(pUnit->GetOwner())];
}

// Linux XP2 RVA 0x2b82530
GameCore::FixedPoint Stats::GetAverageNumConstructableDistricts() const {
    int iBuildableDistricts = 0;
    int iDistrictsConstructed = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (!Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        if (!GetPlayer().GetDistricts().HaveTechAndCivicToZone(type, nullptr)
            || !GetPlayer().GetDistricts().CanEverZone(type)) continue;
        ++iBuildableDistricts;
        iDistrictsConstructed += GetNumDistrictsOfType(type, false, false, true);
    }
    if (iBuildableDistricts == 0) return GameCore::FixedPoint(0);
    return GameCore::FixedPoint(static_cast<float>(iDistrictsConstructed) / static_cast<float>(iBuildableDistricts));
}

// Linux XP2 RVA 0x2b83850
GameCore::FixedPoint Stats::GetScienceVictoryPointsTotalNeeded() const {
    GameCore::FixedPoint xNeeded(Context::Globals::GetParameters()->SCIENCE_VICTORY_POINTS_REQUIRED());
    xNeeded = Rules::Economic::Get().AdjustForGameSpeed(xNeeded);
    return xNeeded;
}

// Linux XP2 RVA 0x2b842f0
int Stats::CalculateImprovedTilePercentage() const {
    GameCore::Map::Instance* kMap = Context::Globals::EditMap();
    GameCore::Map::CityPlots& kMapCityPlots = kMap->GetCityPlots();
    GameCore::FixedPoint numPlots(0);
    GameCore::FixedPoint numImprovedPlots(0);
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        GameCore::Map::CityPlotArray kPlots;
        kMapCityPlots.GetPurchasedPlots(city->GetComponentID(), kPlots);
        numPlots = numPlots + GameCore::FixedPoint(static_cast<int>(kPlots.size()));
        const auto& cityDistricts = city->GetDistricts();
        for (const int kCityPlot : kPlots) {
            const auto* district = cityDistricts.GetDistrictAt(kCityPlot);
            const auto* pkPlot = kMap->GetPlot(kCityPlot);
            if (!district && !pkPlot->IsNaturalWonder() && !pkPlot->IsMountain()) {
                const ImprovementTypes improvtype = pkPlot->GetImprovementType();
                if (improvtype != ImprovementTypes::NO_IMPROVEMENT) {
                    numImprovedPlots = numImprovedPlots + GameCore::FixedPoint(1);
                }
            } else {
                numPlots = numPlots - GameCore::FixedPoint(1);
            }
        }
    }
    if (numPlots <= GameCore::FixedPoint(0)) return 0;
    return (numImprovedPlots / numPlots * GameCore::FixedPoint(100)).AsInt();
}

// Linux XP2 RVA 0x2b80a40
int Stats::GetNumCivicsCulturevatedPerEra(GameCore::EraTypes eEra) const {
    if (!m_pPlayer) return 0;
    int count = 0;
    const auto& culture = m_pPlayer->GetCulture();
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (era) {
        for (const auto* civic : era->GetCivicCollectionReference()) {
            if (culture.HasCivic(CivicTypes(civic->GetCollectionIndex()))) ++count;
        }
        return count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80b00
int Stats::GetNumTechnologiesResearchedPerEra(GameCore::EraTypes eEra) const {
    if (!m_pPlayer) return 0;
    int count = 0;
    const auto& techs = m_pPlayer->GetTechs();
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (era) {
        for (const auto* technology : era->GetTechCollectionReference()) {
            if (techs.HasTech(TechTypes(technology->GetCollectionIndex()))) ++count;
        }
        return count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80c40
int Stats::GetNumWonders() const {
    int iReturnValue = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        const auto& kBuildingTypes = Definitions::GetBuildingDefinitions();
        auto building = kBuildingTypes.begin();
        const auto buildingEnd = kBuildingTypes.end();
        for (; building != buildingEnd; ++building) {
            const BuildingTypes eBuilding = static_cast<BuildingTypes>((*building)->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(eBuilding) && (*building)->IsIsWonder()) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b80d70
int Stats::GetNumThemedBuildings() const {
    int count = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        for (const auto* building : Definitions::GetBuildingDefinitions()) {
            const BuildingTypes type = static_cast<BuildingTypes>(building->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(type) && city->GetBuildings().IsBuildingThemedCorrectly(type)) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b80eb0
int Stats::GetNumUnitsOfType(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation,
    bool bIncludeLevied, bool bIncludeInTraining) const {
    int count = 0;
    for (auto unit = GetPlayer().GetUnits().Begin(); unit != GetPlayer().GetUnits().End(); ++unit) {
        if (unit->GetType() != eUnit || unit->IsDelayedDeath()) continue;
        if (!bIncludeLevied && unit->IsLevied()) continue;
        const auto formation = unit->GetMilitaryFormation();
        if (static_cast<int>(formation) == -1 && !static_cast<int>(eMilitaryFormation)) {
            ++count;
        } else if (unit->GetMilitaryFormation() == eMilitaryFormation) {
            ++count;
        }
    }
    if (bIncludeInTraining) {
        for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
            if (city->GetBuildQueue().GetCurrentProductionUnit() == eUnit) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b810c0
int Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes eClass) const {
    const auto& unitDefs = Definitions::GetUnitDefinitions();
    int count = 0;
    for (auto unit = GetPlayer().GetUnits().Begin(); unit != GetPlayer().GetUnits().End(); ++unit) {
        if (unit->IsDelayedDeath()) continue;
        const auto* definition = unitDefs.At(static_cast<uint>(unit->GetType()));
        const auto* promotionClass = definition->GetPromotionClassReference();
        if (promotionClass && static_cast<int>(promotionClass->GetCollectionIndex()) == int(eClass)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b7fe40
int Stats::CalculateMilitaryStrength(GameCore::DomainTypes eDomain) const {
    GameCore::FixedPoint powerTotal(0);
    for (auto unit = GetPlayer().GetUnits().Begin(); unit != GetPlayer().GetUnits().End(); ++unit) {
        if (int(eDomain) != -1 && eDomain != unit->GetDomain()) continue;
        const GameCore::FixedPoint power(unit->GetCombat(false) > unit->GetRangedCombat()
            ? unit->GetCombat(false) : unit->GetRangedCombat());
        powerTotal += power * GameCore::FixedPoint(unit->GetMaxDamage() - unit->GetDamage())
            / GameCore::FixedPoint(unit->GetMaxDamage());
    }
    if (int(eDomain) == -1) {
        powerTotal += GetPlayer().GetTreasury().GetGoldBalance() / GameCore::FixedPoint(12);
    }
    return powerTotal.AsInt();
}

// Linux XP2 RVA 0x2b7fc20
void Stats::DoTurnActivate() {
    m_iMilitaryStrength = CalculateMilitaryStrength(DomainTypes(-1));
    m_iAirMilitaryStrength = CalculateMilitaryStrength(DomainTypes::DOMAIN_AIR);
    m_iLandMilitaryStrength = CalculateMilitaryStrength(DomainTypes::DOMAIN_LAND);
    m_iNavalMilitaryStrength = CalculateMilitaryStrength(DomainTypes::DOMAIN_SEA);
    m_iMilitaryStrengthFromGold.edit() = (GetPlayer().GetTreasury().GetGoldBalance()
        / GameCore::FixedPoint(12)).AsInt();
    for (const auto& yieldDef : Definitions::GetYieldDefinitions()) {
        m_axCachedYields.edit()[yieldDef->GetCollectionIndex()] = GetYield(
            static_cast<YieldTypes>(yieldDef->GetCollectionIndex()), false);
    }
    m_iLastTurnFavor = m_iCurrentTurnFavor;
    m_iCurrentTurnFavor = Congress::Get(GetPlayer().GetID()).GetDiplomaticFavor();
    m_iLifetimeFavor.edit() += std::max(0, m_iCurrentTurnFavor.get() - m_iLastTurnFavor.get());
    if (GameCore::FixedPoint(0) != GetScienceVictoryPointsPerTurn()) {
        ChangeScienceVictoryPoints(GetScienceVictoryPointsPerTurn());
    }
}

// Linux XP2 RVA 0x2b81d40
GameCore::UnitTypes Stats::GetBestUnitOfPromotionClass(GameCore::UnitPromotionClassTypes eClass) const {
    UnitTypes eReturnUnit = UnitTypes(-1);
    int iMaxStrength = 0;
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    const auto end = unitDefinitions.end();
    auto it = unitDefinitions.begin();
    for (; end != it; ++it) {
        if (!m_pPlayer->GetUnits().CanEverTrain(
                static_cast<UnitTypes>((*it)->GetCollectionIndex())) || (*it)->IsMustPurchase()) continue;
        const auto* promotionClass = (*it)->GetPromotionClassReference();
        if (!promotionClass || int(promotionClass->GetCollectionIndex()) != int(eClass)) continue;
        if ((*it)->GetPrereqTechReference()
            && !m_pPlayer->GetTechs().HasTech(TechTypes((*it)->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        if ((*it)->GetPrereqCivicReference()
            && !m_pPlayer->GetCulture().HasCivic(CivicTypes((*it)->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        const int iStrength = std::max((*it)->GetCombat(), (*it)->GetRangedCombat());
        if (iStrength >= iMaxStrength) {
            iMaxStrength = iStrength;
            eReturnUnit = static_cast<UnitTypes>((*it)->GetCollectionIndex());
        }
    }
    return eReturnUnit;
}

// Linux XP2 RVA 0x2b81ed0
GameCore::UnitTypes Stats::GetBestUnitOfDomain(GameCore::DomainTypes eDomain) const {
    UnitTypes eReturnUnit = UnitTypes(-1);
    int iMaxStrength = 0;
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    const auto end = unitDefinitions.end();
    auto it = unitDefinitions.begin();
    for (; end != it; ++it) {
        if (!m_pPlayer->GetUnits().CanEverTrain(
                static_cast<UnitTypes>((*it)->GetCollectionIndex())) || (*it)->IsMustPurchase()) continue;
        if (Definition::Utility::NameToDomainType((*it)->GetDomainHash()) != eDomain) continue;
        if ((*it)->GetPrereqTechReference()
            && !m_pPlayer->GetTechs().HasTech(TechTypes((*it)->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        if ((*it)->GetPrereqCivicReference()
            && !m_pPlayer->GetCulture().HasCivic(CivicTypes((*it)->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        const int iStrength = std::max((*it)->GetCombat(), (*it)->GetRangedCombat());
        if (iStrength >= iMaxStrength) {
            iMaxStrength = iStrength;
            eReturnUnit = static_cast<UnitTypes>((*it)->GetCollectionIndex());
        }
    }
    return eReturnUnit;
}

// Linux XP2 RVA 0x2b83f90
GameCore::FixedPoint Stats::GetBuildingYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromBuildings(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b840b0
GameCore::FixedPoint Stats::GetPopulationYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromPopulation(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b841d0
GameCore::FixedPoint Stats::GetOutgoingTradeRouteYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromOutgoingTradeRoutes(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b845f0
GameCore::FixedPoint Stats::GetTileYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromTiles(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b84710
GameCore::FixedPoint Stats::GetDistrictYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromDistricts(YieldTypes(i));
    }
    return total;
}

} // namespace GameCore::Player

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
} // namespace GameCore

namespace GameCore::Player {

// Linux XP2 RVA 0x2b839e0
void Stats::LogStats() {
    Context::Globals::GetLogging()->SetLogFileName(
        0x766d2969u, L"Player_Stats.csv", 0,
        "Game Turn, Player, Num Cities, Population, Techs, Civics, Land Units, corps, Armies, Naval Units, "
        "TILES: Owned, Improved, BALANCE: Gold, Faith, YIELDS: Science, Culture, Gold, Faith, Production, Food");
    Context::Globals::GetLogging()->SetTypeEnabled(0x766d2969u, true);
    Context::Globals::GetLogging()->SetLogFileName(
        0x3792ef4u, L"Player_Stats_2.csv", 0,
        "Game Turn, Player, BY TYPE: Tiles, Buildings, Districts, Population, Outgoing Trade Routes, TOURISM, "
        "Diplo Victory, BALANCE: Favor, LIFETIME: Favor, CO2 Per Turn");
    Context::Globals::GetLogging()->SetTypeEnabled(0x3792ef4u, true);
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x766d2969u);
    auto* log2 = Context::Globals::GetLogging()->GetLogFile(0x3792ef4u);
    if (!log || !log2) return;

    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(uint(
        configuration.GetPlayerConfiguration(uint(GetPlayer().GetID())).GetCivilizationTypeID()));
    if (!civilization) return;

    log->Message("%d, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d",
                 Context::Globals::GetGame()->GetCurrentGameTurn(),
                 Localization::Lookup(civilization->GetTypeName()).toUTF8(), GetNumCities(), GetPopulation(),
                 GetPlayer().GetTechs().GetNumTechsResearched(false),
                 GetPlayer().GetCulture().GetNumCivicsCompleted(false), GetNumLandUnits(), GetNumCorps(), GetNumArmy(),
                 GetNumNavalUnits(), GetNumOwnedTiles(), GetNumImprovedTiles(),
                 GetPlayer().GetTreasury().GetGoldBalance().AsInt(), GetPlayer().GetReligion().GetFaithBalance().AsInt(),
                 GetPlayer().GetTechs().GetScienceYield().AsInt(), GetPlayer().GetCulture().GetCultureYield().AsInt(),
                 GetPlayer().GetTreasury().GetGoldYield().AsInt(), GetPlayer().GetReligion().GetFaithYield().AsInt(),
                 GetYield(YIELD_PRODUCTION, false).AsInt(), GetYield(YIELD_FOOD, false).AsInt());
    log2->Message("%d, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d", Context::Globals::GetGame()->GetCurrentGameTurn(),
                  Localization::Lookup(civilization->GetTypeName()).toUTF8(), GetNumOwnedTiles(),
                  GetBuildingYields().AsInt(), GetNumDistrictsCompleted(true, true), GetPopulationYields().AsInt(),
                  GetOutgoingTradeRouteYields().AsInt(),
                  Game::Climate::Manager::Get().GetPlayerThisTurnCO2(GetPlayer().GetID()) -
                      Game::Climate::Manager::Get().GetPlayerLastTurnCO2(GetPlayer().GetID()));
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

void Stats::OnPlayerPlacedFeature(GameCore::Map::Plot::Instance * pPlot, GameCore::FeatureTypes placedFeatureType) {}

bool Stats::IsUnitAffectMaxStrengthStats(GameCore::UnitTypes eUnitType) const {
    if (int(eUnitType) == -1) return false;
    const auto * unit = Definitions::GetUnitDefinitions().At(uint32(eUnitType));
    if (!unit) return false;
    if (Definition::Utility::NameToDomainType(unit->GetDomainHash()) == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (unit->GetProperty(0x36c125c9u)) return false;

    const auto * unitXP2 = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
    if (unitXP2 && !unitXP2->IsCanFormMilitaryFormation()) return false;
    return true;
}

// Linux XP2 RVA 0x2b81730
int Stats::GetNumFleet() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_SEA) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::CORPS_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81aa0
int Stats::GetMaxBombardStrengthTrained() const {
    return m_iMaxBombardStrengthTrained.get();
}

// Linux XP2 RVA 0x2b81c50
void Stats::IncrementNumUnitsConstructed(UnitTypes eUnit) {
    const auto index = static_cast<uint>(eUnit);
    if (index >= Definitions::GetUnitDefinitions().GetCount()) return;
    auto& count = m_aiNumUnitsConstructed.edit()[index];
    count = static_cast<int>(static_cast<uint>(count) + 1);
}

// Linux XP2 RVA 0x2b82700
void Stats::IncrementNumProjectsAdvanced(ProjectTypes eProject) {
    const int index = static_cast<int>(eProject);
    if (index < 0) return;
    if (index >= static_cast<int>(m_aiNumProjectsAdvanced.get().size())) return;
    auto& count = m_aiNumProjectsAdvanced.edit()[static_cast<uint>(index)];
    count = static_cast<int>(static_cast<uint>(count) + 1);
}

// Linux XP2 RVA 0x2b84a00
void Stats::OnPlayerBuiltWMD(GameCore::Player::Instance* builder, int count) {
    if (GetPlayer().GetID() == builder->GetID()) return;
    if (!GetPlayer().GetDiplomacy().HasMet(builder->GetID())) return;
    m_aKnownWMDCounts.edit()[static_cast<size_t>(builder->GetID())] += count;
}

} // namespace GameCore::Player
