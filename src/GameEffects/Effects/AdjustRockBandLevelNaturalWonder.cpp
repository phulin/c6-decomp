#include "FixedPointT.inl"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/AdjustRockBandLevelNaturalWonder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustRockBandLevelNaturalWonder.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6980
const char * AdjustRockBandLevelNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d6990
void AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d69a0
bool AdjustRockBandLevelNaturalWonder::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d6a20
bool AdjustRockBandLevelNaturalWonder::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedRockbandLevelNaturalWonder(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6a40
bool AdjustRockBandLevelNaturalWonder::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedRockbandLevelNaturalWonder(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustRockBandLevelNaturalWonder.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>> autoregAdjustRockBandLevelNaturalWonder;
}
