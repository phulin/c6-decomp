#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Configuration/Utility.hpp"
#include "GameCore/SharedParameters.hpp"
#include "GameCore/City/BuildQueue.hpp"

#include <bit>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace {
using namespace Data;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct ObservedMap : TypedVariantMap {
    std::vector<VariantKey> changed;
    void SignalKeyValueChanged(VariantKey key, const TypedVariant* slot) override {
        check(slot == FindVariant(key), "signal observes committed entry");
        changed.push_back(key);
    }
};

void defaults() {
    ObservedMap values;
    auto* slot = GameCore::Configuration::Utility::SetDefaultValue(&values, 19, -7, false);
    check(slot == &values.at(19) && slot->type == 2 && slot->AsInt() == -7, "missing signed");
    slot->Set("old");
    check(GameCore::Configuration::Utility::SetDefaultValue(&values, 19, 5, false) == slot && slot->type == 5,
          "existing signed");
    check(GameCore::Configuration::Utility::SetDefaultValue(&values, 19, 0, true) == slot &&
          slot->type == 2 && slot->bytes.empty() && !slot->AsInt(), "force signed");

    auto* u = GameCore::Configuration::Utility::SetDefaultValue(&values, 7, UINT32_MAX, true);
    check(u == &values.at(7) && u->type == 3 && u->AsUnsigned() == UINT32_MAX, "missing unsigned");
    u->Set(-2);
    check(GameCore::Configuration::Utility::SetDefaultValue(&values, 7, 10u, false) == u &&
          u->AsInt() == -2 && u->type == 2, "existing unsigned");
    check(GameCore::Configuration::Utility::SetDefaultValue(&values, 7, 10u, true) == u &&
          u->AsUnsigned() == 10 && u->type == 3, "force unsigned");

    auto* f = GameCore::Configuration::Utility::SetDefaultValue(&values, 8, -0.f, false);
    check(f == &values.at(8) && f->type == 4 && std::signbit(float(*f)), "missing float");
    f->Set("keep");
    check(GameCore::Configuration::Utility::SetDefaultValue(&values, 8, 1.5f, false) == f &&
          f->bytes == std::string("keep", 5), "existing float");
    check(GameCore::Configuration::Utility::SetDefaultValue(&values, 8, 1.5f, true) == f &&
          f->bytes.empty() && float(*f) == 1.5f, "force float");
    check(values.changed == std::vector<VariantKey>{19, 7, 8}, "only missing defaults signal");
    values.SetVariant(8, 1.5f);
    values.SetVariant(8, 1.75f);
    values.SetVariant(8, false);
    values.SetVariant(8, false);
    check(values.changed == std::vector<VariantKey>{19, 7, 8, 8, 8}, "type and value change signals");
}

void conversions() {
    TypedVariant value{3, UINT32_MAX};
    check(value.GetType() == VariantValueType::dvt_UInt32 && float(value) == 4294967296.f &&
          std::int64_t(value) == -1 && std::uint64_t(value) == UINT32_MAX, "signed destination extends word");
    value.Set(-17);
    check(float(value) == -17 && std::int64_t(value) == -17 &&
          std::uint64_t(value) == UINT32_MAX - 16u, "unsigned destination zero extends");
    value.Set(UINT64_MAX);
    check(float(value) == 0x1p64f && std::uint64_t(value) == UINT64_MAX &&
          std::int64_t(value) == -1, "unsigned full width");
    value.Set(INT64_MIN);
    check(float(value) == -0x1p63f && std::int64_t(value) == INT64_MIN &&
          std::uint64_t(value) == (1ULL << 63), "signed full width");
    value.Set(2.5f);
    check(!std::uint64_t(value) && !std::int64_t(value), "float is not integral");
    value = {1, 256};
    check(float(value) == 256 && !bool(value), "float conversion reads entire word");
    value.flags = 0x20000000;
    check(!float(value) && !std::int64_t(value) && !std::uint64_t(value), "array guard");
    value.entries = std::make_shared<TypedVariantMap>();
    check(!value.AsMap(), "wrong map type");
    value.type = 10;
    check(value.AsMap() == value.entries.get() && std::as_const(value).AsMap() == value.AsMap(),
          "map access checks tag only");
}

void containers() {
    TypedVariantMap tree;
    TypedVariantVectorMap vector;
    for (TypedVariantKeyedContainer* map : {static_cast<TypedVariantKeyedContainer*>(&tree),
                                            static_cast<TypedVariantKeyedContainer*>(&vector)}) {
        check(!map->FindVariant(9) && !map->GetVariant(9).type && !map->GetSize(), "missing key");
        map->SetVariant(UINT32_MAX, 11);
        map->SetVariant(0, -3);
        auto* first = map->FindVariant(UINT32_MAX);
        check(map->SetVariant(UINT32_MAX, true) == first && map->GetSize() == 2 &&
              std::as_const(*map).FindVariant(UINT32_MAX) == first && bool(map->GetVariant(UINT32_MAX)),
              "replacement stays in place");
    }
    const auto& sorted = tree;
    check(sorted.GetType() == 2 && sorted.Begin() == sorted.begin() && sorted.End() == sorted.end() &&
          sorted.Begin()->first == 0 && (--sorted.End())->first == UINT32_MAX, "unsigned tree order");
    check(vector.GetType() == 3 && vector.begin()->m_key == UINT32_MAX &&
          std::next(vector.begin())->m_key == 0, "vector insertion order");
    ObservedMap signals;
    auto* slot = signals.SetVariant(22, "long");
    check(slot->bytes == std::string("long", 5) && slot->flags == 0x21000005, "owned string");
    signals.SetVariant(22, "long");
    signals.SetVariant(22, "X");
    check(slot->bytes == std::string("X\0ng", 5), "shorter string preserves unused bytes");
    signals.SetVariant(22, "");
    check(slot->bytes.empty() && slot->flags == 0x20000000 && slot->element_size == 0,
          "empty replacement clears storage");
    check(signals.RemoveVariant(22) && !signals.RemoveVariant(22) &&
          signals.changed == std::vector<VariantKey>{22, 22, 22, 22, 22},
          "every array write and only successful removals signal");
    check(vector.RemoveVariant(UINT32_MAX) && !vector.RemoveVariant(UINT32_MAX) &&
          vector.begin()->m_key == 0 && vector.GetSize() == 1, "vector removal");
    auto* empty = vector.SetVariant(3, "");
    check(empty->element_size == 1 && empty->flags == 0x20000000, "empty first assignment");
    check(!GameCore::SharedParameters::Instance{}.Write(tree) && !Simulation::BuildParameters{}.Write(tree) &&
          tree.GetSize() == 2 && tree.at(0).AsInt() == -3, "unsupported parameter writers retain map");
}
} // namespace

int main() {
    defaults();
    conversions();
    containers();
}
