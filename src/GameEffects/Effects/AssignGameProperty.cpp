#include "GameEffects/Effects/AssignGameProperty.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameEffects/Effects/Property.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameEffects/ObjectInterfaces.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235d780
const char* AssignGameProperty::GetTypeName() { return "EFFECT_ASSIGN_GAME_PROPERTY"; }

// Linux XP2 RVA 0x235d790
void AssignGameProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24cfc50
AssignGameProperty::AssignGameProperty(Simulation::Modifiers::WorldBindings& bindings) : GameEffects::Effects::GameEffect(bindings) {}

// Linux XP2 RVA 0x2433a00
// Linux XP2 RVA 0x2433a30
AssignGameProperty::~AssignGameProperty() = default;

// Linux XP2 RVA 0x235d7a0
bool AssignGameProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// The base Game adapter resolves the archaeology component. The property
// effect can also run on games with no archaeology component installed.
bool AssignGameProperty::Apply(const Simulation::Modifiers::Object& subject) {
    auto* owner = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(
        subject ? subject->QueryInterface<IGameInterface>() : nullptr);
    auto* game = owner ? owner->GetInitializer() : nullptr;
    return game && Apply(*game);
}

bool AssignGameProperty::Remove(const Simulation::Modifiers::Object& subject) {
    auto* owner = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(
        subject ? subject->QueryInterface<IGameInterface>() : nullptr);
    auto* game = owner ? owner->GetInitializer() : nullptr;
    return game && Remove(*game);
}

bool AssignGameProperty::Apply(Game& game) { return Apply(game.harvest.build.game.grants.game); }
bool AssignGameProperty::Remove(Game& game) { return Remove(game.harvest.build.game.grants.game); }

// Linux XP2 RVA 0x235d9b0
bool AssignGameProperty::Apply(Simulation::Initialization::Initializer& object) {
    auto& properties = object.EditDynamicProperties();
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235da80
bool AssignGameProperty::Remove(Simulation::Initialization::Initializer& object) {
    auto& properties = object.EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
