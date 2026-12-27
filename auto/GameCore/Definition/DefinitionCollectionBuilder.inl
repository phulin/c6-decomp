#pragma once
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline DefinitionCollectionBuilder::DefinitionCollectionBuilder(Database::IDatabaseConnection1* connection)
    : m_Connection(connection) {}
}
