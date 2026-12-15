#include "FixedPointT.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Effects/AdjustUnitDisasterCharges.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7960
bool AdjustUnitDisasterCharges::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7a40
const char* AdjustUnitDisasterCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_DISASTER_CHARGES"; }

// Linux XP2 RVA 0x23d7a50
void AdjustUnitDisasterCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7a60
bool AdjustUnitDisasterCharges::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services) return false;
    if (unit->GetDisasterCharges() <= 0) return true;
    unit->ChangeDisasterCharges(m_Amount, services->unit_reports);
    return true;
}

// Linux XP2 RVA 0x23d7a90
bool AdjustUnitDisasterCharges::Remove(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services) return false;
    if (unit->GetDisasterCharges() <= 0) return true;
    auto* live = services->lifetime ? services->lifetime->EditUnit({GameCore::PlayerTypes(unit->owner), unit->id, GameCore::Player::ComponentID::UNIT}) : nullptr;
    if (live != unit) return false;
    unit->ChangeDisasterCharges(int(0u - m_Amount), services->unit_reports);
    if (unit->GetDisasterCharges() == 0) services->lifetime->Kill(unit, true, -1);
    return true;
}

// Linux XP2 RVA 0x24384f0
// Linux XP2 RVA 0x24384c0
AdjustUnitDisasterCharges::~AdjustUnitDisasterCharges() = default;

// Linux XP2 RVA 0x2611300
AdjustUnitDisasterCharges::AdjustUnitDisasterCharges() = default;

} // namespace GameEffects::Effects
