#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerSpyBonus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerSpyBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350050
const char * AdjustPlayerSpyBonus::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPY_BONUS"; }

// Linux XP2 RVA 0x2350060
void AdjustPlayerSpyBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2350070
bool AdjustPlayerSpyBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bOffense = args.GetBooleanValue("Offense", true);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerSpyBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>> autoregAdjustPlayerSpyBonus;
}
