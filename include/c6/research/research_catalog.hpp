#pragma once

#include "c6/civics/civics.hpp"
#include "c6/rules/rules_catalog.hpp"

namespace c6::research {

// Install both sets of definitions before graph construction or stream loading.
// Throws on invalid input or a populated graph. No game state changes on failure.
void LoadResearchCatalog(const std::filesystem::path&, GameTechs&, civics::GameCulture&);

namespace catalog {

// Intermediate rows retain database identities until references are resolved.
// Collection indexes belong to the game managers and are independent of row IDs.
template<class Definition>
struct Entry {
    std::int32_t row_id;
    Definition definition{};
    std::string era;
};

struct Extension {
    std::int32_t row_id;
    std::string type;
    std::uint32_t hash;
    bool hidden, random_prereqs;
};

struct Prerequisite {
    std::int32_t row_id;
    std::string type, prerequisite;
};

struct RandomCost {
    std::int32_t row_id;
    std::string type;
    std::int32_t cost;
};

Entry<Technology> BuildTechnology(const rules::Query&);
Entry<civics::Civic> BuildCivic(const rules::Query&);
Extension BuildTechnologyXP2(const rules::Query&);
Extension BuildCivicXP2(const rules::Query&);
Prerequisite BuildTechnologyPrereq(const rules::Query&);
Prerequisite BuildCivicPrereq(const rules::Query&);
RandomCost BuildTechnologyRandomCost(const rules::Query&);
RandomCost BuildCivicRandomCost(const rules::Query&);

} // namespace catalog
} // namespace c6::research
