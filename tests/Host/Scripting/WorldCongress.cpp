#include "Host/Scripting/WorldCongress.hpp"

#include <cassert>
#include <cstring>
#include <map>
#include <set>
#include <string>

using namespace Host::Scripting::WorldCongress;

namespace {

// Rows and state for the queries the script makes.
struct Fixture final : Game {
    std::map<std::string, Hash> resolutions{
        {"WC_RES_WORLD_RELIGION", 101}, {"WC_RES_DIPLOVICTORY", 102}, {"WC_RES_LUXURY", 103}};
    std::vector<Resource> resources;
    std::map<Hash, Hash> resourceTypes;
    std::map<Hash, int> mapCounts;
    Hashes consumption;
    std::vector<Row> yields, buildings, districts, features, promotions;
    std::map<Hash, District> districtInfo;
    std::map<std::string, int> civicEras, techEras;
    std::optional<int> currentEra = 2;
    std::vector<Governor> governors;
    Hashes policies;
    std::set<std::pair<int, Hash>> unlocked, obsolete;
    std::vector<Government> governments;
    std::vector<Project> projects;
    Hashes classes;
    std::set<int> availableClasses;
    std::vector<Operation> operations;
    std::optional<int> religions = 1;
    bool diplomaticVictory = true;
    std::vector<int> alive;
    std::set<std::pair<int, int>> met;
    std::set<int> invalidPlayers;
    bool greatPeople = true;
    mutable int resourceScans = 0;

    std::optional<Hash> FindResolution(const char* type) const override {
        const auto it = resolutions.find(type);
        if (it == resolutions.end()) return std::nullopt;
        return it->second;
    }
    std::optional<Hash> FindResource(Hash type) const override {
        const auto it = resourceTypes.find(type);
        if (it == resourceTypes.end()) return std::nullopt;
        return it->second;
    }
    std::optional<District> FindDistrict(Hash hash) const override {
        const auto it = districtInfo.find(hash);
        if (it == districtInfo.end()) return std::nullopt;
        return it->second;
    }
    std::optional<int> CivicEraChronology(const char* civic) const override {
        const auto it = civicEras.find(civic);
        if (it == civicEras.end()) return std::nullopt;
        return it->second;
    }
    std::optional<int> TechEraChronology(const char* tech) const override {
        const auto it = techEras.find(tech);
        if (it == techEras.end()) return std::nullopt;
        return it->second;
    }
    std::optional<int> CurrentEraChronology() const override { return currentEra; }
    std::vector<Resource> Resources() const override {
        ++resourceScans;
        return resources;
    }
    Hashes ResourceConsumption() const override { return consumption; }
    std::vector<Row> Yields() const override { return yields; }
    std::vector<Row> Buildings() const override { return buildings; }
    std::vector<Governor> Governors() const override { return governors; }
    Hashes Policies() const override { return policies; }
    std::vector<Government> Governments() const override { return governments; }
    std::vector<Row> Districts() const override { return districts; }
    std::vector<Project> Projects() const override { return projects; }
    Hashes GreatPersonClasses() const override { return classes; }
    std::vector<Row> Features() const override { return features; }
    std::vector<Operation> UnitOperations() const override { return operations; }
    std::vector<Row> UnitPromotionClasses() const override { return promotions; }
    std::optional<int> ReligionCount() const override { return religions; }
    bool IsVictoryEnabled(const char* type) const override {
        assert(std::strcmp(type, "VICTORY_DIPLOMATIC") == 0);
        return diplomaticVictory;
    }
    int MapResourceCount(Hash hash) const override {
        const auto it = mapCounts.find(hash);
        return it == mapCounts.end() ? 0 : it->second;
    }
    std::vector<int> AliveMajors() const override { return alive; }
    bool HasDiplomacy(int player) const override { return !invalidPlayers.count(player); }
    bool HasMet(int player, int other) const override { return met.count({player, other}) != 0; }
    bool HasCulture(int player) const override { return !invalidPlayers.count(player); }
    bool IsPolicyUnlocked(int player, Hash policy) const override { return unlocked.count({player, policy}) != 0; }
    bool IsPolicyObsolete(int player, Hash policy) const override { return obsolete.count({player, policy}) != 0; }
    bool HasGreatPeople() const override { return greatPeople; }
    bool IsClassAvailable(int index) const override { return availableClasses.count(index) != 0; }
};

bool Equal(const std::optional<Hashes>& actual, const Hashes& expected) { return actual && *actual == expected; }

void CanUse() {
    Fixture game;
    game.resources = {{1, "RESOURCECLASS_LUXURY", 0, 0}, {2, "RESOURCECLASS_LUXURY", 1, 0},
                      {3, "RESOURCECLASS_STRATEGIC", 5, 5}};
    game.mapCounts = {{1, 4}, {3, 9}};
    Script script(game);
    const Hashes all{7, 101, 102, 103, 8};

    // A luxury needs both a positive frequency and a placement on the map.
    assert(Equal(script.CanUseResolutions(all), {7, 101, 102, 8}));
    game.mapCounts[2] = 1;
    assert(Equal(script.CanUseResolutions(all), {7, 101, 102, 103, 8}));
    // Admission is recomputed on every call, unlike the validation caches.
    game.religions = 0;
    game.diplomaticVictory = false;
    assert(Equal(script.CanUseResolutions(all), {7, 103, 8}));
    // Duplicates and order are preserved.
    assert(Equal(script.CanUseResolutions({103, 7, 103}), {103, 7, 103}));
    // A missing resolution row disables its check.
    game.resolutions.erase("WC_RES_WORLD_RELIGION");
    assert(Equal(script.CanUseResolutions({101}), {101}));
    // Without a game the religion query raises and the list is unchanged.
    game.resolutions["WC_RES_WORLD_RELIGION"] = 101;
    game.religions.reset();
    assert(!script.CanUseResolutions({7, 101}));
    assert(Equal(script.CanUseResolutions({7, 8}), {7, 8}));
    assert(Equal(script.Call("CanUseResolutions", -1, {102}), {}));
}

void Cached() {
    Fixture game;
    game.resources = {{1, "RESOURCECLASS_LUXURY", 1, 0}, {2, "RESOURCECLASS_LUXURY", 0, 3}};
    game.mapCounts = {{2, 1}};
    // Consumption rows by type hash: oil, a missing resource and coal.
    game.resourceTypes = {{1020, 20}, {1021, 21}};
    game.consumption = {1021, 1099, 1020};
    game.yields = {{30, "YIELD_FOOD"}, {31, "YIELD_FAITH"}, {32, "YIELD_PRODUCTION"}, {33, "YIELD_GOLD"}};
    game.buildings = {{40, "BUILDING_POWER_PLANT"}, {41, "BUILDING_MONUMENT"}, {42, "BUILDING_COAL_POWER_PLANT"},
                      {43, "BUILDING_FOSSIL_FUEL_POWER_PLANT"}};
    game.governors = {{50, nullptr}, {51, "TRAIT_X"}, {52, nullptr}};
    game.governments = {{60, {"SLOT_MILITARY", nullptr}}, {61, {"SLOT_ECONOMIC", "SLOT_WILDCARD", "SLOT_WILDCARD"}},
                        {62, {}}, {63, {"SLOT_WILDCARD"}}};
    game.projects = {{70, true, false}, {71, false, false}, {72, false, true}};
    game.features = {{80, "FEATURE_JUNGLE"}, {81, "FEATURE_ICE"}, {82, "FEATURE_MARSH"}, {83, "FEATURE_FOREST"}};
    game.operations = {{90, "OFFENSIVESPY", 5}, {91, "OFFENSIVESPY", 0}, {92, nullptr, 5}, {93, "DEFENSIVESPY", 5}};
    game.promotions = {{95, "PROMOTION_CLASS_SIEGE"}, {96, "PROMOTION_CLASS_SPY"}, {97, "PROMOTION_CLASS_RECON"}};
    Script script(game);
    const Hashes options{1, 2, 3};

    assert(Equal(script.Call("WC_Validate_LuxuryBan", 0, options), {2}));
    // Every consumed resource with a row is kept: Resources has no
    // PowerProvided column, so the script compares nil with 0.
    assert(Equal(script.Call("WC_Validate_PowerResourceBan", 0, options), {21, 20}));
    assert(Equal(script.Call("WC_Validate_YieldBan", 0, options), {31, 32, 33}));
    assert(Equal(script.Call("WC_Validate_PowerBuilding", 0, options), {40, 42, 43}));
    assert(Equal(script.Call("WC_ValidateGovernanceDoctrine", 0, options), {50, 52}));
    assert(Equal(script.Call("WC_Validate_WorldIdeology", 0, options), {61, 63}));
    assert(Equal(script.Call("WC_Validate_PublicWorks", 0, options), {70, 72}));
    assert(Equal(script.Call("WC_Validate_DeforestationFeature", 0, options), {80, 82, 83}));
    assert(Equal(script.Call("WC_Validate_ESPIONAGE_PACT", 0, options), {90}));
    assert(Equal(script.Call("WC_Validate_MILITARY_ADVISORY", 0, options), {95, 97}));

    // The lists are cached for the life of the script, even if empty.
    const int scans = game.resourceScans;
    game.mapCounts = {{1, 1}};
    game.yields.clear();
    game.projects.clear();
    assert(Equal(script.Call("WC_Validate_LuxuryBan", 0, options), {2}));
    assert(Equal(script.Call("WC_Validate_YieldBan", 1, options), {31, 32, 33}));
    assert(Equal(script.Call("WC_Validate_PublicWorks", 2, options), {70, 72}));
    assert(game.resourceScans == scans);
    // Resolution admission still reads the map on every call.
    assert(Equal(script.CanUseResolutions({103}), {103}));
    assert(game.resourceScans == scans + 1);

    // A fresh load starts with empty caches.
    Script reloaded(game);
    assert(Equal(reloaded.Call("WC_Validate_LuxuryBan", 0, options), {1}));
    assert(Equal(reloaded.Call("WC_Validate_YieldBan", 0, options), {}));
    assert(Equal(reloaded.Call("WC_Validate_PublicWorks", 0, options), {}));
}

void Players() {
    Fixture game;
    game.alive = {3, 0, 5};
    game.met = {{0, 5}, {3, 0}};
    Script script(game);
    for (const char* name : {"WC_Validate_BorderControl", "WC_Validate_MigrationTreaty", "WC_Validate_ArmsControlTreaty",
                             "WC_Validate_TradeTreaty", "WC_Validate_DiploVictory"}) {
        // Met players and the voter, in alive order. The input is ignored.
        assert(Equal(script.Call(name, 0, {77}), {0, 5}));
        assert(Equal(script.Call(name, 3, {}), {3, 0}));
        // A voter that is not an alive major still sees itself only if listed.
        assert(Equal(script.Call(name, 9, {}), {}));
        assert(!script.Call(name, 64, {77}));
    }
    // Players[id]:GetDiplomacy() is nil for an invalid player. HasMet on it
    // raises only once the loop reaches an alive major.
    game.invalidPlayers = {9};
    assert(!script.Call("WC_Validate_TradeTreaty", 9, {77}));
    game.alive.clear();
    assert(Equal(script.Call("WC_Validate_TradeTreaty", 9, {77}), {}));

    game.policies = {10, 11, 12};
    game.unlocked = {{0, 10}, {0, 11}, {1, 12}};
    game.obsolete = {{0, 10}};
    assert(Equal(script.Call("WC_Validate_PolicyTreaty", 0, {}), {11}));
    assert(Equal(script.Call("WC_Validate_PolicyTreaty", 1, {}), {12}));
    // Without a culture the handler still assigns its empty list.
    assert(Equal(script.Call("WC_Validate_PolicyTreaty", 9, {10}), {}));
    assert(!script.Call("WC_Validate_PolicyTreaty", -1, {10}));
    game.unlocked.insert({1, 10});
    assert(Equal(script.Call("WC_Validate_PolicyTreaty", 1, {}), {10, 12}));

    game.classes = {20, 21, 22};
    game.availableClasses = {0, 2};
    assert(Equal(script.Call("WC_Validate_Patronage", 0, {}), {20, 22}));
    game.availableClasses = {1};
    assert(Equal(script.Call("WC_Validate_Patronage", 0, {}), {21}));
    // Without great people the handler returns before assigning.
    game.greatPeople = false;
    assert(!script.Call("WC_Validate_Patronage", 0, {21}));
}

void Districts() {
    Fixture game;
    game.districts = {{1, "DISTRICT_CAMPUS"}, {2, "DISTRICT_AQUEDUCT"}, {3, "DISTRICT_PRESERVE"},
                      {4, "DISTRICT_CITY_CENTER"}, {5, "DISTRICT_GOVERNMENT"}};
    game.districtInfo = {{1, {1, "DISTRICT_CAMPUS", nullptr, "TECH_WRITING"}},
                         {3, {3, "DISTRICT_PRESERVE", "CIVIC_MYSTICISM", ""}},
                         {4, {4, "DISTRICT_CITY_CENTER", "", nullptr}},
                         {5, {5, "DISTRICT_GOVERNMENT", "CIVIC_STATE", "TECH_LATE"}}};
    game.civicEras = {{"CIVIC_MYSTICISM", 1}, {"CIVIC_STATE", 2}};
    game.techEras = {{"TECH_WRITING", 0}, {"TECH_LATE", 3}};
    Script script(game);

    // Both prerequisites must be no later than the current era.
    assert(Equal(script.Call("WC_Validate_UrbanDevelopment", 0, {}), {1, 3, 4}));
    game.currentEra = 3;
    assert(Equal(script.Call("WC_Validate_UrbanDevelopment", 0, {}), {1, 3, 4, 5}));
    game.currentEra = 0;
    assert(Equal(script.Call("WC_Validate_UrbanDevelopment", 0, {}), {1, 4}));
    // The district list is cached but the era check is not.
    game.districts.clear();
    assert(Equal(script.Call("WC_Validate_UrbanDevelopment", 0, {}), {1, 4}));
    // A missing era or prerequisite row raises before assignment.
    game.currentEra.reset();
    assert(!script.Call("WC_Validate_UrbanDevelopment", 0, {9}));
    game.currentEra = 3;
    game.techEras.erase("TECH_LATE");
    assert(!script.Call("WC_Validate_UrbanDevelopment", 0, {9}));
}

void Events() {
    Fixture game;
    Script script(game);
    assert(Script::Handles("CanUseResolutions"));
    assert(Script::Handles("WC_ValidateGovernanceDoctrine"));
    assert(Script::Handles("WC_Validate_GreatWorkObjects"));
    assert(!Script::Handles("WC_Validate_GovernanceDoctrine"));
    assert(!Script::Handles("CanUseResolution"));
    assert(!Script::Handles(nullptr));
    // The great work handler is empty and leaves the options unchanged.
    assert(!script.Call("WC_Validate_GreatWorkObjects", 0, {1, 2}));
    assert(!script.Call("WC_Validate_Unknown", 0, {1, 2}));
}

} // namespace

int main() {
    CanUse();
    Cached();
    Players();
    Districts();
    Events();
}
