#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "au/GameCore/Map/Route/Portal/Instance.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcf400
bool Route::Portal::Instance::HasExitAt(int iExitPlotIndex) const {
    for (int index : m_aExitPlots) if (index == iExitPlotIndex) return true;
    return false;
}

// Linux XP2 RVA 0x2bcf480
bool Route::Portal::Instance::HasExitAt(const GameCore::PlotCoord & kLocation) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2bcf4b0
GameCore::PlotCoord Route::Portal::Instance::GetExitPlotLocation(uint uiIndex) const {
    if (uiIndex < m_aExitPlots.size()) return Map::GetInstance().GetPlotXY(m_aExitPlots[uiIndex]);
    return PlotCoord();
}

// Linux XP2 RVA 0x2bcf600
void Route::Portal::Instance::AddExitAt(const GameCore::PlotCoord & kLocation) {
    AddExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2bcf6e0
bool Route::Portal::Instance::AddSourceAt(int iSourcePlot) {
    if (iSourcePlot == -1) return false;
    const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
    if (it != m_aSourcePlots.end()) return false;
    Route::Portal::Instance::SourcePlotVector::base_type & sourcePlots = m_aSourcePlots;
    sourcePlots.push_back(iSourcePlot);
    return true;
}

// Linux XP2 RVA 0x2bcf7d0
bool Route::Portal::Instance::RemoveSourceAt(int iSourcePlot) {
    if (iSourcePlot == -1) return false;
    const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
    if (it == m_aSourcePlots.end()) return false;
    m_aSourcePlots.erase(it);
    return true;
}

} // namespace GameCore::Map

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "au/GameCore/Map/Route/Portal/AreaInstance.cpp.h"

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcf960
bool AreaInstance::AddSourceAt(int index) {
    if (Instance::AddSourceAt(index)) {
        AttachAreas();
        return true;
    }
    return false;
}

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcf980
void AreaInstance::AttachAreas() {
    const auto& map = Map::GetInstance();
    for (int index : m_aSourcePlots) {
        const auto* plot = map.GetPlot(index);
        if (!plot) continue;
        const auto* area = plot->GetArea();
        if (area->IsMountains() && !LinksArea(area)) AddArea(area);
    }
}

// Linux XP2 RVA 0x2bcfa30
bool AreaInstance::RemoveSourceAt(int index) {
    if (Instance::RemoveSourceAt(index)) {
        m_kAreas.clear();
        AttachAreas();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcfb60
bool AreaInstance::Read(Serialization::IStream& stream, uint version) {
    if (version - 1 <= 1) {
        stream >> m_iEntrancePlotIndex;
        uint exitCount;
        stream >> exitCount;
        using ExitVectorBase = typename decltype(m_aExitPlots)::base_type;
        ExitVectorBase& exits = m_aExitPlots;
        for (uint i = 0; i < exitCount; ++i) {
            uint serializedIndex;
            stream >> serializedIndex;
            int index = serializedIndex;
            exits.push_back(std::move(index));
        }

        if (version >= 2) {
            uint sourceCount;
            stream >> sourceCount;
            SourcePlotVector::base_type& sources = m_aSourcePlots;
            for (uint i = 0; i < sourceCount; ++i) {
                uint serializedIndex;
                stream >> serializedIndex;
                int index = serializedIndex;
                sources.push_back(std::move(index));
            }
        } else {
            m_aSourcePlots.clear();
            auto& map = Map::EditInstance();
            const auto improvement = GameCore::Types::GetIndex(
                GameCore::ImprovementTypes(0xb94f099c));
            // Linux XP2 RVA 0x2bd0b20
            map.IterateNeighbors(map.GetPlotXY(m_iEntrancePlotIndex), 1,
                [this, improvement](const GameCore::Map::Plot::Instance* plot) {
                    if (plot->GetImprovementType() == improvement) {
                        SourcePlotVector::base_type& sources = m_aSourcePlots;
                        sources.push_back(plot->GetIndex());
                    }
                });
        }

        AttachAreas();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcfd00
bool AreaInstance::Write(Serialization::OStream& stream) const {
    stream << m_iEntrancePlotIndex;
    uint exitCount = m_aExitPlots.size();
    stream << exitCount;
    for (uint i = 0; i < m_aExitPlots.size(); ++i) stream << m_aExitPlots[i];
    uint sourceCount = m_aSourcePlots.size();
    stream << sourceCount;
    for (uint i = 0; i < m_aSourcePlots.size(); ++i) stream << m_aSourcePlots[i];
    return true;
}

} // namespace GameCore::Map::Route::Portal
