#include "GameEffects/Effects/AssignGameProperty.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235d780
const char * AssignGameProperty::GetTypeName() { return "EFFECT_ASSIGN_GAME_PROPERTY"; }

// Linux XP2 RVA 0x235d790
void AssignGameProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235d7a0
bool AssignGameProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

} // namespace GameEffects::Effects
