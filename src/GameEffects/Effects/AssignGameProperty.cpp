#include "GameEffects/Effects/AssignGameProperty.hpp"

#include "c6/modifiers/property_effects.hpp"
#include "c6/found_city/found_city.hpp"
#include "c6/components/archaeology.hpp"
#include "c6/modifiers/events/object_interfaces.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235d780
const char* AssignGameProperty::GetTypeName() { return "EFFECT_ASSIGN_GAME_PROPERTY"; }

// Linux XP2 RVA 0x235d790
void AssignGameProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24cfc50
AssignGameProperty::AssignGameProperty(c6::modifiers::WorldBindings& bindings) : GameEffect(bindings) {}

// Linux XP2 RVA 0x2433a00
// Linux XP2 RVA 0x2433a30
AssignGameProperty::~AssignGameProperty() = default;

// Linux XP2 RVA 0x235d7a0
bool AssignGameProperty::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor arguments(definition, context);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = c6::initialization::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// The base Game adapter resolves the archaeology component. The property
// effect can also run on games with no archaeology component installed.
bool AssignGameProperty::Apply(const c6::modifiers::Object& subject) {
    auto* owner = dynamic_cast<c6::modifiers::events::GameInterface*>(subject.get());
    auto* game = owner ? owner->EditGame() : nullptr;
    return game && Apply(*game);
}

bool AssignGameProperty::Remove(const c6::modifiers::Object& subject) {
    auto* owner = dynamic_cast<c6::modifiers::events::GameInterface*>(subject.get());
    auto* game = owner ? owner->EditGame() : nullptr;
    return game && Remove(*game);
}

bool AssignGameProperty::Apply(Game& game) { return Apply(game.harvest.build.game.grants.game); }
bool AssignGameProperty::Remove(Game& game) { return Remove(game.harvest.build.game.grants.game); }

// Linux XP2 RVA 0x235d9b0
bool AssignGameProperty::Apply(c6::initialization::Initializer& object) {
    auto& properties = object.EditDynamicProperties();
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235da80
bool AssignGameProperty::Remove(c6::initialization::Initializer& object) {
    auto& properties = object.EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
