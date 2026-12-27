#include "GameEffects/Effects/AdjustUnitAdvancedCoastalRaid.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitAdvancedCoastalRaid.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d75f0
const char * AdjustUnitAdvancedCoastalRaid::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_COASTAL_RAID"; }

// Linux XP2 RVA 0x23d7600
void AdjustUnitAdvancedCoastalRaid::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7610
bool AdjustUnitAdvancedCoastalRaid::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_UseAdvancedCoastalRaid = args.GetBooleanValue("UseAdvancedCoastalRaid", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitAdvancedCoastalRaid.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>> autoregAdjustUnitAdvancedCoastalRaid;
}
