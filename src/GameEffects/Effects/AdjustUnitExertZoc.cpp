#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitExertZoc.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitExertZoc.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23573d0
const char * AdjustUnitExertZoc::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXERT_ZOC"; }

// Linux XP2 RVA 0x23573e0
void AdjustUnitExertZoc::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23573f0
bool AdjustUnitExertZoc::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Exert = args.GetBooleanValue("Exert", false);
    return true;
}

// Linux XP2 RVA 0x2357450
bool AdjustUnitExertZoc::Apply(GameEffects::UnitReference object) {
    object->SetExertsZOC(m_Exert);
    return true;
}

// Linux XP2 RVA 0x2357470
bool AdjustUnitExertZoc::Remove(GameEffects::UnitReference object) {
    object->SetExertsZOC(!m_Exert);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitExertZoc.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>> autoregAdjustUnitExertZoc;
}
