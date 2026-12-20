#include "GameEffects/Effects/TooltippedTrackedValue.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371890
void TooltippedTrackedValue::UpdateTrackedValue(TrackedValue & value, GameCore::FixedPoint change) {
    if (change == GameCore::FixedPoint(0)) return;
    auto total = value.DeleteSteps(m_StringHash, false);
    total += change;
    value.AddStep(total, m_StringHash, m_Priority, m_String.c_str(), total.AsFloat());
}

// Linux XP2 RVA 0x2371940
GameCore::FixedPoint TooltippedTrackedValue::GetChangeAmount() {
    if (!m_Divisor) m_Divisor = 1;
    return GameCore::FixedPoint(m_Amount / m_Divisor);
}

} // namespace GameEffects::Effects
