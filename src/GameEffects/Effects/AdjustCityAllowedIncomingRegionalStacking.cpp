#include "GameEffects/Effects/AdjustCityAllowedIncomingRegionalStacking.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityAllowedIncomingRegionalStacking.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2810
const char * AdjustCityAllowedIncomingRegionalStacking::GetTypeName() { return "EFFECT_ADJUST_CITY_ALLOWED_INCOMING_REGIONAL_STACKING"; }

// Linux XP2 RVA 0x23a2820
void AdjustCityAllowedIncomingRegionalStacking::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2830
bool AdjustCityAllowedIncomingRegionalStacking::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23a28a0
bool AdjustCityAllowedIncomingRegionalStacking::Apply(GameEffects::CityReference object) {
    object->ChangeAllowIncomingRegionalStackingCount(m_eYield, 1);
    return true;
}

// Linux XP2 RVA 0x23a28c0
bool AdjustCityAllowedIncomingRegionalStacking::Remove(GameEffects::CityReference object) {
    object->ChangeAllowIncomingRegionalStackingCount(m_eYield, -1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAllowedIncomingRegionalStacking.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>> autoregAdjustCityAllowedIncomingRegionalStacking;
}
