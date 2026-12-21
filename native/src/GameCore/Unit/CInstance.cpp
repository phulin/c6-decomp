#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c12b50
bool CInstance::Initialize(UnitTypes eUnitType) {
    const bool result = IInstance::Initialize(eUnitType);
    m_bEmbarked.edit() = false;
    m_bDelayedDeath.edit() = false;
    m_bImmobile.edit() = false;
    m_eAutomation.edit() = UnitAutomateTypes::NO_AUTOMATE;
    m_eActivity.edit() = UnitActivityTypes::ACTIVITY_AWAKE;
    InitializeDomain();
    return result;
}

// Linux XP2 RVA 0x2c12bc0
void CInstance::InitializeDomain() {
    auto domain = DomainTypes::NO_DOMAIN;
    if (const auto* definition = GetDefinition()) {
        switch (static_cast<DomainTypes>(definition->GetDomainHash())) {
        case DomainTypes::HASH_DOMAIN_SEA: domain = DomainTypes::DOMAIN_SEA; break;
        case DomainTypes::HASH_DOMAIN_AIR: domain = DomainTypes::DOMAIN_AIR; break;
        case DomainTypes::HASH_DOMAIN_LAND: domain = DomainTypes::DOMAIN_LAND; break;
        case DomainTypes::HASH_DOMAIN_IMMOBILE: domain = DomainTypes::DOMAIN_IMMOBILE; break;
        case DomainTypes::HASH_DOMAIN_HOVER: domain = DomainTypes::DOMAIN_HOVER; break;
        default: break;
        }
    }
    m_eDomain.edit() = domain;
}

// Linux XP2 RVA 0x2c12ca0
bool CInstance::IsEmbarked() const {
    return GetActivityType() != UnitActivityTypes::ACTIVITY_INTERCEPT && m_bEmbarked.get();
}

// Linux XP2 RVA 0x2c12ad0
// Linux XP2 RVA 0x2c12b40
CInstance::~CInstance() = default;

} // namespace GameCore::Unit

// Linux XP2 RVA 0x1fe4f10
GameCore::DomainTypes GameCore::Unit::CInstance::GetDomain() const { return m_eDomain.get(); }

// Linux XP2 RVA 0x265b300
GameCore::UnitActivityTypes GameCore::Unit::CInstance::GetActivityType() const { return m_eActivity.get(); }

// Linux XP2 RVA 0x2c2c4b0
GameCore::UnitAutomateTypes GameCore::Unit::CInstance::GetAutomateType() const { return m_eAutomation.get(); }

// Linux XP2 RVA 0x2004610
bool GameCore::Unit::CInstance::IsDelayedDeath() const { return m_bDelayedDeath.get(); }
