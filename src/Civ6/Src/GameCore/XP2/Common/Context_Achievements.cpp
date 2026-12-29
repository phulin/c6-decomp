#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "EASTL/string.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/GameCore/Interfaces/IAchievements1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

static const char* const Achievements_SectionName = "CONTEXT_ACHIEVEMENTS";

namespace Serialization {

template<class Key, class Value>
OStream& operator<<(OStream& stream, const std::map<Key, Value>& value);
template<class Key, class Value>
IStream& operator>>(IStream& stream, std::map<Key, Value>& value);

static const int Achivements_CurrentVersion = 17;

// Linux XP2 RVA 0x28ec5d0
OStream& operator<<(OStream& saveTo, const GameCore::Context::Achievements& readFrom) {
    std::string sectionName(Achievements_SectionName);
    saveTo << sectionName;
    saveTo << Achivements_CurrentVersion;
    saveTo << readFrom.m_aiTurnLastCivicBoost;
    saveTo << readFrom.m_aiTurnLastTechBoost;
    saveTo << readFrom.m_aiNumCivicBoostsThisTurn;
    saveTo << readFrom.m_aiNumTechBoostsThisTurn;
    saveTo << readFrom.m_aiTurnFormalWar;
    saveTo << readFrom.m_aiTurnSurpriseWar;
    saveTo << readFrom.m_aiEmergencies;
    saveTo << readFrom.m_aiGoldenAges;
    saveTo << readFrom.m_aiGoldenAgeEra;
    saveTo << readFrom.m_bDarwin;
    saveTo << readFrom.m_bNewton;
    saveTo << readFrom.m_DidoMoveContinents;
    saveTo << readFrom.m_aiUnitsTrained;
    saveTo << readFrom.m_aiCitiesConquered;
    saveTo << readFrom.m_aiCarbonRecaptures;
    saveTo << readFrom.m_aiNobelBits;
    saveTo << readFrom.m_DistrictsPillagedByRandomEvents;
    saveTo << readFrom.m_aiPlagueDoctorsTrained;
    saveTo << readFrom.m_bCometStrike;
    saveTo << readFrom.m_iPlayerCitiesLostInDarkAge;
    saveTo << readFrom.m_iPlayerTechBoostsPastCurrentEra;
    saveTo << sectionName;
    return saveTo;
}

// Linux XP2 RVA 0x28ec790
IStream& operator>>(IStream& loadFrom, GameCore::Context::Achievements& writeTo) {
    writeTo.m_DistrictsPillagedByRandomEvents.clear();

    const std::string guard = Achievements_SectionName;
    std::string startGuardValue;
    loadFrom >> startGuardValue;

    int iVersion;
    loadFrom >> iVersion;
    ReadVersioned(loadFrom, writeTo.m_aiTurnLastCivicBoost, iVersion, 1,
                  writeTo.m_aiTurnLastCivicBoost);
    ReadVersioned(loadFrom, writeTo.m_aiTurnLastTechBoost, iVersion, 1,
                  writeTo.m_aiTurnLastTechBoost);
    ReadVersioned(loadFrom, writeTo.m_aiNumCivicBoostsThisTurn, iVersion, 1,
                  writeTo.m_aiNumCivicBoostsThisTurn);
    ReadVersioned(loadFrom, writeTo.m_aiNumTechBoostsThisTurn, iVersion, 1,
                  writeTo.m_aiNumTechBoostsThisTurn);
    ReadVersioned(loadFrom, writeTo.m_aiTurnFormalWar, iVersion, 4,
                  writeTo.m_aiTurnFormalWar);
    ReadVersioned(loadFrom, writeTo.m_aiTurnSurpriseWar, iVersion, 3,
                  writeTo.m_aiTurnSurpriseWar);
    ReadVersioned(loadFrom, writeTo.m_aiEmergencies, iVersion, 5, writeTo.m_aiEmergencies);
    ReadVersioned(loadFrom, writeTo.m_aiGoldenAges, iVersion, 6, writeTo.m_aiGoldenAges);
    if (iVersion <= 6) {
        ReadVersioned(loadFrom, writeTo.m_aiGoldenAges, iVersion, 6,
                      writeTo.m_aiGoldenAgeEra);
    } else {
        ReadVersioned(loadFrom, writeTo.m_aiGoldenAgeEra, iVersion, 7,
                      writeTo.m_aiGoldenAgeEra);
    }
    ReadVersioned(loadFrom, writeTo.m_bDarwin, iVersion, 2, writeTo.m_bDarwin);
    ReadVersioned(loadFrom, writeTo.m_bNewton, iVersion, 2, writeTo.m_bNewton);
    ReadVersioned(loadFrom, writeTo.m_DidoMoveContinents, iVersion, 8,
                  writeTo.m_DidoMoveContinents);
    ReadVersioned(loadFrom, writeTo.m_aiUnitsTrained, iVersion, 9, writeTo.m_aiUnitsTrained);
    ReadVersioned(loadFrom, writeTo.m_aiCitiesConquered, iVersion, 9,
                  writeTo.m_aiCitiesConquered);
    ReadVersioned(loadFrom, writeTo.m_aiCarbonRecaptures, iVersion, 11,
                  writeTo.m_aiCarbonRecaptures);
    ReadVersioned(loadFrom, writeTo.m_aiNobelBits, iVersion, 12, writeTo.m_aiNobelBits);
    ReadVersioned(loadFrom, writeTo.m_DistrictsPillagedByRandomEvents, iVersion, 13,
                  writeTo.m_DistrictsPillagedByRandomEvents);
    ReadVersioned(loadFrom, writeTo.m_aiPlagueDoctorsTrained, iVersion, 14,
                  writeTo.m_aiPlagueDoctorsTrained);
    // XP2 uses Newton as the fallback for saves without the comet flag.
    ReadVersioned(loadFrom, writeTo.m_bCometStrike, iVersion, 15, writeTo.m_bNewton);
    ReadVersioned(loadFrom, writeTo.m_iPlayerCitiesLostInDarkAge, iVersion, 16, 0);
    ReadVersioned(loadFrom, writeTo.m_iPlayerTechBoostsPastCurrentEra, iVersion, 17, 0);

    if ((iVersion & ~1) == 8) {
        writeTo.m_DidoMoveContinents.resize(5);
        writeTo.m_DidoMoveContinents[4] = 0xffffffffu;
    }

    std::string endGuardValue;
    loadFrom >> endGuardValue;
    return loadFrom;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/VictoryRequirements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.parts/Happiness.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"

#include <algorithm>
#include <cstring>
#include <functional>
#include <tuple>
#include <vector>

namespace Path {
void GetFileTitle(const wchar_t*, wchar_t*, std::size_t);
}

namespace Platform {
int strcmp(const char*, const char*);
int strncmp(const char*, const char*, std::size_t);
}

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Context {

using IntSet = std::MSVC2012::unordered_set<int, std::MSVC2012::hash<int>, std::equal_to<int>, std::allocator<int>>;
using StringMap = std::MSVC2012::unordered_map<std::string, std::string, std::MSVC2012::hash<std::string>,
    std::equal_to<std::string>, std::allocator<std::pair<const std::string, std::string>>>;

// Linux XP2 RVA 0x28ecc00
Achievements::Achievements(Context::Instance* context)
    : m_Context(context),
      m_Started(false),
      m_aiTurnLastCivicBoost(64, -1),
      m_aiTurnLastTechBoost(64, -1),
      m_aiNumCivicBoostsThisTurn(64, 0),
      m_aiNumTechBoostsThisTurn(64, 0),
      m_aiTurnFormalWar(64, -1),
      m_aiTurnSurpriseWar(64, -1),
      m_aiEmergencies(64, 0),
      m_aiGoldenAges(64, 0),
      m_aiGoldenAgeEra(64, -1),
      m_aiUnitsTrained(64, 0),
      m_aiCitiesConquered(64, 0),
      m_aiCarbonRecaptures(64, 0),
      m_aiNobelBits(64, 0),
      m_aiPlagueDoctorsTrained(64, 0),
      m_bDarwin(false),
      m_bNewton(false),
      m_bCometStrike(false),
      m_iPlayerCitiesLostInDarkAge(0),
      m_iPlayerTechBoostsPastCurrentEra(0),
      m_DidoMoveContinents(5, static_cast<uint>(-1)),
      m_CitiesWithFullHealthPerTurn(),
      m_DistrictsPillagedByRandomEvents(),
      m_OnTeamVictoriousHandle(),
      m_PlayerDefeatedHandle(),
      m_OnCivicBoostTriggeredHandle(),
      m_OnTechnologyBoostTriggeredHandle(),
      m_OnInquisitionLaunchedHandle(),
      m_OnSpyGreatWorkHeistHandle(),
      m_OnGreatPersonActivatedHandle(),
      m_OnPlayerGaveInfluenceTokenHandle(),
      m_OnGovernmentEnactedHandle(),
      m_OnImprovementConstructedHandle(),
      m_OnUnitFormationChangedHandle(),
      m_OnContaminationClearedHandle(),
      m_OnDiplomaticVisibilityChangedHandle(),
      m_OnUnitCreatedHandle(),
      m_OnUnitCreatedInCityHandle(),
      m_OnUnitArmyFormedHandle(),
      m_OnCityPopulationChangedHandle(),
      m_OnCityLostToDarkAgeHandle(),
      m_OnUnitWMDStrikeHandle(),
      m_OnUnitNamedHandle(),
      m_OnImportResourceHandle(),
      m_OnUnitAirLiftedHandle(),
      m_OnWarDeclaredHandle(),
      m_OnPlayerTurnInitializationCompleteHandle(),
      m_OnCityBuiltHandle(),
      m_OnCombatOccurredHandle(),
      m_OnNationalParkConstructedHandle(),
      m_OnPlayerLevyMilitaryHandle(),
      m_OnBuildingConstructedHandle(),
      m_OnCityBesiegedHandle(),
      m_OnDistrictConstructedHandle(),
      m_OnPreCityConqueredHandle(),
      m_OnCityConqueredHandle(),
      m_OnCapturedUnitCoastalRaidHandle(),
      m_OnPlotAcquiredFromCultureBomb(),
      m_OnUnitPromotionEarned(),
      m_OnCityChangesReligion(),
      m_OnUnitReligiousHeal(),
      m_OnPolicyEnactedHandle(),
      m_OnEmergencyStartedHandle(),
      m_OnEmergencyEndedHandle(),
      m_OnSpyNeutralizeGovernorHandle(),
      m_OnGovernorPromotedHandle(),
      m_OnPlayerGoldenAgeChangedHandle(),
      m_OnPlayerDarkAgeChangedHandle(),
      m_OnCityReligionChangedHandle(),
      m_OnAllianceLeveledHandle(),
      m_OnAllianceDeclaredHandle(),
      m_OnGovernorEstablishedHandle(),
      m_OnMomementRecordedHandle(),
      m_OnDealEnactedHandle(),
      m_OnCommemorationBegunHandle(),
      m_OnCityLoyaltyChangedHandle(),
      m_OnDisloyalCityKeptHandle(),
      m_OnUnitDiscoveredVolcanoHandle(),
      m_OnCapitalCityChangedHandle(),
      m_OnUnitKilledInCombatHandle(),
      m_OnTradeRouteStartedHandle(),
      m_OnGameTurnStartedHandle(),
      m_OnUnitTourismBomb(),
      m_OnProjectAdvancedInCityHandle(),
      m_OnTechnologyResearchedHandle(),
      m_OnCityRenamedHandle(),
      m_OnPlayerHitByRandomEventHandle(),
      m_OnWorldCongressResolutionApplyHandle(),
      m_OnUnitMovedEventHandle(),
      m_OnRandomEventDamageEventHandle(),
      m_OnPlotPreSubmergedStateChangedHandle(),
      m_OnUnitSacrificed(),
      m_OnHeroCreated(),
      m_OnBarbarianTribeRaided(),
      m_OnBarbarianTribeHired(),
      m_OnBarbarianTribeBribed(),
      m_OnBarbarianTribeUnitRansomed(),
      m_OnBarbarianTribeIncited(),
      m_OnTradingPostChanged(),
      m_OnUnitTakeDefenseDamage() {
    Reset();
}

// Linux XP2 RVA 0x28edbe0
void Achievements::Reset() {
    m_aiTurnLastCivicBoost.assign(64, -1);
    m_aiTurnLastTechBoost.assign(64, -1);
    m_aiTurnFormalWar.assign(64, -1);
    m_aiTurnSurpriseWar.assign(64, -1);
    m_aiNumCivicBoostsThisTurn.assign(64, 0);
    m_aiNumTechBoostsThisTurn.assign(64, 0);
    m_aiGoldenAges.assign(64, 0);
    m_aiGoldenAgeEra.assign(64, -1);
    m_bDarwin = false;
    m_bNewton = false;
    m_bCometStrike = false;
    m_DidoMoveContinents.assign(5, static_cast<uint>(-1));
    m_aiUnitsTrained.assign(64, 0);
    m_aiCitiesConquered.assign(64, 0);
    m_aiCarbonRecaptures.assign(64, 0);
    m_aiNobelBits.assign(64, 0);
    m_aiPlagueDoctorsTrained.assign(64, 0);
    m_iPlayerCitiesLostInDarkAge = 0;
    m_iPlayerTechBoostsPastCurrentEra = 0;
}

// Linux XP2 RVA 0x28ee210
bool Achievements::StartupGame() {
#ifndef C6_HEADLESS  // The harness records no achievements
    if (m_Context) {
        if (auto* game = m_Context->GetGame()) {
            auto& signals = game->GetSignals();
            m_OnAllianceDeclaredHandle = signals.OnAllianceDeclared.Subscribe(
                [this](const Player::Instance* pPlayer1, const Player::Instance* pPlayer2, AllianceTypes eAlliance) {
                    OnAllianceDeclared(pPlayer1, pPlayer2, eAlliance);
                });
            m_OnAllianceLeveledHandle = signals.OnAllianceLeveled.Subscribe(
                [this](Player::Instance& pPlayer1, Player::Instance& pPlayer2, int iLevel) {
                    OnAllianceLeveled(pPlayer1, pPlayer2, iLevel);
                });
            m_OnBuildingConstructedHandle = signals.OnBuildingConstructed.Subscribe(
                [this](City::Instance* pCity, BuildingTypes eBuilding, int iLocation, bool bFinished) {
                    OnBuildingConstructed(pCity, eBuilding, iLocation, bFinished);
                });
            m_OnCapturedUnitCoastalRaidHandle = signals.OnCapturedUnitCoastalRaid.Subscribe(
                [this](const Unit::Instance* pkCapturingUnit, const Unit::Instance* pkCapturedUnit) {
                    OnCapturedUnitCoastalRaid(pkCapturingUnit, pkCapturedUnit);
                });
            m_OnCityBesiegedHandle = signals.OnCityBesieged.Subscribe(
                [this](City::Instance* pCity) { OnCityBesieged(pCity); });
            m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
                [this](City::Instance* pCity, bool bCopiedCity) { OnCityBuilt(pCity, bCopiedCity); });
            m_OnCityChangesReligion = signals.OnCityChangesReligion.Subscribe(
                Message::Slot(this, &Achievements::OnCityChangesReligion));
            m_OnPreCityConqueredHandle = signals.OnPreCityConquered.Subscribe(
                [this](PlayerTypes eCapturingPlayer, const City::Instance* pkCity, const Unit::Instance* pkCapturingUnit) {
                    OnPreCityConquered(eCapturingPlayer, pkCity, pkCapturingUnit);
                });
            m_OnCityConqueredHandle = signals.OnCityConquered.Subscribe(
                [this](PlayerTypes ePreviousOwner, const City::Instance* pkCity) {
                    OnCityConquered(ePreviousOwner, pkCity);
                });
            m_OnCityLoyaltyChangedHandle = signals.OnCityLoyaltyChangedPreTransfer.Subscribe(
                [this](PlayerTypes ePlayer, const City::Instance* pCity) { OnCityLoyaltyChanged(ePlayer, pCity); });
            m_OnCityReligionChangedHandle = signals.OnCityReligionChanged.Subscribe(
                [this](PlayerTypes ePlayer, Player::Instance& pPlayer2, ReligionTypes eMajority) {
                    OnCityReligionChanged(ePlayer, pPlayer2, eMajority);
                });
            m_OnCityPopulationChangedHandle = signals.OnCityPopulationChanged.Subscribe(
                [this](const City::Instance* pkCity, int change) { OnCityPopulationChanged(pkCity, change); });
            m_OnCityLostToDarkAgeHandle = signals.OnCityLostToDarkAge.Subscribe(
                [this](const City::Instance* pkCity) { OnCityLostToDarkAge(pkCity); });
            m_OnCivicBoostTriggeredHandle = signals.OnCivicBoostTriggered.Subscribe(
                [this](Player::Instance* pkPlayer, CivicTypes eCivic) { OnCivicBoostTriggered(pkPlayer, eCivic); });
            m_OnCombatOccurredHandle = signals.OnCombatOccurred.Subscribe(
                [this](const Combat::Results& res) { OnCombatOccurred(res); });
            m_OnCommemorationBegunHandle = signals.OnCommemorationBegun.Subscribe(
                [this](CommemorationTypes eCommemoration, PlayerTypes ePlayer) {
                    OnCommemorationBegun(eCommemoration, ePlayer);
                });
            m_OnContaminationClearedHandle = signals.OnContaminationCleared.Subscribe(
                [this](Unit::Instance* pUnit, const Map::Plot::Instance* pPlot, Player::Instance& pkPlayer) {
                    OnContaminationCleared(pUnit, pPlot, pkPlayer);
                });
            m_OnDealEnactedHandle = signals.OnDealEnacted.Subscribe(
                [this](PlayerTypes a, PlayerTypes b, const Diplomacy::Deal::Instance& deal) { OnDealEnacted(a, b, deal); });
            m_OnDiplomaticVisibilityChangedHandle = signals.OnDiplomaticVisibilityChanged.Subscribe(
                [this](const Player::Instance* pkViewingPlayer, const Player::Instance* pkViewedPlayer) {
                    OnDiplomaticVisibilityChanged(pkViewingPlayer, pkViewedPlayer);
                });
            m_OnDisloyalCityKeptHandle = signals.OnDisloyalCityKept.Subscribe(
                [this](PlayerTypes ePlayer, const City::Instance* pCity) { OnDisloyalCityKept(ePlayer, pCity); });
            m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
                [this](District::Instance* pDistrict, bool) { OnDistrictConstructed(pDistrict); });
            m_OnEmergencyStartedHandle = signals.OnEmergencyStarted.Subscribe(
                [this](PlayerTypes ePlayer, EmergencyTypes eEmergency, int iInt) {
                    OnEmergencyStarted(ePlayer, eEmergency, iInt);
                });
            m_OnEmergencyEndedHandle = signals.OnEmergencyEnded.Subscribe(
                [this](PlayerTypes eTarget, EmergencyTypes eEmergency, int iStartingTurn) {
                    OnEmergencyEnded(eTarget, eEmergency, iStartingTurn);
                });
            m_OnGovernmentEnactedHandle = signals.OnGovernmentEnacted.Subscribe(
                [this](Player::Instance* pPlayer, GovernmentTypes eGovernment) {
                    OnGovernmentEnacted(pPlayer, eGovernment);
                });
            m_OnGovernorEstablishedHandle = signals.OnGovernorEstablished.Subscribe(
                [this](const Governor::Instance* pGovernor, const City::Instance* pCity) {
                    OnGovernorEstablished(pGovernor, pCity);
                });
            m_OnGovernorPromotedHandle = signals.OnGovernorPromoted.Subscribe(
                [this](const Governor::Instance* pGovernor, GovernorPromotionTypes ePromotion) {
                    OnGovernorPromoted(pGovernor, ePromotion);
                });
            m_OnGreatPersonActivatedHandle = signals.OnGreatPersonActivated.Subscribe(
                [this](Unit::Instance* pkUnit, GreatPersonIndividualTypes eIndividual) {
                    OnGreatPersonActivated(pkUnit, eIndividual);
                });
            m_OnImportResourceHandle = signals.OnImportResource.Subscribe(
                [this](const Player::Instance& kPlayer, ResourceTypes eResource, int iAmount) {
                    OnImportResource(kPlayer, eResource, iAmount);
                });
            m_OnImprovementConstructedHandle = signals.OnImprovementConstructed.Subscribe(
                [this](Map::Plot::Instance* pPlot, const ImprovementInitializationParameters& kParams) {
                    OnImprovementConstructed(pPlot, kParams);
                });
            m_OnInquisitionLaunchedHandle = signals.OnInquisitionLaunched.Subscribe(
                [this](PlayerTypes ePlayer, ReligionTypes eReligion) { OnInquisitionLaunched(ePlayer, eReligion); });
            m_OnMomementRecordedHandle = signals.OnMomentRecorded.Subscribe(
                [this](int iMomentID, MomentTypes eMoment, PlayerTypes ePlayer) {
                    OnMomementRecorded(iMomentID, eMoment, ePlayer);
                });
            m_OnNationalParkConstructedHandle = signals.OnNationalParkConstructed.Subscribe(
                [this](PlayerTypes ePlayer, PlotCoord kLocation) { OnNationalParkConstructed(ePlayer, kLocation); });
            m_PlayerDefeatedHandle = signals.PlayerDefeated.Subscribe(Message::Slot(this, &Achievements::OnPlayerDefeated));
            m_OnPlayerGaveInfluenceTokenHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
                [this](Player::Instance* pPlayer, Player::Instance* pPlayerMinor, int iInfluence, PlayerTypes, bool) {
                    OnPlayerGaveInfluenceToken(pPlayer, pPlayerMinor, iInfluence);
                });
            m_OnPlayerGoldenAgeChangedHandle = signals.OnPlayerGoldenAgeChanged.Subscribe(
                [this](PlayerTypes ePlayer, bool bStarted) { OnPlayerGoldenAgeChanged(ePlayer, bStarted); });
            m_OnPlayerDarkAgeChangedHandle = signals.OnPlayerDarkAgeChanged.Subscribe(
                [this](PlayerTypes ePlayer, bool bStarted) { OnPlayerDarkAgeChanged(ePlayer, bStarted); });
            m_OnPlayerLevyMilitaryHandle = signals.OnPlayerLevyMilitary.Subscribe(
                [this](PlayerTypes eSuzerain, PlayerTypes eCityState) { OnPlayerLevyMilitary(eSuzerain, eCityState); });
            m_OnPlayerTurnInitializationCompleteHandle = signals.OnPlayerTurnInitializationComplete.Subscribe(
                [this](Player::Instance* pPlayer) { OnPlayerTurnInitializationComplete(pPlayer); });
            m_OnPlotAcquiredFromCultureBomb = signals.OnPlotAcquiredFromCultureBomb.Subscribe(
                Message::Slot(this, &Achievements::OnPlotAcquiredFromCultureBomb));
            m_OnPolicyEnactedHandle = signals.OnPolicyEnacted.Subscribe(
                [this](Player::Instance* pPlayer, PolicyTypes ePolicy) { OnPolicyEnacted(pPlayer, ePolicy); });
            m_OnSpyGreatWorkHeistHandle = signals.OnSpyGreatWorkHeist.Subscribe(
                [this](PlayerTypes ePlayer, City::Instance* pkCity, bool bDetected) {
                    OnSpyGreatWorkHeist(ePlayer, pkCity, bDetected);
                });
            m_OnSpyNeutralizeGovernorHandle = signals.OnSpyNeutralizeGovernor.Subscribe(
                [this](PlayerTypes ePlayer, City::Instance* pkCity, bool bDetected) {
                    OnSpyNeutralizeGovernor(ePlayer, pkCity, bDetected);
                });
            m_OnTeamVictoriousHandle = signals.TeamVictorious.Subscribe(
                [this](TeamTypes team, VictoryTypes victory) { OnTeamVictorious(team, victory); });
            m_OnTechnologyBoostTriggeredHandle = signals.OnTechnologyBoostTriggered.Subscribe(
                [this](Player::Instance* pkPlayer, TechTypes eTech) { OnTechBoostTriggered(pkPlayer, eTech); });
            m_OnUnitAirLiftedHandle = signals.OnUnitAirLifted.Subscribe(
                [this](Unit::Instance* pUnit, const PlotCoord& kCoord) { OnUnitAirLifted(pUnit, kCoord); });
            m_OnUnitArmyFormedHandle = signals.OnUnitArmyFormed.Subscribe(
                [this](const Unit::Instance* pkUnit) { OnUnitArmyFormed(pkUnit); });
            m_OnUnitCreatedHandle = signals.OnUnitCreated.Subscribe(
                [this](Unit::Instance* pUnit, const City::Instance* pkCity) { OnUnitCreated(pUnit, pkCity); });
            m_OnUnitCreatedInCityHandle = signals.OnUnitCreatedInCity.Subscribe(
                [this](Unit::Instance* pUnit, const City::Instance* pkCity) { OnUnitCreatedInCity(pUnit, pkCity); });
            m_OnUnitFormationChangedHandle = signals.OnUnitFormationChanged.Subscribe(
                [this](const Unit::Instance* pUnit) { OnUnitFormationChanged(pUnit); });
            m_OnUnitNamedHandle = signals.OnUnitNamed.Subscribe([this](Unit::Instance* pkUnit) { OnUnitNamed(pkUnit); });
            m_OnUnitPromotionEarned = signals.OnUnitPromotionEarned.Subscribe(
                Message::Slot(this, &Achievements::OnUnitPromotionEarned));
            m_OnUnitReligiousHeal = signals.OnUnitReligiousHeal.Subscribe(
                Message::Slot(this, &Achievements::OnUnitReligiousHeal));
            m_OnUnitWMDStrikeHandle = signals.OnUnitWMDStrike.Subscribe(
                [this](Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
                    OnUnitWMDStrike(pkUnit, pkPlot, eWMD);
                });
            m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
                [this](Player::Instance* player1, Player::Instance* player2, WarTypes eWarType, bool) {
                    OnWarDeclared(player1, player2, eWarType);
                });
            m_OnUnitDiscoveredVolcanoHandle = signals.OnUnitDiscoveredVolcano.Subscribe(
                [this](Unit::Instance* pkUnit, int iPlotIndex) { OnUnitDiscoveredVolcano(pkUnit, iPlotIndex); });
            m_OnCapitalCityChangedHandle = signals.OnCapitalCityChanged.Subscribe(
                [this](const City::Instance* pkCity) { OnCapitalCityChanged(pkCity); });
            m_OnUnitKilledInCombatHandle = signals.OnUnitKilledInCombat.Subscribe(
                [this](const Unit::Instance* pkUnit, const Unit::Instance* pkKiller) {
                    OnUnitKilledInCombat(pkUnit, pkKiller);
                });
            m_OnTradeRouteStartedHandle = signals.OnTradeRouteStarted.Subscribe(
                [this](Player::CityID pOrigin, Player::CityID pDestination) {
                    OnTradeRouteStarted(pOrigin, pDestination);
                });
            m_OnGameTurnStartedHandle = signals.OnGameTurnStarted.Subscribe(
                [this](uint uTurn) { OnGameTurnStarted(uTurn); });
            m_OnUnitTourismBomb = signals.OnUnitTourismBomb.Subscribe(
                [this](Unit::Instance* pkUnit, const PlotCoord& plot, int iTourism, RockBandResultTypes eResult) {
                    OnUnitTourismBomb(pkUnit, plot, iTourism, eResult);
                });
            m_OnProjectAdvancedInCityHandle = signals.OnProjectAdvancedInCity.Subscribe(
                [this](City::Instance* pCity, ProjectTypes eProj) { OnProjectAdvancedInCity(pCity, eProj); });
            m_OnTechnologyResearchedHandle = signals.OnTechnologyResearched.Subscribe(
                [this](Player::Instance* pPlayer, TechTypes eTechType) { OnTechnologyResearched(pPlayer, eTechType); });
            m_OnCityRenamedHandle = signals.OnCityRenamed.Subscribe(
                [this](const City::Instance& city) { OnCityRenamed(city); });
            m_OnPlayerHitByRandomEventHandle = signals.OnPlayerHitByRandomEvent.Subscribe(
                [this](RandomEventTypes eEvent, PlayerTypes ePlayer, uint iTilesDamaged, uint iPopulationLost,
                       uint iUnitsKilled) {
                    OnPlayerHitByRandomEvent(eEvent, ePlayer, iTilesDamaged, iPopulationLost, iUnitsKilled);
                });
            m_OnWorldCongressResolutionApplyHandle = signals.OnWorldCongressResolutionApply.Subscribe(
                [this](Congress::Manager& cmanager, const Congress::Resolution& res, PlayerTypes eController) {
                    OnWorldCongressResolutionApply(cmanager, res, eController);
                });
            m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
                [this](Unit::Instance* pUnit, const PlotCoord& before, const PlotCoord& after) {
                    OnUnitMoved(pUnit, before, after);
                });
            m_OnRandomEventDamageEventHandle = signals.OnRandomEventDamage.Subscribe(
                [this](RandomEventTypes eEvent, const Game::PlayerRandomDamageArray& damages) {
                    OnRandomEventDamage(eEvent, damages);
                });
            m_OnPlotPreSubmergedStateChangedHandle = signals.OnPlotPreSubmergedStateChanged.Subscribe(
                [this](PlotCoord plot, bool bIsSubmerging) { OnPlotPreSubmergedStateChanged(plot, bIsSubmerging); });
            m_OnUnitSacrificed = signals.OnUnitSacrificed.Subscribe(
                [this](const Unit::Instance* pUnit, const Unit::Instance* pSoothsayer) {
                    OnUnitSacrificed(pUnit, pSoothsayer);
                });
            m_OnHeroCreated = signals.OnHeroCreated.Subscribe(Message::Slot(this, &Achievements::OnHeroCreated));
            m_OnBarbarianTribeRaided = signals.OnBarbarianTribeRaided.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeRaided));
            m_OnBarbarianTribeHired = signals.OnBarbarianTribeHired.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeHired));
            m_OnBarbarianTribeBribed = signals.OnBarbarianTribeBribed.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeBribed));
            m_OnBarbarianTribeUnitRansomed = signals.OnBarbarianTribeUnitRansomed.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeUnitRansomed));
            m_OnBarbarianTribeIncited = signals.OnBarbarianTribeIncited.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeIncited));
            m_OnTradingPostChanged = signals.OnTradingPostChanged.Subscribe(
                Message::Slot(this, &Achievements::OnTradingPostChanged));
            m_OnUnitTakeDefenseDamage = signals.OnUnitTakeDefenseDamage.Subscribe(
                Message::Slot(this, &Achievements::OnUnitTakeDefenseDamage));
        }
    }
    m_Started = true;
#endif
    return true;
}

// Linux XP2 RVA 0x28f05b0
void Achievements::OnCityChangesReligion(City::Instance* pCity, ReligionTypes eOldReligion,
                                         ReligionTypes eNewReligion) {
    if (eOldReligion == eNewReligion) return;
    if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        auto* game = Globals::GetGame();
        if (eNewReligion == ReligionTypes::NO_RELIGION || !game) return;
        const auto& gameReligion = Game::Religion::Get();
        const auto& religions = gameReligion.GetReligions();
        const auto founder = gameReligion.GetReligion(eNewReligion)->m_eFounder;
        const auto& players = game->GetPlayerManager();
        const auto& cities = game->GetMap().GetCities();
        int converted = 0;
        for (const auto& religion : religions) {
            if (religion.m_eReligion == eNewReligion) continue;
            const auto holyCity = cities.GetCity(religion.m_kHolyCityCoord);
            const auto& holyPlayer = players.GetPlayer(holyCity.GetPlayer());
            const auto* city = holyPlayer.GetCities().Find(holyCity.GetID());
            if (city && city->GetReligion().GetMajorityReligion() == eNewReligion) ++converted;
        }
        if (converted >= 3) UnlockAchievement(Globals::GetPlayer(founder).GetID(), "DLC6_ACHIEVEMENT_10");
        return;
    }
    const auto& cityPlots = Globals::GetMap()->GetCityPlots();
    const auto* rockBand = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_ROCK_BAND"));
    if (!rockBand) return;
    const auto rockBandType = rockBand->GetCollectionIndex();
    const auto* map = Globals::GetMap();
    bool followedElsewhere = false;
    for (const auto* player : Globals::GetPlayerManager().GetAlive()) {
        for (const auto& city : player->GetCities().GetList()) {
            if (city.GetID() != pCity->GetID() && city.GetReligion().GetMajorityReligion() == eNewReligion) {
                followedElsewhere = true;
                break;
            }
        }
    }
    if (followedElsewhere) return;
    Map::CityPlotArray plots;
    cityPlots.GetPurchasedPlots(pCity->GetComponentID(), plots);
    for (const auto* player : Globals::GetPlayerManager().GetAlive()) {
        const auto& religion = player->GetReligion();
        if (!religion.HasCreatedReligion() || religion.GetReligionTypeCreated() != eNewReligion) continue;
        for (auto unit = player->GetUnits().Begin(); unit != player->GetUnits().End(); ++unit) {
            if (static_cast<int>(unit->GetType()) != rockBandType) continue;
            const auto* unitPlot = unit->GetPlot();
            if (!unitPlot) continue;
            for (const auto index : plots) {
                const auto* plot = map->GetPlot(index);
                if (plot->GetX() == unitPlot->GetX() && plot->GetY() == unitPlot->GetY()) {
                    UnlockAchievement(unit->GetOwner(), "VSV_ACHIEVEMENT_19");
                    break;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28f0dc0
void Achievements::OnPlayerDefeated(PlayerTypes player, DefeatTypes) {
    if (!CanUnlockAchievements() || !m_bCometStrike) return;
    auto survivor = PlayerTypes::NO_PLAYER;
    for (const auto& configuration : Globals::GetConfiguration()->GetPlayers()) {
        if (configuration.GetID() == player || !configuration.IsAlive() || !configuration.IsMajor()) continue;
        if (survivor != PlayerTypes::NO_PLAYER) return;
        survivor = configuration.GetID();
    }
    if (survivor != PlayerTypes::NO_PLAYER) UnlockAchievement(survivor, "STK1_ACHIEVEMENT_06");
}

// Linux XP2 RVA 0x28f0f40
void Achievements::OnPlotAcquiredFromCultureBomb(PlayerTypes eAcquiringPlayer, const PlotCoord&,
                                                 const PlotCoord& kStealerLocation, BuildingTypes eRemovedWonder,
                                                 ImprovementTypes eStolenImprovement, PlayerTypes) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(eAcquiringPlayer).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (!civilization) return;
    if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_POLAND") == 0 &&
        eRemovedWonder != BuildingTypes::NO_BUILDING) {
        UnlockAchievement(eAcquiringPlayer, "DLC2_ACHIEVEMENT_02");
    }
    if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AUSTRALIA") == 0 &&
        eStolenImprovement != ImprovementTypes::NO_IMPROVEMENT) {
        const auto millHash = Utilities::MakeHash("IMPROVEMENT_LUMBER_MILL");
        const auto* mill = Definitions::GetImprovementDefinitions().Find(millHash);
        if (!mill) return;
        const auto* plot = Globals::GetMap()->GetPlot(kStealerLocation);
        const auto sheepHash = Utilities::MakeHash("RESOURCE_SHEEP");
        const auto* sheep = Definitions::GetResourceDefinitions().Find(sheepHash);
        if (sheep && plot && plot->GetResourceType() == static_cast<ResourceTypes>(sheep->GetCollectionIndex()) &&
            static_cast<ImprovementTypes>(mill->GetCollectionIndex()) == eStolenImprovement) {
            UnlockAchievement(eAcquiringPlayer, "DLC3_ACHIEVEMENT_02");
        }
    }
}

// Linux XP2 RVA 0x28f1210
void Achievements::OnUnitPromotionEarned(const Unit::Instance* unit, UnitPromotionTypes) {
    const auto warriorMonk = Definitions::GetUnitDefinitions().FindIndex("UNIT_WARRIOR_MONK");
    if (warriorMonk != -1 && static_cast<int>(unit->GetType()) == warriorMonk && unit->GetExperience().GetLevel() >= 4) {
        UnlockAchievement(unit->GetOwner(), "DLC6_ACHIEVEMENT_07");
    }
}

// Linux XP2 RVA 0x28f1280
void Achievements::OnUnitReligiousHeal(const Unit::Instance* unit, int numUnitsHealed) {
    if (numUnitsHealed < 7) return;
    const auto guru = Definitions::GetUnitDefinitions().FindIndex("UNIT_GURU");
    if (guru != -1 && static_cast<int>(unit->GetType()) == guru) {
        UnlockAchievement(unit->GetOwner(), "DLC6_ACHIEVEMENT_08");
    }
}

// Linux XP2 RVA 0x28f1500
void Achievements::OnHeroCreated(Unit::Instance* pkUnit, HeroClassTypes eHeroClass) {
    if (!pkUnit || eHeroClass == HeroClassTypes::NO_HERO_CLASS || !CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetStats().GetNumUnitsConstructed(pkUnit->GetType()) >= 5) {
        UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_05");
    }
    const auto& eras = Definitions::GetEraDefinitions();
    const auto industrialHash = Utilities::MakeHash("ERA_INDUSTRIAL");
    const auto* industrial = eras.Find(industrialHash);
    if (industrial && player.GetStats().GetNumUnitsConstructed(pkUnit->GetType()) > 0) {
        const auto currentType = Game::Eras::Get().GetCurrentEra();
        const auto* current = eras.At(static_cast<uint>(currentType));
        if (current && current->GetChronologyIndex() > industrial->GetChronologyIndex()) {
            UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_06");
        }
    }
    const auto& heroes = Game::HeroesManager::Get();
    const auto& heroClasses = Definitions::GetHeroClassDefinitions();
    auto* engine = Globals::GetEngineUtility();
    auto* achievements = engine->GetAchievements();
    uint claimedNow = 0;
    uint claimedEver = 0;
    if (engine && achievements) {
        for (const auto* heroClass : heroClasses) {
            const auto type = static_cast<HeroClassTypes>(heroClass->GetCollectionIndex());
            if (type == HeroClassTypes::NO_HERO_CLASS) continue;
            int claims = 0;
            eastl::string stat;
            stat.sprintf("STK4_STATS_ACHIEVEMENT_03_%d", heroClass->GetCollectionIndex());
            achievements->GetStat(stat.c_str(), claims);
            if (heroes.GetHeroClaimPlayer(type) == player.GetID()) {
                ++claimedNow;
                if (claims == 0) {
                    achievements->SetStat(stat.c_str(), 1);
                    ++claimedEver;
                } else if (claims > 0) {
                    ++claimedEver;
                }
            } else if (claims > 0) {
                ++claimedEver;
            }
        }
    }
    if (claimedNow >= 5) UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_07");
    if (claimedEver >= heroClasses.GetCount()) UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_03");
}

// Linux XP2 RVA 0x28f1940
void Achievements::OnTradingPostChanged(const City::Instance&, PlayerTypes ePlayer, bool) {
    if (!CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(ePlayer);
    int posts = 0;
    for (const auto id : Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (id == ePlayer) continue;
        const auto civilizationType = Globals::GetPlayer(id).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_BRAZIL") == 0 ||
                             Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_INDIA") == 0 ||
                             Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_JAPAN") == 0)) {
            posts += player.GetTrade().HasTradingPostInOpponentCity(id, false);
        }
    }
    if (posts == 3) UnlockAchievement(ePlayer, "STK6_ACHIEVEMENT_02");
}

// Linux XP2 RVA 0x28f1af0
bool Achievements::ShutdownGame() {
    if (m_Context && m_Started) {
        m_OnAllianceDeclaredHandle.Unsubscribe();
        m_OnAllianceLeveledHandle.Unsubscribe();
        m_OnBuildingConstructedHandle.Unsubscribe();
        m_OnCapturedUnitCoastalRaidHandle.Unsubscribe();
        m_OnCityBesiegedHandle.Unsubscribe();
        m_OnCityBuiltHandle.Unsubscribe();
        m_OnCityChangesReligion.Unsubscribe();
        m_OnPreCityConqueredHandle.Unsubscribe();
        m_OnCityConqueredHandle.Unsubscribe();
        m_OnCityLoyaltyChangedHandle.Unsubscribe();
        m_OnCityReligionChangedHandle.Unsubscribe();
        m_OnCityPopulationChangedHandle.Unsubscribe();
        m_OnCityLostToDarkAgeHandle.Unsubscribe();
        m_OnCivicBoostTriggeredHandle.Unsubscribe();
        m_OnCombatOccurredHandle.Unsubscribe();
        m_OnCommemorationBegunHandle.Unsubscribe();
        m_OnContaminationClearedHandle.Unsubscribe();
        m_OnDealEnactedHandle.Unsubscribe();
        m_OnDiplomaticVisibilityChangedHandle.Unsubscribe();
        m_OnDisloyalCityKeptHandle.Unsubscribe();
        m_OnDistrictConstructedHandle.Unsubscribe();
        m_OnEmergencyStartedHandle.Unsubscribe();
        m_OnEmergencyEndedHandle.Unsubscribe();
        m_OnGovernmentEnactedHandle.Unsubscribe();
        m_OnGovernorEstablishedHandle.Unsubscribe();
        m_OnGovernorPromotedHandle.Unsubscribe();
        m_OnGreatPersonActivatedHandle.Unsubscribe();
        m_OnImportResourceHandle.Unsubscribe();
        m_OnImprovementConstructedHandle.Unsubscribe();
        m_OnInquisitionLaunchedHandle.Unsubscribe();
        m_OnMomementRecordedHandle.Unsubscribe();
        m_OnNationalParkConstructedHandle.Unsubscribe();
        m_PlayerDefeatedHandle.Unsubscribe();
        m_OnPlayerGaveInfluenceTokenHandle.Unsubscribe();
        m_OnPlayerGoldenAgeChangedHandle.Unsubscribe();
        m_OnPlayerDarkAgeChangedHandle.Unsubscribe();
        m_OnPlayerLevyMilitaryHandle.Unsubscribe();
        m_OnPlayerTurnInitializationCompleteHandle.Unsubscribe();
        m_OnPlotAcquiredFromCultureBomb.Unsubscribe();
        m_OnPolicyEnactedHandle.Unsubscribe();
        m_OnSpyGreatWorkHeistHandle.Unsubscribe();
        m_OnSpyNeutralizeGovernorHandle.Unsubscribe();
        m_OnTeamVictoriousHandle.Unsubscribe();
        m_OnTechnologyBoostTriggeredHandle.Unsubscribe();
        m_OnUnitAirLiftedHandle.Unsubscribe();
        m_OnUnitArmyFormedHandle.Unsubscribe();
        m_OnUnitCreatedHandle.Unsubscribe();
        m_OnUnitCreatedInCityHandle.Unsubscribe();
        m_OnUnitFormationChangedHandle.Unsubscribe();
        m_OnUnitNamedHandle.Unsubscribe();
        m_OnUnitPromotionEarned.Unsubscribe();
        m_OnUnitReligiousHeal.Unsubscribe();
        m_OnUnitWMDStrikeHandle.Unsubscribe();
        m_OnWarDeclaredHandle.Unsubscribe();
        m_OnUnitDiscoveredVolcanoHandle.Unsubscribe();
        m_OnCapitalCityChangedHandle.Unsubscribe();
        m_OnUnitKilledInCombatHandle.Unsubscribe();
        m_OnTradeRouteStartedHandle.Unsubscribe();
        m_OnGameTurnStartedHandle.Unsubscribe();
        m_OnUnitTourismBomb.Unsubscribe();
        m_OnProjectAdvancedInCityHandle.Unsubscribe();
        m_OnTechnologyResearchedHandle.Unsubscribe();
        m_OnCityRenamedHandle.Unsubscribe();
        m_OnPlayerHitByRandomEventHandle.Unsubscribe();
        m_OnWorldCongressResolutionApplyHandle.Unsubscribe();
        m_OnUnitMovedEventHandle.Unsubscribe();
        m_OnRandomEventDamageEventHandle.Unsubscribe();
        m_OnPlotPreSubmergedStateChangedHandle.Unsubscribe();
        m_OnUnitSacrificed.Unsubscribe();
        m_OnHeroCreated.Unsubscribe();
        m_OnBarbarianTribeRaided.Unsubscribe();
        m_OnBarbarianTribeHired.Unsubscribe();
        m_OnBarbarianTribeBribed.Unsubscribe();
        m_OnBarbarianTribeUnitRansomed.Unsubscribe();
        m_OnBarbarianTribeIncited.Unsubscribe();
        m_OnTradingPostChanged.Unsubscribe();
        m_OnUnitTakeDefenseDamage.Unsubscribe();
    }
    m_Started = false;
    Reset();
    return true;
}

// Linux XP2 RVA 0x28f1ee0
bool Achievements::CanUnlockAchievements() {
    bool allowed = CheckIntegrity();
    allowed &= !WorldBuilder::Manager::GetInstance().IsActive();
    allowed &= IsNotTutorial();
    return allowed;
}

// Linux XP2 RVA 0x28f1f20
bool Achievements::IsNotTutorial() {
    if (CheckIntegrity()) {
        const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
        if (ruleset && Platform::strcmp(ruleset, "RULESET_TUTORIAL") != 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28f1f60
void Achievements::UnlockAchievement(PlayerTypes player, const char* achievement) {
    if (!CanUnlockAchievements()) return;
    auto* utility = Globals::GetEngineUtility();
    if (!utility) return;
    auto* achievements = utility->GetAchievements();
    if (!achievements) return;
    if (player == Globals::GetLocalPlayer()) {
        achievements->Unlock(achievement);
    } else if (Globals::GetConfiguration()->IsHotseat()
        && m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player)).IsHuman()) {
        achievements->Unlock(achievement);
    }
}

// Linux XP2 RVA 0x28f2070
bool Achievements::IsRegularGame() {
    if (CheckIntegrity()) {
        const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
        if (ruleset
            && (Platform::strcmp(ruleset, "RULESET_STANDARD") == 0
                || Platform::strcmp(ruleset, "RULESET_EXPANSION_1") == 0
                || Platform::strcmp(ruleset, "RULESET_EXPANSION_2") == 0)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28f20e0
bool Achievements::IsRuleset(const char* name) {
    if (CheckIntegrity()) {
        const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
        if (ruleset && Platform::strcmp(ruleset, name) == 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28f2130
void Achievements::Check_ExtraLongCanalAchievement(const Map::Plot::Instance* pPlot) {
    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto* canal = districts.Find("DISTRICT_CANAL");
    const auto* cityCenter = districts.Find("DISTRICT_CITY_CENTER");
    const auto* panamaCanal = buildings.Find("BUILDING_PANAMA_CANAL");
    if (canal && panamaCanal && cityCenter) {
        // City centers, canals and Panama Canals joined to the plot.
        using Canal = std::tuple<int, int, int>;
        const int cityCenterType = cityCenter->GetCollectionIndex();
        const int canalType = canal->GetCollectionIndex();
        const int panamaCanalType = panamaCanal->GetCollectionIndex();
        std::function<void(const Map::Plot::Instance*, IntSet&, Canal&)> visit;
        visit = [&](const Map::Plot::Instance* plot, IntSet& visited, Canal& found) {
                if (!visited.emplace(plot->GetIndex()).second) return;
                const auto district = static_cast<int>(plot->GetDistrictType());
                const auto wonder = static_cast<int>(plot->GetCityAttributes().GetWonderType());
                if (district == cityCenterType) {
                    ++std::get<0>(found);
                } else if (district == canalType) {
                    ++std::get<1>(found);
                } else if (wonder == panamaCanalType) {
                    ++std::get<2>(found);
                } else {
                    return;
                }
                for (int direction = 0; direction < 6; ++direction) {
                    const auto* adjacent = plot->GetMap().GetAdjacentPlot(plot->GetLocation(),
                                                                           static_cast<DirectionTypes>(direction));
                    if (adjacent) visit(adjacent, visited, found);
                }
            };
        IntSet visited;
        Canal found(0, 0, 0);
        visit(pPlot, visited, found);
        if (std::get<0>(found) >= 2 && std::get<1>(found) >= 4 && std::get<2>(found) > 0) {
            UnlockAchievement(pPlot->GetOwner(), "VSV_ACHIEVEMENT_12");
        }
    }
}

// Linux XP2 RVA 0x28f2310
void Achievements::Check_VictoryDifficultyAchievements(PlayerTypes player) {
    std::string difficulty;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player));
    const auto handicap = configuration.GetHandicapTypeID();
    const auto& difficulties = Definitions::GetDifficultyDefinitions();
    const auto* definition = difficulties.Find(static_cast<uint>(handicap));
    if (definition) difficulty = definition->GetDifficultyType();

    const bool isRegularGame = IsRegularGame();
    if (isRegularGame) {
        static const std::vector<std::pair<std::string, std::string>> cheevos = {
            {"DIFFICULTY_DEITY", "NEW_ACHIEVEMENT_2_7"},
            {"DIFFICULTY_IMMORTAL", "NEW_ACHIEVEMENT_2_6"},
            {"DIFFICULTY_EMPEROR", "NEW_ACHIEVEMENT_2_5"},
            {"DIFFICULTY_KING", "NEW_ACHIEVEMENT_2_4"},
            {"DIFFICULTY_PRINCE", "NEW_ACHIEVEMENT_2_3"},
            {"DIFFICULTY_WARLORD", "NEW_ACHIEVEMENT_2_2"},
            {"DIFFICULTY_CHIEFTAIN", "NEW_ACHIEVEMENT_2_1"},
            {"DIFFICULTY_SETTLER", "NEW_ACHIEVEMENT_2_0"},
        };
        // A win also counts for every easier difficulty.
        bool reached = false;
        for (const auto& cheevo : cheevos) {
            if (cheevo.first == difficulty) reached = true;
            if (reached) UnlockAchievement(player, cheevo.second.c_str());
        }
    } else if (IsRuleset("RULESET_SCENARIO_VIKINGS")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC1_ACHIEVEMENT_07");
    } else if (IsRuleset("RULESET_SCENARIO_POLAND")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC2_ACHIEVEMENT_06");
    } else if (IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC3_ACHIEVEMENT_07");
    } else if (IsRuleset("RULESET_SCENARIO_ALEXANDER")) {
        UnlockAchievement(player, "DLC4_ACHIEVEMENT_06");
        if (difficulty == "DIFFICULTY_DEITY") {
            auto& alexander = Globals::GetPlayer(player);
            std::unique_ptr<Database::IDatabaseQuery1> ranking(Globals::GetContext()->GetGameplayDatabase()->Query(
                "SELECT Score from HistoricRankings where HistoricLeader='LOC_ALEXANDER_ENDGAME_RANKING_LEADER_1_NAME'", -1));
            if (ranking) {
                ranking->Step();
                const int score = ranking->GetInt(0);
                if (alexander.EditScoring().CalculateScore(true) >= score) UnlockAchievement(player, "DLC4_ACHIEVEMENT_07");
            }
        }
    } else if (IsRuleset("RULESET_SCENARIO_NUBIA")) {
        if (difficulty == "DIFFICULTY_DEITY") {
            static StringMap cheevos = {
                {"LEADER_CLEOPATRA", "DLC5_ACHIEVEMENT_07"},
                {"LEADER_AMANITORE", "DLC5_ACHIEVEMENT_08"},
            };
            std::string leader;
            const auto& playerConfiguration = m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player));
            const auto* leaderDefinition = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(playerConfiguration.GetLeaderTypeID()));
            if (leaderDefinition) leader = leaderDefinition->GetLeaderType();
            const auto cheevo = cheevos.find(leader);
            if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
        }
    } else if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC6_ACHIEVEMENT_04");
    } else if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "VSV_ACHIEVEMENT_49");
    }
}

// Linux XP2 RVA 0x28f3150
void Achievements::Check_VictoryLeaderAchievements(PlayerTypes player) {
    std::string leader;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player));
    const auto* definition = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (definition) leader = definition->GetLeaderType();

    const bool isRegularGame = IsRegularGame();
    if (isRegularGame) {
        static StringMap cheevos = {
            {"LEADER_BARBAROSSA", "NEW_ACHIEVEMENT_2_12"},
            {"LEADER_CATHERINE_DE_MEDICI", "NEW_ACHIEVEMENT_2_13"},
            {"LEADER_CATHERINE_DE_MEDICI_ALT", "NEW_ACHIEVEMENT_2_13"},
            {"LEADER_CLEOPATRA", "NEW_ACHIEVEMENT_2_14"},
            {"LEADER_GANDHI", "NEW_ACHIEVEMENT_2_15"},
            {"LEADER_GILGAMESH", "NEW_ACHIEVEMENT_2_16"},
            {"LEADER_GORGO", "NEW_ACHIEVEMENT_2_17"},
            {"LEADER_HARDRADA", "NEW_ACHIEVEMENT_2_18"},
            {"LEADER_HOJO", "NEW_ACHIEVEMENT_2_19"},
            {"LEADER_MONTEZUMA", "NEW_ACHIEVEMENT_2_20"},
            {"LEADER_MVEMBA", "NEW_ACHIEVEMENT_2_21"},
            {"LEADER_PEDRO", "NEW_ACHIEVEMENT_2_22"},
            {"LEADER_PERICLES", "NEW_ACHIEVEMENT_2_23"},
            {"LEADER_PETER_GREAT", "NEW_ACHIEVEMENT_2_24"},
            {"LEADER_PHILIP_II", "NEW_ACHIEVEMENT_2_25"},
            {"LEADER_QIN", "NEW_ACHIEVEMENT_2_26"},
            {"LEADER_SALADIN", "NEW_ACHIEVEMENT_2_27"},
            {"LEADER_TOMYRIS", "NEW_ACHIEVEMENT_2_28"},
            {"LEADER_TRAJAN", "NEW_ACHIEVEMENT_2_29"},
            {"LEADER_T_ROOSEVELT", "NEW_ACHIEVEMENT_2_30"},
            {"LEADER_T_ROOSEVELT_ROUGHRIDER", "NEW_ACHIEVEMENT_2_30"},
            {"LEADER_VICTORIA", "NEW_ACHIEVEMENT_2_31"},
            {"LEADER_JADWIGA", "DLC2_ACHIEVEMENT_01"},
            {"LEADER_JOHN_CURTIN", "DLC3_ACHIEVEMENT_01"},
            {"LEADER_ALEXANDER", "DLC4_ACHIEVEMENT_01"},
            {"LEADER_CYRUS", "DLC4_ACHIEVEMENT_02"},
            {"LEADER_AMANITORE", "DLC5_ACHIEVEMENT_01"},
            {"LEADER_JAYAVARMAN", "DLC6_ACHIEVEMENT_01"},
            {"LEADER_GITARJA", "DLC6_ACHIEVEMENT_02"},
            {"LEADER_CHANDRAGUPTA", "RAF_ACHIEVEMENT_02"},
            {"LEADER_GENGHIS_KHAN", "RAF_ACHIEVEMENT_04"},
            {"LEADER_LAUTARO", "RAF_ACHIEVEMENT_08"},
            {"LEADER_POUNDMAKER", "RAF_ACHIEVEMENT_09"},
            {"LEADER_ROBERT_THE_BRUCE", "RAF_ACHIEVEMENT_06"},
            {"LEADER_SEONDEOK", "RAF_ACHIEVEMENT_05"},
            {"LEADER_SHAKA", "RAF_ACHIEVEMENT_01"},
            {"LEADER_TAMAR", "RAF_ACHIEVEMENT_07"},
            {"LEADER_WILHELMINA", "RAF_ACHIEVEMENT_03"},
            {"LEADER_MANSA_MUSA", "VSV_ACHIEVEMENT_01"},
            {"LEADER_PACHACUTI", "VSV_ACHIEVEMENT_02"},
            {"LEADER_DIDO", "VSV_ACHIEVEMENT_03"},
            {"LEADER_SULEIMAN", "VSV_ACHIEVEMENT_04"},
            {"LEADER_KRISTINA", "VSV_ACHIEVEMENT_05"},
            {"LEADER_LAURIER", "VSV_ACHIEVEMENT_06"},
            {"LEADER_ELEANOR_ENGLAND", "VSV_ACHIEVEMENT_07"},
            {"LEADER_ELEANOR_FRANCE", "VSV_ACHIEVEMENT_07"},
            {"LEADER_MATTHIAS_CORVINUS", "VSV_ACHIEVEMENT_08"},
            {"LEADER_KUPE", "VSV_ACHIEVEMENT_09"},
            {"LEADER_LADY_SIX_SKY", "STK1_ACHIEVEMENT_01"},
            {"LEADER_SIMON_BOLIVAR", "STK1_ACHIEVEMENT_02"},
            {"LEADER_MENELIK", "STK2_ACHIEVEMENT_01"},
            {"LEADER_BASIL", "STK3_ACHIEVEMENT_01"},
            {"LEADER_AMBIORIX", "STK3_ACHIEVEMENT_02"},
            {"LEADER_HAMMURABI", "STK4_ACHIEVEMENT_01"},
            {"LEADER_LADY_TRIEU", "STK5_ACHIEVEMENT_01"},
            {"LEADER_KUBLAI_KHAN_CHINA", "STK5_ACHIEVEMENT_02"},
            {"LEADER_KUBLAI_KHAN_MONGOLIA", "STK5_ACHIEVEMENT_02"},
            {"LEADER_JOAO_III", "STK6_ACHIEVEMENT_01"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
        const auto& capabilities = Game::Capabilities::Manager::Get();
        if (capabilities.HasCapability(0x5fbfd802u)) UnlockAchievement(player, "STK1_ACHIEVEMENT_05");
    } else if (IsRuleset("RULESET_SCENARIO_VIKINGS")) {
        static StringMap cheevos = {
            {"LEADER_CNUT", "DLC1_ACHIEVEMENT_04"},
            {"LEADER_HARDRADA", "DLC1_ACHIEVEMENT_05"},
            {"LEADER_OLOF", "DLC1_ACHIEVEMENT_06"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_POLAND")) {
        static StringMap cheevos = {
            {"LEADER_POTOCKI", "DLC2_ACHIEVEMENT_03"},
            {"LEADER_RADZIWILL", "DLC2_ACHIEVEMENT_04"},
            {"LEADER_OSTROGSKI", "DLC2_ACHIEVEMENT_05"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        static StringMap cheevos = {
            {"LEADER_QUEENSLAND", "DLC3_ACHIEVEMENT_03"},
            {"LEADER_WESTERN_AUSTRALIA", "DLC3_ACHIEVEMENT_06"},
            {"LEADER_SCENARIO_VICTORIA", "DLC3_ACHIEVEMENT_05"},
            {"LEADER_SOUTH_AUSTRALIA", "DLC3_ACHIEVEMENT_04"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_NUBIA")) {
        UnlockAchievement(player, "DLC5_ACHIEVEMENT_06");
    } else if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        UnlockAchievement(player, "DLC6_ACHIEVEMENT_03");
    } else if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        static StringMap cheevos = {
            {"LEADER_BLACKDEATH_SCENARIO_ENGLAND", "VSV_ACHIEVEMENT_36"},
            {"LEADER_BLACKDEATH_SCENARIO_FRANCE", "VSV_ACHIEVEMENT_37"},
            {"LEADER_BLACKDEATH_SCENARIO_CASTILE", "VSV_ACHIEVEMENT_38"},
            {"LEADER_BLACKDEATH_SCENARIO_HOLY_ROMAN_EMPIRE", "VSV_ACHIEVEMENT_39"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        static StringMap cheevos = {
            {"LEADER_WARMACHINE_SCENARIO_FRANCE", "VSV_ACHIEVEMENT_43"},
            {"LEADER_WARMACHINE_SCENARIO_GERMANY", "VSV_ACHIEVEMENT_44"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    }
}

// Linux XP2 RVA 0x28f6320
void Achievements::Check_VictoryMapSizeAchievements(PlayerTypes player) {
    if (!IsRegularGame()) return;
    const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
    const auto* definition = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
    if (!definition) return;
    const char* sizeType = definition->GetMapSizeType();
    static StringMap cheevos = {
        {"MAPSIZE_DUEL", "NEW_ACHIEVEMENT_3_25"},
        {"MAPSIZE_TINY", "NEW_ACHIEVEMENT_3_26"},
        {"MAPSIZE_SMALL", "NEW_ACHIEVEMENT_3_27"},
        {"MAPSIZE_STANDARD", "NEW_ACHIEVEMENT_3_28"},
        {"MAPSIZE_LARGE", "NEW_ACHIEVEMENT_3_29"},
        {"MAPSIZE_HUGE", "NEW_ACHIEVEMENT_3_30"},
    };
    const auto cheevo = cheevos.find(sizeType);
    if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
}

// Linux XP2 RVA 0x28f6830
void Achievements::Check_VictoryMapTypeAchievements(PlayerTypes player) {
    if (!IsRegularGame()) return;
    const auto& configuration = m_Context->GetConfiguration();
    Path::FixedBuffer script;
    configuration.GetMapConfiguration().GetScript(script.GetBufferWriter(), script.GetBufferSize());
    if (script.GetLength() != 0) {
        Path::FixedBuffer title;
        Path::GetFileTitle(script.c_str(), title.GetBufferWriter(), title.GetBufferSize());
        const std::vector<std::tuple<Path::FixedBuffer, std::string>> cheevos = {
            {L"Continents", "NEW_ACHIEVEMENT_3_31"},
            {L"InlandSea", "NEW_ACHIEVEMENT_4_0"},
            {L"Island_Plates", "NEW_ACHIEVEMENT_4_1"},
            {L"Shuffle", "NEW_ACHIEVEMENT_4_2"},
            {L"Pangaea", "NEW_ACHIEVEMENT_4_3"},
            {L"Fractal", "NEW_ACHIEVEMENT_4_4"},
            {L"Archipelago", "RAF_ACHIEVEMENT_10"},
            {L"Archipelago_XP2", "RAF_ACHIEVEMENT_10"},
        };
        for (auto cheevo : cheevos) {
            if (std::get<0>(cheevo) == title) UnlockAchievement(player, std::get<1>(cheevo).c_str());
        }
    }
}

// Linux XP2 RVA 0x28f6eb0
void Achievements::Check_VictoryStartEraAchievements(PlayerTypes player) {
    if (!IsRegularGame()) return;
    const auto start = m_Context->GetConfiguration().GetStartEra();
    const auto* definition = Definitions::GetEraDefinitions().Find(static_cast<uint>(start));
    if (!definition) return;
    const std::string era(definition->GetEraType());
    static StringMap cheevos = {
        {"ERA_ANCIENT", "NEW_ACHIEVEMENT_4_28"},
        {"ERA_CLASSICAL", "NEW_ACHIEVEMENT_4_29"},
        {"ERA_MEDIEVAL", "NEW_ACHIEVEMENT_4_30"},
        {"ERA_RENAISSANCE", "NEW_ACHIEVEMENT_4_31"},
        {"ERA_INDUSTRIAL", "NEW_ACHIEVEMENT_5_0"},
        {"ERA_MODERN", "NEW_ACHIEVEMENT_5_1"},
        {"ERA_ATOMIC", "NEW_ACHIEVEMENT_5_2"},
        {"ERA_INFORMATION", "NEW_ACHIEVEMENT_5_3"},
    };
    const auto cheevo = cheevos.find(era);
    if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
}

// Linux XP2 RVA 0x28f74d0
void Achievements::Check_VictoryTypeAchievements(PlayerTypes player, VictoryTypes victory) {
    if (!IsRegularGame()) return;
    const auto* definition = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
    if (!definition) return;
    const std::string type(definition->GetVictoryType());
    static StringMap cheevos = {
        {"VICTORY_TECHNOLOGY", "NEW_ACHIEVEMENT_2_8"},
        {"VICTORY_RELIGIOUS", "NEW_ACHIEVEMENT_2_9"},
        {"VICTORY_CULTURE", "NEW_ACHIEVEMENT_2_10"},
        {"VICTORY_CONQUEST", "NEW_ACHIEVEMENT_2_11"},
        {"VICTORY_DIPLOMATIC", "VSV_ACHIEVEMENT_10"},
    };
    const auto cheevo = cheevos.find(type);
    if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
}

// Linux XP2 RVA 0x28f7930
void Achievements::Check_VictoryUniqueAchievements(PlayerTypes player, VictoryTypes victory) {
    if (Globals::GetConfiguration()->IsNetworkMultiplayer() && IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        for (const PlayerTypes& major : Globals::GetPlayerManager().GetWasEverAliveMajorIDs()) {
            UnlockAchievement(major, "DLC3_ACHIEVEMENT_08");
        }
    } else if (IsRegularGame()) {
        const auto* culture = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
        if (culture && Platform::strcmp(culture->GetVictoryType(), "VICTORY_CULTURE") == 0) {
            const auto& configuration = m_Context->GetConfiguration();
            const auto& winner = configuration.GetPlayerConfiguration(static_cast<uint>(player));
            const auto leader = winner.GetLeaderTypeID();
            const auto team = winner.GetTeam();
            for (const PlayerTypes& major : Globals::GetPlayerManager().GetWasEverAliveMajorIDs()) {
                if (major == player) continue;
                const auto& other = configuration.GetPlayerConfiguration(static_cast<uint>(major));
                if (other.GetTeam() != team && other.GetLeaderTypeID() == leader) {
                    UnlockAchievement(player, "NEW_ACHIEVEMENT_4_26");
                    break;
                }
            }
            const auto* leaderDefinition = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(winner.GetLeaderTypeID()));
            if (leaderDefinition && Platform::strcmp(leaderDefinition->GetLeaderType(), "LEADER_GENGHIS_KHAN") == 0) {
                UnlockAchievement(player, "RAF_ACHIEVEMENT_12");
            }
        }

        const auto* conquest = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
        if (conquest && Platform::strcmp(conquest->GetVictoryType(), "VICTORY_CONQUEST") == 0) {
            const auto& configuration = m_Context->GetConfiguration();
            const auto size = configuration.GetMapConfiguration().GetMapSize();
            const auto* map = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (map && Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_HUGE") == 0) {
                Path::FixedBuffer script;
                configuration.GetMapConfiguration().GetScript(script.GetBufferWriter(), script.GetBufferSize());
                if (script.GetLength() != 0) {
                    Path::FixedBuffer title;
                    Path::GetFileTitle(script.c_str(), title.GetBufferWriter(), title.GetBufferSize());
                    if (title == L"Island_Plates") UnlockAchievement(player, "NEW_ACHIEVEMENT_4_27");
                }
            }
        }

        const auto& winner = Globals::GetPlayer(player);
        const auto* religious = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
        if (religious && Platform::strcmp(religious->GetVictoryType(), "VICTORY_RELIGIOUS") == 0) {
            for (Player::Instance* const& minor : Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
                if (minor->GetInfluence().GetSuzerain() != winner.GetID()) continue;
                const auto type = Globals::GetPlayer(minor->GetID()).GetCivilizationType();
                const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(type));
                if (!civilization
                    || Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ZANZIBAR") != 0) continue;
                if (!winner.GetReligion().HasCreatedReligion()) continue;
                const auto created = winner.GetReligion().GetReligionTypeCreated();
                const auto* religion = Definitions::GetReligionDefinitions().Find(static_cast<uint>(created));
                if (religion && Platform::strcmp(religion->GetReligionType(), "RELIGION_ZOROASTRIANISM") == 0) {
                    UnlockAchievement(winner.GetID(), "NEW_ACHIEVEMENT_4_25");
                }
            }
        }

        if (m_bDarwin && m_bNewton) {
            const auto* science = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
            if (science && Platform::strcmp(science->GetVictoryType(), "VICTORY_TECHNOLOGY") == 0) {
                const auto& scientist = Globals::GetPlayer(player);
                for (auto city = scientist.GetCities().Begin(); city != scientist.GetCities().End(); ++city) {
                    const auto type = Globals::GetPlayer(city->GetOriginalOwner()).GetCivilizationType();
                    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(type));
                    if (civilization
                        && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0
                        && city->GetOriginalOwner() != city->GetOwner()) {
                        UnlockAchievement(scientist.GetID(), "NEW_ACHIEVEMENT_4_24");
                        break;
                    }
                }
            }
        }

        Globals::GetGame();
        if (Game::Eras::Get().HasDarkAge(player) == true) UnlockAchievement(player, "RAF_ACHIEVEMENT_33");

        if (Game::Economic::Manager::Get().IsAllowedToUse(player)) {
            const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
            const auto* map = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (map
                && (Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_STANDARD") == 0
                    || Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_LARGE") == 0
                    || Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_HUGE") == 0)
                && Game::Economic::Manager::Get().GetNumIndustries(player, false) >= 5
                && Game::Economic::Manager::Get().GetNumCorporations(player, false) <= 0) {
                UnlockAchievement(player, "STK5_ACHIEVEMENT_04");
            }
        }
    } else if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        if (Globals::GetGame()->GetCurrentGameTurn() > 80) UnlockAchievement(player, "VSV_ACHIEVEMENT_40");
        if (m_aiCitiesConquered[static_cast<int>(player)] > 4) UnlockAchievement(player, "VSV_ACHIEVEMENT_41");
    } else if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_WARMACHINE_SCENARIO_GERMANY") == 0
            && Globals::GetGame()->GetCurrentGameTurn() < 26) {
            UnlockAchievement(player, "VSV_ACHIEVEMENT_46");
        }
        if (m_aiUnitsTrained[static_cast<int>(player)] == 0) UnlockAchievement(player, "VSV_ACHIEVEMENT_45");
    }
}

// Linux XP2 RVA 0x28f8270
bool Achievements::HasWorldWonderAndImprovementInProximity(const Map::Plot::Instance* pPlot, const int iProximityRadius,
                                                           PlayerTypes player, const char* worldWonderName,
                                                           const char* improvementName) const {
    if (pPlot && iProximityRadius > 0 && player != PlayerTypes::NO_PLAYER && worldWonderName && improvementName) {
        const auto wonderHash = Utilities::MakeHash(worldWonderName);
        const auto improvementHash = Utilities::MakeHash(improvementName);
        const auto* wonder = Definitions::GetBuildingDefinitions().Find(wonderHash);
        const auto* improvement = Definitions::GetImprovementDefinitions().Find(improvementHash);
        const auto* map = Globals::GetMap();
        if (wonder && improvement && map) {
            const auto wonderType = static_cast<BuildingTypes>(wonder->GetCollectionIndex());
            const auto improvementType = static_cast<ImprovementTypes>(improvement->GetCollectionIndex());
            bool hasWonder = false;
            bool hasImprovement = false;
            map->IterateNeighbors(pPlot, iProximityRadius,
                [&hasWonder, &hasImprovement, wonderType, improvementType, player](const Map::Plot::Instance* plot) {
                    if (!plot || plot->GetOwner() != player) return;
                    if (plot->GetImprovementType() == improvementType) hasImprovement = true;
                    if (plot->GetCityAttributes().GetWonderType() == wonderType && plot->GetCityAttributes().IsWonderComplete()) {
                        hasWonder = true;
                    }
                });
            return hasWonder && hasImprovement;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28f8410
bool Achievements::HasNaturalWonderAndImprovementInProximity(const Map::Plot::Instance* pPlot, const int iProximityRadius,
                                                             PlayerTypes player, const char* naturalWonderName,
                                                             const char* improvementName) const {
    if (pPlot && iProximityRadius > 0 && player != PlayerTypes::NO_PLAYER && naturalWonderName && improvementName) {
        const auto wonderHash = Utilities::MakeHash(naturalWonderName);
        const auto improvementHash = Utilities::MakeHash(improvementName);
        const auto* wonder = Definitions::GetFeatureDefinitions().Find(wonderHash);
        const auto* improvement = Definitions::GetImprovementDefinitions().Find(improvementHash);
        const auto* map = Globals::GetMap();
        if (wonder && improvement && map) {
            const auto wonderType = static_cast<FeatureTypes>(wonder->GetCollectionIndex());
            const auto improvementType = static_cast<ImprovementTypes>(improvement->GetCollectionIndex());
            bool hasWonder = false;
            bool hasImprovement = false;
            map->IterateNeighbors(pPlot, iProximityRadius,
                [&hasWonder, &hasImprovement, wonderType, improvementType, player](const Map::Plot::Instance* plot) {
                    if (!plot) return;
                    if (plot->GetOwner() == player && plot->GetImprovementType() == improvementType) hasImprovement = true;
                    if (plot->GetFeatureType() == wonderType) hasWonder = true;
                });
            return hasWonder && hasImprovement;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28f85b0
void Achievements::OnTeamVictorious(TeamTypes team, VictoryTypes victory) {
    if (!CanUnlockAchievements()) return;
    for (Player::Instance* const& major : Globals::GetPlayerManager().GetWasEverAliveMajors()) {
        if (major->GetTeam() != team) continue;
        const auto player = major->GetID();
        Check_VictoryDifficultyAchievements(player);
        Check_VictoryLeaderAchievements(player);
        Check_VictoryMapSizeAchievements(player);
        Check_VictoryMapTypeAchievements(player);
        Check_VictoryStartEraAchievements(player);
        Check_VictoryTypeAchievements(player, victory);
        Check_VictoryUniqueAchievements(player, victory);
    }
}

// Linux XP2 RVA 0x28f8680
void Achievements::OnCivicBoostTriggered(Player::Instance* pkPlayer, CivicTypes) {
    if (!CanUnlockAchievements()) return;
    const auto player = static_cast<int>(pkPlayer->GetID());
    const int turn = Globals::GetGame()->GetCurrentGameTurn();
    if (m_aiTurnLastCivicBoost[player] < turn) {
        m_aiNumCivicBoostsThisTurn[player] = 1;
        m_aiTurnLastCivicBoost[player] = turn;
    } else {
        ++m_aiNumCivicBoostsThisTurn[player];
    }
    if (m_aiNumCivicBoostsThisTurn[player] >= 5) {
        UnlockAchievement(static_cast<PlayerTypes>(player), "NEW_ACHIEVEMENT_4_6");
    }
}

// Linux XP2 RVA 0x28f8740
void Achievements::OnTechBoostTriggered(Player::Instance* pkPlayer, TechTypes eTech) {
    if (!CanUnlockAchievements()) return;
    const auto player = static_cast<int>(pkPlayer->GetID());
    const int turn = Globals::GetGame()->GetCurrentGameTurn();
    if (m_aiTurnLastTechBoost[player] < turn) {
        m_aiNumTechBoostsThisTurn[player] = 1;
        m_aiTurnLastTechBoost[player] = turn;
    } else {
        ++m_aiNumTechBoostsThisTurn[player];
    }
    if (m_aiNumTechBoostsThisTurn[player] >= 5) {
        UnlockAchievement(static_cast<PlayerTypes>(player), "NEW_ACHIEVEMENT_4_5");
    }
    if (pkPlayer->GetID() != Globals::GetLocalPlayer()) return;
    const auto civilizationType = pkPlayer->GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_BABYLON_STK") == 0) {
        const auto* technology = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (!technology) return;
        const auto* technologyEra = technology->GetEraReference();
        if (!technologyEra) return;
        const auto* playerEra = Definitions::GetEraDefinitions().Find(static_cast<uint>(pkPlayer->GetEra()));
        if (playerEra && playerEra->GetChronologyIndex() > technologyEra->GetChronologyIndex()) {
            if (m_iPlayerTechBoostsPastCurrentEra++ >= 4) UnlockAchievement(pkPlayer->GetID(), "STK4_ACHIEVEMENT_02");
        }
    }
}

// Linux XP2 RVA 0x28f8900
void Achievements::OnInquisitionLaunched(PlayerTypes ePlayer, ReligionTypes) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(ePlayer).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SPAIN") == 0) {
        UnlockAchievement(ePlayer, "NEW_ACHIEVEMENT_3_21");
    }
}

// Linux XP2 RVA 0x28f89f0
void Achievements::OnGreatPersonActivated(Unit::Instance* pkUnit, GreatPersonIndividualTypes eIndividual) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit && pkUnit->GetOwner() == Globals::GetLocalPlayer()) {
        const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization) {
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_GRAN_COLOMBIA") == 0) {
                const auto* person = Definitions::GetGreatPersonIndividualDefinitions().Find(
                    static_cast<uint>(eIndividual));
                if (person && Platform::strcmp(person->GetGreatPersonClassType(),
                                               "GREAT_PERSON_CLASS_COMANDANTE_GENERAL") == 0) {
                    auto* engine = Globals::GetEngineUtility();
                    auto* achievements = engine ? engine->GetAchievements() : nullptr;
                    if (achievements) {
                        static const char* pCommandantes[] = {
                            "JOSE_DE_SUCRE", "PAULA_SANTANDER", "ANTONIO_PAEZ", "URDANETA", "MARINO",
                            "MACGREGOR",     "PIAR",            "NARINO",       "MONTILLA", "RIBAS",
                        };
                        int index = 0;
                        uint activated = 0;
                        bool isNew = false;
                        for (const char* commandante : pCommandantes) {
                            int count = 0;
                            eastl::string stat;
                            eastl::string name;
                            name.sprintf("GREAT_PERSON_INDIVIDUAL_COMMANDANTE_%s", commandante);
                            stat.sprintf("STK1_STATS_ACHIEVEMENT_04_%d", index);
                            achievements->GetStat(stat.c_str(), count);
                            if (Platform::strcmp(person->GetGreatPersonIndividualType(), name.c_str()) == 0) {
                                if (count == 0) {
                                    isNew = true;
                                    achievements->SetStat(stat.c_str(), 1);
                                }
                                ++activated;
                            } else if (count > 0) {
                                ++activated;
                            }
                            ++index;
                        }
                        if (isNew) achievements->ShowProgress("STK1_ACHIEVEMENT_04", activated, 10);
                        if (activated >= 10) UnlockAchievement(pkUnit->GetOwner(), "STK1_ACHIEVEMENT_04");
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SUMERIA") == 0) {
                int writings = 0;
                bool ownsWriting = false;
                for (const auto work : Game::Culture::Get().GetGreatWorks()) {
                    const auto* definition = Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(work.m_eType));
                    if (Platform::strcmp(definition->GetGreatWorkObjectType(), "GREATWORKOBJECT_WRITING") == 0) {
                        if (++writings > 1) break;
                    }
                    if (work.m_ePlayer == pkUnit->GetOwner()) ownsWriting = true;
                }
                if (writings == 1 && ownsWriting) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_3_22");
            }
        }
    }
    const auto* person = Definitions::GetGreatPersonIndividualDefinitions().Find(static_cast<uint>(eIndividual));
    if (!person) return;
    if (Platform::strcmp(person->GetGreatPersonIndividualType(), "GREAT_PERSON_INDIVIDUAL_CHARLES_DARWIN") == 0) {
        bool nearGalapagos = false;
        const auto* map = Globals::GetMap();
        const auto galapagosHash = Utilities::MakeHash("FEATURE_GALAPAGOS");
        const auto* galapagos = Definitions::GetFeatureDefinitions().Find(galapagosHash);
        if (galapagos) {
            const auto galapagosType = static_cast<FeatureTypes>(galapagos->GetCollectionIndex());
            map->IterateNeighbors(pkUnit->GetPlot(), 1,
                                  [&nearGalapagos, galapagosType](const Map::Plot::Instance* plot) {
                                      if (plot) nearGalapagos |= plot->GetFeatureType() == galapagosType;
                                  });
            if (nearGalapagos == true) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_3_23");
        }
        m_bDarwin = true;
    }
    if (Platform::strcmp(person->GetGreatPersonIndividualType(), "GREAT_PERSON_INDIVIDUAL_ISAAC_NEWTON") == 0) {
        m_bNewton = true;
    }
    if (Platform::strcmp(person->GetGreatPersonIndividualType(), "GREAT_PERSON_INDIVIDUAL_LEONARDO_DA_VINCI") == 0) {
        const auto* city = City::CManager::GetCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
        if (std::strcmp(city->GetName(), "LOC_CITY_NAME_NEW_YORK") == 0) {
            const auto sewerHash = Utilities::MakeHash("BUILDING_SEWER");
            if (Definitions::GetBuildingDefinitions().Find(sewerHash)) {
                bool hasDonatello = false;
                bool hasMichelangelo = false;
                City::GreatWorkBuildingArray buildings = city->GetBuildings().GetGreatWorkBuildings();
                for (auto& building : buildings) {
                    for (auto& slot : building.m_kSlots) {
                        if (static_cast<int>(slot.m_eGreatWorkIndex) == -1) continue;
                        const auto& name = Game::Culture::Get().GetGreatWorks()[static_cast<int>(slot.m_eGreatWorkIndex)].m_szGreatPersonName;
                        if (name == "LOC_GREAT_PERSON_INDIVIDUAL_DONATELLO_NAME") {
                            hasDonatello = true;
                        } else if (name == "LOC_GREAT_PERSON_INDIVIDUAL_MICHELANGELO_NAME") {
                            hasMichelangelo = true;
                        }
                    }
                }
                if (hasDonatello && hasMichelangelo) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_8");
            }
        }
    }
}

// Linux XP2 RVA 0x28f9190
void Achievements::OnGovernmentEnacted(Player::Instance* pPlayer, GovernmentTypes) {
    if (!CanUnlockAchievements()) return;
    UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_20");
    const auto civilizationType = Globals::GetPlayer(pPlayer->GetID()).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_GREECE") == 0 &&
        pPlayer->GetCulture().GetNumPolicySlots() >= 12) {
        UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_13");
    }
}

// Linux XP2 RVA 0x28f9240
void Achievements::OnImprovementConstructed(Map::Plot::Instance* pPlot, const ImprovementInitializationParameters& kParams) {
    const auto type = kParams.m_eType;
    if (!CanUnlockAchievements() || pPlot->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto civilizationType = Globals::GetPlayer(pPlot->GetOwner()).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
    if (ruleset && Platform::strcmp(ruleset, "RULESET_EXPANSION_2") == 0) {
        const auto& player = Globals::GetPlayer(pPlot->GetOwner());
        const auto* map = Globals::GetMap();
        const auto& cityPlots = map->GetCityPlots();
        const auto* terrace = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_TERRACE_FARM"));
        if (terrace && type == static_cast<ImprovementTypes>(terrace->GetCollectionIndex())) {
            const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
                static_cast<uint>(pPlot->GetOwner()));
            const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
            if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_PACHACUTI") == 0) {
                const auto* world = Globals::GetMap();
                const auto* aqueduct = Definitions::GetDistrictDefinitions().Find(Utilities::MakeHash("DISTRICT_AQUEDUCT"));
                int aqueducts = 0;
                int mountains = 0;
                for (int direction = 0; direction < 6; ++direction) {
                    const auto* adjacent = world->GetAdjacentPlot(pPlot->GetLocation(),
                                                                  static_cast<DirectionTypes>(direction));
                    if (!adjacent) continue;
                    if (aqueduct && adjacent->GetDistrictType() == static_cast<DistrictTypes>(aqueduct->GetCollectionIndex())) {
                        ++aqueducts;
                    }
                    if (adjacent->GetTerrainType() == static_cast<TerrainTypes>(2) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(5) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(8) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(11) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(14)) {
                        ++mountains;
                    }
                }
                if (mountains == 4 && aqueducts == 2) UnlockAchievement(pPlot->GetOwner(), "VSV_ACHIEVEMENT_24");
            }
        }
        const auto* geothermal = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_GEOTHERMAL_PLANT"));
        const auto* solar = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_SOLAR_FARM"));
        const auto* wind = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_WIND_FARM"));
        const auto* dam = Definitions::GetBuildingDefinitions().Find(Utilities::MakeHash("BUILDING_HYDROELECTRIC_DAM"));
        for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
            Map::CityPlotArray plots;
            cityPlots.GetPurchasedPlots(city->GetComponentID(), plots);
            int hasGeothermal = 0;
            int hasWind = 0;
            int hasSolar = 0;
            int hasDam = 0;
            if (dam) hasDam = city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(dam->GetCollectionIndex()));
            for (const auto index : plots) {
                const auto* plot = map->GetPlot(index);
                const auto improvement = plot->GetImprovementType();
                if (geothermal && improvement == static_cast<ImprovementTypes>(geothermal->GetCollectionIndex())) {
                    hasGeothermal = 1;
                } else if (solar && improvement == static_cast<ImprovementTypes>(solar->GetCollectionIndex())) {
                    hasSolar = 1;
                } else if (wind && improvement == static_cast<ImprovementTypes>(wind->GetCollectionIndex())) {
                    hasWind = 1;
                }
                if (hasGeothermal == 1 && hasWind == 1 && hasSolar == 1 && hasDam) {
                    UnlockAchievement(plot->GetOwner(), "VSV_ACHIEVEMENT_31");
                }
            }
        }
    }
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0) {
        const auto sphinxHash = Utilities::MakeHash("IMPROVEMENT_SPHINX");
        const auto* sphinx = Definitions::GetImprovementDefinitions().Find(sphinxHash);
        if (sphinx && static_cast<ImprovementTypes>(sphinx->GetCollectionIndex()) == type) {
            const auto floodplainsHash = Utilities::MakeHash("FEATURE_FLOODPLAINS");
            const auto* floodplains = Definitions::GetFeatureDefinitions().Find(floodplainsHash);
            if (floodplains) {
                const auto floodplainsType = static_cast<FeatureTypes>(floodplains->GetCollectionIndex());
                if (floodplainsType == pPlot->GetFeatureType()) {
                    bool nearPyramids = false;
                    const auto pyramidsHash = Utilities::MakeHash("BUILDING_PYRAMIDS");
                    const auto* pyramids = Definitions::GetBuildingDefinitions().Find(pyramidsHash);
                    if (pyramids) {
                        const auto pyramidsType = static_cast<BuildingTypes>(pyramids->GetCollectionIndex());
                        Globals::GetMap()->IterateNeighbors(pPlot, 1,
                            [&nearPyramids, floodplainsType, pyramidsType](const Map::Plot::Instance* plot) {
                                if (!plot) return;
                                nearPyramids |= plot->GetFeatureType() == floodplainsType &&
                                                plot->GetCityAttributes().GetWonderType() == pyramidsType &&
                                                plot->GetCityAttributes().IsWonderComplete() &&
                                                !plot->GetCityAttributes().IsDistrictPillaged();
                            });
                        if (nearPyramids) UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_3_8");
                    }
                }
            }
        }
    }
    const auto headHash = Utilities::MakeHash("IMPROVEMENT_COLOSSAL_HEAD");
    const auto* head = Definitions::GetImprovementDefinitions().Find(headHash);
    if (head && static_cast<ImprovementTypes>(head->GetCollectionIndex()) == type) {
        bool nearTemple = false;
        const auto templeHash = Utilities::MakeHash("BUILDING_TEMPLE");
        const auto* temple = Definitions::GetBuildingDefinitions().Find(templeHash);
        if (temple) {
            const auto templeType = static_cast<BuildingTypes>(temple->GetCollectionIndex());
            Globals::GetMap()->IterateNeighbors(pPlot, 1, [&nearTemple, templeType](const Map::Plot::Instance* plot) {
                if (!plot) return;
                ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildings;
                const auto* city = City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
                if (!city) return;
                city->GetBuildings().GetBuildingsAtLocation(plot->GetIndex(), buildings);
                for (const auto building : buildings) {
                    const auto* definition = Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
                    if (!definition) continue;
                    auto& rules = Rules::Buildings::Get();
                    if (rules.AreSameOrReplacement(static_cast<BuildingTypes>(definition->GetCollectionIndex()), templeType))
                        nearTemple = true;
                }
            });
            if (nearTemple) UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_3_1");
        }
    }
    const auto alcazarHash = Utilities::MakeHash("IMPROVEMENT_ALCAZAR");
    const auto* alcazar = Definitions::GetImprovementDefinitions().Find(alcazarHash);
    if (alcazar && static_cast<ImprovementTypes>(alcazar->GetCollectionIndex()) == type &&
        HasWorldWonderAndImprovementInProximity(pPlot, 2, pPlot->GetOwner(), "BUILDING_ALHAMBRA", "IMPROVEMENT_ALCAZAR")) {
        UnlockAchievement(pPlot->GetOwner(), "DLC1_ACHIEVEMENT_01");
    }
    const auto monasteryHash = Utilities::MakeHash("IMPROVEMENT_MONASTERY");
    const auto* monastery = Definitions::GetImprovementDefinitions().Find(monasteryHash);
    if (monastery && static_cast<ImprovementTypes>(monastery->GetCollectionIndex()) == type &&
        HasNaturalWonderAndImprovementInProximity(pPlot, 2, pPlot->GetOwner(), "FEATURE_GIANTS_CAUSEWAY",
                                                  "IMPROVEMENT_MONASTERY")) {
        UnlockAchievement(pPlot->GetOwner(), "DLC1_ACHIEVEMENT_02");
    }
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_FRANCE") == 0) {
        const auto chateauHash = Utilities::MakeHash("IMPROVEMENT_CHATEAU");
        const auto* chateau = Definitions::GetImprovementDefinitions().Find(chateauHash);
        if (chateau) {
            const auto chateauType = static_cast<ImprovementTypes>(chateau->GetCollectionIndex());
            const auto* city = City::CManager::GetCity(pPlot->GetCityAttributes().GetOwningCity());
            const int plotCount = City::CityHexspace::GetNumPlots();
            int chateaux = 0;
            for (int i = 0; i < plotCount; ++i) {
                const auto* plot = City::CityHexspace::GetPlotFromCityIndex(city, i);
                if (!plot) continue;
                const auto* worker = Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
                if (worker && worker->GetID() == city->GetID() && plot->GetImprovementType() == chateauType &&
                    !plot->IsImprovementPillaged()) {
                    ++chateaux;
                }
            }
            if (chateaux >= 5) {
                const auto wineHash = Utilities::MakeHash("RESOURCE_WINE");
                const auto* wine = Definitions::GetResourceDefinitions().Find(wineHash);
                if (wine) {
                    const auto wineType = static_cast<ResourceTypes>(wine->GetCollectionIndex());
                    if (city->GetResources().CountLocalResourceTypes(wineType, true) != 0) {
                        UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_3_11");
                    }
                }
            }
        }
    }
    if (IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        const auto wellHash = Utilities::MakeHash("IMPROVEMENT_OIL_WELL");
        const auto* well = Definitions::GetImprovementDefinitions().Find(wellHash);
        if (well && static_cast<ImprovementTypes>(well->GetCollectionIndex()) == type &&
            Globals::GetGame()->GetCurrentGameTurn() == 60) {
            UnlockAchievement(pPlot->GetOwner(), "DLC3_ACHIEVEMENT_09");
        }
    }
    const auto& owner = Globals::GetPlayer(pPlot->GetOwner());
    if (owner.GetStats().GetNumImprovedTiles() >= 6) UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_4_14");
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SCOTLAND") == 0) {
        const auto golfHash = Utilities::MakeHash("IMPROVEMENT_GOLF_COURSE");
        const auto* golf = Definitions::GetImprovementDefinitions().Find(golfHash);
        if (golf && static_cast<ImprovementTypes>(golf->GetCollectionIndex()) == type &&
            owner.GetStats().IsWonderLostPlot(pPlot->GetIndex())) {
            UnlockAchievement(pPlot->GetOwner(), "RAF_ACHIEVEMENT_14");
        }
    }
    if (!IsRegularGame()) return;
    const auto fisheryHash = Utilities::MakeHash("IMPROVEMENT_FISHERY");
    const auto* fishery = Definitions::GetImprovementDefinitions().Find(fisheryHash);
    if (!fishery) return;
    if (static_cast<ImprovementTypes>(fishery->GetCollectionIndex()) == type) {
        const auto reefHash = Utilities::MakeHash("FEATURE_BARRIER_REEF");
        const auto* reef = Definitions::GetFeatureDefinitions().Find(reefHash);
        const auto* map = Globals::GetMap();
        if (reef && map) {
            const auto reefType = static_cast<FeatureTypes>(reef->GetCollectionIndex());
            bool nearReef = false;
            map->IterateNeighbors(pPlot, 1, [&nearReef, reefType](const Map::Plot::Instance* plot) {
                if (plot && plot->GetFeatureType() == reefType) nearReef = true;
            });
            if (nearReef) UnlockAchievement(pPlot->GetOwner(), "RAF_ACHIEVEMENT_27");
        }
    }
    if (!Game::Economic::Manager::Get().IsAllowedToUse(pPlot->GetOwner())) return;
    const auto& economy = Game::Economic::Manager::Get();
    const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
    const auto* mapSize = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
    if (!mapSize) return;
    const auto player = pPlot->GetOwner();
    if (Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_STANDARD") == 0 ||
        Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_LARGE") == 0 ||
        Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_HUGE") == 0) {
        uint monopolies = 0;
        for (const auto& resource : Definitions::GetResourceDefinitions()) {
            const auto resourceType = static_cast<ResourceTypes>(resource->GetCollectionIndex());
            const int total = economy.GetNumResourceType(resourceType);
            const int controlled = economy.GetNumControlledResources(player, resourceType);
            if (controlled > 0 && total == controlled) UnlockAchievement(player, "STK5_ACHIEVEMENT_03");
            monopolies += economy.HasResourceMonopolyOf(player, resourceType);
        }
        if (monopolies >= 5) UnlockAchievement(player, "STK5_ACHIEVEMENT_05");
    }
}

// Linux XP2 RVA 0x28fa150
void Achievements::OnUnitSacrificed(const Unit::Instance* pUnit, const Unit::Instance* pSoothsayer) {
    const auto& promotions = Definitions::GetUnitPromotionDefinitions();
    const auto* messenger = promotions.Find("PROMOTION_SOOTHSAYER_MESSENGER");
    const auto* inquisitor = promotions.Find("PROMOTION_SOOTHSAYER_INQUISITOR");
    const auto* zealot = promotions.Find("PROMOTION_SOOTHSAYER_ZEALOT");
    if (messenger && inquisitor && zealot &&
        pSoothsayer->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(messenger->GetCollectionIndex())) &&
        pSoothsayer->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(inquisitor->GetCollectionIndex())) &&
        pSoothsayer->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(zealot->GetCollectionIndex()))) {
        const auto* robot = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_GIANT_DEATH_ROBOT"));
        if (!robot || static_cast<UnitTypes>(robot->GetCollectionIndex()) != pUnit->GetType()) return;
        const auto* antiAir = promotions.Find("PROMOTION_GDR_AA_DEFENSE");
        const auto* siegeLaser = promotions.Find("PROMOTION_GDR_SIEGE_LASER");
        const auto* movement = promotions.Find("PROMOTION_GDR_BONUS_MOVEMENT");
        const auto* armor = promotions.Find("PROMOTION_GDR_ARMOR_UPGRADE");
        if (antiAir && siegeLaser && movement && armor &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(antiAir->GetCollectionIndex())) &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(siegeLaser->GetCollectionIndex())) &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(movement->GetCollectionIndex())) &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(armor->GetCollectionIndex()))) {
            UnlockAchievement(pSoothsayer->GetOwner(), "STK1_ACHIEVEMENT_07");
        }
    }
}

// Linux XP2 RVA 0x28fa3c0
void Achievements::OnContaminationCleared(Unit::Instance* pUnit, const Map::Plot::Instance*, Player::Instance& pkPlayer) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = pkPlayer.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ROME") == 0) {
        const auto legionHash = Utilities::MakeHash("UNIT_ROMAN_LEGION");
        const auto* legion = Definitions::GetUnitDefinitions().Find(legionHash);
        if (legion && static_cast<UnitTypes>(legion->GetCollectionIndex()) == pUnit->GetType()) {
            UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_18");
        }
    }
}

// Linux XP2 RVA 0x28fa470
void Achievements::OnDiplomaticVisibilityChanged(const Player::Instance* pkViewingPlayer, const Player::Instance*) {
    if (!CanUnlockAchievements()) return;
    int secret = 0;
    for (const auto id : Globals::GetPlayerManager().GetWasEverAliveMajorIDs()) {
        if (id != pkViewingPlayer->GetID() && pkViewingPlayer->GetDiplomacy().GetVisibilityOn(id) > DiplomaticVisibilityTypes::VISIBILITY_SECRET) ++secret;
    }
    if (secret >= 5) UnlockAchievement(pkViewingPlayer->GetID(), "NEW_ACHIEVEMENT_4_21");
}

// Linux XP2 RVA 0x28fa530
void Achievements::OnUnitCreated(Unit::Instance* pUnit, const City::Instance*) {
    if (!CanUnlockAchievements()) return;
    if (pUnit->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(pUnit->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    const auto owner = pUnit->GetOwner();
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pUnit->GetType()));
    if (definition && Platform::strncmp(definition->GetTypeName(), "UNIT_GREAT_", 11) != 0) {
        ++m_aiUnitsTrained[static_cast<int>(owner)];
    }
    if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        const auto doctorHash = Utilities::MakeHash("UNIT_PLAGUE_DOCTOR");
        const auto* doctor = Definitions::GetUnitDefinitions().Find(doctorHash);
        if (doctor && static_cast<UnitTypes>(doctor->GetCollectionIndex()) == pUnit->GetType()) {
            ++m_aiPlagueDoctorsTrained[static_cast<int>(owner)];
            if (m_aiPlagueDoctorsTrained[static_cast<int>(owner)] >= 25) {
                UnlockAchievement(pUnit->GetOwner(), "VSV_ACHIEVEMENT_42");
            }
        }
    }
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SCYTHIA") == 0) {
        const auto archerHash = Utilities::MakeHash("UNIT_SCYTHIAN_HORSE_ARCHER");
        const auto* archer = Definitions::GetUnitDefinitions().Find(archerHash);
        if (archer) {
            const auto archerType = static_cast<UnitTypes>(archer->GetCollectionIndex());
            if (archerType == pUnit->GetType() &&
                player.GetStats().GetNumUnitsOfType(archerType, static_cast<MilitaryFormationTypes>(0), false, false) >= 10) {
                UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_20");
            }
        }
    }
    if (player.GetStats().GetNumArmy() >= 1 && player.GetStats().GetNumArmada() >= 2) {
        UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_24");
    }
}

// Linux XP2 RVA 0x28fa780
void Achievements::OnUnitCreatedInCity(Unit::Instance* pUnit, const City::Instance* pkCity) {
    if (!CanUnlockAchievements() || !IsRegularGame()) return;
    if (pUnit->GetOwner() == PlayerTypes::NO_PLAYER || pkCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pUnit->GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_SHAKA") == 0 &&
        pUnit->GetMilitaryFormation() == static_cast<MilitaryFormationTypes>(1)) {
        const auto impiHash = Utilities::MakeHash("UNIT_ZULU_IMPI");
        const auto* impi = Definitions::GetUnitDefinitions().Find(impiHash);
        if (!impi) return;
        const auto impiType = static_cast<UnitTypes>(impi->GetCollectionIndex());
        if (pUnit->GetType() != impiType) return;
        const auto ikandaHash = Utilities::MakeHash("DISTRICT_IKANDA");
        const auto* ikanda = Definitions::GetDistrictDefinitions().Find(ikandaHash);
        if (!ikanda) return;
        const auto ikandaType = static_cast<DistrictTypes>(ikanda->GetCollectionIndex());
        if (pkCity->GetDistricts().HasDistrict(ikandaType, true, false)) {
            UnlockAchievement(pUnit->GetOwner(), "RAF_ACHIEVEMENT_18");
        }
    }
}

// Linux XP2 RVA 0x28fa910
void Achievements::OnUnitArmyFormed(const Unit::Instance* pkUnit) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetStats().GetNumArmy() >= 1 && player.GetStats().GetNumArmada() >= 2) {
        UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_3_24");
    }
}

// Linux XP2 RVA 0x28fa990
void Achievements::OnCityPopulationChanged(const City::Instance* pkCity, int) {
    if (!CanUnlockAchievements()) return;
    if (pkCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(pkCity->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_KONGO") == 0 &&
        pkCity->IsCapital() && pkCity->GetPopulation() >= 30) {
        UnlockAchievement(pkCity->GetOwner(), "NEW_ACHIEVEMENT_3_16");
    }
}

// Linux XP2 RVA 0x28faac0
void Achievements::OnUnitWMDStrike(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit->GetOwner() == PlayerTypes::NO_PLAYER || eWMD == WMDTypes::NO_WMD) return;
    const auto* map = Globals::GetMap();
    const auto target = pkPlot->GetLocation();
    int wondersHit = 0;
    const int radius = Definitions::GetWMDDefinitions().At(static_cast<uint>(eWMD))->GetBlastRadius() + 1;
    ::Types::Vector<uint, ::Types::LinearAlloc::DefaultInline<uint, 64, 51, 0>> plots;
    map->IterateNeighbors(target, radius, [map, radius, &target, &wondersHit](const Map::Plot::Instance* plot) {
        if (map->GetPlotDistance(target, plot->GetLocation()) > radius) return;
        if (plot->GetCityAttributes().GetWonderType() != BuildingTypes::NO_BUILDING &&
            plot->GetCityAttributes().IsWonderComplete()) {
            ++wondersHit;
        }
    });
    if (wondersHit >= 7) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_9");
    const auto* unitPlot = pkUnit->GetPlot();
    if (unitPlot && unitPlot->GetContinentType() != ContinentTypes::NO_CONTINENT) {
        const auto continentType = unitPlot->GetContinentType();
        const auto* continent = Definitions::GetContinentDefinitions().Find(static_cast<uint>(continentType));
        if (continent && Platform::strcmp(continent->GetContinentType(), "CONTINENT_NENA") == 0) {
            const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
            int balloons = 0;
            for (auto unit = player.GetUnits().Begin(); unit != player.GetUnits().End(); ++unit) {
                const auto* plot = unit->GetPlot();
                if (!plot) continue;
                const auto type = plot->GetContinentType();
                if (type == ContinentTypes::NO_CONTINENT) continue;
                const auto* other = Definitions::GetContinentDefinitions().Find(static_cast<uint>(type));
                if (!other || Platform::strcmp(other->GetContinentType(), "CONTINENT_NENA") != 0) continue;
                const auto definitionType = unit->GetType();
                const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(definitionType));
                if (definition && Platform::strcmp(definition->GetUnitType(), "UNIT_OBSERVATION_BALLOON") == 0) {
                    ++balloons;
                }
            }
            if (balloons >= 9) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_7");
        }
    }
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkUnit->GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (leader && IsRegularGame() && Platform::strcmp(leader->GetLeaderType(), "LEADER_CHANDRAGUPTA") == 0) {
        UnlockAchievement(pkUnit->GetOwner(), "RAF_ACHIEVEMENT_16");
    }
}

// Linux XP2 RVA 0x28faed0
void Achievements::OnImportResource(const Player::Instance& kPlayer, ResourceTypes, int iAmount) {
    if (!CanUnlockAchievements() || iAmount <= 0) return;
    for (Player::Instance* const& minor : Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (minor->GetInfluence().GetSuzerain() != kPlayer.GetID()) continue;
        const auto civilizationType = Globals::GetPlayer(minor->GetID()).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_HATTUSA") == 0) {
            UnlockAchievement(kPlayer.GetID(), "NEW_ACHIEVEMENT_3_0");
        }
    }
}

// Linux XP2 RVA 0x28fafe0
void Achievements::OnUnitAirLifted(Unit::Instance* pUnit, const PlotCoord&) {
    if (!CanUnlockAchievements()) return;
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pUnit->GetType()));
    if (Platform::strcmp(definition->GetUnitType(), "UNIT_SLINGER") == 0 && pUnit->GetExperience().GetLevel() >= 3) {
        UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_9");
    }
}

// Linux XP2 RVA 0x28fb070
void Achievements::OnUnitDiscoveredVolcano(const Unit::Instance* pkUnit, int iPlotIndex) {
    if (!CanUnlockAchievements()) return;
    const auto volcano = Map::Feature::Manager::Edit().GetVolcanoType(iPlotIndex);
    const auto* ngauruhoe = Definitions::GetNamedVolcanoDefinitions().Find(Utilities::MakeHash("NAMED_VOLCANO_NGAURUHOE"));
    if (!ngauruhoe || static_cast<int>(volcano) != ngauruhoe->GetCollectionIndex()) return;
    const auto toaHash = Utilities::MakeHash("UNIT_MAORI_TOA");
    const auto* toa = Definitions::GetUnitDefinitions().Find(toaHash);
    if (toa && static_cast<UnitTypes>(toa->GetCollectionIndex()) == pkUnit->GetType()) {
        UnlockAchievement(pkUnit->GetOwner(), "VSV_ACHIEVEMENT_25");
    }
}

// Linux XP2 RVA 0x28fb140
void Achievements::OnUnitKilledInCombat(const Unit::Instance* pkUnit, const Unit::Instance* pkKiller) {
    if (!CanUnlockAchievements() || !pkUnit || !pkKiller) return;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkKiller->GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (leader && Platform::strcmp("LEADER_MATTHIAS_CORVINUS", leader->GetLeaderType()) == 0 &&
        configuration.IsHuman()) {
        const auto& killer = Globals::GetPlayer(pkKiller->GetOwner());
        if (killer.GetReligion().HasCreatedReligion() == true) {
            const auto religionType = killer.GetReligion().GetReligionTypeCreated();
            const auto* religion = Definitions::GetReligionDefinitions().Find(static_cast<uint>(religionType));
            if (Platform::strcmp(religion->GetReligionType(), "RELIGION_CATHOLICISM") == 0 ||
                Platform::strcmp(religion->GetReligionType(), "RELIGION_PROTESTANTISM") == 0) {
                const auto& killed = Globals::GetPlayer(pkUnit->GetOwner());
                if (killed.GetReligion().HasCreatedReligion() == true) {
                    const auto otherType = killed.GetReligion().GetReligionTypeCreated();
                    const auto* other = Definitions::GetReligionDefinitions().Find(static_cast<uint>(otherType));
                    if (Platform::strcmp(other->GetReligionType(), "RELIGION_CATHOLICISM") != 0 &&
                        Platform::strcmp(other->GetReligionType(), "RELIGION_PROTESTANTISM") != 0) {
                        UnlockAchievement(pkKiller->GetOwner(), "VSV_ACHIEVEMENT_23");
                    }
                }
            }
        }
    }
    const auto& killed = Globals::GetPlayer(pkUnit->GetOwner());
    const auto& killer = Globals::GetPlayer(pkKiller->GetOwner());
    if (killed.IsMajor() && killer.IsHuman() && killed.GetCapitalContinent() != killer.GetCapitalContinent()) {
        const auto* killerType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkKiller->GetType()));
        const auto* killedType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkUnit->GetType()));
        if (killerType && killedType &&
            Platform::strcmp(killerType->GetUnitType(), "UNIT_ETHIOPIAN_OROMO_CAVALRY") == 0 &&
            Platform::strcmp(killedType->GetUnitType(), "UNIT_INFANTRY") == 0) {
            UnlockAchievement(pkKiller->GetOwner(), "STK2_ACHIEVEMENT_02");
        }
    }
    if (leader && Platform::strcmp("LEADER_AMBIORIX", leader->GetLeaderType()) == 0 && configuration.IsHuman()) {
        Globals::GetPlayer(pkKiller->GetOwner());
        const auto* killerType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkKiller->GetType()));
        const auto* killedType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkUnit->GetType()));
        if (killerType && killedType && Platform::strcmp(killerType->GetUnitType(), "UNIT_GAUL_GAESATAE") == 0 &&
            Platform::strcmp(killedType->GetUnitType(), "UNIT_TANK") == 0) {
            UnlockAchievement(pkKiller->GetOwner(), "STK3_ACHIEVEMENT_04");
        }
    }
    if (pkUnit->IsHero() && pkKiller->IsHero()) UnlockAchievement(pkKiller->GetOwner(), "STK4_ACHIEVEMENT_04");
    const auto* zombie = Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
    if (zombie && static_cast<UnitTypes>(zombie->GetCollectionIndex()) == pkUnit->GetType()) {
        int startPercent = 0;
        if (Globals::GetGame()->GetGameEndTurn() != 0) {
            startPercent = Globals::GetGame()->GetGameStartTurn() * 50 / Globals::GetGame()->GetGameEndTurn();
        }
        const auto deathsKey = Utilities::MakeHash("GAME_NUMBER_OF_ZOMBIE_DEATHS");
        const int deaths = m_Context->GetGame()->GetDynamicProperties().GetVariant(deathsKey);
        FixedPointT<8> scale(0.5f);
        scale = scale * FixedPointT<8>(100) / FixedPointT<8>(Globals::GetPlayerManager().GetWasEverAliveMajorsCount());
        const auto deathPercent = FixedPointT<8>(deaths).ScaleByPercentage(scale, nullptr);
        if (deathPercent.AsInt() + startPercent >= 50) UnlockAchievement(pkKiller->GetOwner(), "STK6_ACHIEVEMENT_04");
    }
}

// Linux XP2 RVA 0x28fb6a0
void Achievements::OnTradeRouteStarted(const Player::CityID& pOrigin, const Player::CityID& pDestination) {
    if (!CanUnlockAchievements()) return;
    const auto configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pOrigin.GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (Platform::strcmp("LEADER_MANSA_MUSA", leader->GetLeaderType()) == 0) {
        const char* name = City::CManager::GetCity(pDestination)->GetName();
        if (name && Platform::strcmp("LOC_CITY_NAME_MECCA", name) == 0) {
            const auto* route = Trade::Manager::Get().GetRoute(pOrigin, pDestination);
            if (route->GetOriginYieldAmount(YIELD_GOLD).AsInt() >= 30) {
                UnlockAchievement(pOrigin.GetOwner(), "VSV_ACHIEVEMENT_26");
            }
        }
    }
}

// Linux XP2 RVA 0x28fb7e0
void Achievements::OnCityRenamed(const City::Instance& City) {
    if (!CanUnlockAchievements()) return;
    if (!City.IsOriginalCapital()) return;
    const auto ownerType = Globals::GetPlayer(City.GetOwner()).GetCivilizationType();
    const auto* owner = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(ownerType));
    if (!owner || Platform::strcmp(owner->GetCivilizationType(), "CIVILIZATION_OTTOMAN") != 0) return;
    const auto originalType = Globals::GetPlayer(City.GetOriginalOwner()).GetCivilizationType();
    const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
    if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_OTTOMAN") != 0) {
        UnlockAchievement(City.GetOwner(), "VSV_ACHIEVEMENT_28");
    }
}

// Linux XP2 RVA 0x28fb8c0
void Achievements::OnTechnologyResearched(Player::Instance* pPlayer, TechTypes) {
    static const char* future_techs[] = {
        "TECH_SEASTEADS",          "TECH_ADVANCED_AI",     "TECH_ADVANCED_POWER_CELLS", "TECH_CYBERNETICS",
        "TECH_SMART_MATERIALS",    "TECH_PREDICTIVE_SYSTEMS", "TECH_OFFWORLD_MISSION",
    };
    if (!CanUnlockAchievements()) return;
    if (Globals::GetPlayerManager().GetWasEverAliveMajorIDs().size() < 8) return;
    int researched = 0;
    for (int i = 0; i < 7; ++i) {
        const auto* technology = Definitions::GetTechnologyDefinitions().Find(Utilities::MakeHash(future_techs[i]));
        if (technology && pPlayer->GetTechs().HasTech(static_cast<TechTypes>(technology->GetCollectionIndex()))) {
            if (++researched == 7) UnlockAchievement(pPlayer->GetID(), "VSV_ACHIEVEMENT_33");
        }
    }
}

// Linux XP2 RVA 0x28fb9a0
void Achievements::OnProjectAdvancedInCity(City::Instance* pCity, ProjectTypes eProj) {
    if (!CanUnlockAchievements()) return;
    const auto* project = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProj));
    if (project && Platform::strcmp("PROJECT_CARBON_RECAPTURE", project->GetTypeName()) == 0) {
        if (pCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
        ++m_aiCarbonRecaptures[static_cast<int>(pCity->GetOwner())];
        if (m_aiCarbonRecaptures[static_cast<int>(pCity->GetOwner())] >= 10) {
            UnlockAchievement(pCity->GetOwner(), "VSV_ACHIEVEMENT_32");
        }
    }
}

// Linux XP2 RVA 0x28fba50
void Achievements::OnGameTurnStarted(uint) {
    if (!CanUnlockAchievements()) return;
    for (Player::Instance* const& major : Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const auto civilizationType = Globals::GetPlayer(major->GetID()).GetCivilizationType();
        City::CityHexspace::GetNumPlots();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        const auto& player = Globals::GetPlayer(major->GetID());
        if (player.IsHuman()) {
            const auto* map = Globals::GetMap();
            const auto& cityPlots = map->GetCityPlots();
            const auto* canal = Definitions::GetDistrictDefinitions().Find(Utilities::MakeHash("DISTRICT_CANAL"));
            const auto* dam = Definitions::GetDistrictDefinitions().Find(Utilities::MakeHash("DISTRICT_DAM"));
            const auto* aqueduct = Definitions::GetDistrictDefinitions().Find(Utilities::MakeHash("DISTRICT_AQUEDUCT"));
            const auto* bridge = Definitions::GetBuildingDefinitions().Find(Utilities::MakeHash("BUILDING_GOLDEN_GATE_BRIDGE"));
            const auto* tunnel = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_MOUNTAIN_TUNNEL"));
            const auto railroad = static_cast<RouteTypes>(Definitions::GetRouteDefinitions().FindIndex("ROUTE_RAILROAD"));
            for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
                bool hasCanal = false;
                bool hasDam = false;
                bool hasAqueduct = false;
                bool hasBridge = false;
                bool hasRailroad = false;
                bool hasTunnel = false;
                uint zombies = 0;
                Map::CityPlotArray plots;
                cityPlots.GetPurchasedPlots(city->GetComponentID(), plots);
                hasBridge = bridge && city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(bridge->GetCollectionIndex()));
                hasCanal = canal && city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(canal->GetCollectionIndex()), true, false);
                hasAqueduct = aqueduct && city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(aqueduct->GetCollectionIndex()), true, false);
                hasDam = dam && city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(dam->GetCollectionIndex()), true, false);
                for (const auto index : plots) {
                    const auto* plot = map->GetPlot(index);
                    if (tunnel && plot->GetImprovementType() == static_cast<ImprovementTypes>(tunnel->GetCollectionIndex())) {
                        hasTunnel = true;
                    }
                    if (plot->GetRouteType() == railroad) hasRailroad = true;
                    if (hasCanal && hasDam && hasAqueduct && hasRailroad && hasBridge && hasTunnel) {
                        UnlockAchievement(plot->GetOwner(), "VSV_ACHIEVEMENT_13");
                    }
                }
                const auto* zombie = Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
                if (zombie) {
                    for (auto unit = player.GetUnits().Begin(); unit != player.GetUnits().End(); ++unit) {
                        if (static_cast<UnitTypes>(zombie->GetCollectionIndex()) == unit->GetType()) ++zombies;
                    }
                    if (zombies < 20) continue;
                    UnlockAchievement(player.GetID(), "STK6_ACHIEVEMENT_03");
                }
            }
        }
        if (civilization && Platform::strcmp("CIVILIZATION_SWEDEN", civilization->GetCivilizationType()) == 0) {
            const auto* map = Globals::GetMap();
            const auto* museum = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_OPEN_AIR_MUSEUM"));
            if (museum) {
                // The search below stops before the two water terrains.
                static const int Terrains[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
                const auto museumType = static_cast<ImprovementTypes>(museum->GetCollectionIndex());
                int distinct = 0;
                const Map::Plot::Instance* cityPlot;
                {
                    int seen[5] = {};
                    for (auto city = major->GetCities().Begin(); city != major->GetCities().End(); ++city) {
                        Map::CityPlotArray plots;
                        map->GetCityPlots().GetPurchasedPlots(city->GetComponentID(), plots);
                        for (const auto index : plots) {
                            if (map->GetPlot(index)->GetImprovementType() != museumType) continue;
                            cityPlot = map->GetPlot(city->GetLocation());
                            if (cityPlot) {
                                for (int i = 0; i < 15; ++i) {
                                    if (static_cast<int>(cityPlot->GetTerrainType()) == Terrains[i] && seen[i / 3] == 0) {
                                        seen[i / 3] = 1;
                                        ++distinct;
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
                if (distinct >= 5) {
                    UnlockAchievement(cityPlot->GetOwner(), "VSV_ACHIEVEMENT_29");
                    break;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28fc280
void Achievements::OnPlotPreSubmergedStateChanged(const PlotCoord plot, const bool bIsSubmerging) {
    if (!bIsSubmerging) return;
    const auto* submerged = Globals::GetMap()->GetPlot(plot);
    const auto* stonehenge = Definitions::GetBuildingDefinitions().Find(Utilities::MakeHash("BUILDING_STONEHENGE"));
    if (!City::CManager::GetAttributes(submerged).GetOwningCity().IsValid()) return;
    const auto* city = City::CManager::GetCity(City::CManager::GetAttributes(submerged).GetOwningCity());
    if (city && stonehenge &&
        city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(stonehenge->GetCollectionIndex())) &&
        city->GetBuildings().GetBuildingLocation(static_cast<BuildingTypes>(stonehenge->GetCollectionIndex())) ==
            submerged->GetIndex()) {
        UnlockAchievement(city->GetOwner(), "VSV_ACHIEVEMENT_18");
    }
}

// Linux XP2 RVA 0x28fc3a0
void Achievements::OnCapitalCityChanged(const City::Instance* pkCity) {
    if (!CanUnlockAchievements()) return;
    const auto* plot = Globals::GetMap()->GetPlot(pkCity->GetLocation());
    const auto& player = Globals::GetPlayer(pkCity->GetOwner());
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkCity->GetOwner()));
    const auto continent = static_cast<uint>(plot->GetContinentType());
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (0 != Platform::strcmp("LEADER_DIDO", leader->GetLeaderType())) return;
    bool seen = false;
    for (int i = 0; i < 5; ++i) {
        if (m_DidoMoveContinents[i] == continent) {
            seen = true;
            break;
        }
    }
    if (!seen) {
        for (int i = 0; i < 5; ++i) {
            if (m_DidoMoveContinents[i] == static_cast<uint>(-1)) {
                m_DidoMoveContinents[i] = continent;
                if (i >= 3) UnlockAchievement(player.GetID(), "VSV_ACHIEVEMENT_27");
                break;
            }
        }
    }
    if (m_DidoMoveContinents[3] != static_cast<uint>(-1)) UnlockAchievement(player.GetID(), "VSV_ACHIEVEMENT_27");
}

// Linux XP2 RVA 0x28fc510
void Achievements::OnWarDeclared(const Player::Instance* player1, const Player::Instance* player2, WarTypes eWarType) {
    if (!CanUnlockAchievements()) return;
    if (eWarType == WarTypes::FORMAL_WAR) {
        UnlockAchievement(player1->GetID(), "NEW_ACHIEVEMENT_4_18");
        const auto civilizationType = player1->GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0) {
            const int turn = Globals::GetGame()->GetCurrentGameTurn();
            m_aiTurnFormalWar[static_cast<int>(player2->GetID())] = turn;
        }
    } else if (eWarType == WarTypes::SURPRISE_WAR) {
        const auto civilizationType = player1->GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_PERSIA") == 0) {
            const int turn = Globals::GetGame()->GetCurrentGameTurn();
            m_aiTurnSurpriseWar[static_cast<int>(player2->GetID())] = turn;
        }
    }
}

// Linux XP2 RVA 0x28fc620
void Achievements::OnPlayerTurnInitializationComplete(Player::Instance* pPlayer) {
    if (!CanUnlockAchievements()) return;
    for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
        const auto* happiness = Definitions::GetHappinessDefinitions().Find(static_cast<uint>(city->GetGrowth().GetHappiness()));
        if (happiness && Platform::strcmp(happiness->GetHappinessType(), "HAPPINESS_ECSTATIC") == 0) {
            UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_16");
            break;
        }
    }
    const auto& emergencies = Emergency::Manager::Get();
    const auto* literature = Definitions::GetEmergencyAllianceDefinitions().Find(Utilities::MakeHash("EMERGENCY_NOBEL_PRIZE_LITERATURE"));
    const auto* peace = Definitions::GetEmergencyAllianceDefinitions().Find(Utilities::MakeHash("EMERGENCY_NOBEL_PRIZE_PEACE"));
    const auto* physics = Definitions::GetEmergencyAllianceDefinitions().Find(Utilities::MakeHash("EMERGENCY_NOBEL_PRIZE_PHYSICS"));
    const auto player = pPlayer->GetID();
    if (literature &&
        emergencies.GetPlayersCompletedEmergencies(player, static_cast<EmergencyTypes>(literature->GetCollectionIndex()))
                .size() != 0) {
        for (const auto& emergency : emergencies.GetPlayersCompletedEmergencies(
                 player, static_cast<EmergencyTypes>(literature->GetCollectionIndex()))) {
            if (emergency->IsGoalCompleted() && emergency->IsPlayerInFirstPlace(player)) {
                m_aiNobelBits[static_cast<int>(player)] |= 1;
            }
        }
    }
    if (peace &&
        emergencies.GetPlayersCompletedEmergencies(player, static_cast<EmergencyTypes>(peace->GetCollectionIndex()))
                .size() != 0) {
        for (const auto& emergency : emergencies.GetPlayersCompletedEmergencies(
                 player, static_cast<EmergencyTypes>(peace->GetCollectionIndex()))) {
            if (emergency->IsGoalCompleted() && emergency->IsPlayerInFirstPlace(player)) {
                m_aiNobelBits[static_cast<int>(player)] |= 2;
            }
        }
    }
    if (physics &&
        emergencies.GetPlayersCompletedEmergencies(player, static_cast<EmergencyTypes>(physics->GetCollectionIndex()))
                .size() != 0) {
        for (const auto& emergency : emergencies.GetPlayersCompletedEmergencies(
                 player, static_cast<EmergencyTypes>(physics->GetCollectionIndex()))) {
            if (emergency->IsGoalCompleted() && emergency->IsPlayerInFirstPlace(player)) {
                m_aiNobelBits[static_cast<int>(player)] |= 4;
            }
        }
    }
    if (m_aiNobelBits[static_cast<int>(player)] == 7) UnlockAchievement(player, "VSV_ACHIEVEMENT_20");

    const auto civilizationType = pPlayer->GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization) {
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_CHINA") == 0) {
            const auto* map = Globals::GetMap();
            const auto& units = map->GetUnits();
            int tigers = 0;
            for (int i = 0; i < map->GetPlotCount(); ++i) {
                const auto* plot = Globals::GetMap()->GetPlot(i);
                if (!plot || plot->GetOwner() != pPlayer->GetID()) continue;
                const auto improvement = plot->GetImprovementType();
                if (improvement == ImprovementTypes::NO_IMPROVEMENT ||
                    std::strcmp(Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement))->GetTypeName(),
                                "IMPROVEMENT_GREAT_WALL") != 0) {
                    continue;
                }
                const auto& ids = units.GetUnits(plot->GetLocation(), 0u);
                for (auto id = ids.begin(); id != ids.end(); ++id) {
                    if (!id->IsValid()) continue;
                    const auto* unit = pPlayer->GetUnits().Find(id->GetID());
                    if (unit && unit->GetOwner() == pPlayer->GetID() &&
                        std::strcmp(Definitions::GetUnitDefinitions().At(static_cast<uint>(unit->GetType()))->GetTypeName(),
                                    "UNIT_CHINESE_CROUCHING_TIGER") == 0) {
                        if (++tigers >= 5) {
                            UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_7");
                            break;
                        }
                    }
                }
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_INDIA") == 0) {
            const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
            const auto* mapSize = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (mapSize && Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_HUGE") == 0 &&
                pPlayer->GetReligion().GetFaithFromPeacefulReligionFounders() >= 35) {
                UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_14");
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ENGLAND") == 0) {
            const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
            const auto* mapSize = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (mapSize && Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_HUGE") == 0) {
                bool everyContinent = true;
                for (const auto& continent : Globals::GetMap()->GetContinents()) {
                    bool hasCity = false;
                    for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
                        if (city->GetPlot()->GetContinentType() == continent.GetContinentType()) {
                            hasCity = true;
                            break;
                        }
                    }
                    if (!hasCity) {
                        everyContinent = false;
                        break;
                    }
                }
                if (everyContinent) UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_10");
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_RUSSIA") == 0) {
            const auto* capital = pPlayer->GetCities().GetCapitalCity();
            if (capital) {
                const auto* capitalPlot = capital->GetPlot();
                const auto* map = Globals::GetMap();
                for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
                    if (map->GetPlotDistance(capitalPlot->GetLocation(), PlotCoord(city->GetLocation())) >= 60) {
                        if (Trade::Manager::Get().BestPathConnectingValue(capital->GetComponentID(),
                                                                           city->GetComponentID()) > 0) {
                            UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_19");
                        }
                    }
                }
            }
        }
    }
    const auto silverHash = Utilities::MakeHash("RESOURCE_SILVER");
    const auto* silver = Definitions::GetResourceDefinitions().Find(silverHash);
    if (silver) {
        const auto silverType = static_cast<ResourceTypes>(silver->GetCollectionIndex());
        if (pPlayer->GetResources().GetResourceAmount(silverType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >= 6) {
            UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_22");
        }
    }
    const auto jebelBarkalHash = Utilities::MakeHash("BUILDING_JEBEL_BARKAL");
    const auto* jebelBarkal = Definitions::GetBuildingDefinitions().Find(jebelBarkalHash);
    if (jebelBarkal) {
        const auto jebelBarkalType = static_cast<BuildingTypes>(jebelBarkal->GetCollectionIndex());
        int location = -1;
        for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
            if (city->GetBuildings().HasBuilding(jebelBarkalType)) {
                location = city->GetBuildings().GetBuildingLocation(jebelBarkalType);
                break;
            }
        }
        if (location >= 0) {
            uint nearby = 0;
            for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
                if (Globals::GetMap()->GetPlotDistance(location, city->GetPlot()->GetIndex()) <= 6) ++nearby;
            }
            if (nearby >= 7) UnlockAchievement(pPlayer->GetID(), "DLC5_ACHIEVEMENT_05");
        }
    }
    if (IsRegularGame()) {
        for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
            const auto& buildings = Definitions::GetBuildingDefinitions();
            const auto& districts = Definitions::GetDistrictDefinitions();
            const auto amberHash = Utilities::MakeHash("RESOURCE_AMBER");
            const auto* amber = Definitions::GetResourceDefinitions().Find(amberHash);
            if (amber) {
                const auto amberType = static_cast<ResourceTypes>(amber->GetCollectionIndex());
                if (city->GetResources().CountLocalResourceTypes(amberType, true) != 0) {
                    const auto zooHash = Utilities::MakeHash("BUILDING_ZOO");
                    const auto* zoo = buildings.Find(zooHash);
                    if (zoo) {
                        const auto zooType = static_cast<BuildingTypes>(zoo->GetCollectionIndex());
                        if (city->GetBuildings().HasBuilding(zooType)) {
                            const auto museumHash = Utilities::MakeHash("BUILDING_MUSEUM_ARTIFACT");
                            const auto* museum = buildings.Find(museumHash);
                            if (museum) {
                                const auto museumType = static_cast<BuildingTypes>(museum->GetCollectionIndex());
                                if (city->GetBuildings().HasBuilding(museumType)) {
                                    UnlockAchievement(pPlayer->GetID(), "RAF_ACHIEVEMENT_37");
                                }
                            }
                        }
                    }
                }
            }
            const auto governmentHash = Utilities::MakeHash("DISTRICT_GOVERNMENT");
            const auto* government = districts.Find(governmentHash);
            if (government) {
                const auto governmentType = static_cast<DistrictTypes>(government->GetCollectionIndex());
                if (city->GetDistricts().HasDistrict(governmentType, true, false)) {
                    const auto* map = Globals::GetMap();
                    if (map) {
                        int complete = 0;
                        const auto owner = pPlayer->GetID();
                        const auto* plot = city->GetDistricts().GetDistrict(governmentType, 0)->GetPlot();
                        map->IterateNeighbors(plot, 1, [&complete, owner](const Map::Plot::Instance* neighbor) {
                            if (!neighbor || neighbor->GetOwner() != owner) return;
                            if ((neighbor->GetCityAttributes().IsDistrictComplete() &&
                                 !neighbor->GetCityAttributes().IsDistrictPillaged()) ||
                                (!neighbor->GetCityAttributes().IsDistrictPillaged() &&
                                 neighbor->GetCityAttributes().IsWonderComplete())) {
                                ++complete;
                            }
                        });
                        if (complete == 7) UnlockAchievement(owner, "RAF_ACHIEVEMENT_38");
                    }
                }
            }
        }
        const auto provincienHash = Utilities::MakeHash("UNIT_DE_ZEVEN_PROVINCIEN");
        const auto* provincien = Definitions::GetUnitDefinitions().Find(provincienHash);
        if (provincien) {
            const auto provincienType = static_cast<UnitTypes>(provincien->GetCollectionIndex());
            int ships = pPlayer->GetStats().GetNumUnitsOfType(provincienType, static_cast<MilitaryFormationTypes>(0), false, false);
            ships += pPlayer->GetStats().GetNumUnitsOfType(provincienType, static_cast<MilitaryFormationTypes>(1), false, false);
            ships += pPlayer->GetStats().GetNumUnitsOfType(provincienType, static_cast<MilitaryFormationTypes>(2), false, false);
            if (ships == 7 && pPlayer->GetStats().GetNumCities() == 7) {
                UnlockAchievement(pPlayer->GetID(), "RAF_ACHIEVEMENT_13");
            }
        }
    }
    if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        m_CitiesWithFullHealthPerTurn.clear();
        for (Player::Instance* const& other : Globals::GetGame()->GetPlayerManager().GetAlive()) {
            for (const auto& district : other->GetDistricts()) {
                if (district.IsCityCenter() && district.GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) == 0 &&
                    district.GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) == 0) {
                    m_CitiesWithFullHealthPerTurn.emplace(district.GetPlot()->GetIndex());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28fd790
void Achievements::OnCityBuilt(City::Instance* pCity, bool) {
    if (!CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(pCity->GetOwner());
    if (player.GetCapitalContinent() != ContinentTypes::NO_CONTINENT &&
        pCity->GetPlot()->GetContinentType() != player.GetCapitalContinent()) {
        UnlockAchievement(pCity->GetOwner(), "NEW_ACHIEVEMENT_4_15");
    }
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    const auto indonesia = civilizations.FindIndex("CIVILIZATION_INDONESIA");
    const auto civilization = civilizations.FindIndex(static_cast<uint>(player.GetCivilizationType()));
    if (indonesia != -1 && civilization == indonesia) {
        const auto& cities = player.GetCities();
        std::vector<int> islands;
        islands.reserve(cities.GetCount());
        for (const auto& city : cities) {
            const auto* plot = city.GetPlot();
            if (!plot) continue;
            const auto* landmass = plot->GetLandmass();
            if (landmass && landmass->GetPlotCount() <= 5) islands.push_back(landmass->GetID());
        }
        ASL::StdLib::Sort::sort(islands.begin(), islands.end());
        islands.erase(std::unique(islands.begin(), islands.end()), islands.end());
        if (islands.size() >= 5) UnlockAchievement(player.GetID(), "DLC6_ACHIEVEMENT_06");
    }
    if (IsRuleset("RULESET_SCENARIO_ALEXANDER")) {
        const auto& cities = player.GetCities();
        int founded = 0;
        for (auto city = cities.Begin(); city != cities.End(); city++) {
            if ((*city).GetOriginalOwner() == player.GetID()) ++founded;
        }
        if (founded == 5) UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_08");
    }
    if (IsRuleset("RULESET_SCENARIO_NUBIA")) {
        const auto nubiaType = player.GetCivilizationType();
        const auto* nubia = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(nubiaType));
        if (nubia && Platform::strcmp(nubia->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0 &&
            pCity->GetPlot()->IsAdjacentToShallowWater() && pCity->GetY() >= 69 && pCity->GetX() <= 30) {
            UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_09");
        }
    }
    const auto mayaType = player.GetCivilizationType();
    const auto& defs_ = Definitions::GetCivilizationDefinitions();
    const auto* maya = defs_.Find(static_cast<uint>(mayaType));
    if (maya && Platform::strcmp(maya->GetCivilizationType(), "CIVILIZATION_MAYA") == 0) {
        const auto* map = Globals::GetMap();
        int luxuries = 0;
        for (int direction = 0; direction < 6; ++direction) {
            if (map->GetAdjacentPlot(pCity->GetX(), pCity->GetY(), static_cast<DirectionTypes>(direction)) && Definition::Utility::IsResourceLuxury(map->GetAdjacentPlot(pCity->GetX(), pCity->GetY(), static_cast<DirectionTypes>(direction))->GetResourceType())) ++luxuries;
        }
        if (luxuries >= 4) UnlockAchievement(player.GetID(), "STK1_ACHIEVEMENT_03");
    }
    Check_ExtraLongCanalAchievement(pCity->GetPlot());
}

// Linux XP2 RVA 0x28fdc40
void Achievements::OnCombatOccurred(const Combat::Results& res) {
    if (!CanUnlockAchievements()) return;
    const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
    const auto* map = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
    if (map && Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_STANDARD") == 0 &&
        res.GetVersusType() != CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT &&
        res.GetVersusType() != CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT &&
        res.GetVersusType() != CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION) {
        const auto* attacker = res.GetUnit(static_cast<Combat::CombatMemberTypes>(0));
        if (attacker) {
            const auto& player = Globals::GetPlayer(attacker->GetOwner());
            const auto civilizationType = player.GetCivilizationType();
            const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
            if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AZTEC") == 0) {
                const int perLuxury = attacker->GetCombatModifiers().GetPerLuxuryAttackModifier();
                if (player.GetResources().GetNumOwnedLuxuries() * perLuxury >= 16) {
                    UnlockAchievement(player.GetID(), "NEW_ACHIEVEMENT_3_5");
                }
            }
        }
    }
    if (res.GetVersusType() == CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT) {
        const auto* attacker = res.GetUnit(static_cast<Combat::CombatMemberTypes>(0));
        if (!attacker) return;
        const auto* district = res.GetDistrict(static_cast<Combat::CombatMemberTypes>(1));
        if (!district) return;
        const auto definitionType = district->GetType();
        const auto* definition = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(definitionType));
        if (Platform::strcmp(definition->GetDistrictType(), "DISTRICT_CITY_CENTER") != 0) return;
        if (!district->HasMaxDamage()) return;
        const auto civilizationType = Globals::GetPlayer(attacker->GetOwner()).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ARABIA") == 0) {
            const auto mamlukHash = Utilities::MakeHash("UNIT_ARABIAN_MAMLUK");
            const auto* mamluk = Definitions::GetUnitDefinitions().Find(mamlukHash);
            if (mamluk && static_cast<UnitTypes>(mamluk->GetCollectionIndex()) == attacker->GetType()) {
                UnlockAchievement(attacker->GetOwner(), "NEW_ACHIEVEMENT_3_4");
            }
        }
    }
}

// Linux XP2 RVA 0x28fdec0
void Achievements::OnNationalParkConstructed(PlayerTypes ePlayer, PlotCoord) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(ePlayer).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (!civilization || Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AMERICA") != 0) return;
    const auto* map = Globals::GetMap();
    map->GetUnits();
    bool hasCraterLake = false;
    bool hasYosemite = false;
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        const auto* plot = Globals::GetMap()->GetPlot(i);
        if (!plot || plot->GetOwner() != ePlayer) continue;
        if (!Game::NationalParks::Get().IsNationalPark(plot->GetLocation())) continue;
        const auto feature = plot->GetFeatureType();
        if (feature == FeatureTypes::NO_FEATURE) continue;
        if (std::strcmp(Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature))->GetTypeName(),
                        "FEATURE_CRATER_LAKE") == 0) {
            hasCraterLake = true;
        } else if (std::strcmp(Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature))->GetTypeName(),
                               "FEATURE_YOSEMITE") == 0) {
            hasYosemite = true;
        }
        if (hasYosemite && hasCraterLake) {
            UnlockAchievement(ePlayer, "NEW_ACHIEVEMENT_3_3");
            break;
        }
    }
}

// Linux XP2 RVA 0x28fe0c0
void Achievements::OnPlayerLevyMilitary(PlayerTypes eSuzerain, PlayerTypes eCityState) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(eCityState).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NAN_MADOL") == 0) {
        UnlockAchievement(eSuzerain, "NEW_ACHIEVEMENT_3_2");
    }
}

// Linux XP2 RVA 0x28fe130
void Achievements::OnBuildingConstructed(City::Instance* pCity, BuildingTypes eBuilding, int iLocation, bool bFinished) {
    if (!CanUnlockAchievements() || !bFinished) return;
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto& player = Globals::GetPlayer(pCity->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization) {
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_BRAZIL") == 0) {
            const auto cristoHash = Utilities::MakeHash("BUILDING_CRISTO_REDENTOR");
            const auto* cristo = buildings.Find(cristoHash);
            if (cristo) {
                const auto cristoType = static_cast<BuildingTypes>(cristo->GetCollectionIndex());
                if (pCity->GetBuildings().HasBuilding(cristoType)) {
                    const auto maracanaHash = Utilities::MakeHash("BUILDING_ESTADIO_DO_MARACANA");
                    const auto* maracana = buildings.Find(maracanaHash);
                    if (maracana) {
                        const auto maracanaType = static_cast<BuildingTypes>(maracana->GetCollectionIndex());
                        if (pCity->GetBuildings().HasBuilding(maracanaType)) {
                            UnlockAchievement(pCity->GetOwner(), "NEW_ACHIEVEMENT_3_6");
                        }
                    }
                }
            }
        } else if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AMERICA") == 0) {
            const auto panamaCanal = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_PANAMA_CANAL"));
            if (panamaCanal != BuildingTypes::NO_BUILDING && pCity->GetBuildings().HasBuilding(panamaCanal)) {
                UnlockAchievement(pCity->GetOwner(), "VSV_ACHIEVEMENT_15");
            }
        }
    }
    const auto apadanaHash = Utilities::MakeHash("BUILDING_APADANA");
    const auto* apadana = buildings.Find(apadanaHash);
    if (apadana) {
        const auto apadanaType = static_cast<BuildingTypes>(apadana->GetCollectionIndex());
        if (pCity->GetBuildings().HasBuilding(apadanaType)) {
            uint wonders = 0;
            for (const auto& building : Definitions::GetBuildingDefinitions()) {
                if (pCity->GetBuildings().HasBuilding(static_cast<BuildingTypes>(building->GetCollectionIndex())) &&
                    building->IsIsWonder()) {
                    ++wonders;
                }
            }
            if (wonders >= 7) UnlockAchievement(pCity->GetOwner(), "DLC4_ACHIEVEMENT_05");
        }
    }
    const auto alhambraHash = Utilities::MakeHash("BUILDING_ALHAMBRA");
    const auto* map = Globals::GetMap();
    if (buildings.Find(alhambraHash) && map) {
        const auto* plot = map->GetPlot(iLocation);
        const auto alhambraType = static_cast<BuildingTypes>(buildings.Find(alhambraHash)->GetCollectionIndex());
        if (plot && alhambraType == eBuilding &&
            HasWorldWonderAndImprovementInProximity(plot, 2, plot->GetOwner(), "BUILDING_ALHAMBRA",
                                                    "IMPROVEMENT_ALCAZAR")) {
            UnlockAchievement(plot->GetOwner(), "DLC1_ACHIEVEMENT_01");
        }
    }
    int districts = 0;
    for (const auto& id : pCity->GetDistricts()) {
        const auto* district = pCity->GetDistricts().GetDistrictByID(id);
        if (!district) continue;
        const auto& defs_ = Definitions::GetDistrictDefinitions();
        const auto* definition = defs_.At(static_cast<uint>(district->GetType()));
        if (definition && !definition->IsInternalOnly() && !definition->IsCityCenter()) ++districts;
    }
    if (districts >= 12) {
        const auto colosseumHash = Utilities::MakeHash("BUILDING_COLOSSEUM");
        const auto* colosseum = Definitions::GetBuildingDefinitions().Find(colosseumHash);
        if (colosseum) {
            const auto colosseumType = static_cast<BuildingTypes>(colosseum->GetCollectionIndex());
            if (pCity->GetBuildings().HasBuilding(colosseumType)) {
                UnlockAchievement(pCity->GetOwner(), "NEW_ACHIEVEMENT_4_11");
            }
        }
    }
    const auto angkorWat = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_ANGKOR_WAT"));
    const auto wat = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_WAT"));
    if (angkorWat != BuildingTypes::NO_BUILDING && wat != BuildingTypes::NO_BUILDING &&
        Platform::strcmp(pCity->GetName(), "LOC_CITY_NAME_ANGKOR_WAT") == 0) {
        const auto& cityBuildings = pCity->GetBuildings();
        if (cityBuildings.HasBuilding(angkorWat) && cityBuildings.HasBuilding(wat)) {
            UnlockAchievement(pCity->GetOwner(), "DLC6_ACHIEVEMENT_05");
        }
    }
    if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        const auto angkor = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_ANGKOR_WAT"));
        const auto mahabodhi = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_MAHABODHI_TEMPLE"));
        const auto potala = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_POTALA_PALACE"));
        if (angkor != BuildingTypes::NO_BUILDING && mahabodhi != BuildingTypes::NO_BUILDING &&
            potala != BuildingTypes::NO_BUILDING) {
            const auto& builder = Globals::GetPlayer(pCity->GetOwner());
            bool hasAngkor = false;
            bool hasMahabodhi = false;
            bool hasPotala = false;
            for (const auto& city : builder.GetCities()) {
                const auto& cityBuildings = city.GetBuildings();
                if (!hasAngkor && cityBuildings.HasBuilding(angkor)) hasAngkor = true;
                if (!hasMahabodhi && cityBuildings.HasBuilding(mahabodhi)) hasMahabodhi = true;
                if (!hasPotala && cityBuildings.HasBuilding(potala)) hasPotala = true;
            }
            if (hasAngkor && hasMahabodhi && hasPotala) UnlockAchievement(builder.GetID(), "DLC6_ACHIEVEMENT_09");
        }
    }
    if (IsRegularGame()) {
        const auto mallHash = Utilities::MakeHash("BUILDING_SHOPPING_MALL");
        const auto* mall = buildings.Find(mallHash);
        if (mall) {
            const auto mallType = static_cast<BuildingTypes>(mall->GetCollectionIndex());
            if (Globals::GetPlayer(pCity->GetOwner()).GetStats().GetNumBuildingsOfType(mallType) >= 10) {
                UnlockAchievement(pCity->GetOwner(), "RAF_ACHIEVEMENT_29");
            }
        }
        const auto intelligenceHash = Utilities::MakeHash("BUILDING_GOV_SPIES");
        const auto* intelligence = buildings.Find(intelligenceHash);
        if (intelligence) {
            const auto intelligenceType = static_cast<BuildingTypes>(intelligence->GetCollectionIndex());
            if (pCity->GetBuildings().HasBuilding(intelligenceType)) {
                const auto& owner = Globals::GetPlayer(pCity->GetOwner());
                const auto franceType = owner.GetCivilizationType();
                const auto* france = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(franceType));
                if (france && Platform::strcmp(france->GetCivilizationType(), "CIVILIZATION_FRANCE") == 0) {
                    UnlockAchievement(pCity->GetOwner(), "RAF_ACHIEVEMENT_24");
                }
            }
        }
    }
    const auto* panamaCanal = buildings.Find("BUILDING_PANAMA_CANAL");
    const auto* world = Globals::GetMap();
    if (panamaCanal && world) Check_ExtraLongCanalAchievement(world->GetPlot(iLocation));
}

// Linux XP2 RVA 0x28fe8d0
void Achievements::OnCityBesieged(City::Instance* pCity) {
    if (!CanUnlockAchievements()) return;
    for (const auto& player : Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        if (!player->GetDiplomacy().IsAtWarWith(pCity->GetOwner())) continue;
        bool besieging = false;
        const auto* map = Globals::GetMap();
        map->IterateNeighbors(pCity->GetPlot(), 1, [&besieging, map, &player](const Map::Plot::Instance* plot) {
            if (!plot || plot->GetUnitCount() <= 0) return;
            const Map::ComponentIDFixedVector units = map->GetUnits().GetUnits(plot->GetLocation(), 0u);
            for (const auto& id : units) {
                const auto* unit = Unit::CManager::GetUnit(id);
                if (unit->IsCombat() && unit->GetOwner() == player->GetID()) {
                    besieging = true;
                    break;
                }
            }
        });
        if (besieging == true) UnlockAchievement(player->GetID(), "NEW_ACHIEVEMENT_4_17");
    }
}

// Linux XP2 RVA 0x28fea40
void Achievements::OnDistrictConstructed(District::Instance* pDistrict) {
    if (!CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(pDistrict->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization) {
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_JAPAN") == 0) {
            int districts = 0;
            const auto* map = Globals::GetMap();
            const auto* city = pDistrict->GetCity();
            const auto& cityPlots = map->GetCityPlots();
            Map::CityPlotArray plots;
            cityPlots.GetPurchasedPlots(city->GetComponentID(), plots);
            for (const auto index : plots) {
                const auto* plot = map->GetPlot(index);
                districts = 0;
                if (plot->GetCityAttributes().GetDistrictType() == DistrictTypes::NO_DISTRICT ||
                    plot->GetCityAttributes().IsDistrictPillaged()) {
                    continue;
                }
                map->IterateNeighbors(plot, 1, [&districts](const Map::Plot::Instance* neighbor) {
                    if (neighbor && neighbor->GetCityAttributes().GetDistrictType() != DistrictTypes::NO_DISTRICT &&
                        !neighbor->GetCityAttributes().IsDistrictPillaged() &&
                        !Definitions::GetDistrictDefinitions()
                             .At(static_cast<uint>(neighbor->GetCityAttributes().GetDistrictType()))
                             ->IsInternalOnly()) {
                        ++districts;
                    }
                });
                const bool isMeijiRestoration = districts > 6;
                if (isMeijiRestoration) UnlockAchievement(pDistrict->GetOwner(), "NEW_ACHIEVEMENT_3_15");
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0) {
            const auto pyramidHash = Utilities::MakeHash("IMPROVEMENT_PYRAMID");
            const auto* pyramid = Definitions::GetImprovementDefinitions().Find(pyramidHash);
            if (pyramid) {
                const auto* map = Globals::GetMap();
                for (uint direction = 0; direction < 6; ++direction) {
                    const auto* plot = map->GetAdjacentPlot(pDistrict->GetPlot()->GetLocation(),
                                                            static_cast<DirectionTypes>(direction));
                    if (!plot || static_cast<int>(plot->GetImprovementType()) != pyramid->GetCollectionIndex()) continue;
                    int districts = 0;
                    map->IterateNeighbors(plot, 1, [&districts](const Map::Plot::Instance* neighbor) {
                        if (neighbor && neighbor->GetCityAttributes().GetDistrictType() != DistrictTypes::NO_DISTRICT &&
                            !neighbor->GetCityAttributes().IsDistrictPillaged()) {
                            const auto* district = Definitions::GetDistrictDefinitions().At(
                                static_cast<uint>(neighbor->GetCityAttributes().GetDistrictType()));
                            if (district->IsCityCenter() || district->GetAdjacencyYieldChanges().GetCount() != 0) {
                                ++districts;
                            }
                        }
                    });
                    if (districts <= 5) continue;
                    UnlockAchievement(pDistrict->GetOwner(), "DLC5_ACHIEVEMENT_02");
                    break;
                }
            }
        }
    }
    const auto* city = pDistrict->GetCity();
    int districts = 0;
    for (const auto& id : city->GetDistricts()) {
        const auto* district = city->GetDistricts().GetDistrictByID(id);
        if (!district) continue;
        const auto* definition = Definitions::GetDistrictDefinitions().At(static_cast<uint>(district->GetType()));
        if (definition && !definition->IsInternalOnly() && !definition->IsCityCenter()) ++districts;
    }
    if (districts >= 12) {
        const auto colosseumHash = Utilities::MakeHash("BUILDING_COLOSSEUM");
        const auto* colosseum = Definitions::GetBuildingDefinitions().Find(colosseumHash);
        if (colosseum) {
            const auto colosseumType = static_cast<BuildingTypes>(colosseum->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(colosseumType)) {
                UnlockAchievement(pDistrict->GetOwner(), "NEW_ACHIEVEMENT_4_11");
            }
        }
    }
    const auto aerodromeHash = Utilities::MakeHash("DISTRICT_AERODROME");
    const auto volcanoHash = Utilities::MakeHash("FEATURE_EYJAFJALLAJOKULL");
    const auto& defs_ = Definitions::GetDistrictDefinitions();
    const auto* aerodrome = defs_.Find(aerodromeHash);
    const auto* volcano = Definitions::GetFeatureDefinitions().Find(volcanoHash);
    const auto* map = Globals::GetMap();
    if (aerodrome && volcano && map) {
        const auto aerodromeType = static_cast<DistrictTypes>(aerodrome->GetCollectionIndex());
        if (pDistrict->GetType() == aerodromeType) {
            const auto volcanoType = static_cast<FeatureTypes>(volcano->GetCollectionIndex());
            int nearby = 0;
            for (const auto& district : player.GetDistricts()) {
                const auto* plot = district.GetPlot();
                const auto type = district.GetType();
                if (!plot || type != aerodromeType) continue;
                bool nearVolcano = false;
                map->IterateNeighbors(plot, 2, [&nearVolcano, volcanoType](const Map::Plot::Instance* neighbor) {
                    if (neighbor && neighbor->GetFeatureType() == volcanoType) nearVolcano = true;
                });
                if (nearVolcano) ++nearby;
            }
            if (nearby >= 3) UnlockAchievement(pDistrict->GetOwner(), "DLC1_ACHIEVEMENT_03");
        }
    }
    if (IsRegularGame()) {
        const auto owner = pDistrict->GetOwner();
        const auto* world = Globals::GetMap();
        const auto spaceportHash = Utilities::MakeHash("DISTRICT_SPACEPORT");
        const auto seowonHash = Utilities::MakeHash("DISTRICT_SEOWON");
        const auto* spaceport = Definitions::GetDistrictDefinitions().Find(spaceportHash);
        const auto* seowon = Definitions::GetDistrictDefinitions().Find(seowonHash);
        if (world && spaceport && seowon) {
            bool paired = false;
            const auto seowonType = static_cast<DistrictTypes>(seowon->GetCollectionIndex());
            const auto spaceportType = static_cast<DistrictTypes>(spaceport->GetCollectionIndex());
            enum class Built { NONE = -1, SPACEPORT, SEOWON };
            auto built = Built::NONE;
            if (pDistrict->GetType() == spaceportType) {
                built = Built::SPACEPORT;
            } else if (pDistrict->GetType() == seowonType) {
                built = Built::SEOWON;
            }
            if (built != Built::NONE) {
                world->IterateNeighbors(pDistrict->GetPlot(), 1,
                    [&paired, owner, built, spaceportType, seowonType](const Map::Plot::Instance* neighbor) {
                        if (!neighbor || neighbor->GetOwner() != owner) return;
                        switch (built) {
                        case Built::SEOWON:
                            if (neighbor->GetDistrictType() != spaceportType) return;
                            break;
                        case Built::SPACEPORT:
                            if (neighbor->GetDistrictType() != seowonType) return;
                            break;
                        default:
                            return;
                        }
                        if (neighbor->GetCityAttributes().IsDistrictComplete() &&
                            !neighbor->GetCityAttributes().IsDistrictPillaged()) {
                            paired = true;
                        }
                    });
                if (paired) UnlockAchievement(owner, "RAF_ACHIEVEMENT_17");
            }
        }
    }
    Check_ExtraLongCanalAchievement(pDistrict->GetPlot());
}

// Linux XP2 RVA 0x28ff200
void Achievements::OnPreCityConquered(PlayerTypes eCapturingPlayer, const City::Instance* pkCity,
                                      const Unit::Instance* pkCapturingUnit) {
    if (!CanUnlockAchievements() || !pkCapturingUnit) return;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkCapturingUnit->GetOwner()));
    Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    const auto& player = Globals::GetPlayer(pkCapturingUnit->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_RUSSIA") == 0) {
        const auto* map = Globals::GetMap();
        const auto& cityPlots = map->GetCityPlots();
        const auto* rink = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_ICE_HOCKEY_RINK"));
        if (rink) {
            const auto rinkType = static_cast<ImprovementTypes>(rink->GetCollectionIndex());
            Map::CityPlotArray plots;
            cityPlots.GetPurchasedPlots(pkCity->GetComponentID(), plots);
            bool hasRink = false;
            for (const auto index : plots) {
                if (map->GetPlot(index)->GetImprovementType() == rinkType) {
                    hasRink = true;
                    break;
                }
            }
            if (hasRink) UnlockAchievement(eCapturingPlayer, "VSV_ACHIEVEMENT_11");
        }
    }
    const auto* robot = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_GIANT_DEATH_ROBOT"));
    if (!robot || static_cast<UnitTypes>(robot->GetCollectionIndex()) != pkCapturingUnit->GetType()) return;
    const auto& promotions = Definitions::GetUnitPromotionDefinitions();
    const auto* antiAir = promotions.Find("PROMOTION_GDR_AA_DEFENSE");
    const auto* siegeLaser = promotions.Find("PROMOTION_GDR_SIEGE_LASER");
    const auto* movement = promotions.Find("PROMOTION_GDR_BONUS_MOVEMENT");
    const auto* armor = promotions.Find("PROMOTION_GDR_ARMOR_UPGRADE");
    if (antiAir && siegeLaser && movement && armor &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(antiAir->GetCollectionIndex())) &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(siegeLaser->GetCollectionIndex())) &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(movement->GetCollectionIndex())) &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(armor->GetCollectionIndex()))) {
        UnlockAchievement(eCapturingPlayer, "VSV_ACHIEVEMENT_14");
    }
}

// Linux XP2 RVA 0x28ff520
void Achievements::OnCityConquered(PlayerTypes ePreviousOwner, const City::Instance* pkCity) {
    if (!CanUnlockAchievements()) return;
    if (pkCity->GetOwner() != PlayerTypes::NO_PLAYER) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        ++m_aiCitiesConquered[static_cast<int>(pkCity->GetOwner())];
        if (civilization) {
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_GERMANY") == 0) {
                const auto previousType = Globals::GetPlayer(ePreviousOwner).GetCivilizationType();
                const auto* previous = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(previousType));
                if (Platform::strcmp(previous->GetCivilizationType(), "CIVILIZATION_JERUSALEM") == 0) {
                    UnlockAchievement(pkCity->GetOwner(), "NEW_ACHIEVEMENT_3_12");
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_MACEDON") == 0) {
                const auto libraryHash = Utilities::MakeHash("BUILDING_GREAT_LIBRARY");
                const auto* library = Definitions::GetBuildingDefinitions().Find(libraryHash);
                if (library) {
                    const auto libraryType = static_cast<BuildingTypes>(library->GetCollectionIndex());
                    if (pkCity->GetBuildings().HasBuilding(libraryType)) {
                        const auto lighthouseHash = Utilities::MakeHash("BUILDING_GREAT_LIGHTHOUSE");
                        const auto* lighthouse = Definitions::GetBuildingDefinitions().Find(lighthouseHash);
                        if (lighthouse) {
                            const auto lighthouseType = static_cast<BuildingTypes>(lighthouse->GetCollectionIndex());
                            if (pkCity->GetBuildings().HasBuilding(lighthouseType)) {
                                UnlockAchievement(pkCity->GetOwner(), "DLC4_ACHIEVEMENT_03");
                            }
                        }
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_PERSIA") == 0 &&
                pkCity->IsOriginalCapital()) {
                const auto originalType = Globals::GetPlayer(pkCity->GetOriginalOwner()).GetCivilizationType();
                const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
                if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_SCYTHIA") == 0) {
                    const auto turn = Globals::GetGame()->GetCurrentGameTurn();
                    if (turn - m_aiTurnSurpriseWar[static_cast<int>(pkCity->GetOriginalOwner())] <= 10) {
                        UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_04");
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SCYTHIA") == 0 &&
                pkCity->GetOriginalOwner() == player.GetID()) {
                const auto previousType = Globals::GetPlayer(ePreviousOwner).GetCivilizationType();
                const auto* previous = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(previousType));
                if (previous && Platform::strcmp(previous->GetCivilizationType(), "CIVILIZATION_PERSIA") == 0) {
                    UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_10");
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0 &&
                pkCity->IsOriginalCapital()) {
                const auto& originalOwner = Globals::GetPlayer(pkCity->GetOriginalOwner());
                const auto originalType = originalOwner.GetCivilizationType();
                const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
                if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0) {
                    const auto turn = Globals::GetGame()->GetCurrentGameTurn();
                    if (turn - m_aiTurnFormalWar[static_cast<int>(originalOwner.GetID())] <= 10) {
                        UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_3");
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0 &&
                pkCity->IsOriginalCapital()) {
                const auto originalType = Globals::GetPlayer(pkCity->GetOriginalOwner()).GetCivilizationType();
                const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
                if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0 &&
                    pkCity->GetOriginalOwner() != ePreviousOwner &&
                    Game::DiplomaticRelations::Get().GetWarType(player.GetID(), ePreviousOwner) ==
                        WarTypes::LIBERATION_WAR) {
                    UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_4");
                }
            }
        }
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(pkCity->GetOwner()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp("LEADER_BASIL", leader->GetLeaderType()) == 0 && pkCity->IsOriginalCapital()) {
            const auto originalType = Globals::GetPlayer(pkCity->GetOriginalOwner()).GetCivilizationType();
            const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
            if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_ROME") == 0) {
                const auto cityReligion = pkCity->GetReligion().GetMajorityReligion();
                const auto playerReligion = player.GetReligion().GetReligionTypeCreated();
                const auto* majority = Definitions::GetReligionDefinitions().Find(static_cast<uint>(cityReligion));
                const auto* created = Definitions::GetReligionDefinitions().Find(static_cast<uint>(playerReligion));
                if (majority && created && majority->GetReligionTypeHash() == created->GetReligionTypeHash()) {
                    UnlockAchievement(player.GetID(), "STK3_ACHIEVEMENT_03");
                }
            }
        }
        if (Game::Capabilities::Manager::Get().HasCapability(
                static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES)) &&
            Globals::GetLocalPlayer() == ePreviousOwner) {
            if (m_iPlayerCitiesLostInDarkAge++ >= 3) UnlockAchievement(ePreviousOwner, "STK3_ACHIEVEMENT_05");
        }
    }
    if (IsRuleset("RULESET_SCENARIO_ALEXANDER") && pkCity->GetOwner() != PlayerTypes::NO_PLAYER) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_MACEDON") == 0) {
            const std::vector<std::string> uniqueUnits = {
                "UNIT_GREEK_HOPLITE",         "UNIT_INDIAN_VARU",
                "UNIT_PERSIAN_IMMORTAL",      "UNIT_SCYTHIAN_HORSE_ARCHER",
                "UNIT_EGYPTIAN_CHARIOT_ARCHER",
            };
            uint owned = 0;
            for (const auto& name : uniqueUnits) {
                const auto unitHash = Utilities::MakeHash(name.c_str());
                const auto unit = GameCore::Types::GetIndex(static_cast<UnitTypes>(unitHash));
                if (unit != UnitTypes::NO_UNIT && player.GetUnits().GetNumUnitsOfType(unit) != 0) ++owned;
            }
            if (owned == uniqueUnits.size()) UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_09");
        }
    }
    if (IsRuleset("RULESET_SCENARIO_NUBIA") && pkCity->GetOwner() != PlayerTypes::NO_PLAYER) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0) {
            if (pkCity->GetX() == 34 && pkCity->GetY() == 32) {
                if (Globals::GetMap()->GetPlot(18, 1)->GetOwner() == player.GetID()) {
                    UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_10");
                }
            } else if (pkCity->GetX() == 18 && pkCity->GetY() == 1) {
                if (Globals::GetMap()->GetPlot(34, 32)->GetOwner() == player.GetID()) {
                    UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_10");
                }
            }
        }
    }
    if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization &&
            Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_WARMACHINE_SCENARIO_FRANCE") == 0 &&
            pkCity && std::strcmp(pkCity->GetName(), "LOC_CITY_NAME_METZ") == 0 &&
            Globals::GetGame()->GetCurrentGameTurn() <= 5) {
            UnlockAchievement(pkCity->GetOwner(), "VSV_ACHIEVEMENT_47");
        }
        const int plot = pkCity->GetPlot()->GetIndex();
        if (m_CitiesWithFullHealthPerTurn.find(plot) != m_CitiesWithFullHealthPerTurn.end()) {
            UnlockAchievement(pkCity->GetOwner(), "VSV_ACHIEVEMENT_48");
        }
    }
    if (IsRegularGame() && ePreviousOwner != PlayerTypes::NO_PLAYER && pkCity->IsOriginalCapital() &&
        pkCity->GetOriginalOwner() == ePreviousOwner) {
        const auto& game = m_Context->GetConfiguration();
        const auto& previousConfiguration = game.GetPlayerConfiguration(static_cast<uint>(ePreviousOwner));
        const auto* previous =
            Definitions::GetLeaderDefinitions().Find(static_cast<uint>(previousConfiguration.GetLeaderTypeID()));
        if (previous && Platform::strcmp(previous->GetLeaderType(), "LEADER_PHILIP_II") == 0) {
            const auto& configuration = game.GetPlayerConfiguration(static_cast<uint>(pkCity->GetOwner()));
            const auto* leader =
                Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
            if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_LAUTARO") == 0) {
                UnlockAchievement(pkCity->GetOwner(), "RAF_ACHIEVEMENT_11");
            }
        }
    }
}

// Linux XP2 RVA 0x29001b0
void Achievements::OnCapturedUnitCoastalRaid(const Unit::Instance* pkCapturingUnit, const Unit::Instance* pkCapturedUnit) {
    if (!CanUnlockAchievements()) return;
    if (pkCapturingUnit->GetOwner() == PlayerTypes::NO_PLAYER || pkCapturedUnit->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto civilizationType = Globals::GetPlayer(pkCapturingUnit->GetOwner()).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NORWAY") == 0) {
        const auto longshipHash = Utilities::MakeHash("UNIT_NORWEGIAN_LONGSHIP");
        const auto* longship = Definitions::GetUnitDefinitions().Find(longshipHash);
        if (!longship || static_cast<UnitTypes>(longship->GetCollectionIndex()) != pkCapturingUnit->GetType()) return;
        const auto settlerHash = Utilities::MakeHash("UNIT_SETTLER");
        const auto* settler = Definitions::GetUnitDefinitions().Find(settlerHash);
        if (settler && static_cast<UnitTypes>(settler->GetCollectionIndex()) == pkCapturedUnit->GetType()) {
            UnlockAchievement(pkCapturingUnit->GetOwner(), "NEW_ACHIEVEMENT_3_17");
        }
    }
}

// Linux XP2 RVA 0x29002d0
void Achievements::OnPolicyEnacted(Player::Instance* pPlayer, PolicyTypes ePolicy) {
    const auto& policies = Definitions::GetPolicyDefinitions();
    const auto& agePolicies = Definitions::GetPolicy_XP1Definitions();
    const auto* policy = policies.At(static_cast<uint>(ePolicy));
    const auto agePolicyType = policy->GetPolicyTypeHash();
    const auto* agePolicy = agePolicies.Find(agePolicyType);
    if (IsRegularGame() && CanUnlockAchievements() && agePolicy && agePolicy->IsRequiresDarkAge()) {
        UnlockAchievement(pPlayer->GetID(), "RAF_ACHIEVEMENT_30");
    }
    if (CanUnlockAchievements() &&
        Game::Capabilities::Manager::Get().HasCapability(
            static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES)) &&
        agePolicy) {
        const auto& culture = pPlayer->GetCulture();
        for (int slot = 0; slot < culture.GetNumPolicySlots(); ++slot) {
            const auto otherType = culture.GetSlotPolicy(slot);
            const auto* other = policies.Find(static_cast<uint>(otherType));
            if (!other) continue;
            const auto otherAgePolicyType = other->GetPolicyTypeHash();
            const auto* otherAgePolicy = agePolicies.Find(otherAgePolicyType);
            if (!otherAgePolicy) continue;
            if ((agePolicy->IsRequiresGoldenAge() && otherAgePolicy->IsRequiresDarkAge()) ||
                (agePolicy->IsRequiresDarkAge() && otherAgePolicy->IsRequiresGoldenAge())) {
                UnlockAchievement(pPlayer->GetID(), "STK3_ACHIEVEMENT_07");
                return;
            }
        }
    }
}

// Linux XP2 RVA 0x2900480
void Achievements::OnEmergencyStarted(PlayerTypes ePlayer, EmergencyTypes eEmergency, int iInt) {
    if (ePlayer == PlayerTypes::NO_PLAYER) return;
    const auto* definition = Definitions::GetEmergencyAllianceDefinitions().Find(static_cast<uint>(eEmergency));
    if (!IsRegularGame() || !CanUnlockAchievements() || !Globals::GetGame()) return;
    const auto* emergency = Emergency::Manager::Get().GetEmergency(ePlayer, eEmergency, iInt);
    if (!emergency) return;
    if (!emergency->IsGoalCompleted()) {
        for (const auto* member = emergency->GetMemberPlayers(); member != emergency->GetMemberPlayersEnd(); ++member) {
            if (!member) continue;
            const auto player = *member;
            if (definition && Platform::strcmp(definition->GetName(), "LOC_EMERGENCY_NAME_BACKSTAB") == 0) {
                UnlockAchievement(player, "RAF_ACHIEVEMENT_23");
            }
            ++m_aiEmergencies[static_cast<int>(player)];
            if (m_aiEmergencies[static_cast<int>(player)] >= 3) UnlockAchievement(player, "RAF_ACHIEVEMENT_22");
        }
    }
    ++m_aiEmergencies[static_cast<int>(ePlayer)];
    if (m_aiEmergencies[static_cast<int>(ePlayer)] >= 3) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_22");
}

// Linux XP2 RVA 0x2900620
void Achievements::OnEmergencyEnded(PlayerTypes eTarget, EmergencyTypes eEmergency, int) {
    if (!CanUnlockAchievements()) return;
    const auto* emergency = Emergency::Manager::Get().GetEmergency(eTarget, eEmergency);
    const auto& configuration = m_Context->GetConfiguration();
    const auto* members = emergency->GetMemberPlayers();
    const auto count = emergency->GetNumMembers();
    for (uint i = 0; i < count; ++i) {
        const auto& member = configuration.GetPlayerConfiguration(static_cast<uint>(members[i]));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(member.GetLeaderTypeID()));
        if (member.GetID() == Globals::GetLocalPlayer() &&
            Platform::strcmp(leader->GetLeaderType(), "LEADER_LAURIER") == 0 && emergency->IsGoalCompleted()) {
            UnlockAchievement(member.GetID(), "VSV_ACHIEVEMENT_22");
            return;
        }
    }
}

// Linux XP2 RVA 0x2900740
void Achievements::OnGovernorPromoted(const Governor::Instance* pGovernor, GovernorPromotionTypes) {
    bool fullyPromoted = true;
    for (const auto& promotion : Definitions::GetGovernorPromotionDefinitions()) {
        for (const auto& governor : promotion->GetGovernorCollection()) {
            const auto type = static_cast<GovernorTypes>(governor->GetCollectionIndex());
            if (pGovernor->GetType() == type &&
                !pGovernor->HasPromotion(static_cast<GovernorPromotionTypes>(promotion->GetCollectionIndex()))) {
                fullyPromoted = false;
                break;
            }
        }
    }
    if (IsRegularGame() && CanUnlockAchievements() && fullyPromoted) {
        UnlockAchievement(pGovernor->GetOwner(), "RAF_ACHIEVEMENT_20");
    }
    if (CanUnlockAchievements() && pGovernor->GetNumTitles() == 4) {
        const auto* definition = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(pGovernor->GetType()));
        if (!definition) return;
        if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_OWLS_OF_MINERVA") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_03");
        } else if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_HERMETIC_ORDER") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_04");
        } else if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_VOIDSINGERS") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_05");
        } else if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_SANGUINE_PACT") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_06");
        }
    }
}

// Linux XP2 RVA 0x2900970
void Achievements::OnPlayerGoldenAgeChanged(PlayerTypes ePlayer, bool bStarted) {
    if (!IsRegularGame() || !CanUnlockAchievements() || !bStarted) return;
    Globals::GetGame();
    const auto& eras = Game::Eras::Get();
    if (eras.HasHeroicGoldenAge(ePlayer)) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_35");
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(eras.GetCurrentEra()));
    if (era->GetChronologyIndex() == m_aiGoldenAgeEra[static_cast<int>(ePlayer)] + 1) {
        ++m_aiGoldenAges[static_cast<int>(ePlayer)];
        if (m_aiGoldenAges[static_cast<int>(ePlayer)] == 3) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_36");
    } else {
        m_aiGoldenAges[static_cast<int>(ePlayer)] = 1;
    }
    m_aiGoldenAgeEra[static_cast<int>(ePlayer)] = era->GetChronologyIndex();
    if (Game::Capabilities::Manager::Get().HasCapability(
            static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES))) {
        const auto& gameEras = Game::Eras::Get();
        const int score = gameEras.GetPlayerCurrentScore(ePlayer);
        const int threshold = gameEras.GetPlayerGoldenAgeThreshold(ePlayer);
        if (score - threshold >= 20) UnlockAchievement(ePlayer, "STK3_ACHIEVEMENT_06");
    }
}

// Linux XP2 RVA 0x2900b40
void Achievements::OnCityReligionChanged(PlayerTypes, Player::Instance& pPlayer2, ReligionTypes eMajority) {
    if (!IsRegularGame() || !CanUnlockAchievements() || eMajority == ReligionTypes::NO_RELIGION) return;
    if (pPlayer2.GetLevel() != CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return;
    for (Player::Instance* const& major : Player::Manager::GetInstance().GetAliveMajors()) {
        if (major->GetReligion().GetReligionTypeCreated() != eMajority) continue;
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(major->GetID()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (!leader || Platform::strcmp(leader->GetLeaderType(), "LEADER_TAMAR") != 0) continue;
        bool everyCityState = true;
        for (Player::Instance* const& minor : Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
            if (minor->GetReligion().GetReligionInMajorityOfCities() != eMajority) everyCityState = false;
        }
        if (everyCityState == true) UnlockAchievement(major->GetID(), "RAF_ACHIEVEMENT_19");
    }
}

// Linux XP2 RVA 0x2900ce0
void Achievements::OnAllianceLeveled(Player::Instance& pPlayer1, Player::Instance& pPlayer2, int iLevel) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (iLevel != Globals::GetParameters()->ALLIANCE_LEVEL_COUNT()) return;
    const auto& configuration = m_Context->GetConfiguration();
    const auto& first = configuration.GetPlayerConfiguration(static_cast<uint>(pPlayer1.GetID()));
    const auto* firstLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(first.GetLeaderTypeID()));
    if (firstLeader && Platform::strcmp(firstLeader->GetLeaderType(), "LEADER_GILGAMESH") == 0) {
        UnlockAchievement(pPlayer2.GetID(), "RAF_ACHIEVEMENT_25");
    }
    const auto& second = configuration.GetPlayerConfiguration(static_cast<uint>(pPlayer2.GetID()));
    const auto* secondLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(second.GetLeaderTypeID()));
    if (secondLeader && Platform::strcmp(secondLeader->GetLeaderType(), "LEADER_GILGAMESH") == 0) {
        UnlockAchievement(pPlayer1.GetID(), "RAF_ACHIEVEMENT_25");
    }
}

// Linux XP2 RVA 0x2900e20
void Achievements::OnAllianceDeclared(const Player::Instance* pPlayer1, const Player::Instance* pPlayer2, AllianceTypes) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    m_Context->GetConfiguration();
    const auto alliances = Definitions::GetAllianceDefinitions().GetCount();
    if (pPlayer1->GetDiplomacy().GetNumAlliances() == alliances) {
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(pPlayer1->GetID()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_POUNDMAKER") == 0) {
            UnlockAchievement(pPlayer1->GetID(), "RAF_ACHIEVEMENT_15");
        }
    }
    if (pPlayer2->GetDiplomacy().GetNumAlliances() == alliances) {
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(pPlayer2->GetID()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_POUNDMAKER") == 0) {
            UnlockAchievement(pPlayer2->GetID(), "RAF_ACHIEVEMENT_15");
        }
    }
}

// Linux XP2 RVA 0x2900fa0
void Achievements::OnGovernorEstablished(const Governor::Instance* pGovernor, const City::Instance* pCity) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (!pGovernor || !pCity) return;
    const auto& player = Globals::GetPlayer(pGovernor->GetOwner());
    const auto governors = Definitions::GetGovernorDefinitions().GetCount();
    if (Player::Governors::Get(player).GetNumGovernors() != governors) return;
    Globals::GetGame();
    const auto& eras = Game::Eras::Get();
    const auto* current = Definitions::GetEraDefinitions().Find(static_cast<uint>(eras.GetCurrentEra()));
    if (!current) return;
    const auto industrialHash = Utilities::MakeHash("ERA_INDUSTRIAL");
    const auto* industrial = Definitions::GetEraDefinitions().Find(industrialHash);
    if (industrial && industrial->GetChronologyIndex() > current->GetChronologyIndex()) {
        UnlockAchievement(pGovernor->GetOwner(), "RAF_ACHIEVEMENT_21");
    }
}

// Linux XP2 RVA 0x29010b0
void Achievements::OnMomementRecorded(int, MomentTypes eMoment, PlayerTypes ePlayer) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (eMoment != MomentTypes::MOMENT_WORLD_CIRCUMNAVIGATED_FIRST_IN_WORLD) return;
    Globals::GetGame();
    const auto& greatPeople = Game::GreatPeople::Get();
    const auto magellanHash = Utilities::MakeHash("GREAT_PERSON_INDIVIDUAL_FERDINAND_MAGELLAN");
    const auto* magellan = Definitions::GetGreatPersonIndividualDefinitions().Find(magellanHash);
    if (!magellan) return;
    const auto individual = static_cast<GreatPersonIndividualTypes>(magellan->GetCollectionIndex());
    if (greatPeople.GetPersonBeenRecruitedBy(individual) != PlayerTypes::NO_PLAYER &&
        greatPeople.GetPersonBeenRecruitedBy(individual) != ePlayer) {
        UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_32");
    }
}

// Linux XP2 RVA 0x2901160
void Achievements::OnDealEnacted(PlayerTypes a, PlayerTypes b, const Diplomacy::Deal::Instance& deal) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (!deal.FindItemByType(a, b, Diplomacy::Deal::Item::Types::AGREEMENTS,
                             static_cast<uint>(Diplomacy::Deal::Item::ActionTypes::MAKE_PEACE))) {
        return;
    }
    const auto& resources = Definitions::GetResourceDefinitions();
    for (const auto& item : deal.GetItems()) {
        if (item->GetType() != static_cast<uint>(Diplomacy::Deal::Item::Types::RESOURCES)) continue;
        const uint resource = item->GetValueType();
        const auto olivesHash = Utilities::MakeHash("RESOURCE_OLIVES");
        const auto* olives = resources.Find(olivesHash);
        if (olives && resource == static_cast<uint>(olives->GetCollectionIndex())) {
            UnlockAchievement(a, "RAF_ACHIEVEMENT_28");
            UnlockAchievement(b, "RAF_ACHIEVEMENT_28");
        }
    }
}

// Linux XP2 RVA 0x29012f0
void Achievements::OnCityLoyaltyChanged(PlayerTypes ePlayer, const City::Instance* pCity) {
    if (!IsRegularGame() || !CanUnlockAchievements() || pCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(ePlayer);
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ENGLAND") == 0) {
        const auto* governor = Player::Governors::Get(player).GetAssignedGovernor(pCity);
        if (governor && governor->IsEstablished()) {
            const auto merchantHash = Utilities::MakeHash("GOVERNOR_THE_MERCHANT");
            const auto* merchant = Definitions::GetGovernorDefinitions().Find(merchantHash);
            if (merchant && static_cast<GovernorTypes>(merchant->GetCollectionIndex()) == governor->GetType()) {
                UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_34");
            }
        }
    }
    const auto owner = pCity->GetOwner();
    const auto transferPlayer = pCity->GetCulturalIdentity().GetTransferPlayer();
    const auto& configuration = m_Context->GetConfiguration();
    const auto& ownerConfiguration = configuration.GetPlayerConfiguration(static_cast<uint>(owner));
    const auto* ownerLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(ownerConfiguration.GetLeaderTypeID()));
    Globals::GetPlayer(transferPlayer);
    if (!ownerLeader) return;
    const auto& transferConfiguration = configuration.GetPlayerConfiguration(static_cast<uint>(transferPlayer));
    const auto* transferLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(transferConfiguration.GetLeaderTypeID()));
    if (Platform::strcmp(ownerLeader->GetLeaderType(), "LEADER_ELEANOR_ENGLAND") == 0) {
        if (transferLeader && Platform::strcmp(transferLeader->GetLeaderType(), "LEADER_ELEANOR_FRANCE") == 0) {
            UnlockAchievement(transferPlayer, "VSV_ACHIEVEMENT_30");
        }
    } else if (Platform::strcmp(ownerLeader->GetLeaderType(), "LEADER_ELEANOR_FRANCE") == 0) {
        if (transferLeader && Platform::strcmp(transferLeader->GetLeaderType(), "LEADER_ELEANOR_ENGLAND") == 0) {
            UnlockAchievement(transferPlayer, "VSV_ACHIEVEMENT_30");
        }
    }
}

// Linux XP2 RVA 0x2901530
void Achievements::OnDisloyalCityKept(PlayerTypes ePlayer, const City::Instance* pCity) {
    if (!IsRegularGame() || !CanUnlockAchievements() || pCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    if (Game::DiplomaticRelations::Get().IsAllied(ePlayer, pCity->GetOriginalOwner())) {
        UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_31");
    }
}

// Linux XP2 RVA 0x29015b0
void Achievements::OnUnitTourismBomb(const Unit::Instance* pkUnit, const PlotCoord& plot, int, RockBandResultTypes) {
    if (!CanUnlockAchievements() || !Globals::GetMap()) return;
    const auto* target = Globals::GetMap()->GetPlot(plot);
    if (City::CManager::GetAttributes(target).GetOwningCity().IsValid()) {
        const auto* city = City::CManager::GetCity(City::CManager::GetAttributes(target).GetOwningCity());
        if (city && std::strcmp(city->GetName(), "LOC_CITY_NAME_CLEVELAND") == 0) {
            UnlockAchievement(pkUnit->GetOwner(), "VSV_ACHIEVEMENT_50");
        }
    }
    const auto* pa = Definitions::GetImprovementDefinitions().Find("IMPROVEMENT_MAORI_PA");
    const auto* unitPlot = pkUnit->GetPlot();
    if (pa && unitPlot) {
        const auto& map = unitPlot->GetMap();
        const auto paType = static_cast<ImprovementTypes>(pa->GetCollectionIndex());
        for (int direction = 0; direction < 6; ++direction) {
            const auto* adjacent = map.GetAdjacentPlot(plot, static_cast<DirectionTypes>(direction));
            if (adjacent && adjacent->GetImprovementType() == paType) {
                UnlockAchievement(pkUnit->GetOwner(), "VSV_ACHIEVEMENT_17");
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2901710
void Achievements::OnPlayerHitByRandomEvent(RandomEventTypes eEvent, PlayerTypes ePlayer, uint, uint iPopulationLost, uint) {
    const auto* event = Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(eEvent));
    if (event && Platform::strcmp(event->GetRandomEventType(), "RANDOM_EVENT_COMET_STRIKE") == 0) m_bCometStrike = true;
    if (IsRegularGame() && CanUnlockAchievements() && iPopulationLost >= 6 && event &&
        Platform::strcmp(event->GetRandomEventType(), "RANDOM_EVENT_VESUVIUS_MEGACOLOSSAL") == 0) {
        const auto civilizationType = Globals::GetPlayer(ePlayer).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ROME") == 0) {
            UnlockAchievement(ePlayer, "VSV_ACHIEVEMENT_34");
        }
    }
}

// Linux XP2 RVA 0x2901810
void Achievements::OnRandomEventDamage(RandomEventTypes, const Game::PlayerRandomDamageArray& damages) {
    if (!CanUnlockAchievements()) return;
    const auto* map = Globals::GetMap();
    for (const auto& plot : damages.GetDistrictsPillaged()) {
        const auto pillaged = m_DistrictsPillagedByRandomEvents.emplace(map->GetCities().GetDistrict(static_cast<uint>(plot)), 1);
        if (!pillaged.second) ++pillaged.first->second;
        if (pillaged.first->second >= 3) UnlockAchievement(pillaged.first->first.GetOwner(), "VSV_ACHIEVEMENT_35");
    }
}

// Linux XP2 RVA 0x2901900
void Achievements::OnWorldCongressResolutionApply(Congress::Manager&, const Congress::Resolution& res,
                                                   PlayerTypes eController) {
    if (!CanUnlockAchievements()) return;
    if (Platform::strcmp(res.GetResolutionTypeString(), "PlayerType") != 0) return;
    const auto* definition = Definitions::GetResolutionDefinitions().At(static_cast<uint>(res.GetResolutionType()));
    for (const auto& effect : definition->GetEffects()) {
        if (res.GetSelectedOption() == effect->GetWhichEffect() &&
            Platform::strcmp(effect->GetModifierId(), "APPLY_DECREASED_DIPLO_VP_TO_PLAYER") == 0) {
            UnlockAchievement(eController, "VSV_ACHIEVEMENT_21");
        }
    }
}

// Linux XP2 RVA 0x2901a00
void Achievements::OnUnitMoved(Unit::Instance* pUnit, const PlotCoord& before, const PlotCoord& after) {
    if (!CanUnlockAchievements()) return;
    const auto* map = Globals::GetMap();
    const auto* from = map->GetPlot(before);
    const auto* to = map->GetPlot(after);
    if (from && to && from->GetOwner() != to->GetOwner() &&
        Globals::GetPlayer(pUnit->GetOwner()).GetDiplomacy().IsAtWarWith(to->GetOwner()) &&
        map->GetPlotDistance(before, after) > 1) {
        UnlockAchievement(pUnit->GetOwner(), "VSV_ACHIEVEMENT_16");
    }
}

Achievements::~Achievements() {}
}

namespace GameCore::Context {

void Achievements::OnUnitTakeDefenseDamage(const Unit::Instance*, PlayerTypes ePlayer, int iDamage) {
    if (CanUnlockAchievements() && iDamage >= 50) UnlockAchievement(ePlayer, "STK6_ACHIEVEMENT_05");
}

// Linux XP2 RVA 0x28f17f0
void Achievements::OnBarbarianTribeRaided(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}

// Linux XP2 RVA 0x28f1800
void Achievements::OnBarbarianTribeHired(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer, UnitTypes eHiredUnit) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
    const auto tribe = Barbarian::Manager::Get().GetClansManager().GetUniqueUnitClaimTribe(eHiredUnit);
    if (tribe != -1 && tribe == pkTribe->GetTribeIndex()) UnlockAchievement(eByPlayer, "STK5_ACHIEVEMENT_06");
}

// Linux XP2 RVA 0x28f1870
void Achievements::OnBarbarianTribeBribed(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}

// Linux XP2 RVA 0x28f1880
void Achievements::OnBarbarianTribeUnitRansomed(Barbarian::Instance*, Unit::Instance*, PlayerTypes eByPlayer) {
    int ransoms = 0;
    for (const auto& tribe : Barbarian::Manager::Get().GetTribes()) {
        const auto stats = tribe.GetStats(eByPlayer);
        ransoms += stats.m_iRansomCount;
        if (ransoms >= 5) break;
    }
    if (ransoms >= 5) UnlockAchievement(eByPlayer, "STK5_ACHIEVEMENT_07");
}

// Linux XP2 RVA 0x28f1930
void Achievements::OnBarbarianTribeIncited(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer, PlayerTypes) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}

// Linux XP2 RVA 0x28f1ec0
bool Achievements::CheckIntegrity() {
    return m_Context && m_Started;
}

// Linux XP2 RVA 0x28f1ff0
void Achievements::IncrementStatAchievement(PlayerTypes player, const char* stat, const char* achievement,
                                            int unlockThreshold, int progressDelta, int delta) {
    if (Globals::GetLocalPlayer() != player || !CanUnlockAchievements()) return;
    auto* utility = Globals::GetEngineUtility();
    if (!utility) return;
    auto* achievements = utility->GetAchievements();
    if (achievements) achievements->IncrementStat(stat, achievement, unlockThreshold, progressDelta, delta);
}

// Linux XP2 RVA 0x28f8970
void Achievements::OnSpyGreatWorkHeist(PlayerTypes ePlayer, City::Instance*, bool bDetected) {
    if (!CanUnlockAchievements()) return;
    if (!bDetected) UnlockAchievement(ePlayer, "NEW_ACHIEVEMENT_4_10");
}

// Linux XP2 RVA 0x28f89b0
void Achievements::OnSpyNeutralizeGovernor(PlayerTypes ePlayer, City::Instance*, bool) {
    if (!CanUnlockAchievements()) return;
    if (IsRegularGame()) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_26");
}

// Linux XP2 RVA 0x28f9130
void Achievements::OnPlayerGaveInfluenceToken(Player::Instance* pPlayer, Player::Instance* pPlayerMinor, int) {
    if (!CanUnlockAchievements()) return;
    if (pPlayerMinor->GetInfluence().GetSuzerain() == pPlayer->GetID()) {
        UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_23");
    }
}

// Linux XP2 RVA 0x28fa0f0
void Achievements::OnUnitFormationChanged(const Unit::Instance* pUnit) {
    if (!CanUnlockAchievements()) return;
    const auto* formation = pUnit->GetFormation();
    if (formation && formation->GetUnitCount() >= 2) UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_4_13");
}

// Linux XP2 RVA 0x28faa40
void Achievements::OnCityLostToDarkAge(const City::Instance* pkCity) {
    if (!Game::Capabilities::Manager::Get().HasCapability(static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES))) return;
    const auto owner = pkCity->GetOwner();
    if (owner == Globals::GetLocalPlayer() && Game::Eras::Get().HasDarkAge(owner)) {
        if (m_iPlayerCitiesLostInDarkAge++ >= 3) UnlockAchievement(owner, "STK3_ACHIEVEMENT_05");
    }
}

// Linux XP2 RVA 0x28fae80
void Achievements::OnUnitNamed(Unit::Instance* pkUnit) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit->GetOwner() != PlayerTypes::NO_PLAYER) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_19");
}

// Linux XP2 RVA 0x2900b00
void Achievements::OnPlayerDarkAgeChanged(PlayerTypes ePlayer, bool) {
    if (Game::Capabilities::Manager::Get().HasCapability(
            static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES)) &&
        Globals::GetLocalPlayer() == ePlayer) {
        m_iPlayerCitiesLostInDarkAge = 0;
    }
}

// Linux XP2 RVA 0x2901290
void Achievements::OnCommemorationBegun(CommemorationTypes, PlayerTypes ePlayer) {
    if (!IsRegularGame() || !CanUnlockAchievements() || ePlayer == PlayerTypes::NO_PLAYER) return;
    Globals::GetGame();
    if (Game::Eras::Get().HasHeroicGoldenAge(ePlayer)) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_35");
}

// Linux XP2 RVA 0x2901af0
void Achievements::ClansMode_PlayerAllActionsAchievement(Barbarian::Instance* pkTribe, PlayerTypes ePlayer) {
    const auto stats = pkTribe->GetStats(ePlayer);
    if (stats.m_iRaidCount > 0 && stats.m_iHireCount > 0 && stats.m_iBribeCount > 0 && stats.m_iInciteCount > 0) {
        UnlockAchievement(ePlayer, "STK5_ACHIEVEMENT_08");
    }
}

} // namespace GameCore::Context
