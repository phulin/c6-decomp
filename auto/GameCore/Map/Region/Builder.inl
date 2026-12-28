#pragma once
#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "HEXVec_i.inl"
#include "GameCore/Map/Area/Container.inl"
#include "GameCore/Map/Area/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Plot/GeographyAccess.inl"
#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/AreaContinentPair.hpp"
#include "GameCore/Map/Region/Chokepoint.inl"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/ContinentMarking.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Region/RegionSplitter.inl"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "RecycledIDContainer.inl"
#include "TFGXInt2.inl"
#include "Types/Vector.inl"
#include "fastdelegate/FastDelegate5.inl"
#include "fastdelegate/MakeDelegate.inl"
namespace GameCore::Map::Region {
inline void Builder::Calculate() {
    m_regionAnalyzer.AnalyzeWholeMap();
    const int plotCount = m_map->GetPlotCount();
    for (const auto & line : m_regionAnalyzer.GetChokePointLines()) {
        auto * chokepoint = m_map->EditRegions().AddChokepoint();
        chokepoint->Initialize(chokepoint->GetID(), line.EndPointA, line.EndPointB);
    }

    const bool wasWrapX = m_regionFinder->IsWrapX();
    const bool wasWrapY = m_regionFinder->IsWrapY();
    m_regionFinder->SetWrap(false, false);
    m_regionFinder->SetValidDelegate(fastdelegate::MakeDelegate(this, &Builder::RegionValid));
    m_regionFinder->SetNotifyListDelegate(fastdelegate::MakeDelegate(this, &Builder::JoinRegion));

    for (int i = 0; i < plotCount; ++i) {
        auto * plot = m_map->EditPlotUnchecked(i);
        if (!plot || plot->GetRegion() || plot->IsImpassable() || plot->IsWater()) continue;

        auto * region = m_map->EditRegions().Add();
        region->Initialize(region->GetID());
        plot->m_pkRegion = region;
        m_buildRegion = region;
        m_regionFinder->GeneratePath(plot->GetX(), plot->GetY(), -1, -1, 0, false);
    }

    auto & allRegions = m_map->EditRegions();
    for (const auto & chokepoint : m_map->EditRegions().GetChokepoints()) {
        if (chokepoint.NumRegions() == 1) {
            for (auto & region : allRegions)
                region.BreakLinkTo(chokepoint.GetID());
        } else {
            (void)chokepoint.NumRegions();
        }
    }
    m_regionFinder->SetWrap(wasWrapX, wasWrapY);
}
}
