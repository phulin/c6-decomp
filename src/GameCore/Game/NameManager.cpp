#include "GameCore/Game/NameManager.hpp"
#include "Collection/UnsortedUnique.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Espionage.hpp"

#include <algorithm>

namespace GameCore::Game {

namespace {
Simulation::Initialization::Initializer& naming_game(const NameManager& names) {
    auto* registry = static_cast<Simulation::Components::Game*>(names.parent);
    if (registry && registry->state) return registry->state->game;
    return names.world.grants.game;
}
}

// Linux XP2 RVA 0x29ff9a0
NameManager::NameManager(GameCore::City::Placement& owner, const Simulation::Components::NameCatalog& rows)
    : archive_id(GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_NAMEMANAGER}.GetBits()), world(owner), catalog(rows) {}

} // namespace GameCore::Game

namespace Simulation::Components {

NameCatalog LoadNameCatalog(const Rules::Catalog& db) {
    NameCatalog result;
    Rules::Query cities(db, "SELECT CivilizationType IS NULL, CivilizationType, LeaderType IS NULL, "
        "LeaderType, ContinentType IS NULL, ContinentType, CityName FROM CityNames ORDER BY SortIndex");
    const auto key = [](const Rules::Query& rows, int column) -> NameCatalog::Key {
        if (rows.Boolean(column)) return std::nullopt;
        return rows.Text(column + 1);
    };
    while (cities.Next())
        result.cities.push_back({key(cities, 0), key(cities, 2), key(cities, 4), cities.Text(6)});
    Rules::Query capitals(db, "SELECT CivilizationType, LeaderType, COALESCE(CapitalName, '') "
        "FROM CivilizationLeaders ORDER BY rowid");
    while (capitals.Next())
        result.capitals.push_back({capitals.Text(0), capitals.Text(1), capitals.Text(2)});
    Rules::Query civs(db, "SELECT CivilizationType, RandomCityNameDepth FROM Civilizations ORDER BY rowid");
    while (civs.Next()) result.civilizations.push_back({civs.Text(0), civs.Integer(1)});
    Rules::Query continents(db, "SELECT ContinentType FROM Continents ORDER BY rowid");
    while (continents.Next()) result.continents.push_back(continents.Text(0));
    Rules::Query units(db, "SELECT NameType IS NULL, NameType, TextKey IS NULL, TextKey FROM UnitNames ORDER BY ID");
    while (units.Next()) result.unit_names.emplace_back(key(units, 0), key(units, 2));
    return result;
}

namespace {
using Part = std::pair<Hash, std::string>;

// ASL's sort at 0x29ffc90 partitions equal hashes into the middle. Their
// resulting order determines which localization key a given draw selects.
void sort_parts(std::span<Part> rows, std::size_t budget) {
    const auto n = rows.size();
    if (n <= 32) {
        std::ranges::stable_sort(rows, {}, &Part::first);
        return;
    }
    if (!budget) {
        std::ranges::make_heap(rows, {}, &Part::first);
        std::ranges::sort_heap(rows, {}, &Part::first);
        return;
    }
    const auto median = [&](std::size_t a, std::size_t b, std::size_t c) {
        if (rows[b].first < rows[a].first) std::swap(rows[a], rows[b]);
        if (rows[c].first < rows[b].first) std::swap(rows[b], rows[c]);
        if (rows[b].first < rows[a].first) std::swap(rows[a], rows[b]);
    };
    const auto mid = n / 2, end = n - 1, step = n / 8;
    if (end > 40) {
        median(0, step, 2 * step);
        median(mid - step, mid, mid + step);
        median(end - 2 * step, end - step, end);
        median(step, mid, end - step);
    } else {
        median(0, mid, end);
    }

    const Hash pivot = rows[mid].first;
    auto lo = mid, hi = mid + 1;
    while (lo && rows[lo - 1].first == pivot) --lo;
    while (hi < n && rows[hi].first == pivot) ++hi;
    auto left = lo, right = hi;
    for (;;) {
        while (right < n && rows[right].first >= pivot) {
            if (rows[right].first == pivot) std::swap(rows[hi++], rows[right]);
            ++right;
        }
        while (left && rows[left - 1].first <= pivot) {
            --left;
            if (rows[left].first == pivot) std::swap(rows[--lo], rows[left]);
        }
        if (!left && right == n) break;
        if (!left) {
            if (right != hi) std::swap(rows[lo], rows[hi]);
            ++hi;
            std::swap(rows[lo++], rows[right++]);
        } else if (right == n) {
            --lo;
            if (--left != lo) std::swap(rows[left], rows[lo]);
            std::swap(rows[lo], rows[--hi]);
        } else {
            std::swap(rows[--left], rows[right++]);
        }
    }
    budget = budget / 2 + budget / 4;
    sort_parts(rows.first(lo), budget);
    sort_parts(rows.subspan(hi), budget);
}
} // namespace

}

namespace GameCore::Game {

// Linux XP2 RVA 0x29ffad0
void NameManager::Initialize(GameCore::Game::IInstance* owner) {
    parent = owner;
    skip_continent_searches = std::ranges::none_of(catalog.cities, [](const auto& row) {
        return row.continent.has_value();
    });
    used.clear();
    for (const auto& [type, key] : catalog.unit_names)
        if (type && key) unit_parts.emplace_back(GameCore::Utilities::MakeHash(type->c_str()), *key);
    Simulation::Components::sort_parts(unit_parts, unit_parts.size());
}

// Linux XP2 RVA 0x29ffca0
void NameManager::Uninitialize() {
    used.clear();
    unit_parts.clear();
    skip_continent_searches = false;
}

// Linux XP2 RVA 0x29ffd10
void NameManager::Reset() {
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x29ffd40
void NameManager::GenerateCityName(Simulation::Components::Id owner, bool capital, Simulation::PlotCoord location, std::string& name) {
    auto& game = naming_game(*this);
    const auto& slot = game.GetConfiguration(owner);
    Key continent;
    if (const auto* plot = game.map ? game.map->GetPlot(location) : nullptr) {
        const Simulation::Components::Id index = world.plots.at(plot->index).continent;
        if (index >= 0 && static_cast<std::size_t>(index) < catalog.continents.size())
            continent = catalog.continents[index];
    }
    Simulation::Components::Id depth = 10;
    for (const auto& civ : catalog.civilizations) {
        if (GameCore::Utilities::MakeHash(civ.type.c_str()) == slot.civilization) {
            depth = civ.random_depth;
            break;
        }
    }
    if (!GenerateCityName(slot.civilization_name, slot.leader_name, continent, capital, depth, name))
        name = "LOC_CITY_NAME_BLANK";
}

// Linux XP2 RVA 0x29ffe40
bool NameManager::GenerateCityName(const Key& civilization, const Key& leader, const Key& continent,
                                   bool capital, Simulation::Components::Id depth, std::string& name) {
    if (!FindCapitalCityName(capital, civilization, leader, name)) {
        Names names;
        GetPossibleCityNames(civilization, leader, continent, names);
        RemoveDuplicates(names);
        RemoveCityNamesInUse(names);
        if (!PickWeightedRandomName(names, depth, name) &&
            !GetFirstUnusedCivilizationCityName(continent, name)) return false;
    }
    MarkCityNamedAsUsed(name);
    return true;
}

// Linux XP2 RVA 0x29fff70
bool NameManager::FindCapitalCityName(bool capital, const Key& civilization, const Key& leader,
                                      std::string& name) const {
    if (!capital || !civilization || civilization->empty() || !leader || leader->empty()) return false;
    std::string candidate;
    for (const auto& row : catalog.capitals) {
        if (row.civilization == *civilization && row.leader == *leader) {
            candidate = row.name;
            break;
        }
    }
    if (candidate.empty()) {
        for (const auto& row : catalog.capitals) {
            if (row.civilization == *civilization) {
                candidate = row.name;
                break;
            }
        }
    }
    if (CityNameWasUsed(candidate)) return false;
    name = candidate;
    return true;
}

// Linux XP2 RVA 0x2a00150
void NameManager::MarkCityNamedAsUsed(const std::string& name) {
    if (!CityNameWasUsed(name)) used.push_back(name);
}

// Linux XP2 RVA 0x2a00190
void NameManager::GetPossibleCityNames(const Key& civilization, const Key& leader,
                                       const Key& continent, Names& names) const {
    const auto matches = [&](const auto& row) {
        return civilization && row.civilization == civilization && (!row.leader || row.leader == leader);
    };
    if (!skip_continent_searches) {
        for (const auto& row : catalog.cities)
            if (matches(row) && (!row.continent || row.continent == continent)) names.push_back(row.name);
        for (const auto& row : catalog.cities)
            if (!row.civilization && !row.leader && (!row.continent || row.continent == continent))
                names.push_back(row.name);
    }
    for (const auto& row : catalog.cities)
        if (matches(row)) names.push_back(row.name);
}

// Linux XP2 RVA 0x2a00460
void NameManager::RemoveDuplicates(Names& names) const {
    if (names.empty()) return;
    auto* first = names.data();
    auto* end = Collection::UnsortedUnique(first, first + names.size());
    names.erase(names.begin() + (end - first), names.end());
}

// Linux XP2 RVA 0x2a004b0
void NameManager::RemoveCityNamesInUse(Names& names) const {
    std::erase_if(names, [&](const auto& name) { return CityNameWasUsed(name); });
}

// Linux XP2 RVA 0x2a00500
bool NameManager::PickWeightedRandomName(Names& names, Simulation::Components::Id depth, std::string& name) {
    if (depth <= 0) return false;
    if (names.size() > static_cast<std::size_t>(depth)) names.resize(depth);
    return PickWeightedRandomName(names, name);
}

// Linux XP2 RVA 0x2a00560
bool NameManager::CanUseUnusedCivilizationCityNames() const { return true; }

// Linux XP2 RVA 0x2a00570
bool NameManager::GetFirstUnusedCivilizationCityName(const Key& continent, std::string& name) const {
    const auto first = [&](auto matches) {
        for (const auto& row : catalog.cities) {
            if (matches(row) && !CityNameWasUsed(row.name)) {
                name = row.name;
                return true;
            }
        }
        return false;
    };
    if (!skip_continent_searches && continent &&
        first([&](const auto& row) { return row.continent == continent; })) return true;
    const auto& game = naming_game(*this);
    std::vector<Simulation::Components::Hash> majors;
    for (Simulation::Components::Id owner : game.GetWasEverAliveMajors()) majors.push_back(game.GetConfiguration(owner).civilization);
    for (const auto& civ : catalog.civilizations) {
        const Simulation::Components::Hash hash = GameCore::Utilities::MakeHash(civ.type.c_str());
        if (std::ranges::find(majors, hash) != majors.end()) continue;
        if (first([&](const auto& row) { return row.civilization == civ.type; })) return true;
    }
    return first([](const auto&) { return true; });
}

// Linux XP2 RVA 0x2a00980
bool NameManager::CityNameWasUsed(const std::string& name) const {
    return !name.empty() && std::ranges::find(used, name) != used.end();
}

// Linux XP2 RVA 0x2a00aa0
void NameManager::MarkCityNamedAsUnused(const std::string& name) {
    if (name.empty()) return;
    const auto found = std::ranges::find(used, name);
    if (found != used.end()) used.erase(found);
}

// Linux XP2 RVA 0x2a00b40
bool NameManager::PickWeightedRandomName(const Names& names, std::string& name) {
    if (names.empty()) return false;
    GameCore::Utilities::WeightedVector<std::uint32_t, 25> choices;
    const auto count = static_cast<std::uint32_t>(names.size());
    choices.items.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i)
        choices.items.push_back({i, static_cast<std::int32_t>(count - i)});
    const auto index = choices.ChooseByWeight(
        [this](std::uint16_t bound, const char*) { return naming_game(*this).GetRandNum(bound); }, nullptr);
    name = names[index];
    return true;
}

// Linux XP2 RVA 0x29ff870
const NameManager* NameManager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const NameManager*>(game.GetComponentByIndex(game.name_manager_index));
}

// Linux XP2 RVA 0x29ff890
NameManager* NameManager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<NameManager*>(game.EditComponentByIndex(game.name_manager_index));
}

// Linux XP2 RVA 0x29ff8b0
void NameManager::RegisterComponent(Simulation::Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc factory) {
    game.name_manager_index = game.RegisterComponent(name, std::move(factory));
    game.name_manager_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x29ff930
std::unique_ptr<NameManager> NameManager::CreateComponent(GameCore::City::Placement& world, const Simulation::Components::NameCatalog& rows) {
    return std::make_unique<NameManager>(world, rows);
}

// Linux XP2 RVA 0x2a00c30
bool NameManager::GetUnitNamePart(const Unit&, Simulation::Components::Hash part, std::string& out, Simulation::Weighted::Roll roll) {
    using Part = decltype(unit_parts)::value_type;
    // Linux XP2 RVA 0x2a01e30
    const auto less = [](const Part& lhs, const Part& rhs) { return lhs.first < rhs.first; };
    const auto range = std::ranges::equal_range(unit_parts, Part{part, {}}, less);
    const auto count = static_cast<std::uint16_t>(range.size());
    if (!count) return false;
    out = range[roll(count, "NameManager::GetUnitNamePart")].second;
    return true;
}

} // namespace GameCore::Game

namespace Simulation::Components {

namespace {
constexpr Hash rock_band = 0xf3d8b4e2, monk = 0xf8a352ea, vampire = 0x0d3ca786, gdr = 0x7c2e488b;
constexpr Hash ranged = 0x99e11a9f, siege = 0x1ccacbf9, recon = 0x30fa72c3;
constexpr Hash light_cavalry = 0xf056b486, heavy_cavalry = 0x15780fde;

Hash promotion_class(const Initialization::UnitType* type) {
    return type ? GameCore::Utilities::MakeHash(type->promotion_class.c_str()) : Initialization::none;
}
} // namespace

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a00d20
Simulation::Components::Hash NameManager::GetUnitNamePrefix(const Unit& unit) {
    switch (Simulation::Components::promotion_class(world.grants.FindUnitDefinition(unit.GetType()))) {
    case Simulation::Components::rock_band: return 0x5bf076e1;
    case Simulation::Components::monk: return 0x3c911ac4;
    case Simulation::Components::vampire: return 0xcf985825;
    case Simulation::Components::gdr: return 0x689c153d;
    default: return 0x5ec7dee4;
    }
}

// Linux XP2 RVA 0x2a00da0
Simulation::Components::Hash NameManager::GetUnitNameSuffix(const Unit& unit) {
    const auto* type = world.grants.FindUnitDefinition(unit.GetType());
    constexpr Simulation::Components::Hash all = 0x5f1e0fcd;
    if (!type) return all;
    if (type->domain == 0) return 0x1968f1d9; // Naval
    if (type->domain == 1) return 0xd866c6eb; // Air
    if (type->domain != 2) return all;
    switch (Simulation::Components::promotion_class(type)) {
    case Simulation::Components::rock_band: return 0x9558e8d2;
    case Simulation::Components::monk: return 0x7e225b79;
    case Simulation::Components::vampire: return 0xb914a956;
    case Simulation::Components::gdr: return 0x6945c414;
    case Simulation::Components::ranged:
    case Simulation::Components::siege: return 0xba51fd63;
    case Simulation::Components::recon: return 0x597a3134;
    case Simulation::Components::light_cavalry:
    case Simulation::Components::heavy_cavalry: return 0x61ad12f2;
    default: return all;
    }
}

// Linux XP2 RVA 0x2a00eb0
bool NameManager::GenerateUnitName(const Unit& unit, Simulation::Components::Hash prefix, Simulation::Components::Hash suffix,
                                   std::string& out, Simulation::Weighted::Roll roll) {
    const bool band = Simulation::Components::promotion_class(world.grants.FindUnitDefinition(unit.GetType())) == Simulation::Components::rock_band;
    std::string first, last;
    if (!GetUnitNamePart(unit, prefix, first, roll) || !GetUnitNamePart(unit, suffix, last, roll))
        return false;
    out = band ? "{LOC_BANDNAME_BASE_TEMPLATE" : "{LOC_UNITNAME_BASE_TEMPLATE";
    out += " << {" + first + "} << {" + last + "}}";
    return true;
}

// Linux XP2 RVA 0x2a01040
bool NameManager::GenerateUnitName(const Unit& unit, std::string& out, Simulation::Weighted::Roll roll) {
    const auto prefix = GetUnitNamePrefix(unit);
    const auto suffix = GetUnitNameSuffix(unit);
    return GenerateUnitName(unit, prefix, suffix, out, roll);
}

bool NameManager::NameUnnamedVeteran(GameCore::Unit::Experience& xp) {
    if (xp.GetVeteranName() != -1 || !xp.unit.veteran_name.empty()) return false;
    std::string name;
    if (!GenerateUnitName(xp.unit, name, [this](std::uint16_t bound, const char*) {
        return naming_game(*this).GetRandNum(bound);
    })) return false;
    // Generated text has no citizen table index. Store it before the setter reports the change.
    xp.unit.veteran_name = std::move(name);
    xp.SetVeteranName(-1);
    return true;
}

// Linux XP2 RVA 0x2a02570
// Linux XP2 RVA 0x2a025b0
NameManager::~NameManager() = default;

} // namespace GameCore::Game
