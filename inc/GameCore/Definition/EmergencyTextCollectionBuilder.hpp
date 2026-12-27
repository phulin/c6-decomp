#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyText; }

namespace GameCore::Definition {

class EmergencyTextCollectionBuilder {
public:
    // XP2 declaration 0x21f77f0
    static GameCore::Definition::EmergencyText * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f79f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7a00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
