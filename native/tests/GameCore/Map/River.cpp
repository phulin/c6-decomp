#include "GameCore/Map/River/Instance.hpp"
#include "String/BasicT.inl"
#include <cassert>

namespace {
struct River : GameCore::Map::River::Instance {
    using Instance::InsertEdge;
    using Instance::RemoveEdge;
    using Instance::RemovePlot;
    using Instance::m_aFloodplainIndices;
    using Instance::m_aFloods;
};
}

int main() {
    using namespace GameCore;
    River river;
    assert(river.InsertEdge(11, 12, 0));
    assert(!river.InsertEdge(12, 11, 0));
    assert(river.InsertEdge(10, 11, 0));
    assert(river.InsertEdge(11, 13, 1));
    const auto& plots = river.GetPlots();
    assert(plots.size() == 4 && plots[0] == 10 && plots[1] == 11 && plots[2] == 13 && plots[3] == 12);
    assert(river.GetRiverEdgeIndex(13, 11) == 1);
    assert(river.GetRiverEdgeIndex(10, 12) == -1);
    assert(!river.RemoveEdge(10, 12));
    assert(river.RemoveEdge(13, 11));
    assert(plots.size() == 3 && plots[2] == 12);
    assert(river.ValidatePlotInRiver(11) == 1);
    assert(!river.RemovePlot(13));
    assert(river.RemovePlot(11));
    assert(!river.IsEdgeInRiver(11, 12));
    river.SetType(NamedRiverTypes{-1});
    river.m_aFloodplainIndices.push_back(10);
    assert(river.IsPlotInFloodplain(10) && !river.IsPlotFloodable(10));
    river.SetType(NamedRiverTypes{3});
    assert(river.IsPlotFloodable(10) && !river.IsPlotFloodable(11));
    Map::River::Flood flood{};
    flood.m_eSeverity = RandomEventSeverityTypes{2};
    river.m_aFloods.push_back(flood);
    assert(river.GetFloods(RandomEventSeverityTypes{-1}) == 1);
    assert(river.GetFloods(RandomEventSeverityTypes{2}) == 1);
    assert(river.GetFloods(RandomEventSeverityTypes{1}) == 0);
}
