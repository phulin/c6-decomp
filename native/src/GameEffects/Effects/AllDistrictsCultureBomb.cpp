#include "GameEffects/Effects/AllDistrictsCultureBomb.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8ac0
const char * AllDistrictsCultureBomb::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_CULTURE_BOMB"; }

// Linux XP2 RVA 0x23d8ad0
void AllDistrictsCultureBomb::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8ae0
bool AllDistrictsCultureBomb::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

} // namespace GameEffects::Effects
