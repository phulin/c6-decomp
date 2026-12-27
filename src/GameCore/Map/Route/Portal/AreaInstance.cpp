#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcf960
bool AreaInstance::AddSourceAt(int index) {
    if (!Instance::AddSourceAt(index)) return false;
    AttachAreas();
    return true;
}

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd1100
const GameCore::Map::Route::Portal::AreaInstance::AreaArray & Route::Portal::AreaInstance::GetAreas() const {
    return m_kAreas;
}

} // namespace GameCore::Map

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
    if (!Instance::RemoveSourceAt(index)) return false;
    m_kAreas.clear();
    AttachAreas();
    return true;
}

// Linux XP2 RVA 0x2bcfa60
bool AreaInstance::LinksArea(const GameCore::Map::Area::Instance* area) const {
    for (const auto* linked : m_kAreas) {
        if (linked == area) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcfab0
void AreaInstance::AddArea(const GameCore::Map::Area::Instance* area) {
    AreaArray::base_type& areas = m_kAreas;
    areas.push_back(area);
}

// Linux XP2 RVA 0x2bcfad0
bool AreaInstance::LinksAnyArea(const AreaArray& other) const {
    for (const auto* area : m_kAreas) {
        for (const auto* candidate : other) {
            if (area == candidate) return true;
        }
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

        if (version > 1) {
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
