#include "GameEffects/ArgumentProcessor.hpp"
#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerImprovedRouteLevel.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ebd0
const char * AdjustPlayerImprovedRouteLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMPROVED_ROUTE_LEVEL"; }

// Linux XP2 RVA 0x234ebe0
void AdjustPlayerImprovedRouteLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234ec70
bool AdjustPlayerImprovedRouteLevel::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImprovedRouteLevel(m_iImprovedRouteLevel);
    return true;
}

// Linux XP2 RVA 0x234ec90
bool AdjustPlayerImprovedRouteLevel::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImprovedRouteLevel(static_cast<int>(0u - m_iImprovedRouteLevel));
    return true;
}

// Linux XP2 RVA 0x234ebf0
bool AdjustPlayerImprovedRouteLevel::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iImprovedRouteLevel = args.GetNumericValue("ImprovedRouteLevel", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>> autoregAdjustPlayerImprovedRouteLevel;
}
