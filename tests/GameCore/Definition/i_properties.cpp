#include "GameCore/Definition/i_properties.hpp"
#include "c6/plot_yield/plot_yield.hpp"

#include <stdexcept>

namespace {
using namespace GameCore::Definition;

struct TestPropertyMap final : PropertyMap {
    explicit TestPropertyMap(int& count) : released(count) {}
    ~TestPropertyMap() override { ++released; }
    int& released;
    Property value, fallback;
    const Property* FindProperty(std::uint32_t id) const override { return id == 42 ? &value : nullptr; }
    const Property& GetProperty(std::uint32_t id) const override { return id == 42 ? value : fallback; }
};

struct Row : IProperties {
    using IProperties::m_pkProperties;
};
}

int main() {
    int released = 0;
    {
        Row row;
        if (row.FindProperty(42) || row.GetProperty(42).type ||
            &row.GetProperty(42) != &Row{}.GetProperty(0)) throw std::runtime_error("unbound properties");
        row.m_pkProperties = std::make_unique<TestPropertyMap>(released);
        auto& map = static_cast<TestPropertyMap&>(*row.m_pkProperties);
        if (row.FindProperty(42) != &map.value || row.FindProperty(0) ||
            &row.GetProperty(42) != &map.value || &row.GetProperty(0) != &map.fallback)
            throw std::runtime_error("bound property dispatch");
    }
    if (released != 1) throw std::runtime_error("stack property disposal");
    auto row = std::make_unique<Row>();
    row->m_pkProperties = std::make_unique<TestPropertyMap>(released);
    std::unique_ptr<IProperties> base = std::move(row);
    base.reset();
    if (released != 2) throw std::runtime_error("heap property disposal");
}

// XP2 test 0x2641270 IProperties::_ResolveProperties
