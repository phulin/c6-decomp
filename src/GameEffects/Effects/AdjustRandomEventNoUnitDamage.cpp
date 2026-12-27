#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustRandomEventNoUnitDamage.hpp"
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
#include "au/GameEffects/Effects/AdjustRandomEventNoUnitDamage.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d63d0
const char * AdjustRandomEventNoUnitDamage::GetTypeName() { return "EFFECT_ADJUST_RANDOM_EVENT_NO_UNIT_DAMAGE"; }

// Linux XP2 RVA 0x23d63e0
void AdjustRandomEventNoUnitDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d63f0
bool AdjustRandomEventNoUnitDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NoDamage = args.GetBooleanValue("NoDamage", false);
    m_Event = GameCore::RandomEventTypes(
        args.GetDefinitionIndex("RandomEventType", GameCore::Definitions::GetRandomEventDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustRandomEventNoUnitDamage.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>> autoregAdjustRandomEventNoUnitDamage;
}
