#include "Types/Vector.inl"
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2715630
Districts::Districts(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27156d0
void Districts::Uninitialize() {
    m_kDistricts.clear();
}

// Linux XP2 RVA 0x27157e0
void Districts::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kDistricts.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kDistricts.m_kValues;
}

// Linux XP2 RVA 0x2715c60
int Districts::GetNumZonedDistrictsRequiringPopulation() const {
    return m_kValues.m_kVariants.m_iNumZonedDistrictsRequiringPopulation;
}

// Linux XP2 RVA 0x2715c70
int Districts::GetNumAllowedDistrictsRequiringPopulation() const {
    return m_kValues.m_kVariants.m_iNumAllowedDistrictsRequiringPopulation;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2715640
Districts::~Districts() = default;

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2715650
void Districts::Initialize(const GameCore::City::Districts * pkCityDistricts, bool bInitailizeChildObjects) {
    m_kDistricts = pkCityDistricts->GetList();
    Fill(pkCityDistricts, m_kValues);
}

// Linux XP2 RVA 0x27156e0
void Districts::Update(const GameCore::City::Districts * pkCityDistricts, bool bUpdateChildObjects, bool bSyncCheck) {
    m_kDistricts = pkCityDistricts->GetList();
    Fill(pkCityDistricts, m_kValues);
}

// Linux XP2 RVA 0x277a700
const GameCore::Cache::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}

// Linux XP2 RVA 0x2715c80
void Districts::Check(const GameCore::City::Districts * pkCityDistricts, const GameCore::Cache::City::Districts::Values & kValues) {
    Values scratch;
    Fill(pkCityDistricts, scratch);
}

// Linux XP2 RVA 0x2715690
void Districts::Fill(const GameCore::City::Districts * pkCityDistricts, GameCore::Cache::City::Districts::Values & kValues) {
    auto& v = kValues.m_kVariants;
    v.m_iNumZonedDistrictsRequiringPopulation = pkCityDistricts->GetNumDistricts(true, false, true, false, false);
    v.m_iNumAllowedDistrictsRequiringPopulation = pkCityDistricts->GetNumAllowedDistricts();
}

} // namespace GameCore::Cache::City
