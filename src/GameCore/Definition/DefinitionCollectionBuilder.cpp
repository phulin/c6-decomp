#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x224a090
DefinitionCollectionBuilder::DefinitionCollectionBuilder(Database::IDatabaseConnection1* connection)
    : m_Connection(connection) {}

} // namespace GameCore::Definition
