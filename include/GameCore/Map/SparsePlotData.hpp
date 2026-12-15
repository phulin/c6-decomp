#pragma once

#include "AutoVariableString.hpp"
#include "Serialization/YieldArrayStream.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

#include <EASTL/vector.h>
#include <vector>

namespace GameCore::Map {

using PlotYieldList = IndexList<int, Definition::YieldCollection, &Definitions::GetYieldDefinitions>;

template<class T>
// Linux XP2 template SparsePlotData.SparsePlotData
// Linux XP2 template SparsePlotData.~SparsePlotData
// Linux XP2 template SparsePlotData.AssignCopy
// Linux XP2 template SparsePlotData.AssignMove
class SparsePlotData {
public:
    // Linux XP2 template SparsePlotData.toString
    AutoVariableString toString() const { return {}; }

    // Linux XP2 template SparsePlotData.Initialize
    void Initialize(int numEntries, const T& emptyData) {
        m_mapPlotToIndex.assign(static_cast<unsigned int>(numEntries), -1);
        m_emptyData = emptyData;
    }

    // Linux XP2 template SparsePlotData.Clear
    void Clear() {
        m_mapPlotToIndex.clear();
        m_plotData.clear();
    }

    // Linux XP2 template SparsePlotData.IsEmpty
    bool IsEmpty() const { return m_mapPlotToIndex.empty(); }

    // Linux XP2 template SparsePlotData.Size
    unsigned int Size() const { return static_cast<unsigned int>(m_mapPlotToIndex.size()); }

    // Linux XP2 template SparsePlotData.IsAllocated
    bool IsAllocated(int index) const {
        return index >= 0 && index < static_cast<int>(Size()) && m_mapPlotToIndex[index] != -1;
    }

    // Linux XP2 template SparsePlotData.Subscript
    T& operator[](int index) {
        if (index < 0 || index >= static_cast<int>(Size())) return m_emptyData;
        auto& slot = m_mapPlotToIndex[index];
        if (slot != -1) return m_plotData[slot];
        slot = static_cast<int>(m_plotData.size());
        m_plotData.push_back(m_emptyData);
        return m_plotData.back();
    }

    // Linux XP2 template SparsePlotData.SubscriptConst
    const T& operator[](int index) const {
        if (index < 0 || index >= static_cast<int>(Size())) return m_emptyData;
        const auto slot = m_mapPlotToIndex[index];
        return slot == -1 ? m_emptyData : m_plotData[slot];
    }

    // Supply yield hashes in collection order until GetYieldDefinitions is available.
    static void Serialize(std::ostream&, const SparsePlotData&, Simulation::MessageStream::YieldArrayStream);
    static void Deserialize(std::istream&, SparsePlotData&, Simulation::MessageStream::YieldArrayStream);

    // The gameplay yield table is keyed by plot. Preserve the allocation
    // order when projecting it onto the indexed sparse representation.
    std::vector<int> AllocationOrder() const {
        std::vector<int> order(m_plotData.size(), -1);
        for (unsigned plot = 0; plot < Size(); ++plot) {
            const auto slot = m_mapPlotToIndex[plot];
            if (slot == -1) continue;
            if (order.at(slot) != -1) throw std::runtime_error("aliased plot yield entry");
            order[slot] = int(plot);
        }
        return order;
    }
protected:
    void ResizePlots(unsigned count) { m_mapPlotToIndex.resize(count, -1); }
private:
    std::vector<int> m_mapPlotToIndex;  // 0x0
    std::vector<T> m_plotData;  // 0x18
    T m_emptyData;  // 0x30
};

} // namespace GameCore::Map
