#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/City/CManager.hpp"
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

// Linux XP2 RVA 0x2715850
bool Districts::HasDistrict(GameCore::DistrictTypes eDistrict, bool bMustBeComplete, bool bIncludeReplacements) const {
    eDistrict = GameCore::Types::GetIndex(eDistrict);
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const GameCore::Cache::District::Instance * pkDistrict = Find(*it);
        if (pkDistrict && pkDistrict->GetType() == eDistrict) {
            if (!bMustBeComplete || pkDistrict->IsComplete()) return true;
            if (bIncludeReplacements
                && GameCore::Rules::Districts::Get().AreSameOrReplacement(pkDistrict->GetType(), eDistrict)
                && pkDistrict->IsComplete()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x27159b0
int Districts::GetNumDistricts(bool bA, bool bB, bool bC, bool bD) const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        return pkCity->GetDistricts().GetNumDistricts(bA, bB, bC, bD, false);
    return 0;
}

// Linux XP2 RVA 0x2715ac0
const GameCore::Cache::District::Instance * Districts::GetDistrictAt(int iPlotIndex) const {
    const GameCore::PlotCoord kLocation = GameCore::Cache::Map::GetInstance().GetPlotXY(iPlotIndex);
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const GameCore::Cache::District::Instance * pkDistrict = Find(*it);
        if (pkDistrict && pkDistrict->GetLocation() == kLocation) return pkDistrict;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2715800
GameCore::Cache::District::Instance * Districts::Find(GameCore::IDType id) const {
    const GameCore::Cache::Player::Instance * pkPlayer = GameCore::Cache::Player::Manager::GetInstance().GetValidPlayer(m_pkParent->GetOwner());
    return pkPlayer ? pkPlayer->GetDistricts().Find(id) : nullptr;
}

// Linux XP2 RVA 0x2715940
const GameCore::Cache::District::Instance * Districts::GetDistrict(GameCore::DistrictTypes eDistrict) const {
    eDistrict = GameCore::Types::GetIndex(eDistrict);
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const GameCore::Cache::District::Instance * pkDistrict = Find(*it);
        if (pkDistrict && pkDistrict->GetType() == eDistrict) return pkDistrict;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2715a20
bool Districts::IsComplete(GameCore::DistrictTypes eDistrict, int iPlotIndex) const {
    eDistrict = GameCore::Types::GetIndex(eDistrict);
    if (iPlotIndex >= 0) {
        if (const GameCore::Cache::District::Instance * pkDistrict = GetDistrictAt(iPlotIndex)) return pkDistrict->IsComplete();
        return false;
    }
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const GameCore::Cache::District::Instance * pkDistrict = Find(*it);
        if (pkDistrict && pkDistrict->GetType() == eDistrict && pkDistrict->IsComplete()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2715b70
bool Districts::IsPillaged(GameCore::DistrictTypes eDistrict, int iPlotIndex) const {
    eDistrict = GameCore::Types::GetIndex(eDistrict);
    if (iPlotIndex >= 0) {
        if (const GameCore::Cache::District::Instance * pkDistrict = GetDistrictAt(iPlotIndex)) return pkDistrict->IsPillaged();
        return false;
    }
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const GameCore::Cache::District::Instance * pkDistrict = Find(*it);
        if (pkDistrict && pkDistrict->GetType() == eDistrict && pkDistrict->IsPillaged()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2715c10
bool Districts::IsContaminated(GameCore::DistrictTypes eDistrict) const {
    eDistrict = GameCore::Types::GetIndex(eDistrict);
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        return pkCity->GetDistricts().IsContaminated(eDistrict);
    return false;
}

} // namespace GameCore::Cache::City
