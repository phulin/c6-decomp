#include "Types/Vector.inl"
#include "GameEffects/Requirements/PlotResourceTypeMatches.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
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
#include "GameEffects/Instance.hpp"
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
#include "au/GameEffects/Requirements/PlotResourceTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238f8b0
bool PlotResourceTypeMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    std::array<unsigned int, 32> resourceIndices;
    const auto resourceIndicesEnd = arguments.GetDefinitionIndices(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), resourceIndices);

    m_Resources.clear();
    m_Resources.reserve(32);
    for (auto index = resourceIndices.begin(); index != resourceIndicesEnd; ++index)
        m_Resources.push_back(GameCore::ResourceTypes(*index));

    auto & signals = parameters.GameEffects.GetSignals();
    std::weak_ptr<PlotResourceTypeMatches> weak =
        std::static_pointer_cast<PlotResourceTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x2407620
    auto onResourceChanged = [weak](const GameCore::Map::Plot::Instance * plot,
                                    GameCore::ResourceTypes) {
        if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    m_ResourceHarvestedHandle = signals.OnResourceHarvested.Subscribe(onResourceChanged);
    return true;
}

// Linux XP2 RVA 0x238f810
void PlotResourceTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238f820
// Linux XP2 RVA 0x238f890
PlotResourceTypeMatches::~PlotResourceTypeMatches() {
    m_ResourceHarvestedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238f800
const char* PlotResourceTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238fb30
GameEffects::RequirementState PlotResourceTypeMatches::TestPlot(
    const GameCore::Map::Plot::Instance * plot) {
    auto resource = m_Resources.begin();
    const auto resourceEnd = m_Resources.end();
    while (resource != resourceEnd) {
        if (plot && plot->GetResourceType() == *resource) return GameEffects::RequirementState::Met;
        ++resource;
    }
    return GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238fba0
void PlotResourceTypeMatches::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotResourceTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceTypeMatches>> autoregPlotResourceTypeMatches;
}
