#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyBuff; }

namespace GameCore::Definition {

class EmergencyBuffCollectionBuilder {
public:
    // XP2 declaration 0x21f6690
    static GameCore::Definition::EmergencyBuff * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6780
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
