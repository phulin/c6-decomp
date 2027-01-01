#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustActiveBuildingProduction.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23446f0
const char * AdjustActiveBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_ACTIVE_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344700
void AdjustActiveBuildingProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344710
bool AdjustActiveBuildingProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = args.GetNumericValue("Amount", 0).AsInt();
    m_Building = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>> autoregAdjustActiveBuildingProduction;

} // namespace

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23447d0
bool AdjustActiveBuildingProduction::Apply(GameEffects::CityReference object) {
    auto& queue = object->EditBuildQueue();
    if (queue.GetCurrentProductionBuilding() == m_Building)
        queue.ChangeProductionModifier(m_Building, m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x2344810
bool AdjustActiveBuildingProduction::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeProductionModifier(m_Building, static_cast<int>(0u - m_ProductionModifier));
    return true;
}

} // namespace GameEffects::Effects
