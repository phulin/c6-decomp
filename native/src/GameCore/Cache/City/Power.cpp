#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Power.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c9d0
Power::Power(GameCore::Cache::City::Instance * parent)
    : m_pkParent(parent) {}

// Linux XP2 RVA 0x271d0d0
void Power::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kPower.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kPower.m_kValues;
}

// Linux XP2 RVA 0x277e970
bool Power::IsFullyPoweredByActiveProject() const {
    return m_kValues.m_kVariants.m_bFullyPoweredByActiveProject;
}

// Linux XP2 RVA 0x277e9d0
GameCore::Cache::City::Instance * Power::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x277ed50
bool Power::IsFullyPowered() const {
    return m_kValues.m_kVariants.m_bFullyPowered;
}

} // namespace GameCore::Cache::City
