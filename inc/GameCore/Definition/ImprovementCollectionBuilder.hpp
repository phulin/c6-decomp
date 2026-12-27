#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }

namespace GameCore::Definition {

class ImprovementCollectionBuilder {
public:
    // XP2 declaration 0x21ff420
    static GameCore::Definition::Improvement * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffb50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffb60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
