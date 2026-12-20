#include "GameEffects/Effects/AdjustMultiplyTreasury.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x234dd20
bool GameEffects::Effects::AdjustMultiplyTreasury::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dc20
const char * AdjustMultiplyTreasury::GetTypeName() { return "EFFECT_ADJUST_MULTIPLY_TREASURY"; }

// Linux XP2 RVA 0x234dc30
void AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
