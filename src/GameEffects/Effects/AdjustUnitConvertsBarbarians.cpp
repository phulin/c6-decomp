#include "GameEffects/Effects/AdjustUnitConvertsBarbarians.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitConvertsBarbarians.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23568b0
const char * AdjustUnitConvertsBarbarians::GetTypeName() { return "EFFECT_ADJUST_UNIT_CONVERTS_BARBARIANS"; }

// Linux XP2 RVA 0x23568c0
void AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23568d0
bool AdjustUnitConvertsBarbarians::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Converts = args.GetBooleanValue("Converts", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitConvertsBarbarians.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>> autoregAdjustUnitConvertsBarbarians;
}
