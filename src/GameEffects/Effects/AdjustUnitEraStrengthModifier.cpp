#include "GameEffects/Effects/AdjustUnitEraStrengthModifier.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357110
const char* AdjustUnitEraStrengthModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_ERA_STRENGTH_MODIFIER"; }

// Linux XP2 RVA 0x2357120
void AdjustUnitEraStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24b6cd0
AdjustUnitEraStrengthModifier::AdjustUnitEraStrengthModifier(Simulation::Modifiers::AttachmentBindings& bindings)
    : GameEffects::Effects::UnitEffect(bindings) {}

// Linux XP2 RVA 0x2432e80
AdjustUnitEraStrengthModifier::~AdjustUnitEraStrengthModifier() = default;

// Linux XP2 RVA 0x2357130
bool AdjustUnitEraStrengthModifier::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23571b0
bool AdjustUnitEraStrengthModifier::Apply(const Unit& object) {
    auto* unit = data_.EditSubject(object);
    if (!unit) return false;
    if (unit->health.GetCombat(false) > 0)
        unit->ChangeEraStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23571e0
bool AdjustUnitEraStrengthModifier::Remove(const Unit& object) {
    auto* unit = data_.EditSubject(object);
    if (!unit) return false;
    if (unit->health.GetCombat(false) > 0)
        unit->ChangeEraStrengthModifier(static_cast<int>(0u - std::uint32_t(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2357210
bool AdjustUnitEraStrengthModifier::SupportsRemove() const {
    return true;
}

} // namespace GameEffects::Effects
