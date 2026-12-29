#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantUnitFeatureYield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantUnitFeatureYield.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236dd80
const char * GrantUnitFeatureYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_FEATURES"; }

// Linux XP2 RVA 0x236dd90
void GrantUnitFeatureYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236dda0
bool GrantUnitFeatureYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_FeatureType = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236de90
bool GrantUnitFeatureYield::Apply(GameEffects::UnitReference object) {
    if (object->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return false;

    const auto * plot = object->GetPlot();
    const auto * map = GameCore::Context::Globals::GetMap();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());

    if (plot->GetFeatureType() == m_FeatureType)
        player.GrantYield(m_YieldType, GameCore::FixedPoint(m_Amount));

    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(
            plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent != nullptr && adjacent->GetFeatureType() == m_FeatureType)
            player.GrantYield(m_YieldType, GameCore::FixedPoint(m_Amount));
    }

    return false;
}

// Linux XP2 RVA 0x236df90
bool GrantUnitFeatureYield::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>> autoregGrantUnitFeatureYield;
}
