#pragma once

#include "c6/civics.hpp"
#include "c6/rules_catalog.hpp"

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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::CivicCollectionBuilder
namespace GameCore::Definition {
class CivicCollectionBuilder {
public:
    // XP2 declaration 0x21ef520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef530
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::CivicPrereqCollectionBuilder
namespace GameCore::Definition {
class CivicPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21ef6e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef6f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::CivicRandomCostCollectionBuilder
namespace GameCore::Definition {
class CivicRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x21ef7e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef7f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Civic_XP2CollectionBuilder
namespace GameCore::Definition {
class Civic_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ef910
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef920
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::TechnologyCollectionBuilder
namespace GameCore::Definition {
class TechnologyCollectionBuilder {
public:
    // XP2 declaration 0x22198c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22198d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::TechnologyPrereqCollectionBuilder
namespace GameCore::Definition {
class TechnologyPrereqCollectionBuilder {
public:
    // XP2 declaration 0x22199c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22199d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::TechnologyRandomCostCollectionBuilder
namespace GameCore::Definition {
class TechnologyRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x2219aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219ab0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Technology_XP2CollectionBuilder
namespace GameCore::Definition {
class Technology_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2219bc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219bd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
