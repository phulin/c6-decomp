#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class EmergencyTextCollectionBuilder {
public:
    // XP2 declaration 0x21f77f0
    static GameCore::Definition::EmergencyText * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
