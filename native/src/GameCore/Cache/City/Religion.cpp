#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Religion.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271f670
Religion::Religion(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x271f8e0
void Religion::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kReligion.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kReligion.m_kValues;
}

// Linux XP2 RVA 0x271f900
GameCore::Cache::City::Instance * Religion::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x271f910
GameCore::ReligionTypes Religion::GetMajorityReligion() const {
    return m_kValues.m_kVariants.m_eMajorityReligion;
}

// Linux XP2 RVA 0x271f920
GameCore::BeliefTypes Religion::GetActivePantheon() const {
    return m_kValues.m_kVariants.m_eActivePantheon;
}

// Linux XP2 RVA 0x271fa50
GameCore::ReligionTypes Religion::GetNextReligion() const {
    return m_kValues.m_kVariants.m_eNextReligion;
}

// Linux XP2 RVA 0x271fa60
int Religion::GetTurnsToNextReligion() const {
    return m_kValues.m_kVariants.m_iTurnsToNextReligion;
}

} // namespace GameCore::Cache::City
