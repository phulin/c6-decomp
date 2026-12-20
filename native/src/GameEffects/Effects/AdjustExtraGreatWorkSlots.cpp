#include "GameEffects/Effects/AdjustExtraGreatWorkSlots.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x234b880
bool GameEffects::Effects::AdjustExtraGreatWorkSlots::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b6c0
const char * AdjustExtraGreatWorkSlots::GetTypeName() { return "EFFECT_ADJUST_EXTRA_GREAT_WORK_SLOTS"; }

// Linux XP2 RVA 0x234b6d0
void AdjustExtraGreatWorkSlots::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b870
bool AdjustExtraGreatWorkSlots::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects
