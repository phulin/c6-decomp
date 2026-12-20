#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/Effects/AdjustCanFaithPurchaseDistricts.hpp"
#include "GameEffects/Effects/AdjustGovernorIdentityPressure.hpp"
#include "GameEffects/Effects/AdjustIgnoreIdentityPressure.hpp"
#include "GameEffects/Effects/AdjustPreventStructuralDamage.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce4c0
bool AdjustCanFaithPurchaseDistricts::Apply(GameEffects::GovernorReference object) {
    object->ChangeFaithPurchaseDistricts(m_bFaithPurchaseDistricts ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23ce4f0
bool AdjustCanFaithPurchaseDistricts::Remove(GameEffects::GovernorReference object) {
    object->ChangeFaithPurchaseDistricts(m_bFaithPurchaseDistricts ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d1b70
bool AdjustIgnoreIdentityPressure::Apply(GameEffects::GovernorReference object) {
    object->ChangeIgnoreIdentityPressure(m_bIgnoreIdentityPressure ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d1ba0
bool AdjustIgnoreIdentityPressure::Remove(GameEffects::GovernorReference object) {
    object->ChangeIgnoreIdentityPressure(m_bIgnoreIdentityPressure ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d6250
bool AdjustPreventStructuralDamage::Apply(GameEffects::GovernorReference object) {
    object->ChangePreventStructuralDamage(m_bPreventStructuralDamage ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d6280
bool AdjustPreventStructuralDamage::Remove(GameEffects::GovernorReference object) {
    object->ChangePreventStructuralDamage(m_bPreventStructuralDamage ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23a5350
bool AdjustGovernorIdentityPressure::Apply(GameEffects::GovernorReference object) {
    if (m_DomesticCities) {
        if (m_OncePerCity) object->EditIdentityPressureDomesticOncePerCity(m_Amount);
        else object->EditIdentityPressureDomestic(m_Amount);
    } else if (m_ForeignCities) {
        if (m_OncePerCity) object->EditIdentityPressureForeignOncePerCity(m_Amount);
        else object->EditIdentityPressureForeign(m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a53b0
bool AdjustGovernorIdentityPressure::Remove(GameEffects::GovernorReference object) {
    if (m_DomesticCities) {
        if (m_OncePerCity) object->EditIdentityPressureDomesticOncePerCity(-m_Amount);
        else object->EditIdentityPressureDomestic(-m_Amount);
    } else if (m_ForeignCities) {
        if (m_OncePerCity) object->EditIdentityPressureForeignOncePerCity(-m_Amount);
        else object->EditIdentityPressureForeign(-m_Amount);
    }
    return true;
}

} // namespace GameEffects::Effects
