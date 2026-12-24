#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a42840
void FeatureLayout::Add(uint uiPlotIndex) {
    m_uiLowestPlot = static_cast<std::uint16_t>(uiPlotIndex);
    if (m_kPlots.size() != 0) {
        auto plot = m_kPlots.begin();
        while (plot != m_kPlots.end()) {
            const auto prior = *plot;
            if (prior < m_uiLowestPlot) m_uiLowestPlot = prior;
            ++plot;
        }
    }
    m_kPlots.push_back(static_cast<std::uint16_t>(uiPlotIndex));
}

// Linux XP2 RVA 0x2a428b0
void FeatureLayout::Clear() { m_kPlots.clear(); }

// Linux XP2 RVA 0x2a49520
uint FeatureLayout::GetLowestPlotIndex() const { return m_uiLowestPlot; }

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a43040
const GameCore::Map::FeaturePlotArray & FeatureLayout::GetPlots() const {
    return m_kPlots;
}

} // namespace GameCore::Map
