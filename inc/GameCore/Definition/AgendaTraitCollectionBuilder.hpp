#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AgendaTrait; }

namespace GameCore::Definition {

class AgendaTraitCollectionBuilder {
public:
    // XP2 declaration 0x21e8450
    static GameCore::Definition::AgendaTrait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e84f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8500
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
