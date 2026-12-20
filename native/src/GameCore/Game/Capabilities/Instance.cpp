#include "GameCore/Game/Capabilities/Instance.hpp"
#include "GameCore/Game/Capabilities/InstanceComparator.hpp"
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x2965ac0
Instance::Instance(uint hType) : m_hType(hType), m_pkPlayerAllowances(nullptr) {}

// Linux XP2 RVA 0x2965af0
uint Instance::GetType() const {
    return m_hType;
}

// Linux XP2 RVA 0x2965b00
void Instance::SetAllowances(const PlayerAllowances* allowances) {
    m_pkPlayerAllowances = allowances;
}

// Linux XP2 RVA 0x2965b70
AllowanceTypes Instance::GetAllowance(PlayerTypes player) const {
    return m_pkPlayerAllowances ? m_pkPlayerAllowances->Get(player) : AllowanceTypes::Full;
}

// Linux XP2 RVA 0x2966370
bool Instance::operator<(const Instance& rhs) const {
    return m_hType < rhs.m_hType;
}

// Linux XP2 RVA 0x29669b0
bool InstanceComparator::operator()(const Instance& a, const uint& b) const {
    return a.m_hType < b;
}

// Linux XP2 RVA 0x29669c0
bool InstanceComparator::operator()(const Instance& a, const Instance& b) const {
    return a.m_hType < b.m_hType;
}

} // namespace GameCore::Game::Capabilities
