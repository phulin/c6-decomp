#include "GameEffects/Effects/AdjustUnitProperty.hpp"

#include "GameCore/City/Founding.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a930
const char* AdjustUnitProperty::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROPERTY"; }

// Linux XP2 RVA 0x235a940
void AdjustUnitProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24c64b0
AdjustUnitProperty::AdjustUnitProperty(Simulation::Modifiers::AttachmentBindings& bindings)
    : GameEffects::Effects::UnitEffect(bindings) {}

// Linux XP2 RVA 0x2433590
AdjustUnitProperty::~AdjustUnitProperty() = default;

// Linux XP2 RVA 0x235a950
bool AdjustUnitProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235aa40
bool AdjustUnitProperty::Apply(const Unit& object) {
    auto* live = data_.EditSubject(object);
    if (!live) return false;
    auto& value = live->EditDynamicProperties()[m_Key];
    const int delta = m_Amount;
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) + delta));
    return true;
}

// Linux XP2 RVA 0x235aa90
bool AdjustUnitProperty::Remove(const Unit& object) {
    auto* live = data_.EditSubject(object);
    if (!live) return false;
    auto& value = live->EditDynamicProperties()[m_Key];
    const int delta = static_cast<int>(0u - std::uint32_t(m_Amount));
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) + delta));
    return true;
}

} // namespace GameEffects::Effects
