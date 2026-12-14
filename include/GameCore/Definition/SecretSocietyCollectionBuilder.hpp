#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class SecretSocietyCollectionBuilder {
public:
    // XP2 declaration 0x22178b0
    static GameCore::Definition::SecretSociety * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
