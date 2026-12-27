#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class FavoredReligion; }

namespace GameCore::Definition {

class FavoredReligionCollectionBuilder {
public:
    // XP2 declaration 0x21f8820
    static GameCore::Definition::FavoredReligion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f8920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8930
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
