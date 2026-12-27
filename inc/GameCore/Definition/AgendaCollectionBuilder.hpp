#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

namespace GameCore::Definition {

class AgendaCollectionBuilder {
public:
    // XP2 declaration 0x21e8060
    static GameCore::Definition::Agenda * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8190
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
