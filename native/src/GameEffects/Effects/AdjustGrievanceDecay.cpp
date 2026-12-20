#include "GameEffects/Effects/AdjustGrievanceDecay.hpp"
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

// Linux XP2 RVA 0x23d15d0
bool GameEffects::Effects::AdjustGrievanceDecay::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d14d0
const char * AdjustGrievanceDecay::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GRIEVANCE_DECAY"; }

// Linux XP2 RVA 0x23d14e0
void AdjustGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects
