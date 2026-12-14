#include "c6/research/research_catalog.hpp"
#include "c6/initialization/starting_grants.hpp"

#include <charconv>
#include <map>
#include <set>
#include <stdexcept>

namespace c6::civics {

// Linux XP2 RVA 0x21ef1a0
void Civic::SetCivicType(const char* name) {
    type_name = name ? name : "";
    hash = name ? initialization::MakeHash(type_name.c_str()) : 0;
}

} // namespace c6::civics

namespace c6::research {

// Linux XP2 RVA 0x2219620
void Technology::SetTechnologyType(const char* name) {
    type_name = name ? name : "";
    hash = name ? initialization::MakeHash(type_name.c_str()) : 0;
}

namespace catalog {

// Linux XP2 RVA 0x2219660
Entry<Technology> BuildTechnology(const rules::Query& row) {
    Entry<Technology> entry{0, Technology::Create(), {}};
    auto& definition = entry.definition;
    entry.row_id = row.Integer(0);
    definition.SetDatabaseRowId(entry.row_id);
    definition.SetAdvisorType(row.IsNull(1) ? nullptr : row.Text(1).c_str());
    definition.SetIsBarbarianFree(row.Boolean(2));
    definition.SetCost(row.Integer(3));
    definition.SetIsCritical(row.Boolean(4));
    definition.SetDescription(row.IsNull(5) ? nullptr : row.Text(5).c_str());
    definition.SetIsEmbarkAll(row.Boolean(6));
    definition.SetEmbarkUnitType(row.IsNull(7) ? nullptr : row.Text(7).c_str());
    entry.era = row.Text(8);
    definition.SetEraType(entry.era.c_str());
    definition.SetName(row.Text(9).c_str());
    definition.SetIsRepeatable(row.Boolean(10));
    definition.SetTechnologyType(row.Text(11).c_str());
    definition.SetUITreeRow(row.IsNull(12) ? std::nullopt : std::optional{row.Integer(12)});
    return entry;
}

// Linux XP2 RVA 0x21ef2e0
Entry<civics::Civic> BuildCivic(const rules::Query& row) {
    Entry<civics::Civic> entry{0, civics::Civic::Create(), {}};
    auto& definition = entry.definition;
    entry.row_id = row.Integer(0);
    definition.SetDatabaseRowId(entry.row_id);
    definition.SetAdvisorType(row.IsNull(1) ? nullptr : row.Text(1).c_str());
    definition.SetIsBarbarianFree(row.Boolean(2));
    definition.SetCivicType(row.Text(3).c_str());
    definition.SetCost(row.Integer(4));
    definition.SetDescription(row.IsNull(5) ? nullptr : row.Text(5).c_str());
    definition.SetIsEmbarkAll(row.Boolean(6));
    definition.SetEmbarkUnitType(row.IsNull(7) ? nullptr : row.Text(7).c_str());
    entry.era = row.Text(8);
    definition.SetEraType(entry.era.c_str());
    definition.SetName(row.Text(9).c_str());
    definition.SetIsRepeatable(row.Boolean(10));
    definition.SetUITreeRow(row.IsNull(11) ? std::nullopt : std::optional{row.Integer(11)});
    return entry;
}

// Linux XP2 RVA 0x2219b00
Extension BuildTechnologyXP2(const rules::Query& row) {
    Extension entry;
    entry.row_id = row.Integer(0);
    entry.hidden = row.Boolean(1);
    entry.random_prereqs = row.Boolean(2);
    entry.type = row.Text(3);
    entry.hash = initialization::MakeHash(entry.type.c_str());
    return entry;
}

// Linux XP2 RVA 0x21ef850
Extension BuildCivicXP2(const rules::Query& row) {
    Extension entry;
    entry.row_id = row.Integer(0);
    entry.type = row.Text(1);
    entry.hash = initialization::MakeHash(entry.type.c_str());
    entry.hidden = row.Boolean(2);
    entry.random_prereqs = row.Boolean(3);
    return entry;
}

// Linux XP2 RVA 0x2219920
Prerequisite BuildTechnologyPrereq(const rules::Query& row) {
    Prerequisite entry;
    entry.row_id = row.Integer(0);
    entry.prerequisite = row.Text(1);
    entry.type = row.Text(2);
    return entry;
}

// Linux XP2 RVA 0x21ef640
Prerequisite BuildCivicPrereq(const rules::Query& row) {
    return {row.Integer(0), row.Text(1), row.Text(2)};
}

// Linux XP2 RVA 0x2219a00
RandomCost BuildTechnologyRandomCost(const rules::Query& row) {
    RandomCost entry;
    entry.row_id = row.Integer(0);
    entry.cost = row.Integer(1);
    entry.type = row.Text(2);
    return entry;
}

// Linux XP2 RVA 0x21ef740
RandomCost BuildCivicRandomCost(const rules::Query& row) {
    return {row.Integer(0), row.Text(1), row.Integer(2)};
}

} // namespace catalog

namespace {

// Local adapter for the export's unique, non-null type keys. Keep the row
// order for all one-to-many relationships, including random cost candidates.
using Index = std::map<std::string, std::int32_t>;

std::int32_t resolve(const Index& index, const std::string& type) {
    const auto found = index.find(type);
    if (found == index.end()) throw std::runtime_error("unknown research reference " + type);
    return found->second;
}

struct Tables {
    const char* base;
    const char* extensions;
    const char* prerequisites;
    const char* costs;
    catalog::Extension (*extension)(const rules::Query&);
    catalog::Prerequisite (*prerequisite)(const rules::Query&);
    catalog::RandomCost (*cost)(const rules::Query&);
};

template<class Definition, class Era>
void load(const rules::Catalog& db, const Index& eras, std::vector<Definition>& rows,
          std::vector<Era>& groups, std::vector<std::int32_t> Era::* members,
          catalog::Entry<Definition> (*build)(const rules::Query&), const Tables& tables) {
    Index by_name;
    std::set<std::uint32_t> hashes;
    rules::Query base(db, tables.base);
    while (base.Next()) {
        auto entry = build(base);
        auto& definition = entry.definition;
        const auto id = static_cast<std::int32_t>(rows.size());
        if (definition.type_name.empty() || !by_name.emplace(definition.type_name, id).second ||
            !hashes.insert(definition.hash).second)
            throw std::runtime_error("invalid or ambiguous research type " + definition.type_name);
        // This adapter leaves Boosts to the host. Derive references from its live rows.
        definition.boost_refs.reset();
        definition.SetCollectionIndex(static_cast<std::uint32_t>(id));
        definition.SetEraReference(resolve(eras, entry.era));
        (groups[definition.GetEraReference()].*members).push_back(id);
        rows.push_back(std::move(definition));
    }
    if (rows.empty()) throw std::runtime_error("empty research definition table");

    rules::Query extensions(db, tables.extensions);
    std::set<std::uint32_t> extended;
    while (extensions.Next()) {
        auto entry = tables.extension(extensions);
        auto& definition = rows[resolve(by_name, entry.type)];
        if (!extended.insert(entry.hash).second)
            throw std::runtime_error("duplicate research extension " + entry.type);
        definition.hidden_until_prereq_complete = entry.hidden;
        definition.random_prereqs = entry.random_prereqs;
    }

    rules::Query prerequisites(db, tables.prerequisites);
    while (prerequisites.Next()) {
        auto entry = tables.prerequisite(prerequisites);
        rows[resolve(by_name, entry.type)].prerequisites.push_back(resolve(by_name, entry.prerequisite));
    }
    rules::Query costs(db, tables.costs);
    while (costs.Next()) {
        auto entry = tables.cost(costs);
        rows[resolve(by_name, entry.type)].random_costs.push_back(entry.cost);
    }
}

Index parameters(const rules::Catalog& db) {
    rules::Query rows(db, "SELECT Name, Value FROM GlobalParameters WHERE Name IN ("
                          "'TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA','TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA',"
                          "'CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA','CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA')");
    Index result;
    while (rows.Next()) {
        const auto key = rows.Text(0);
        const auto value = rows.Text(1);
        std::int32_t number;
        const auto end = value.data() + value.size();
        const auto parsed = std::from_chars(value.data(), end, number);
        if (parsed.ec != std::errc{} || parsed.ptr != end || !result.emplace(key, number).second)
            throw std::runtime_error("invalid research parameter " + key);
    }
    if (result.size() != 4) throw std::runtime_error("missing research cost parameter");
    return result;
}

} // namespace

void LoadResearchCatalog(const std::filesystem::path& file, GameTechs& techs, civics::GameCulture& culture) {
    if (!techs.nodes.empty() || !techs.iteration.empty() || !culture.nodes.empty() || !culture.iteration.empty())
        throw std::logic_error("load research definitions before building graphs");

    rules::Catalog db(file);
    Index eras;
    std::vector<Era> tech_eras;
    std::vector<civics::Era> civic_eras;
    rules::Query era(db, "SELECT EraType, ChronologyIndex FROM Eras ORDER BY rowid");
    while (era.Next()) {
        const auto type = era.Text(0);
        if (type.empty() || !eras.emplace(type, eras.size()).second)
            throw std::runtime_error("invalid research era " + type);
        tech_eras.push_back({era.Integer(1)});
        civic_eras.push_back({era.Integer(1)});
    }

    std::vector<Technology> technologies;
    load(db, eras, technologies, tech_eras, &Era::technologies, catalog::BuildTechnology, {
        "SELECT rowid, AdvisorType, BarbarianFree, Cost, Critical, Description, EmbarkAll, "
        "EmbarkUnitType, EraType, Name, Repeatable, TechnologyType, UITreeRow FROM Technologies ORDER BY rowid",
        "SELECT rowid, HiddenUntilPrereqComplete, RandomPrereqs, TechnologyType FROM Technologies_XP2 ORDER BY rowid",
        "SELECT rowid, PrereqTech, Technology FROM TechnologyPrereqs ORDER BY rowid",
        "SELECT rowid, Cost, TechnologyType FROM TechnologyRandomCosts ORDER BY rowid",
        catalog::BuildTechnologyXP2, catalog::BuildTechnologyPrereq, catalog::BuildTechnologyRandomCost});

    std::vector<civics::Civic> civic_rows;
    load(db, eras, civic_rows, civic_eras, &civics::Era::civics, catalog::BuildCivic, {
        "SELECT rowid, AdvisorType, BarbarianFree, CivicType, Cost, Description, EmbarkAll, "
        "EmbarkUnitType, EraType, Name, Repeatable, UITreeRow FROM Civics ORDER BY rowid",
        "SELECT rowid, CivicType, HiddenUntilPrereqComplete, RandomPrereqs FROM Civics_XP2 ORDER BY rowid",
        "SELECT rowid, Civic, PrereqCivic FROM CivicPrereqs ORDER BY rowid",
        "SELECT rowid, CivicType, Cost FROM CivicRandomCosts ORDER BY rowid",
        catalog::BuildCivicXP2, catalog::BuildCivicPrereq, catalog::BuildCivicRandomCost});

    const auto costs = parameters(db);
    const auto tech_before = costs.at("TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA");
    const auto tech_after = costs.at("TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA");
    const auto civic_before = costs.at("CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA");
    const auto civic_after = costs.at("CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA");

    techs.before_era_percent_change = tech_before;
    techs.after_era_percent_change = tech_after;
    culture.before_era_percent_change = civic_before;
    culture.after_era_percent_change = civic_after;
    techs.definitions = std::move(technologies);
    techs.eras = std::move(tech_eras);
    culture.definitions = std::move(civic_rows);
    culture.eras = std::move(civic_eras);
}

} // namespace c6::research
