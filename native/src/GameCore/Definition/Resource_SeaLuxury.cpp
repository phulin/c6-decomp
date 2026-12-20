#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x226cc50
void GameCore::Definition::Resource_SeaLuxury::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226cc60
void GameCore::Definition::Resource_SeaLuxury::SetDuel(int32 duel) {
    this->m_Duel = duel;
}

// Linux XP2 RVA 0x226cc90
void GameCore::Definition::Resource_SeaLuxury::SetMapArgument(int32 mapArgument) {
    this->m_MapArgument = mapArgument;
}

// Linux XP2 RVA 0x22feaf0
void GameCore::Definition::Resource_SeaLuxury::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231def0
void Resource_SeaLuxury::ResolveProperties(::Database::IDatabaseQuery1 *) {}

} // namespace GameCore::Definition
