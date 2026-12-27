#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerEmbarkUnitPass.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerEmbarkUnitPass.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e4e0
const char * AdjustPlayerEmbarkUnitPass::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMBARK_UNIT_PASS"; }

// Linux XP2 RVA 0x234e4f0
void AdjustPlayerEmbarkUnitPass::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e500
bool AdjustPlayerEmbarkUnitPass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Unit = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234e570
bool AdjustPlayerEmbarkUnitPass::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().AddEmbarkUnitPass(m_Unit);
    return true;
}

// Linux XP2 RVA 0x234e590
bool AdjustPlayerEmbarkUnitPass::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().RemoveEmbarkUnitPass(m_Unit);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEmbarkUnitPass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>> autoregAdjustPlayerEmbarkUnitPass;
}
