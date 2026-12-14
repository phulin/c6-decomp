#include "FixedPointT.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Effects/AdjustUnitDisasterCharges.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7960
bool AdjustUnitDisasterCharges::Initialize(const Simulation::Modifiers::Definition& definition) {
    m_Owner = context;
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7a40
const char* AdjustUnitDisasterCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_DISASTER_CHARGES"; }

// Linux XP2 RVA 0x23d7a50
void AdjustUnitDisasterCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7a60
bool AdjustUnitDisasterCharges::Apply(const Unit& subject) {
    if (subject.GetDisasterCharges() <= 0) return true;
    auto* unit = data_.EditSubject(subject);
    if (unit != &subject) return false;
    unit->ChangeDisasterCharges(m_Amount, data_.unit_reports);
    return true;
}

// Linux XP2 RVA 0x23d7a90
bool AdjustUnitDisasterCharges::Remove(const Unit& subject) {
    if (subject.GetDisasterCharges() <= 0) return true;
    auto* unit = data_.lifetime ? data_.lifetime->EditUnit({std::int16_t(subject.owner), 1, subject.id}) : nullptr;
    if (unit != &subject) return false;
    unit->ChangeDisasterCharges(int(0u - m_Amount), data_.unit_reports);
    if (unit->GetDisasterCharges() == 0) data_.lifetime->Kill(unit, true, -1);
    return true;
}

// Linux XP2 RVA 0x24384f0
// Linux XP2 RVA 0x24384c0
AdjustUnitDisasterCharges::~AdjustUnitDisasterCharges() = default;

// Linux XP2 RVA 0x2611300
AdjustUnitDisasterCharges::AdjustUnitDisasterCharges(Simulation::Modifiers::AttachmentBindings& bindings) : GameEffects::Effects::UnitEffect(bindings) {}

} // namespace GameEffects::Effects
