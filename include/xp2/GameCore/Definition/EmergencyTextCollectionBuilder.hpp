#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class EmergencyTextCollectionBuilder {
public:
    // XP2 declaration 0x21f77f0
    static GameCore::Definition::EmergencyText * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f79f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7a00
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
