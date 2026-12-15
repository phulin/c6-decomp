#include "GameEffects/Effects/AdjustHealCharges.hpp"

#include "FixedPointT.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d540
const char* AdjustHealCharges::GetTypeName() { return "EFFECT_ADJUST_HEAL_CHARGES"; }

// Linux XP2 RVA 0x234d550
void AdjustHealCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d560
bool AdjustHealCharges::Initialize(const EffectParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234d5e0
bool AdjustHealCharges::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services) return false;
    if (!services->unit_reports) return false;
    unit->religion.ChangeReligiousHealCharges(m_Amount, *services->unit_reports);
    return true;
}

// Linux XP2 RVA 0x234d600
bool AdjustHealCharges::Remove(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services) return false;
    if (!services->unit_reports) return false;
    unit->religion.ChangeReligiousHealCharges(int(0u - m_Amount), *services->unit_reports);
    return true;
}

// Linux XP2 RVA 0x2431e80
AdjustHealCharges::~AdjustHealCharges() = default;

// Linux XP2 RVA 0x248fb60
AdjustHealCharges::AdjustHealCharges() = default;

} // namespace GameEffects::Effects
