#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustNumUnitsSupported.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>> autoregAdjustNumUnitsSupported;
}
