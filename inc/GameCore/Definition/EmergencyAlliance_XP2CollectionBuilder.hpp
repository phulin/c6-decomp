#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance_XP2; }

namespace GameCore::Definition {

class EmergencyAlliance_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f63d0
    static GameCore::Definition::EmergencyAlliance_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6560
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6570
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
