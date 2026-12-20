#include "GameEffects/Effects/AdjustPlayerFreeGreatPersonPoints.hpp"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e770
const char * AdjustPlayerFreeGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x234e780
void AdjustPlayerFreeGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Adjust the number of free great person points.");
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects
