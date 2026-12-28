#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Exports/CityPower.hpp"
#include "GameCore/Exports/CityReligion.hpp"
#include "GameCore/Exports/CityGold.hpp"
#include "GameCore/Exports/CityCulture.hpp"
#include "GameCore/Exports/CityGrowth.hpp"
#include "GameCore/Exports/CityDistricts.hpp"
#include "GameCore/Exports/CityCitizens.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/City.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Exports/CityBuildings.hpp"
#include "GameCore/Exports/CityBuildQueue.hpp"
#include "GameCore/City/Reflection/Constants1.hpp"
#include "GameCore/City/Reflection/Variants1.hpp"
#include "GameCore/Interfaces/ICityBuildQueue1.hpp"
#include "GameCore/Interfaces/ICityBuildings1.hpp"
#include "GameCore/Interfaces/ICityCitizens1.hpp"
#include "GameCore/Interfaces/ICityCulture1.hpp"
#include "GameCore/Interfaces/ICityDistricts1.hpp"
#include "GameCore/Interfaces/ICityGold1.hpp"
#include "GameCore/Interfaces/ICityGrowth1.hpp"
#include "GameCore/Interfaces/ICityPower1.hpp"
#include "GameCore/Interfaces/ICityReligion1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Exports/City.cpp.h"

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

// Linux XP2 RVA 0x2c7a4c0
unsigned int City::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7a4d0
unsigned int City::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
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

namespace GameCore::Exports {
City::~City() = default;
}
