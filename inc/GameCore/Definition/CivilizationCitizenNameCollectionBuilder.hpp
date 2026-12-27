#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationCitizenName; }

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionBuilder {
public:
    // XP2 declaration 0x21efcd0
    static GameCore::Definition::CivilizationCitizenName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efdb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21efdc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
