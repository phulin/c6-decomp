#include "GameEffects/Effects/AdjustInfluencePointsPerTurn.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234db00
const char * AdjustInfluencePointsPerTurn::GetTypeName() { return "EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x234db10
void AdjustInfluencePointsPerTurn::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
