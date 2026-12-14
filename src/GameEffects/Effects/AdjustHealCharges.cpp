#include "GameEffects/Effects/AdjustHealCharges.hpp"

#include "FixedPointT.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d540
const char* AdjustHealCharges::GetTypeName() { return "EFFECT_ADJUST_HEAL_CHARGES"; }

// Linux XP2 RVA 0x234d550
void AdjustHealCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d560
bool AdjustHealCharges::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234d5e0
bool AdjustHealCharges::Apply(const Unit& subject) {
    auto* unit = data_.EditSubject(subject);
    if (!unit || !data_.unit_reports) return false;
    unit->religion.ChangeReligiousHealCharges(m_Amount, *data_.unit_reports);
    return true;
}

// Linux XP2 RVA 0x234d600
bool AdjustHealCharges::Remove(const Unit& subject) {
    auto* unit = data_.EditSubject(subject);
    if (!unit || !data_.unit_reports) return false;
    unit->religion.ChangeReligiousHealCharges(int(0u - m_Amount), *data_.unit_reports);
    return true;
}

// Linux XP2 RVA 0x2431e80
AdjustHealCharges::~AdjustHealCharges() = default;

// Linux XP2 RVA 0x248fb60
AdjustHealCharges::AdjustHealCharges(Simulation::Modifiers::AttachmentBindings& bindings) : GameEffects::Effects::UnitEffect(bindings) {}

} // namespace GameEffects::Effects
