#include "c6/game_name_manager.hpp"
#include "c6/blocking.hpp"
#include "c6/found_city.hpp"
#include "c6/rules_catalog.hpp"
#include "c6/utilities_weighted_vector.hpp"

#include <algorithm>

namespace c6::components {

// Linux XP2 RVA 0x29ff9a0
NameManager::NameManager(found_city::World& owner, const NameCatalog& rows)
    : archive_id(NotificationTarget{-1, 0x47, 0}.GetBits()), world(owner), catalog(rows) {}

NameCatalog LoadNameCatalog(const rules::Catalog& db) {
    NameCatalog result;
    rules::Query cities(db, "SELECT CivilizationType IS NULL, CivilizationType, LeaderType IS NULL, "
        "LeaderType, ContinentType IS NULL, ContinentType, CityName FROM CityNames ORDER BY SortIndex");
    const auto key = [](const rules::Query& rows, int column) -> NameCatalog::Key {
        if (rows.Boolean(column)) return std::nullopt;
        return rows.Text(column + 1);
    };
    while (cities.Next())
        result.cities.push_back({key(cities, 0), key(cities, 2), key(cities, 4), cities.Text(6)});
    rules::Query capitals(db, "SELECT CivilizationType, LeaderType, COALESCE(CapitalName, '') "
        "FROM CivilizationLeaders ORDER BY rowid");
    while (capitals.Next())
        result.capitals.push_back({capitals.Text(0), capitals.Text(1), capitals.Text(2)});
    rules::Query civs(db, "SELECT CivilizationType, RandomCityNameDepth FROM Civilizations ORDER BY rowid");
    while (civs.Next()) result.civilizations.push_back({civs.Text(0), civs.Integer(1)});
    rules::Query continents(db, "SELECT ContinentType FROM Continents ORDER BY rowid");
    while (continents.Next()) result.continents.push_back(continents.Text(0));
    rules::Query units(db, "SELECT NameType IS NULL, NameType, TextKey IS NULL, TextKey FROM UnitNames ORDER BY ID");
    while (units.Next()) result.unit_names.emplace_back(key(units, 0), key(units, 2));
    return result;
}

// Linux XP2 RVA 0x29ffad0
void NameManager::Initialize() {
    skip_continent_searches = std::ranges::none_of(catalog.cities, [](const auto& row) {
        return row.continent.has_value();
    });
    used.clear();
    for (const auto& [type, key] : catalog.unit_names)
        if (type && key) unit_parts.emplace_back(initialization::MakeHash(type->c_str()), *key);
    std::ranges::stable_sort(unit_parts, {}, &decltype(unit_parts)::value_type::first);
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
    Initialize();
}

void NameManager::BindFounding() {
    world.mark_name = [this](const std::string& name) { MarkCityNamedAsUsed(name); };
    world.generate_name = [this](Id owner, bool capital, PlotCoord location) {
        std::string name;
        GenerateCityName(owner, capital, location, name);
        return name;
    };
}

// Linux XP2 RVA 0x29ffd40
void NameManager::GenerateCityName(Id owner, bool capital, PlotCoord location, std::string& name) {
    auto& game = world.grants.game;
    const auto& slot = game.GetConfiguration(owner);
    Key continent;
    if (const auto* plot = game.map ? game.map->GetPlot(location) : nullptr) {
        const Id index = world.plots.at(plot->index).continent;
        if (index >= 0 && static_cast<std::size_t>(index) < catalog.continents.size())
            continent = catalog.continents[index];
    }
    Id depth = 10;
    for (const auto& civ : catalog.civilizations) {
        if (initialization::MakeHash(civ.type.c_str()) == slot.civilization) {
            depth = civ.random_depth;
            break;
        }
    }
    if (!GenerateCityName(slot.civilization_name, slot.leader_name, continent, capital, depth, name))
        name = "LOC_CITY_NAME_BLANK";
}

// Linux XP2 RVA 0x29ffe40
bool NameManager::GenerateCityName(const Key& civilization, const Key& leader, const Key& continent,
                                   bool capital, Id depth, std::string& name) {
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
void NameManager::RemoveDuplicates(Names&) const {
    // XP2 UnsortedUnique (0x2a02200) sorts and compares addresses of distinct
    // vector slots (0x2a043e0), so even repeated text survives in input order.
}

// Linux XP2 RVA 0x2a004b0
void NameManager::RemoveCityNamesInUse(Names& names) const {
    std::erase_if(names, [&](const auto& name) { return CityNameWasUsed(name); });
}

// Linux XP2 RVA 0x2a00500
bool NameManager::PickWeightedRandomName(Names& names, Id depth, std::string& name) {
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
    const auto& game = world.grants.game;
    std::vector<Hash> majors;
    for (Id owner : game.GetWasEverAliveMajors()) majors.push_back(game.GetConfiguration(owner).civilization);
    for (const auto& civ : catalog.civilizations) {
        const Hash hash = initialization::MakeHash(civ.type.c_str());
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
    weighted::WeightedVector<std::uint32_t, 25> choices;
    const auto count = static_cast<std::uint32_t>(names.size());
    choices.items.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i)
        choices.items.push_back({i, static_cast<std::int32_t>(count - i)});
    const auto index = choices.ChooseByWeight(
        [this](std::uint16_t bound, const char*) { return world.grants.game.GetRandNum(bound); }, nullptr);
    name = names[index];
    return true;
}

} // namespace c6::components

#if 0 // XP2 scaffold
// GameCore::Game::NameManager
// XP2 pending 0x2a02570
GameCore::Game::NameManager::~NameManager() {
    throw "TODO: reconstruct 0x2a02570";
}
// XP2 pending 0x2a025b0
GameCore::Game::NameManager::~NameManager() {
    throw "TODO: reconstruct 0x2a025b0";
}
// XP2 pending 0x29ff870
const GameCore::Game::NameManager & GameCore::Game::NameManager::Get() {
    throw "TODO: reconstruct 0x29ff870";
}
// XP2 pending 0x29ff890
GameCore::Game::NameManager & GameCore::Game::NameManager::Edit() {
    throw "TODO: reconstruct 0x29ff890";
}
// XP2 pending 0x29ff8b0
void GameCore::Game::NameManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x29ff8b0";
}
// XP2 pending 0x29ff930
GameCore::Game::NameManager * GameCore::Game::NameManager::CreateComponent() {
    throw "TODO: reconstruct 0x29ff930";
}
// XP2 pending 0x2a00c30
bool GameCore::Game::NameManager::GetUnitNamePart(const GameCore::Unit::Instance &, uint uiPart, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    throw "TODO: reconstruct 0x2a00c30";
}
// XP2 pending 0x2a00d20
uint GameCore::Game::NameManager::GetUnitNamePrefix(const GameCore::Unit::Instance & unit) {
    throw "TODO: reconstruct 0x2a00d20";
}
// XP2 pending 0x2a00da0
uint GameCore::Game::NameManager::GetUnitNameSuffix(const GameCore::Unit::Instance & unit) {
    throw "TODO: reconstruct 0x2a00da0";
}
// XP2 pending 0x2a00eb0
bool GameCore::Game::NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, uint uiUnitNamePrefix, uint uiUnitNameSuffix, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    throw "TODO: reconstruct 0x2a00eb0";
}
// XP2 pending 0x2a01040
bool GameCore::Game::NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    throw "TODO: reconstruct 0x2a01040";
}
#endif // XP2 scaffold
