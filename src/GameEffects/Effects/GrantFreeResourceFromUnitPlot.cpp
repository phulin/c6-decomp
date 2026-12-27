#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantFreeResourceFromUnitPlot.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeResourceFromUnitPlot.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>> autoregGrantFreeResourceFromUnitPlot;
}
