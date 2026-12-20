#include "GameEffects/Effects/AdjustPlayerYieldChangePerUsedInfluenceToken.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352970
const char * AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x2352980
void AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
