#include "GameEffects/Requirements/PlotResourceClassTypeMatches.hpp"
#include <cstring>
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "au/GameEffects/Requirements/PlotResourceClassTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238f260
bool PlotResourceClassTypeMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_ResourceClassType = arguments.GetStringValue("ResourceClassType", "");

    auto & signals = parameters.GameEffects.GetSignals();
    std::weak_ptr<PlotResourceClassTypeMatches> weak =
        std::static_pointer_cast<PlotResourceClassTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x2407480
    auto onResourceChanged = [weak](const GameCore::Map::Plot::Instance * plot,
                                    GameCore::ResourceTypes) {
        if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    m_ResourceHarvestedHandle = signals.OnResourceHarvested.Subscribe(onResourceChanged);
    return true;
}

// Linux XP2 RVA 0x238f250
void PlotResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238f520
// Linux XP2 RVA 0x238f590
PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches() {
    m_ResourceHarvestedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238f240
const char* PlotResourceClassTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238f5b0
GameEffects::RequirementState PlotResourceClassTypeMatches::TestPlot(
    const GameCore::Map::Plot::Instance * plot) {
    auto resource = GameCore::Definitions::GetResourceDefinitions().At(
        static_cast<unsigned int>(plot->GetResourceType()));
    auto state = GameEffects::RequirementState::NotMet;
    if (resource && !std::strcmp(resource->GetResourceClassType(), m_ResourceClassType.c_str()))
        state = GameEffects::RequirementState::Met;
    return state;
}

// Linux XP2 RVA 0x238f630
void PlotResourceClassTypeMatches::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotResourceClassTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceClassTypeMatches>> autoregPlotResourceClassTypeMatches;
}
