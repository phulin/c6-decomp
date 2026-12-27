#include "GameEffects/Effects/AdjustUnitSeeHidden.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitSeeHidden.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b220
const char * AdjustUnitSeeHidden::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_HIDDEN"; }

// Linux XP2 RVA 0x235b230
void AdjustUnitSeeHidden::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b240
bool AdjustUnitSeeHidden::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bSeeHidden = args.GetBooleanValue("SeeHidden", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitSeeHidden.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>> autoregAdjustUnitSeeHidden;
}
