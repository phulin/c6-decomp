#include "GameCore/Optional.inl"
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

// Linux XP2 RVA 0x226cc00
Resource_SeaLuxury::Resource_SeaLuxury() = default;

// Linux XP2 RVA 0x227fea0
Resource_SeaLuxury::~Resource_SeaLuxury() = default;

// Linux XP2 RVA 0x226cc70
void Resource_SeaLuxury::SetHuge(const GameCore::Optional<int> & huge) {
    m_Huge = huge;
}

// Linux XP2 RVA 0x226cc80
void Resource_SeaLuxury::SetLarge(const GameCore::Optional<int> & large) {
    m_Large = large;
}

// Linux XP2 RVA 0x226cca0
void Resource_SeaLuxury::SetSmall(const GameCore::Optional<int> & small_) {
    m_Small = small_;
}

// Linux XP2 RVA 0x226ccb0
void Resource_SeaLuxury::SetStandard(const GameCore::Optional<int> & standard) {
    m_Standard = standard;
}

// Linux XP2 RVA 0x226ccc0
void Resource_SeaLuxury::SetTiny(const GameCore::Optional<int> & tiny) {
    m_Tiny = tiny;
}

} // namespace GameCore::Definition
