#include "GameEffects/Effects/AdjustInquisitionStartCharges.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23a55f0
bool GameEffects::Effects::AdjustInquisitionStartCharges::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5500
const char * AdjustInquisitionStartCharges::GetTypeName() { return "EFFECT_ADJUST_INQUISITION_START_CHARGES"; }

// Linux XP2 RVA 0x23a5510
void AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
