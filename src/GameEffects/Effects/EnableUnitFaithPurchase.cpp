#include "GameEffects/Effects/EnableUnitFaithPurchase.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/EnableUnitFaithPurchase.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23696b0
const char * EnableUnitFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_UNIT_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x23696c0
void EnableUnitFaithPurchase::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23696d0
bool EnableUnitFaithPurchase::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_szTag = args.GetStringValue("Tag", nullptr);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/EnableUnitFaithPurchase.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>> autoregEnableUnitFaithPurchase;
}
