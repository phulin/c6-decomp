#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ExclusiveAgendaCollectionBuilder {
public:
    // XP2 declaration 0x21f8660
    static GameCore::Definition::ExclusiveAgenda * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f8700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8710
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
