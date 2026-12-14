#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ImprovementCollectionBuilder {
public:
    // XP2 declaration 0x21ff420
    static GameCore::Definition::Improvement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffb50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffb60
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
