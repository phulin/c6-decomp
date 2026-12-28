#include "GameEffects/Requirements/PlotResourceTagMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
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
#include "au/GameEffects/Requirements/PlotResourceTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238f6a0
bool PlotResourceTagMatches::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Tag = args.GetStringValue("Tag", "");
    return true;
}

// Linux XP2 RVA 0x238f7a0
RequirementState PlotResourceTagMatches::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    const auto resourceType = plot->GetResourceType();
    if (resourceType == GameCore::ResourceTypes::NO_RESOURCE) return RequirementState::NotMet;

    const auto* resource = GameCore::Definitions::GetResourceDefinitions().At(
        static_cast<unsigned int>(resourceType));
    if (!resource) return RequirementState::NotMet;

    const auto typeHash = resource->GetTypeHash();
    return GameCore::Context::Globals::GetTags()->HasTag(typeHash, m_Tag)
        ? RequirementState::Met
        : RequirementState::NotMet;
}

// Linux XP2 RVA 0x238f690
void PlotResourceTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238f680
const char* PlotResourceTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES";
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotResourceTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceTagMatches>> autoregPlotResourceTagMatches;
}
