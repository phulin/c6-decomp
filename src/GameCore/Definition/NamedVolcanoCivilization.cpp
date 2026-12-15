#include "GameCore/Definition/NamedVolcanoCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204660
void NamedVolcanoCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2204680
void NamedVolcanoCivilization::SetNamedVolcanoType(const char* namedVolcanoType) {
    m_NamedVolcanoType = namedVolcanoType ? namedVolcanoType : "";
}

// Linux XP2 RVA 0x2240e40
NamedVolcanoCivilization::NamedVolcanoCivilization() = default;

// Linux XP2 RVA 0x227e6a0
// Linux XP2 RVA 0x227e6d0
NamedVolcanoCivilization::~NamedVolcanoCivilization() = default;

// Linux XP2 RVA 0x231d310
void NamedVolcanoCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a5e0
    [[nodiscard]] std::int32_t NamedVolcanoCivilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2240ea0
    void NamedVolcanoCivilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ed980
    void NamedVolcanoCivilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a650
    void NamedVolcanoCivilization::SetNamedVolcanoReference(const NamedVolcano* namedVolcanoReference) { m_NamedVolcanoReference = namedVolcanoReference; }

    // Linux XP2 RVA 0x2dd9650
    [[nodiscard]] const char* NamedVolcanoCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x2dd9660
    [[nodiscard]] const NamedVolcano* NamedVolcanoCivilization::GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

}
