#include "GameEffects/Effects/AdjustPlayerFreeResourceImport.hpp"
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

// Linux XP2 RVA 0x234e880
const char * AdjustPlayerFreeResourceImport::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_RESOURCE_IMPORT"; }

// Linux XP2 RVA 0x234e890
void AdjustPlayerFreeResourceImport::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
