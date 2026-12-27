#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyScoreSource; }

namespace GameCore::Definition {

class EmergencyScoreSourceCollectionBuilder {
public:
    // XP2 declaration 0x21f71c0
    static GameCore::Definition::EmergencyScoreSource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7550
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7560
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
