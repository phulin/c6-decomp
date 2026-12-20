#include "GameEffects/Effects/AddCultureBombTrigger.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2343bb0
bool GameEffects::Effects::AddCultureBombTrigger::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23439e0
const char * AddCultureBombTrigger::GetTypeName() { return "EFFECT_ADD_CULTURE_BOMB_TRIGGER"; }

// Linux XP2 RVA 0x23439f0
void AddCultureBombTrigger::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
