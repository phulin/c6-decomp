#include "GameCore/Definition/NamedRiverCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22041c0
void NamedRiverCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x22041e0
void NamedRiverCivilization::SetNamedRiverType(const char* namedRiverType) {
    m_NamedRiverType = namedRiverType ? namedRiverType : "";
}

// Linux XP2 RVA 0x2240800
NamedRiverCivilization::NamedRiverCivilization() = default;

// Linux XP2 RVA 0x227e540
// Linux XP2 RVA 0x227e570
NamedRiverCivilization::~NamedRiverCivilization() = default;

// Linux XP2 RVA 0x231d270
void NamedRiverCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a3c0
    [[nodiscard]] std::int32_t NamedRiverCivilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2240860
    void NamedRiverCivilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ec320
    void NamedRiverCivilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a430
    void NamedRiverCivilization::SetNamedRiverReference(const NamedRiver* namedRiverReference) { m_NamedRiverReference = namedRiverReference; }

    // Linux XP2 RVA 0x2dea240
    [[nodiscard]] const char* NamedRiverCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x2dea250
    [[nodiscard]] const NamedRiver* NamedRiverCivilization::GetNamedRiverReference() const { return m_NamedRiverReference; }

}
