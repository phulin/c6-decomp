#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustNumUnitsSupported.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustNumUnitsSupported.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234de10
const char * AdjustNumUnitsSupported::GetTypeName() { return "EFFECT_ADJUST_NUM_UNITS_SUPPORTED"; }

// Linux XP2 RVA 0x234de20
void AdjustNumUnitsSupported::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234de30
bool AdjustNumUnitsSupported::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eBuildingType = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", buildings, -1));
    return true;
}

// Linux XP2 RVA 0x234df00
bool AdjustNumUnitsSupported::Apply(GameEffects::CityReference object) {
    m_eBuildingType = GameCore::Context::Globals::GetPlayer(object->GetOwner())
        .GetCities().GetBuildBuilding(m_eBuildingType);
    if (m_eBuildingType != GameCore::BuildingTypes(-1))
        object->EditBuildings().ChangeNumUnitsSupported(m_eBuildingType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234df60
bool AdjustNumUnitsSupported::Remove(GameEffects::CityReference object) {
    m_eBuildingType = GameCore::Context::Globals::GetPlayer(object->GetOwner())
        .GetCities().GetBuildBuilding(m_eBuildingType);
    if (m_eBuildingType != GameCore::BuildingTypes(-1))
        object->EditBuildings().ChangeNumUnitsSupported(m_eBuildingType, -m_iAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustNumUnitsSupported.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>> autoregAdjustNumUnitsSupported;
}
