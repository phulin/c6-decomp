#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantFreeResourceFromUnitPlot.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantFreeResourceFromUnitPlot.cpp.h"

// Linux XP2 RVA 0x236add0
bool GameEffects::Effects::GrantFreeResourceFromUnitPlot::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236aca0
const char * GrantFreeResourceFromUnitPlot::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_FROM_UNIT_PLOT"; }

// Linux XP2 RVA 0x236acb0
void GrantFreeResourceFromUnitPlot::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236acc0
bool GrantFreeResourceFromUnitPlot::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236ad40
bool GrantFreeResourceFromUnitPlot::Apply(GameEffects::UnitReference object) {
    auto & player = GameCore::Context::Globals::EditPlayer(object->GetOwner());
    auto * plot = object->GetPlot();
    if (plot != nullptr) {
        const auto resource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (resource != GameCore::ResourceTypes(-1)) {
            player.EditResources().ChangeFreeResources(resource, m_Amount);
        }
    }
    return false;
}

// Linux XP2 RVA 0x236adc0
bool GrantFreeResourceFromUnitPlot::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>> autoregGrantFreeResourceFromUnitPlot;
}
