#include "GameEffects/Effects/GrantPlayerFreeResourceExtracted.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dcef0
const char * GrantPlayerFreeResourceExtracted::GetTypeName() { return "EFFECT_GRANT_PLAYER_FREE_RESOURCE_EXTRACTED"; }

// Linux XP2 RVA 0x23dcf00
void GrantPlayerFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
