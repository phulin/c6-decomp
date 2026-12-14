#include "GameEffects/Effects/AdjustDistrictProperty.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234aa20
const char* AdjustDistrictProperty::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PROPERTY"; }

// Linux XP2 RVA 0x234aa30
void AdjustDistrictProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2483eb0
AdjustDistrictProperty::AdjustDistrictProperty(Simulation::Modifiers::WorldBindings& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2431980
AdjustDistrictProperty::~AdjustDistrictProperty() = default;

// Linux XP2 RVA 0x234aa40
bool AdjustDistrictProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234ab30
bool AdjustDistrictProperty::Apply(Simulation::DistrictWork& district) {
    auto& value = district.EditDynamicProperties()[m_Key];
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) + m_Amount));
    return true;
}

// Linux XP2 RVA 0x234ab80
bool AdjustDistrictProperty::Remove(Simulation::DistrictWork& district) {
    auto& value = district.EditDynamicProperties()[m_Key];
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) - m_Amount));
    return true;
}

} // namespace GameEffects::Effects
