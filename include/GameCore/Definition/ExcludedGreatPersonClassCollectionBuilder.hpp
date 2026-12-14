#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ExcludedGreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x21f8550
    static GameCore::Definition::ExcludedGreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
