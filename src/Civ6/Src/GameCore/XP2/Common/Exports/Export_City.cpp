#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityPower.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityGold.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityGrowth.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCitizens.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_City_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCitizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityDistricts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGold.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGrowth.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityPower.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityReligion.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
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
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildQueue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCitizens.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCulture.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityDistricts.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGold.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGrowth.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityPower.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityReligion.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c799e0
City::City(GameCore::City::Instance * pkCity)
    : m_pkCity(pkCity), m_pkCacheCity(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c79a20
City::City(const GameCore::Cache::City::Instance * pkCity)
    : m_pkCity(nullptr), m_pkCacheCity(pkCity), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c79ad0
void City::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c799c0
void City::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c799d0
void * City::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c79e10
const Interfaces::ICityBuildings1 * City::GetBuildings() const {
    if (m_pkCity) return new CityBuildings(const_cast<GameCore::City::Buildings *>(&m_pkCity->m_kBuildings.get()));
    return new CityBuildings(&m_pkCacheCity->GetBuildings());
}

// Linux XP2 RVA 0x2c79ef0
const Interfaces::ICityBuildQueue1 * City::GetBuildQueue() const {
    if (m_pkCity) return new CityBuildQueue(const_cast<GameCore::City::BuildQueue *>(&m_pkCity->m_kBuildQueue.get()));
    return new CityBuildQueue(&m_pkCacheCity->GetBuildQueue());
}

// Linux XP2 RVA 0x2c79a70
void * City::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICity1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICity1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c79ae0
unsigned int City::GetID() const {
    return m_pkCity ? m_pkCity->GetID() : m_pkCacheCity->GetID();
}

// Linux XP2 RVA 0x2c79b00
GameCore::Player::CityID City::GetComponentID() const {
    if (m_pkCity) return m_pkCity->GetComponentID();
    return m_pkCacheCity->GetComponentID();
}

// Linux XP2 RVA 0x2c79b30
GameCore::PlayerTypes City::GetOwner() const {
    return m_pkCity ? m_pkCity->GetOwner() : m_pkCacheCity->GetOwner();
}

// Linux XP2 RVA 0x2c79b50
GameCore::PlayerTypes City::GetOriginalOwner() const {
    return m_pkCity ? m_pkCity->GetOriginalOwner() : m_pkCacheCity->GetOriginalOwner();
}

// Linux XP2 RVA 0x2c79b70
GameCore::PlotCoord City::GetLocation() const {
    if (m_pkCity) return m_pkCity->GetLocation();
    return m_pkCacheCity->GetLocation();
}

// Linux XP2 RVA 0x2c79ba0
bool City::IsOccupied() const {
    return m_pkCity ? m_pkCity->IsOccupied(false) : m_pkCacheCity->IsOccupied();
}

// Linux XP2 RVA 0x2c79bc0
bool City::IsCapital() const {
    return m_pkCity ? m_pkCity->IsCapital() : m_pkCacheCity->IsCapital();
}

// Linux XP2 RVA 0x2c79be0
int City::GetPopulation() const {
    return m_pkCity ? m_pkCity->GetPopulation() : m_pkCacheCity->GetPopulation();
}

// Linux XP2 RVA 0x2c79c00
GameCore::FixedPoint City::GetYield(GameCore::YieldTypes eYield) const {
    if (m_pkCity) return m_pkCity->GetYield(eYield);
    return m_pkCacheCity->GetYield(static_cast<unsigned int>(eYield));
}

// Linux XP2 RVA 0x2c79c30
const char * City::GetName() const {
    return m_pkCity ? m_pkCity->GetName() : m_pkCacheCity->GetName();
}

// Linux XP2 RVA 0x2c7a450
void City::FillCache(GameCore::City::Reflection::Constants1 * pkData) {
    GameCore::Cache::City::Instance::Fill(m_pkCity, pkData);
}

// Linux XP2 RVA 0x2c7a460
void City::FillCache(GameCore::City::Reflection::Variants1 * pkData, bool) {
    GameCore::Cache::City::Instance::Fill(m_pkCity, pkData, false);
}

// Linux XP2 RVA 0x2c79c50
const GameCore::Interfaces::ICityCitizens1 * City::GetCitizens() const {
    if (m_pkCity) return new CityCitizens(const_cast<GameCore::City::Citizens *>(&m_pkCity->m_kCitizens.get()));
    return new CityCitizens(&m_pkCacheCity->GetCitizens());
}

// Linux XP2 RVA 0x2c79cc0
GameCore::Interfaces::ICityCitizens1 * City::EditCitizens() {
    if (m_pkCity) return new CityCitizens(&m_pkCity->EditCitizens());
    return new CityCitizens(&m_pkCacheCity->GetCitizens());
}

// Linux XP2 RVA 0x2c79d30
const GameCore::Interfaces::ICityDistricts1 * City::GetDistricts() const {
    if (m_pkCity) return new CityDistricts(const_cast<GameCore::City::Districts *>(&m_pkCity->m_kDistricts.get()));
    return new CityDistricts(&m_pkCacheCity->GetDistricts());
}

// Linux XP2 RVA 0x2c79da0
GameCore::Interfaces::ICityDistricts1 * City::EditDistricts() {
    if (m_pkCity) return new CityDistricts(&m_pkCity->EditDistricts());
    return new CityDistricts(&m_pkCacheCity->GetDistricts());
}

// Linux XP2 RVA 0x2c79e80
GameCore::Interfaces::ICityBuildings1 * City::EditBuildings() {
    if (m_pkCity) return new CityBuildings(&m_pkCity->EditBuildings());
    return new CityBuildings(&m_pkCacheCity->GetBuildings());
}

// Linux XP2 RVA 0x2c79f60
GameCore::Interfaces::ICityBuildQueue1 * City::EditBuildQueue() {
    if (m_pkCity) return new CityBuildQueue(&m_pkCity->EditBuildQueue());
    return new CityBuildQueue(&m_pkCacheCity->GetBuildQueue());
}

// Linux XP2 RVA 0x2c79fd0
const GameCore::Interfaces::ICityGrowth1 * City::GetGrowth() const {
    if (m_pkCity) return new CityGrowth(const_cast<GameCore::City::Growth *>(&m_pkCity->m_kGrowth.get()));
    return new CityGrowth(&m_pkCacheCity->GetGrowth());
}

// Linux XP2 RVA 0x2c7a040
GameCore::Interfaces::ICityGrowth1 * City::EditGrowth() {
    if (m_pkCity) return new CityGrowth(&m_pkCity->EditGrowth());
    return new CityGrowth(&m_pkCacheCity->GetGrowth());
}

// Linux XP2 RVA 0x2c7a0b0
const GameCore::Interfaces::ICityCulture1 * City::GetCulture() const {
    if (m_pkCity) return new CityCulture(const_cast<GameCore::City::Culture *>(&m_pkCity->m_kCulture.get()));
    return new CityCulture(&m_pkCacheCity->GetCulture());
}

// Linux XP2 RVA 0x2c7a120
GameCore::Interfaces::ICityCulture1 * City::EditCulture() {
    if (m_pkCity) return new CityCulture(&m_pkCity->EditCulture());
    return new CityCulture(&m_pkCacheCity->GetCulture());
}

// Linux XP2 RVA 0x2c7a190
const GameCore::Interfaces::ICityGold1 * City::GetGold() const {
    if (m_pkCity) return new CityGold(const_cast<GameCore::City::Gold *>(&m_pkCity->m_kGold.get()));
    return new CityGold(&m_pkCacheCity->GetGold());
}

// Linux XP2 RVA 0x2c7a200
GameCore::Interfaces::ICityGold1 * City::EditGold() {
    if (m_pkCity) return new CityGold(&m_pkCity->EditGold());
    return new CityGold(&m_pkCacheCity->GetGold());
}

// Linux XP2 RVA 0x2c7a270
const GameCore::Interfaces::ICityReligion1 * City::GetReligion() const {
    if (m_pkCity) return new CityReligion(&m_pkCity->EditReligion());
    return new CityReligion(&m_pkCacheCity->GetReligion());
}

// Linux XP2 RVA 0x2c7a2e0
GameCore::Interfaces::ICityReligion1 * City::EditReligion() {
    if (m_pkCity) return new CityReligion(&m_pkCity->EditReligion());
    return new CityReligion(&m_pkCacheCity->GetReligion());
}

// Linux XP2 RVA 0x2c7a350
const GameCore::Interfaces::ICityPower1 * City::GetPower() const {
    if (m_pkCity) return new CityPower(&m_pkCity->EditPower());
    return new CityPower(&const_cast<GameCore::Cache::City::Instance *>(m_pkCacheCity)->GetPower());
}

// Linux XP2 RVA 0x2c7a3c0
GameCore::Interfaces::ICityPower1 * City::EditPower() {
    if (m_pkCity) return new CityPower(&m_pkCity->EditPower());
    return new CityPower(&const_cast<GameCore::Cache::City::Instance *>(m_pkCacheCity)->GetPower());
}

// Linux XP2 RVA 0x2c7a430
const ::Data::TypedVariantMap & City::GetProperties() const {
    return m_pkCity ? m_pkCity->GetDynamicProperties() : m_pkCacheCity->GetProperties();
}

// Linux XP2 RVA 0x2c7a470
void City::Push(lua_State * L) const {
    GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(
        L, const_cast<GameCore::Cache::City::Instance *>(m_pkCacheCity));
}

} // namespace GameCore::Exports
