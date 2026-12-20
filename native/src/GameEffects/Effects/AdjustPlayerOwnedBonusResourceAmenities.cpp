#include "GameEffects/Effects/AdjustPlayerOwnedBonusResourceAmenities.hpp"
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

// Linux XP2 RVA 0x234f7e0
const char * AdjustPlayerOwnedBonusResourceAmenities::GetTypeName() { return "EFFECT_ADJUST_OWNED_BONUS_RESOURCE_EXTRA_AMENITIES"; }

// Linux XP2 RVA 0x234f7f0
void AdjustPlayerOwnedBonusResourceAmenities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
