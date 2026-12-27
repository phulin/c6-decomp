#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature; }

namespace GameCore::Definition {

class FeatureCollectionBuilder {
public:
    // XP2 declaration 0x21f8c40
    static GameCore::Definition::Feature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9150
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
