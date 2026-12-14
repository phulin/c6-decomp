#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class EmergencyBuffCollectionBuilder {
public:
    // XP2 declaration 0x21f6690
    static GameCore::Definition::EmergencyBuff * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6780
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
