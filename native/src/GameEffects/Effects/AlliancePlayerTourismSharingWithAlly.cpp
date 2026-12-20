#include "GameEffects/Effects/AlliancePlayerTourismSharingWithAlly.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa910
const char * AlliancePlayerTourismSharingWithAlly::GetTypeName() { return "EFFECT_ALLIANCE_TOURISM_SHARING"; }

// Linux XP2 RVA 0x23aa920
void AlliancePlayerTourismSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
