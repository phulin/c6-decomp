#include "c6/definition/definition_i_properties.hpp"
#include "c6/plot_yield.hpp"

#include <stdexcept>

namespace {
using namespace GameCore::Definition;

struct Map final : PropertyMap {
    explicit Map(int& count) : released(count) {}
    ~Map() override { ++released; }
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
        row.m_pkProperties = std::make_unique<Map>(released);
        auto& map = static_cast<Map&>(*row.m_pkProperties);
        if (row.FindProperty(42) != &map.value || row.FindProperty(0) ||
            &row.GetProperty(42) != &map.value || &row.GetProperty(0) != &map.fallback)
            throw std::runtime_error("bound property dispatch");
    }
    if (released != 1) throw std::runtime_error("stack property disposal");
    auto row = std::make_unique<Row>();
    row->m_pkProperties = std::make_unique<Map>(released);
    std::unique_ptr<IProperties> base = std::move(row);
    base.reset();
    if (released != 2) throw std::runtime_error("heap property disposal");
}

#if 0 // XP2 scaffold
// GameCore::Definition::IProperties
// XP2 test 0x2641270
void test_0x2641270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2641270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PropertyManagerAccessor
// XP2 test 0x2641510
void test_0x2641510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2641510";
}
// XP2 test 0x2641140
void test_0x2641140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2641140";
}
// XP2 test 0x2641150
void test_0x2641150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2641150";
}
#endif // XP2 scaffold
