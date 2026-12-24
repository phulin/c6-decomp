#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c128b0
CInstance::CInstance()
    : IInstance(),
      m_eAutomation(AutoVariableString("m_eAutomation"), m_syncArchive),
      m_eActivity(AutoVariableString("m_eActivity"), m_syncArchive),
      m_eDomain(AutoVariableString("m_eDomain"), m_syncArchive),
      m_bEmbarked(AutoVariableString("m_bEmbarked"), m_syncArchive),
      m_bImmobile(AutoVariableString("m_bImmobile"), m_syncArchive),
      m_bDelayedDeath(AutoVariableString("m_bDelayedDeath"), m_syncArchive) {}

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
    const auto* const kUnitDefinition = GetDefinition();
    if (kUnitDefinition) {
        uint uiHash = kUnitDefinition->GetDomainHash();
        switch (uiHash) {
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_LAND): m_eDomain.edit() = DomainTypes::DOMAIN_LAND; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_SEA): m_eDomain.edit() = DomainTypes::DOMAIN_SEA; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_AIR): m_eDomain.edit() = DomainTypes::DOMAIN_AIR; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_IMMOBILE): m_eDomain.edit() = DomainTypes::DOMAIN_IMMOBILE; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_HOVER): m_eDomain.edit() = DomainTypes::DOMAIN_HOVER; break;
        default: m_eDomain.edit() = DomainTypes::NO_DOMAIN; break;
        }
    } else {
        m_eDomain.edit() = DomainTypes::NO_DOMAIN;
    }
}

// Linux XP2 RVA 0x2c12c50
bool CInstance::IsImmobile() const {
    return GetDomain() == DomainTypes::DOMAIN_IMMOBILE || m_bImmobile.get();
}

// Linux XP2 RVA 0x2c12c70
FormationClassTypes CInstance::GetFormationClass() const {
    const auto definition = GetDefinition();
    if (!definition) return FormationClassTypes::NO_FORMATION_CLASS;
    return Definition::Utility::NameToFormationClassType(
        static_cast<int>(definition->GetFormationClassHash()));
}

// Linux XP2 RVA 0x2c12cc0
bool CInstance::IsWaiting() const {
    switch (GetActivityType()) {
    case UnitActivityTypes::ACTIVITY_SLEEP:
    case UnitActivityTypes::ACTIVITY_HOLD:
    case UnitActivityTypes::ACTIVITY_INTERCEPT:
    case static_cast<UnitActivityTypes>(0xb29e7722u): // ACTIVITY_HEAL
    case static_cast<UnitActivityTypes>(0xd0aed661u): // ACTIVITY_SENTRY
        return true;
    default:
        return false;
    }
}

// Linux XP2 RVA 0x2c12d00
void CInstance::InitializePostLoad() {
    IInstance::InitializePostLoad();
    InitializeDomain();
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

namespace GameCore::Unit {

// Linux XP2 RVA 0x294aee0
bool CInstance::IsAutomated() const {
    return m_eAutomation != UnitAutomateTypes::NO_AUTOMATE;
}

} // namespace GameCore::Unit
