#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class EraCollectionBuilder {
public:
    // XP2 declaration 0x21f7bf0
    static GameCore::Definition::Era * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
