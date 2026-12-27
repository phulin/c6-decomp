#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/GrantAirSlots.hpp"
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
#include "au/GameEffects/Effects/GrantAirSlots.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23699e0
const char * GrantAirSlots::GetTypeName() { return "EFFECT_GRANT_AIR_SLOTS"; }

// Linux XP2 RVA 0x23699f0
void GrantAirSlots::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2369a00
bool GrantAirSlots::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2369a80
bool GrantAirSlots::Apply(GameEffects::UnitReference object) {
    object->ChangeAirSlotModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2369aa0
bool GrantAirSlots::Remove(GameEffects::UnitReference object) {
    object->ChangeAirSlotModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantAirSlots.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>> autoregGrantAirSlots;
}
