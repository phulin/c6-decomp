#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerSuzerainBonusDisabled.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerSuzerainBonusDisabled.cpp.h"

// Linux XP2 RVA 0x23d5180
bool GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5110
const char * AdjustPlayerSuzerainBonusDisabled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_BONUS_DISABLED"; }

// Linux XP2 RVA 0x23d5120
void AdjustPlayerSuzerainBonusDisabled::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d5130
bool AdjustPlayerSuzerainBonusDisabled::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x23d5140
bool AdjustPlayerSuzerainBonusDisabled::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeSuzerainUniqueBonusDisabledCount(1);
    return true;
}

// Linux XP2 RVA 0x23d5160
bool AdjustPlayerSuzerainBonusDisabled::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeSuzerainUniqueBonusDisabledCount(-1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerSuzerainBonusDisabled.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>> autoregAdjustPlayerSuzerainBonusDisabled;
}
