#include "GameEffects/Effects/AlliancePlayerFaithIncomeFromAllyReligion.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aaa80
const char * AlliancePlayerFaithIncomeFromAllyReligion::GetTypeName() { return "EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION"; }

// Linux XP2 RVA 0x23aaa90
void AlliancePlayerFaithIncomeFromAllyReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
