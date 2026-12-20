#include "Data/VariantMap.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Events/BuildingVisState1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include <cstring>
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Configuration/Utility.hpp"
#include "GameCore/Unit/Commands/NameUnit.hpp"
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

void native_payloads() {
    static_assert(sizeof(VariantType) == 4);
    static_assert(sizeof(VariantKeyPairArray<64, 64>) == 0x1100);
    VariantType tag;
    ArrayVariant raw;
    check(tag.m_type == VariantValueType::dvt_None &&
          tag.m_modifiers == VariantModifierType::dvt_NoModifiers &&
          !raw.bits && !raw.element_size && !raw.flags, "empty tag and payload");
    check(!static_cast<const char*>(raw) && !bool(raw), "null payload");
    raw.flags = UINT32_MAX;
    raw.bits = 0x12345678ffffff00ULL;
    check(unsigned(raw) == 0xffffff00 && int(raw) == -256 && !bool(raw), "raw load widths");
    raw.bits |= 1;
    check(bool(raw), "nonzero first byte");

    VariantKeyPairArray<64, 64> keys;
    keys.m_keys[63] = {0xff001234u, "PLAYER_63"};
    check(&keys[63] == keys.m_keys + 63 && keys[63].GetKey() == 0xff001234u &&
          keys[0].GetKey() == 0, "unsigned key and fixed stride");
    check(IsNullOrEmpty(nullptr) && IsNullOrEmpty("") && IsNullOrEmpty("\0x") &&
          !IsNullOrEmpty(" "), "only first byte matters");

    TypedVariant text(7);
    check(!static_cast<const char*>(text), "scalar rejects generic pointer");
    const char name[] = "iron";
    text.SetBorrowedBuffer(name, 1, sizeof(name));
    check(static_cast<const char*>(text) == name && static_cast<const char*>(text.GetValue()) == name &&
          !text.AsString() && !static_cast<const char16_t*>(text), "generic conversion ignores tag");
    const char16_t wide[] = u"iron";
    text.type = 6;
    text.SetBorrowedBuffer(wide, 2, std::size(wide));
    check(static_cast<const char16_t*>(text) == wide, "borrowed wide string");
    text.flags = 0;
    check(!static_cast<const char16_t*>(text), "wide conversion requires array");

    TypedVariantVector options;
    TypedVariantVectorMap results;
    TypedVariant v{11, reinterpret_cast<std::uintptr_t>(&options)};
    TypedVariant m{22, reinterpret_cast<std::uintptr_t>(&results)};
    check(!static_cast<TypedVariantVectorMap*>(v) && !static_cast<TypedVariantVector*>(m) &&
          !static_cast<const TypedVariantVectorMap*>(std::as_const(v)) &&
          !static_cast<const TypedVariantVector*>(std::as_const(m)), "different container tags");
    auto* list = static_cast<TypedVariantVector*>(v);
    auto* map = static_cast<TypedVariantVectorMap*>(m);
    check(list == &options && map == &results, "mutable payload identity");
    list->entries.emplace_back(4);
    map->SetVariant(keys[63].GetKey(), -7);
    check(static_cast<const TypedVariantVector*>(std::as_const(v))->GetSize() == 1 &&
          static_cast<const TypedVariantVectorMap*>(std::as_const(m))->GetVariant(0xff001234u).AsInt() == -7,
          "const views observe writes");
    m.Clear();
    check(results.GetSize() == 1 && !static_cast<TypedVariantVectorMap*>(m), "borrowed lifetime");
}

void attribute_assignment() {
    VariantMap source, dest;
    dest.Scalar(9).m_iValue = -1;
    source.Scalar(2).m_uiValue = UINT32_MAX;
    const char data[] = "ore";
    source.SetBuffer(2, data, 1, sizeof(data));
    check(&(dest = source) == &dest && !dest.FindScalar(9) &&
          dest.FindScalar(2)->m_uiValue == UINT32_MAX, "replace scalar table");
    auto* copy = dest.FindBuffer(2);
    check(copy && copy->m_pBuffer != source.FindBuffer(2)->m_pBuffer &&
          copy->flags == 0x21000004 && copy->element_size == 1, "independent buffer");
    source = VariantMap{};
    check(!source.FindBuffer(2) && !std::memcmp(copy->m_pBuffer, data, sizeof(data)), "source reset");
    const auto& alias = dest;
    dest = alias;
    check(!dest.FindScalar(2) && !dest.FindBuffer(2), "clear before copying self");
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
    check(!GameCore::Unit::Commands::NameUnit::ClassParameters{}.Instance::Write(tree) && !Simulation::BuildParameters{}.Write(tree) &&
          tree.GetSize() == 2 && tree.at(0).AsInt() == -3, "unsupported parameter writers retain map");
}

void typed_buffers() {
    using enum VariantValueType;
    using namespace GameCore::Player;
    constexpr unsigned owned = 0x01000000;
    TypedVariant empty;
    const auto& payload = empty.GetValue();
    check(!empty.type && !payload.bits && !payload.flags && !payload.element_size &&
          !empty.GetAs<const char>(), "default value");
    empty.Set(-1);
    check(payload.bits == UINT32_MAX && !std::as_const(empty).GetAs<int>() &&
          TypedVariant(-2).AsInt() == -2 && TypedVariant(UINT32_MAX).GetType() == dvt_UInt32,
          "live payload and signed and unsigned constructors");
    TypedVariantVector list;
    check(!list.GetSize() && list.GetType() == 4, "empty vector");
    list.entries.emplace_back(2);
    list.entries.emplace_back(3u);
    check(list.GetSize() == 2, "vector size");

    ObservedMap map;
    int number = 17;
    auto* slot = map.SetVariant(1, number, dvt_None, 0);
    const auto& view = std::as_const(*slot);
    check(view.GetAs<int>() == &number && view.GetAs<void>() == &number &&
          view.GetAs<GameCore::TechTypes>() == static_cast<void*>(&number) &&
          view.GetAs<GameCore::CivicTypes>() == static_cast<void*>(&number),
          "borrowed buffer ignores type and requested element");
    number = -3;
    check(*view.GetAs<int>() == -3, "borrow observes subsequent edits");
    float weight = 3.5f;
    check(map.SetVariant(1, weight, dvt_Float, owned) == slot &&
          view.flags == 0x21000001 && view.GetElementSize() == 4 &&
          !std::memcmp(view.GetAs<void>(), &weight, 4), "owned float");
    GameCore::PlotCoord plot{7, -5};
    map.SetVariant(1, plot, dvt_UserType, owned);
    check(view.GetAs<GameCore::PlotCoord>() != &plot && view.GetElementSize() == 8 &&
          !std::memcmp(view.GetAs<void>(), &plot, 8), "grow owned plot");
    TypedVariantVectorMap ordered;
    const auto* point = ordered.SetVariant(3, plot, dvt_None, 0);
    check(point->GetAs<GameCore::PlotCoord>() == &plot, "ordered map plot");
    ComponentID ids[] = {ComponentID(7ULL), ComponentID(11ULL)};
    CityID city;
    DistrictID district;
    check(map.SetVariant(1, city, dvt_UserType, 0)->GetAs<void>() == &city &&
          map.SetVariant(1, district, dvt_UserType, 0)->GetAs<void>() == &district &&
          map.SetVariant(1, ids[0], dvt_UserType, 0)->GetAs<void>() == ids,
          "single object forwarding");
    map.SetVariant(1, ids, 2, dvt_UserType, 0);
    check(view.GetAs<ComponentID>() == ids && view.GetElementCount() == 2 &&
          view.GetElementSize() == 8, "component range");
    GameCore::Events::BuildingEvent::BuildingVisState1 states[2]{};
    map.SetVariant(1, states, 2, dvt_None, owned);
    check(view.GetElementSize() == 16 && view.GetElementCount() == 2 &&
          !std::memcmp(view.GetAs<void>(), states, sizeof(states)), "building range");
    map.SetVariant(1, ids, 0, dvt_None, owned);
    check(!view.GetAs<void>() && !view.GetElementSize() && view.IsArray(), "release owned range");
    map.SetVariant<ComponentID>(1, nullptr, 1, dvt_UserType, 0);
    check(!view.IsArray() && !view.GetAs<ComponentID>() && view.GetType() == dvt_UserType,
          "null borrowed range keeps tag only");
    bool rejected = false;
    try {
        map.SetVariant(2, ids, 0x1000000, dvt_UserType, owned);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    check(rejected && !map.contains(2) && map.changed.size() == 10,
          "oversized simulator range rejected before insertion or signal");
}

void assignments() {
    using enum VariantValueType;
    TypedVariantManager manager;
    TypedVariantMap tree(&manager);
    TypedVariantVectorMap ordered;
    check(ordered.GetManager() == TypedVariantManager::GetDefault() && tree.GetManager() == &manager,
          "default and supplied registry");
    tree.SetVariant(8, "hello");
    int borrowed = 9;
    tree.SetVariant(1, borrowed, dvt_Int32, 0);
    TypedVariantMap copy;
    copy.SetVariant(7, true);
    check(&(copy = tree) == &copy && copy.GetManager() == &manager && !copy.contains(7) &&
          copy.at(8).GetAs<const char>() != tree.at(8).GetAs<const char>() &&
          !std::strcmp(std::as_const(copy.at(8)).GetAs<char>(), "hello") &&
          std::as_const(copy.at(8)).GetAs<const char>() == copy.at(8).bytes.data(),
          "replace and rebind owned string");
    borrowed = 12;
    int snapshot;
    std::memcpy(&snapshot, copy.at(1).GetAs<void>(), sizeof(snapshot));
    check(snapshot == 9, "copy owns borrowed range");
    const TypedVariantKeyedContainer& keys = tree;
    check(&(ordered = keys) == &ordered && ordered.begin()->m_key == 1 &&
          ordered.GetManager() == TypedVariantManager::GetDefault(), "tree iteration and retained registry");
    TypedVariantVectorMap second(&manager);
    second.SetVariant(9, 42);
    second.SetVariant(2, -8);
    check(&(ordered = second) == &ordered && ordered.begin()->m_key == 9 &&
          ordered.GetManager() == &manager && ordered.GetSize() == 2, "ordered copy");
    check(&(copy = ordered) == &copy && copy.begin()->first == 2 && copy.at(9).AsInt() == 42,
          "vector to tree");
    check(&(copy = std::move(tree)) == &copy && copy.GetManager() == &manager &&
          tree.GetSize() == 2 && !tree.at(8).type && copy.at(1).GetAs<int>() == &borrowed &&
          !std::strcmp(copy.at(8).AsString(), "hello"), "move clears source values but retains keys");
    const auto& alias = copy;
    copy = alias;
    check(copy.empty(), "host clears before iterating aliased source");

    auto& child = tree.at(8);
    child.type = 10;
    child.flags = 0x05000000;
    child.entries = std::make_shared<TypedVariantMap>();
    child.entries->SetVariant(2, -12);
    copy = tree;
    std::weak_ptr<TypedVariantMap> snapshot_owner = copy.at(8).entries;
    child.entries->SetVariant(2, 90);
    check(copy.at(8).AsMap()->at(2).AsInt() == -12, "nested copy is independent");
    const auto* moved = child.AsMap();
    copy = std::move(tree);
    check(snapshot_owner.expired() && copy.at(8).AsMap() == moved && !tree.at(8).entries,
          "move releases old children and transfers ownership");
}
} // namespace

int main() {
    defaults();
    native_payloads();
    attribute_assignment();
    conversions();
    containers();
    typed_buffers();
    assignments();
}
