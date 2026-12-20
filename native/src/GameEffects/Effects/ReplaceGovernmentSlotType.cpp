#include "GameEffects/Effects/ReplaceGovernmentSlotType.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aeda0
const char * ReplaceGovernmentSlotType::GetTypeName() { return "EFFECT_REPLACE_PLAYER_GOVERNMENT_SLOT_TYPE"; }

// Linux XP2 RVA 0x23aedb0
void ReplaceGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("AddedGovernmentSlotType")
        .ArgumentType("database")
        .IsRequired();
    info.Argument("ReplacedGovernmentSlotType")
        .ArgumentType("database")
        .IsRequired();
}

} // namespace GameEffects::Effects
