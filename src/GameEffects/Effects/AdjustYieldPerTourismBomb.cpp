#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/AdjustYieldPerTourismBomb.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustYieldPerTourismBomb.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d89a0
const char * AdjustYieldPerTourismBomb::GetTypeName() { return "EFFECT_ADJUST_UNIT_YIELD_PER_TOURISM_BOMB"; }

// Linux XP2 RVA 0x23d89b0
void AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d89c0
bool AdjustYieldPerTourismBomb::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eYieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d8a80
bool AdjustYieldPerTourismBomb::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedYieldPerTourismBomb(m_eYieldType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d8aa0
bool AdjustYieldPerTourismBomb::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedYieldPerTourismBomb(m_eYieldType, static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustYieldPerTourismBomb.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>> autoregAdjustYieldPerTourismBomb;
}
