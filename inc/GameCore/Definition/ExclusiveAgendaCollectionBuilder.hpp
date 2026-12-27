#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExclusiveAgenda; }

namespace GameCore::Definition {

class ExclusiveAgendaCollectionBuilder {
public:
    // XP2 declaration 0x21f8660
    static GameCore::Definition::ExclusiveAgenda * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f8700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
