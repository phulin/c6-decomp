#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustUnitHeal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitHeal.cpp.h"

// Linux XP2 RVA 0x2358150
bool GameEffects::Effects::AdjustUnitHeal::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358060
const char * AdjustUnitHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEAL"; }

// Linux XP2 RVA 0x2358070
void AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358080
bool AdjustUnitHeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2358140
bool AdjustUnitHeal::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitHeal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>> autoregAdjustUnitHeal;
}
