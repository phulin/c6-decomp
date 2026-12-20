#include "GameEffects/Effects/AdjustGreatPersonGuarantee.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x234d090
bool GameEffects::Effects::AdjustGreatPersonGuarantee::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cf70
const char * AdjustGreatPersonGuarantee::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_GUARANTEE"; }

// Linux XP2 RVA 0x234cf80
void AdjustGreatPersonGuarantee::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
