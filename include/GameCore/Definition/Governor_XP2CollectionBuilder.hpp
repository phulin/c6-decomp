#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Governor_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fc140
    static GameCore::Definition::Governor_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
