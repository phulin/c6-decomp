#include "GameCore/Map/SparsePlotData.hpp"

#include <concepts>

namespace GameCore::Map {
namespace {
using Simulation::MessageStream::YieldArrayStream;

template<class Value>
void writePlotValue(std::ostream& out, const Value& value, YieldArrayStream catalog) {
    using Simulation::MessageStream::Write;
    if constexpr (std::same_as<Value, int>) {
        Write(out, value);
    } else if constexpr (std::same_as<Value, PlotYieldList>) {
        catalog.WriteYields(out, value.get());
    } else {
        Write(out, static_cast<std::uint32_t>(value.size()));
        for (const auto& item : value) writePlotValue(out, item, catalog);
    }
}

template<class Value>
void readPlotValue(std::istream& in, Value& value, YieldArrayStream catalog) {
    using Simulation::MessageStream::Read;
    if constexpr (std::same_as<Value, int>) {
        Read(in, value);
    } else if constexpr (std::same_as<Value, PlotYieldList>) {
        value.fallback = 0;
        value.edit().assign(catalog.yields.size(), 0);
        catalog.ReadYields(in, value.edit());
    } else {
        value.clear();
        std::uint32_t count;
        Read(in, count);
        for (std::uint32_t i = 0; i < count; ++i) {
            value.emplace_back();
            readPlotValue(in, value.back(), catalog);
        }
    }
}
} // namespace

// Linux XP2 template SparsePlotData.Serialize
template<class T>
void SparsePlotData<T>::Serialize(std::ostream& out, const SparsePlotData& data, YieldArrayStream catalog) {
    Simulation::MessageStream::Write(out, 4);
    writePlotValue(out, data.m_emptyData, catalog);
    writePlotValue(out, data.m_mapPlotToIndex, catalog);
    writePlotValue(out, data.m_plotData, catalog);
}

// Linux XP2 template SparsePlotData.Deserialize
template<class T>
void SparsePlotData<T>::Deserialize(std::istream& in, SparsePlotData& data, YieldArrayStream catalog) {
    int version;
    Simulation::MessageStream::Read(in, version);
    if (version != 4) throw std::runtime_error("unsupported sparse plot data");
    readPlotValue(in, data.m_emptyData, catalog);
    readPlotValue(in, data.m_mapPlotToIndex, catalog);
    readPlotValue(in, data.m_plotData, catalog);
    for (int index : data.m_mapPlotToIndex) {
        if (index != -1 && unsigned(index) >= data.m_plotData.size()) {
            data.Clear();
            throw std::runtime_error("invalid sparse plot index");
        }
    }
}

template class SparsePlotData<std::vector<int>>;
template class SparsePlotData<PlotYieldList>;
template class SparsePlotData<eastl::vector<int>>;

} // namespace GameCore::Map
