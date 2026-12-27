#include "GameEffects/Effects/AdjustForbidLandRoute.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustForbidLandRoute.cpp.h"

// Linux XP2 RVA 0x234c5e0
bool GameEffects::Effects::AdjustForbidLandRoute::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c500
const char * AdjustForbidLandRoute::GetTypeName() { return "EFFECT_ADJUST_FORBID_LAND_ROUTE"; }

// Linux XP2 RVA 0x234c510
void AdjustForbidLandRoute::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c520
bool AdjustForbidLandRoute::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Domestic = args.GetBooleanValue("Domestic", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustForbidLandRoute.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>> autoregAdjustForbidLandRoute;
}
