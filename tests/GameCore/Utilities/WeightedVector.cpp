#include "GameCore/Utilities/WeightedVectorStream.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include <sstream>

#include <stdexcept>
#include <string_view>
#include <type_traits>

namespace {
using namespace Simulation::Weighted;
using GameCore::Utilities::WeightedVector;

template<class V>
auto value(int n) {
    using T = typename V::Value;
    if constexpr (std::is_same_v<T, std::string>) return std::to_string(n);
    else if constexpr (std::is_same_v<T, const char*>) return n == 1 ? "first" : "second";
    else return static_cast<T>(n);
}

template<class V>
void sum(const char* rva) {
    V v;
    if (v.GetTotalWeight()) throw std::runtime_error(rva);
    v.items = {{value<V>(1), INT32_MAX}, {value<V>(2), 1}};
    if (v.GetTotalWeight() != INT32_MIN) throw std::runtime_error(rva);
    v.items.back().weight = -4;
    if (v.GetTotalWeight() != INT32_MAX - 4) throw std::runtime_error(rva);
}

template<class V>
void weighted(const char* rva) {
    V v;
    int draws = 0;
    auto draw = [&](std::uint16_t bound, const char* label) {
        if (label != rva || bound != (draws ? 3 : 0)) throw std::runtime_error(rva);
        return draws++ == 1 ? 1 : 2;
    };
    if (v.ChooseByWeight(draw, rva) != typename V::Value{}) throw std::runtime_error(rva);
    v.items = {{value<V>(1), 2}, {value<V>(2), 65537}};
    if (v.ChooseByWeight(draw, rva) != value<V>(1) || v.ChooseByWeight(draw, rva) != value<V>(2) ||
        draws != 3) throw std::runtime_error(rva);
    v.items = {{value<V>(1), 0}, {value<V>(2), 0}};
    if (v.ChooseByWeight([](auto, auto) { return 0; }, rva) != value<V>(2)) throw std::runtime_error(rva);
}

template<class V>
void uniform(const char* rva) {
    V v;
    v.items = {{value<V>(1), 1000}, {value<V>(2), 0}};
    int draws = 0;
    const auto chosen = v.ChooseAtRandom([&](auto bound, auto label) {
        if (bound != 2 || label != rva) throw std::runtime_error(rva);
        ++draws;
        return 1;
    }, rva);
    if (chosen != value<V>(2) || v.items.size() != 2 || draws != 1) throw std::runtime_error(rva);
}

template<class V>
void remove(const char* rva) {
    V v;
    v.items = {{value<V>(1), 2}, {value<V>(2), 0}, {value<V>(3), 4}};
    const auto selected = v.RemoveAtRandom([&](auto bound, auto label) {
        if (bound != 3 || label != rva) throw std::runtime_error(rva);
        return 1;
    }, rva);
    if (selected != value<V>(2) || v.items.size() != 2 || v.items[0].value != value<V>(1) ||
        v.items[1].value != value<V>(3) || v.items[1].weight != 4) throw std::runtime_error(rva);
}

void player_stream() {
    using Player = GameCore::PlayerTypes;
    using Row = WeightedVector<Player, 1>::WeightedElement;
    GameCore::AI::ValueManager definitions{};
    std::stringstream bytes;
    Serialization::OStream out{bytes, definitions, {}};
    const Row first{Player{-1}, 0x12345678}, second{Player{7}, -3};
    if (&(out << first << second) != &out ||
        bytes.str() != std::string("\xff\xff\xff\xff\x78\x56\x34\x12\x07\0\0\0\xfd\xff\xff\xff", 16))
        throw std::runtime_error("weighted player bytes");
    Serialization::IStream in{bytes, definitions, {}};
    Row a{}, b{};
    if (&(in >> a >> b) != &in || a.value != first.value || a.weight != first.weight ||
        b.value != second.value || b.weight != second.weight)
        throw std::runtime_error("weighted player fields");
    std::istringstream truncated(bytes.str().substr(0, 4));
    truncated.exceptions(std::ios::failbit);
    Serialization::IStream partial{truncated, definitions, {}};
    try {
        partial >> b;
        throw std::runtime_error("missing weight accepted");
    } catch (const std::ios_base::failure&) {
        if (b.value != first.value || b.weight != second.weight)
            throw std::runtime_error("weighted player read order");
    }
}
}

int main() {
    player_stream();
    sum<WeightedVector<Civic, 1>>("0x2980620");
    sum<WeightedVector<Direction, 1>>("0x2976860");
    weighted<WeightedVector<Direction, 1>>("0x29748a0");
    remove<WeightedVector<Discussion, 1>>("0x2c4fa30");
    sum<WeightedVector<District, 1>>("0x2bea640");
    remove<WeightedVector<District, 1>>("0x2c9a690");
    weighted<WeightedVector<District, 1>>("0x2bea460");
    remove<WeightedVector<GreatPersonClass, 1>>("0x2c97140");
    uniform<WeightedVector<NamedDesert, 1>>("0x2df2b10");
    uniform<WeightedVector<NamedLake, 1>>("0x2df2d80");
    uniform<WeightedVector<NamedMountain, 1>>("0x2df2c40");
    uniform<WeightedVector<NamedOcean, 1>>("0x2df2ec0");
    uniform<WeightedVector<NamedSea, 1>>("0x2df3000");
    uniform<WeightedVector<NamedVolcano, 1>>("0x2dd96f0");
    sum<WeightedVector<Tech, 1>>("0x2a316f0");
    remove<WeightedVector<Unit, 1>>("0x2c987b0");
    uniform<WeightedVector<const char*, 1>>("0x294d280");
    sum<WeightedVector<std::int32_t, 20>>("0x2b08f80");
    weighted<WeightedVector<std::int32_t, 20>>("0x2b07ad0");
    sum<WeightedVector<std::string, 1>>("0x29ff330");
    weighted<WeightedVector<std::string, 1>>("0x29feea0");
    sum<WeightedVector<std::uint32_t, 1>>("0x29feb50");
    weighted<WeightedVector<std::uint32_t, 1>>("0x29fca20");
    sum<WeightedVector<std::uint32_t, 25>>("0x2a04860");
    weighted<WeightedVector<std::uint32_t, 25>>("0x2a024d0");
}
