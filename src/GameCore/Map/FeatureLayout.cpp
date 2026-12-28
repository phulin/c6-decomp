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
#include "au/GameCore/Map/FeatureLayout.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a42840
void FeatureLayout::Add(uint uiPlotIndex) {
    m_uiLowestPlot = static_cast<std::uint16_t>(uiPlotIndex);
    if (m_kPlots.size() != 0) {
        auto plot = m_kPlots.begin();
        while (plot != m_kPlots.end()) {
            const auto & prior = *plot;
            if (prior < m_uiLowestPlot) m_uiLowestPlot = prior;
            ++plot;
        }
    }
    m_kPlots.push_back(static_cast<std::uint16_t>(uiPlotIndex));
}





} // namespace GameCore::Map

namespace GameCore::Map {



} // namespace GameCore::Map
