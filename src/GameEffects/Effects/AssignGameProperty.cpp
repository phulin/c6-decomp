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
AssignGameProperty::AssignGameProperty() = default;

// Linux XP2 RVA 0x2433a00
// Linux XP2 RVA 0x2433a30
AssignGameProperty::~AssignGameProperty() = default;

// Linux XP2 RVA 0x235d7a0
bool AssignGameProperty::Initialize(const EffectParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235d9b0
bool AssignGameProperty::Apply(GameReference game) {
    auto* session = Simulation::Modifiers::GameSession(game);
    if (!session) return false;
    auto& properties = session->EditDynamicProperties();
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235da80
bool AssignGameProperty::Remove(GameReference game) {
    auto* session = Simulation::Modifiers::GameSession(game);
    if (!session) return false;
    auto& properties = session->EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
