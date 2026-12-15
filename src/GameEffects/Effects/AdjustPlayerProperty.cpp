#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234fa80
const char* AdjustPlayerProperty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PROPERTY"; }

// Linux XP2 RVA 0x234fa90
void AdjustPlayerProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x249ade0
AdjustPlayerProperty::AdjustPlayerProperty(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x24322d0
AdjustPlayerProperty::~AdjustPlayerProperty() = default;

// Linux XP2 RVA 0x234faa0
bool AdjustPlayerProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234fb90
bool AdjustPlayerProperty::Apply(const Player& object) {
    auto* live = data_.EditSubject(object);
    if (!live) return false;
    auto& value = live->EditDynamicProperties()[m_Key];
    const int delta = m_Amount;
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) + delta));
    data_.terrain.world.build.game.grants.game.GetSignals().player_property_changed.Emit(&object, m_Key, delta);
    return true;
}

// Linux XP2 RVA 0x234fc00
bool AdjustPlayerProperty::Remove(const Player& object) {
    auto* live = data_.EditSubject(object);
    if (!live) return false;
    auto& value = live->EditDynamicProperties()[m_Key];
    const int delta = static_cast<int>(0u - std::uint32_t(m_Amount));
    value.Set(static_cast<int>(std::uint32_t(value.AsInt()) + delta));
    data_.terrain.world.build.game.grants.game.GetSignals().player_property_changed.Emit(&object, m_Key, delta);
    return true;
}

} // namespace GameEffects::Effects
