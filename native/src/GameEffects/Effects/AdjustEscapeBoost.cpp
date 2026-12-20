#include "GameEffects/Effects/AdjustEscapeBoost.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b5c0
const char * AdjustEscapeBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCAPE_BOOST"; }

// Linux XP2 RVA 0x234b5d0
void AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
