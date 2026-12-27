#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerGoldInterestPercent.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerGoldInterestPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ea80
const char * AdjustPlayerGoldInterestPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOLD_INTEREST_PERCENT"; }

// Linux XP2 RVA 0x234ea90
void AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234eaa0
bool AdjustPlayerGoldInterestPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = args.GetNumericValue("Percent", 0);
    return true;
}

// Linux XP2 RVA 0x234eb30
bool AdjustPlayerGoldInterestPercent::Apply(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeGoldInterestPercent(m_Percent);
    return true;
}

// Linux XP2 RVA 0x234eb70
bool AdjustPlayerGoldInterestPercent::Remove(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeGoldInterestPercent(m_Percent * GameCore::FixedPoint(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerGoldInterestPercent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>> autoregAdjustPlayerGoldInterestPercent;
}
