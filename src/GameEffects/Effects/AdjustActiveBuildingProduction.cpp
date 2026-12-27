#include "GameEffects/ArgumentProcessor.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustActiveBuildingProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23446f0
const char * AdjustActiveBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_ACTIVE_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344700
void AdjustActiveBuildingProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344810
bool AdjustActiveBuildingProduction::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeProductionModifier(m_Building, static_cast<int>(0u - m_ProductionModifier));
    return true;
}

// Linux XP2 RVA 0x2344710
bool AdjustActiveBuildingProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = args.GetNumericValue("Amount", 0).AsInt();
    m_Building = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>> autoregAdjustActiveBuildingProduction;
}
