#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticState; }

namespace GameCore::Definition {

class DiplomaticStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3480
    static GameCore::Definition::DiplomaticState * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3580
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
