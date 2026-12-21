#include "GameEffects/Requirements/PlotResourceVisible.hpp"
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
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238fc80
void PlotResourceVisible::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238fbf0
// Linux XP2 RVA 0x238fc50
PlotResourceVisible::~PlotResourceVisible() {
    m_TileResourceVisibilityChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238fc70
const char* PlotResourceVisible::GetTypeName() {
    return "REQUIREMENT_PLOT_RESOURCE_VISIBLE";
}

// Linux XP2 RVA 0x238fc90
bool PlotResourceVisible::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    m_TileResourceVisibilityChangedEventHandle = parameters.GameEffects.GetSignals().OnTileResourceVisibilityChanged.Subscribe(
        // Linux XP2 RVA 0x2407740
        [this](GameCore::Player::Instance* const& player, GameCore::ResourceTypes const& eResource) {
            OnTileResourceVisiblityChanged(player, eResource);
        });
    return true;
}

} // namespace GameEffects::Requirements
