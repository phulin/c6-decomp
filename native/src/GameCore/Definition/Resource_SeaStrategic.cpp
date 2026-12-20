#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x226cd20
void GameCore::Definition::Resource_SeaStrategic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226cd30
void GameCore::Definition::Resource_SeaStrategic::SetDuel(int32 duel) {
    this->m_Duel = duel;
}

// Linux XP2 RVA 0x226cd60
void GameCore::Definition::Resource_SeaStrategic::SetMapArgument(int32 mapArgument) {
    this->m_MapArgument = mapArgument;
}

// Linux XP2 RVA 0x22fedf0
void GameCore::Definition::Resource_SeaStrategic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231df20
void Resource_SeaStrategic::ResolveProperties(::Database::IDatabaseQuery1 *) {}

} // namespace GameCore::Definition
