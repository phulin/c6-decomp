#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/Cache/City/Districts.cpp.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2715630
Districts::Districts(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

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

namespace GameCore::Cache::City {
Districts::~Districts() = default;
}

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2715720
void Districts::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    unsigned int * result;
    unsigned int * result2;
    if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::District::EventStream::Command>(2)) {
        if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::District::EventStream::Command>(1)) {
            if (kEventEntry.m_eCommand == static_cast<GameCore::Cache::District::EventStream::Command>(0)) {
                auto* begin2 = m_kDistricts.begin();
                auto* end2 = m_kDistricts.end();
                if (begin2 != end2) {
                    unsigned int * it2 = begin2;
                    do {
                        if (*it2 == kEventEntry.m_kConstants.m_id) break;
                        ++it2;
                    } while (end2 != it2);
                    result = it2;
                } else {
                    result = begin2;
                }
                if (result == m_kDistricts.end()) {
                    m_kDistricts.push_back(kEventEntry.m_kConstants.m_id);
                    return;
                }
                return;
            }
            return;
        }
        unsigned int * it3 = m_kDistricts.begin();
        while (it3 != m_kDistricts.end()) {
            if (*it3 == kEventEntry.m_kConstants.m_id) {
                m_kDistricts.erase(it3);
                return;
            }
            ++it3;
        }
        return;
    }
    auto* begin3 = m_kDistricts.begin();
    auto* end3 = m_kDistricts.end();
    if (begin3 != end3) {
        unsigned int * it4 = begin3;
        do {
            if (*it4 == kEventEntry.m_kConstants.m_id) break;
            ++it4;
        } while (end3 != it4);
        result2 = it4;
    } else {
        result2 = begin3;
    }
    if (result2 == m_kDistricts.end()) m_kDistricts.push_back(kEventEntry.m_kConstants.m_id);
}

} // namespace GameCore::Cache::City
