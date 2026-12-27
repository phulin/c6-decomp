#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CorporationName; }

namespace GameCore::Definition {

class CorporationNameCollectionBuilder {
public:
    // XP2 declaration 0x21f1a70
    static GameCore::Definition::CorporationName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1b30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1b40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
