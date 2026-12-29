#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantUnitNaturalWonderYield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantUnitNaturalWonderYield.cpp.h"

// Linux XP2 RVA 0x236e580
bool GameEffects::Effects::GrantUnitNaturalWonderYield::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e390
const char * GrantUnitNaturalWonderYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_NATURAL_WONDERS"; }

// Linux XP2 RVA 0x236e3a0
void GrantUnitNaturalWonderYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236e3b0
bool GrantUnitNaturalWonderYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236e470
bool GrantUnitNaturalWonderYield::Apply(GameEffects::UnitReference object) {
    if (object->GetOwner() == GameCore::PlayerTypes(-1)) return false;
    const auto * plot = object->GetPlot();
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto owner = object->GetOwner();
    auto & player = GameCore::Context::Globals::GetPlayer(owner);
    if (plot->IsNaturalWonder()) {
        player.GrantYield(m_YieldType, FixedPointT<8u>(m_Amount));
    }
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(
            plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && adjacent->IsNaturalWonder()) {
            player.GrantYield(m_YieldType, FixedPointT<8u>(m_Amount));
        }
    }
    return false;
}

// Linux XP2 RVA 0x236e570
bool GrantUnitNaturalWonderYield::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>> autoregGrantUnitNaturalWonderYield;
}
