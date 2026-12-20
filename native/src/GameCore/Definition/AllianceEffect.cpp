#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2221a90
void GameCore::Definition::AllianceEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2221aa0
void GameCore::Definition::AllianceEffect::SetLevelRequirement(int32 levelRequirement) {
    this->m_LevelRequirement = levelRequirement;
}

// Linux XP2 RVA 0x22aaa90
void GameCore::Definition::AllianceEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8fb0
void AllianceEffect::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
}

// Linux XP2 RVA 0x21e9010
void AllianceEffect::SetModifierID(const char * modifierID) {
    if (modifierID) m_ModifierID = modifierID;
    else m_ModifierID.Clear();
}

// Linux XP2 RVA 0x231ac20
void AllianceEffect::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2221a30
AllianceEffect::AllianceEffect() = default;

// Linux XP2 RVA 0x2278600
// Linux XP2 RVA 0x2278630
AllianceEffect::~AllianceEffect() = default;

} // namespace GameCore::Definition
