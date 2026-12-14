#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class AgendaCollectionBuilder {
public:
    // XP2 declaration 0x21e8060
    static GameCore::Definition::Agenda * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8190
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
