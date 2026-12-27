#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationTrait; }

namespace GameCore::Definition {

class CivilizationTraitCollectionBuilder {
public:
    // XP2 declaration 0x21f01b0
    static GameCore::Definition::CivilizationTrait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0260
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
