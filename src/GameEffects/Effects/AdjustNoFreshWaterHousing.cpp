#include "GameEffects/Effects/AdjustNoFreshWaterHousing.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustNoFreshWaterHousing.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dd30
const char * AdjustNoFreshWaterHousing::GetTypeName() { return "EFFECT_ADJUST_NO_FRESH_WATER_HOUSING"; }

// Linux XP2 RVA 0x234dd40
void AdjustNoFreshWaterHousing::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234dd50
bool AdjustNoFreshWaterHousing::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NoHousing = args.GetBooleanValue("NoHousing", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustNoFreshWaterHousing.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>> autoregAdjustNoFreshWaterHousing;
}
