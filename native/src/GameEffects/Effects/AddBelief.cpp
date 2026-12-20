#include "GameEffects/Effects/AddBelief.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23439d0
bool GameEffects::Effects::AddBelief::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23438c0
const char * AddBelief::GetTypeName() { return "EFFECT_ADD_BELIEF"; }

} // namespace GameEffects::Effects
