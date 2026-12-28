#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AdjustUnitIgnoreResourceMaintenance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitIgnoreResourceMaintenance.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358920
const char * AdjustUnitIgnoreResourceMaintenance::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_IGNORE_RESOURCE_MAINTENANCE";
}

// Linux XP2 RVA 0x2358930
void AdjustUnitIgnoreResourceMaintenance::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustUnitIgnoreResourceMaintenance");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to water damage");
    info.Argument("Ignore")
        .Description("When set to true, the unit no longer accrues resource maintenance.")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x23589a0
bool AdjustUnitIgnoreResourceMaintenance::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bIgnore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358a00
bool AdjustUnitIgnoreResourceMaintenance::Apply(GameEffects::UnitReference object) {
    object->SetIgnoreResourceMaintenance(m_bIgnore);
    return true;
}

// Linux XP2 RVA 0x2358a20
bool AdjustUnitIgnoreResourceMaintenance::Remove(GameEffects::UnitReference object) {
    object->SetIgnoreResourceMaintenance(!m_bIgnore);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitIgnoreResourceMaintenance.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>> autoregAdjustUnitIgnoreResourceMaintenance;
}
