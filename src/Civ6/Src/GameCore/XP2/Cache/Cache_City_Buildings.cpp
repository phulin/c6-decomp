#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include <cstring>
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;
}

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x270dcd0
Buildings::Buildings(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x270dce0
void Buildings::Initialize(const GameCore::City::Buildings * city, bool) {
    Update(city, false, false);
}

// Linux XP2 RVA 0x270dcf0
void Buildings::Update(const GameCore::City::Buildings * city, bool, bool syncCheck) {
    if (syncCheck) Check(city, m_kValues);
    Fill(city, m_kValues);
}

// Linux XP2 RVA 0x270dd20
void Buildings::Check(const GameCore::City::Buildings * city, const GameCore::Cache::City::Buildings::Values &) {
    Values scratch;
    Fill(city, scratch);
}

// Linux XP2 RVA 0x270de40
GameCore::Cache::City::Instance * Buildings::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x270df20
void Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::Cache::City::Buildings::BuildingTypeArray & kBuildings) const {
    int index = 0;
    for (short location : m_kValues.m_aiBuildingLoc) {
        if (location == iPlotIndex) kBuildings.push_back(static_cast<BuildingTypes>(index));
        ++index;
    }
}

// Linux XP2 RVA 0x270dd70
void Buildings::Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues) {
    const uint count = pkCityBuildings->m_aiBuildingLoc.size();
    kValues.m_aiBuildingLoc.resize(count);
    std::memcpy(kValues.m_aiBuildingLoc.data(), pkCityBuildings->m_aiBuildingLoc.data(), count * sizeof(short));
    kValues.m_abPillaged.resize(count);
    std::memcpy(kValues.m_abPillaged.data(), pkCityBuildings->m_abPillaged.data(), count);
}

// Linux XP2 RVA 0x270de50
bool Buildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_aiBuildingLoc[iIndex] >= 0 : false;
}

// Linux XP2 RVA 0x270de90
int Buildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_aiBuildingLoc[iIndex] : -1;
}

// Linux XP2 RVA 0x270dfa0
bool Buildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_abPillaged[iIndex] : false;
}

// Linux XP2 RVA 0x270dfe0
int Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetNumGreatWorkSlots(eBuilding);
    return 0;
}

// Linux XP2 RVA 0x270e060
GameCore::GreatWorkListIndex Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes eBuilding, int iSlot) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetGreatWorkInSlot(eBuilding, iSlot);
    return static_cast<GameCore::GreatWorkListIndex>(-1);
}

// Linux XP2 RVA 0x270e0e0
GameCore::GreatWorkSlotTypes Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes eBuilding, int iSlot) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetGreatWorkSlotType(eBuilding, iSlot);
    return static_cast<GameCore::GreatWorkSlotTypes>(-1);
}

// Linux XP2 RVA 0x270e160
GameCore::GreatWorkTypes Buildings::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    if (iIndex != static_cast<GameCore::GreatWorkListIndex>(-1)) return GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)].m_eType;
    return static_cast<GameCore::GreatWorkTypes>(-1);
}

// Linux XP2 RVA 0x270e190
GameCore::PlayerTypes Buildings::GetPlayerFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    return GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)].m_ePlayer;
}

// Linux XP2 RVA 0x270e1b0
int Buildings::GetTurnFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    return GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)].m_iTurnCreated;
}

// Linux XP2 RVA 0x270e1d0
const char * Buildings::GetCreatorNameFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    const auto& work = GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)];
    const auto* definition = GameCore::Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(work.m_eType));
    const auto type = static_cast<GameCore::GreatWorkObjectTypes>(definition->GetGreatWorkObjectReference()->GetCollectionIndex());
    if (type == GREATWORKOBJECT_ARTIFACT || type == GREATWORKOBJECT_HERO) {
        const auto& player = GameCore::Context::Globals::GetPlayer(work.m_ePlayer);
        const char* name = player.GetName();
        if (!name || !*name) {
            if (player.GetCivilizationType() == static_cast<GameCore::CivilizationTypes>(0x972b6a23))
                return "LOC_CIVILIZATION_BARBARIAN_NAME";
        }
        return name;
    }
    return work.m_szGreatPersonName.c_str();
}

// Linux XP2 RVA 0x270e280
bool Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().IsBuildingThemedCorrectly(eBuilding);
    return false;
}

// Linux XP2 RVA 0x270e300
int Buildings::GetBuildingYieldFromGreatWorks(GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetBuildingYieldFromGreatWorks(eYield, eBuilding);
    return 0;
}

// Linux XP2 RVA 0x270e380
int Buildings::GetBuildingTourismFromGreatWorks(bool bReligious, GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetBuildingTourismFromGreatWorks(bReligious, eBuilding);
    return 0;
}

// Linux XP2 RVA 0x270e400
int Buildings::GetBuildingMaintenance(GameCore::BuildingTypes eBuilding) const {
    GameCore::Types::GetIndex(eBuilding);
    return 0;
}

// Linux XP2 RVA 0x270de00
void Buildings::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    m_kValues.m_abPillaged = kEntry.m_kValues.m_abPillaged;
    m_kValues.m_aiBuildingLoc = kEntry.m_kValues.m_aiBuildingLoc;
}

bool Buildings::GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const {
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetBuildingNameOverride(eBuilding, OutNameLocString);
    return false;
}

// Linux XP2 RVA 0x270ded0
int Buildings::GetNumBuildingsAtLocation(int plot) const {
    auto it = m_kValues.m_aiBuildingLoc.begin();
    auto end = m_kValues.m_aiBuildingLoc.end();
    int count = 0;
    while (it != end) {
        if (*it == plot) ++count;
        ++it;
    }
    return count;
}

} // namespace GameCore::Cache::City
