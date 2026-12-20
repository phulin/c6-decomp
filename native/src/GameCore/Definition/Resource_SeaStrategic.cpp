#include "GameCore/Optional.inl"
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

// Linux XP2 RVA 0x226ccd0
Resource_SeaStrategic::Resource_SeaStrategic() = default;

// Linux XP2 RVA 0x227fec0
Resource_SeaStrategic::~Resource_SeaStrategic() = default;

// Linux XP2 RVA 0x226cd40
void Resource_SeaStrategic::SetHuge(const GameCore::Optional<int> & huge) {
    m_Huge = huge;
}

// Linux XP2 RVA 0x226cd50
void Resource_SeaStrategic::SetLarge(const GameCore::Optional<int> & large) {
    m_Large = large;
}

// Linux XP2 RVA 0x226cd70
void Resource_SeaStrategic::SetSmall(const GameCore::Optional<int> & small_) {
    m_Small = small_;
}

// Linux XP2 RVA 0x226cd80
void Resource_SeaStrategic::SetStandard(const GameCore::Optional<int> & standard) {
    m_Standard = standard;
}

// Linux XP2 RVA 0x226cd90
void Resource_SeaStrategic::SetTiny(const GameCore::Optional<int> & tiny) {
    m_Tiny = tiny;
}

} // namespace GameCore::Definition
