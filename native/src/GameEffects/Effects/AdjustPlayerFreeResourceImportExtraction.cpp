#include "GameEffects/Effects/AdjustPlayerFreeResourceImportExtraction.hpp"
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

// Linux XP2 RVA 0x23d3a30
const char * AdjustPlayerFreeResourceImportExtraction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_RESOURCE_IMPORT_EXTRACTION"; }

// Linux XP2 RVA 0x23d3a40
void AdjustPlayerFreeResourceImportExtraction::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
