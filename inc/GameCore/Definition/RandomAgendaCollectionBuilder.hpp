#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgenda; }

namespace GameCore::Definition {

class RandomAgendaCollectionBuilder {
public:
    // XP2 declaration 0x2207dc0
    static GameCore::Definition::RandomAgenda * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207e70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207e80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
