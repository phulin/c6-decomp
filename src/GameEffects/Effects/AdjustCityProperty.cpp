#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23476b0
const char* AdjustCityProperty::GetTypeName() { return "EFFECT_ADJUST_CITY_PROPERTY"; }

// Linux XP2 RVA 0x23476c0
void AdjustCityProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2477300
AdjustCityProperty::AdjustCityProperty(Simulation::Modifiers::WorldBindings& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2431420
AdjustCityProperty::~AdjustCityProperty() = default;

// Linux XP2 RVA 0x23476d0
bool AdjustCityProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x23477c0
bool AdjustCityProperty::Apply(GameCore::City::Instance& city) {
    auto& value = city.EditDynamicProperties()[m_Key];
    const int delta = m_Amount;
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) + delta));
    data_.terrain.world.build.game.grants.game.GetSignals().city_property_changed.Emit(&city, m_Key, delta);
    return true;
}

// Linux XP2 RVA 0x2347830
bool AdjustCityProperty::Remove(GameCore::City::Instance& city) {
    auto& value = city.EditDynamicProperties()[m_Key];
    const int delta = static_cast<int>(0u - std::uint32_t(m_Amount));
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) + delta));
    data_.terrain.world.build.game.grants.game.GetSignals().city_property_changed.Emit(&city, m_Key, delta);
    return true;
}

} // namespace GameEffects::Effects
