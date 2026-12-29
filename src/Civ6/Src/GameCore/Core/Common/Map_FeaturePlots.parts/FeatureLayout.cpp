#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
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
