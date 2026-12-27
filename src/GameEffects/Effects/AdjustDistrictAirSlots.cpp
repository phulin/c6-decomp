#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustDistrictAirSlots.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictAirSlots.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a0c0
const char * AdjustDistrictAirSlots::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_AIR_SLOTS"; }

// Linux XP2 RVA 0x234a0d0
void AdjustDistrictAirSlots::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a0e0
bool AdjustDistrictAirSlots::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234a160
bool AdjustDistrictAirSlots::Apply(GameEffects::DistrictReference object) {
    object->ChangeAirSlotsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a180
bool AdjustDistrictAirSlots::Remove(GameEffects::DistrictReference object) {
    object->ChangeAirSlotsModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictAirSlots.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>> autoregAdjustDistrictAirSlots;
}
