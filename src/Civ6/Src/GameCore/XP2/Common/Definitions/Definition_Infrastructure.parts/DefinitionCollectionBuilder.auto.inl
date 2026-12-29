#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
namespace GameCore::Definition {
inline DefinitionCollectionBuilder::DefinitionCollectionBuilder(Database::IDatabaseConnection1* connection)
    : m_Connection(connection) {}
}
