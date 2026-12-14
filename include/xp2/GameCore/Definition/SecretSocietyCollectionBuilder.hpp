#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class SecretSocietyCollectionBuilder {
public:
    // XP2 declaration 0x22178b0
    static GameCore::Definition::SecretSociety * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217ab0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
