#include "GameEffects/Effects/AdjustUnitIgnoreRivers.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitIgnoreRivers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358a40
const char * AdjustUnitIgnoreRivers::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_RIVERS"; }

// Linux XP2 RVA 0x2358a50
void AdjustUnitIgnoreRivers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358a60
bool AdjustUnitIgnoreRivers::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitIgnoreRivers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>> autoregAdjustUnitIgnoreRivers;
}
