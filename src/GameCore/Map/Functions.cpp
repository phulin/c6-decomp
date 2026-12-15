#include "GameCore/Map/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"

#include <stdexcept>

namespace GameCore::Map {

// Linux XP2 RVA 0x2a474d0
const Instance& GetInstance() {
    const auto* map = Context::Globals::GetMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a474e0
const Instance& Get() {
    const auto* map = Context::Globals::GetMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a474f0
const IInstance& GetInstance(const Interfaces::ICore* pkParent) {
    if (!pkParent) throw std::invalid_argument("map selection requires a core");
    if (pkParent->IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47510
const IInstance& Get(const Interfaces::ICore* pkParent) {
    if (!pkParent) throw std::invalid_argument("map selection requires a core");
    if (pkParent->IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47530
const IInstance& GetInstance(const Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47550
const IInstance& Get(const Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47570
Instance& EditInstance() {
    auto* map = Context::Globals::EditMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a47580
Instance& Edit() {
    auto* map = Context::Globals::EditMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a4f700
void UninitializeUtilities() {}

} // namespace GameCore::Map
