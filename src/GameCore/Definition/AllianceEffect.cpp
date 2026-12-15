#include "GameCore/Definition/AllianceEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8fb0
void AllianceEffect::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
}

// Linux XP2 RVA 0x21e9010
void AllianceEffect::SetModifierID(const char* modifierID) {
    if (modifierID) m_ModifierID = modifierID;
    else m_ModifierID.reset();
}

// Linux XP2 RVA 0x2221a30
AllianceEffect::AllianceEffect() = default;

// Linux XP2 RVA 0x2278600
// Linux XP2 RVA 0x2278630
AllianceEffect::~AllianceEffect() = default;

// Linux XP2 RVA 0x231ac20
void AllianceEffect::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2221a90
    void AllianceEffect::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22aaa90
    void AllianceEffect::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2221aa0
    void AllianceEffect::SetLevelRequirement(std::int32_t levelRequirement) { m_LevelRequirement = levelRequirement; }

}
