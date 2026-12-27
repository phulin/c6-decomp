#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBoostAllSpies.hpp"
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
#include "au/GameEffects/Effects/AdjustBoostAllSpies.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce190
const char * AdjustBoostAllSpies::GetTypeName() { return "EFFECT_ADJUST_UNIT_BOOST_ALL_SPIES"; }

// Linux XP2 RVA 0x23ce1a0
void AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce1b0
bool AdjustBoostAllSpies::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_bDefense = args.GetBooleanValue("Defense", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBoostAllSpies.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>> autoregAdjustBoostAllSpies;
}
