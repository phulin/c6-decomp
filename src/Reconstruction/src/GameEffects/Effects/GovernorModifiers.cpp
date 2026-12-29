#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCanFaithPurchaseDistricts.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustGovernorIdentityPressure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustIgnoreIdentityPressure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPreventStructuralDamage.h"
#include "au/GameEffects/Effects/GovernorModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce4c0
bool AdjustCanFaithPurchaseDistricts::Apply(GameEffects::GovernorReference object) {
    if (m_bFaithPurchaseDistricts) object->ChangeFaithPurchaseDistricts(1);
    else object->ChangeFaithPurchaseDistricts(-1);
    return true;
}

// Linux XP2 RVA 0x23ce4f0
bool AdjustCanFaithPurchaseDistricts::Remove(GameEffects::GovernorReference object) {
    if (m_bFaithPurchaseDistricts) object->ChangeFaithPurchaseDistricts(-1);
    else object->ChangeFaithPurchaseDistricts(1);
    return true;
}

// Linux XP2 RVA 0x23d1b70
bool AdjustIgnoreIdentityPressure::Apply(GameEffects::GovernorReference object) {
    if (m_bIgnoreIdentityPressure) object->ChangeIgnoreIdentityPressure(1);
    else object->ChangeIgnoreIdentityPressure(-1);
    return true;
}

// Linux XP2 RVA 0x23d1ba0
bool AdjustIgnoreIdentityPressure::Remove(GameEffects::GovernorReference object) {
    if (m_bIgnoreIdentityPressure) object->ChangeIgnoreIdentityPressure(-1);
    else object->ChangeIgnoreIdentityPressure(1);
    return true;
}

// Linux XP2 RVA 0x23d6250
bool AdjustPreventStructuralDamage::Apply(GameEffects::GovernorReference object) {
    if (m_bPreventStructuralDamage) object->ChangePreventStructuralDamage(1);
    else object->ChangePreventStructuralDamage(-1);
    return true;
}

// Linux XP2 RVA 0x23d6280
bool AdjustPreventStructuralDamage::Remove(GameEffects::GovernorReference object) {
    if (m_bPreventStructuralDamage) object->ChangePreventStructuralDamage(-1);
    else object->ChangePreventStructuralDamage(1);
    return true;
}

// Linux XP2 RVA 0x23a5350
bool AdjustGovernorIdentityPressure::Apply(GameEffects::GovernorReference object) {
    if (m_OncePerCity) {
        if (m_DomesticCities) object->EditIdentityPressureDomesticOncePerCity(m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeignOncePerCity(m_Amount);
    } else {
        if (m_DomesticCities) object->EditIdentityPressureDomestic(m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeign(m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a53b0
bool AdjustGovernorIdentityPressure::Remove(GameEffects::GovernorReference object) {
    if (m_OncePerCity) {
        if (m_DomesticCities) object->EditIdentityPressureDomesticOncePerCity(-m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeignOncePerCity(-m_Amount);
    } else {
        if (m_DomesticCities) object->EditIdentityPressureDomestic(-m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeign(-m_Amount);
    }
    return true;
}

} // namespace GameEffects::Effects
