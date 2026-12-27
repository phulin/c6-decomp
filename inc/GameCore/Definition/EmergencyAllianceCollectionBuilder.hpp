#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance; }

namespace GameCore::Definition {

class EmergencyAllianceCollectionBuilder {
public:
    // XP2 declaration 0x21f5f70
    static GameCore::Definition::EmergencyAlliance * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6210
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6220
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
