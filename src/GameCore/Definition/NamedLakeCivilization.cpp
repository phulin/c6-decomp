#include "GameCore/Definition/NamedLakeCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203ad0
void NamedLakeCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2203af0
void NamedLakeCivilization::SetNamedLakeType(const char* namedLakeType) {
    m_NamedLakeType = namedLakeType ? namedLakeType : "";
}

// Linux XP2 RVA 0x223fea0
NamedLakeCivilization::NamedLakeCivilization() = default;

// Linux XP2 RVA 0x227e330
// Linux XP2 RVA 0x227e360
NamedLakeCivilization::~NamedLakeCivilization() = default;

// Linux XP2 RVA 0x231d180
void NamedLakeCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a090
    [[nodiscard]] std::int32_t NamedLakeCivilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223ff00
    void NamedLakeCivilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ea190
    void NamedLakeCivilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a100
    void NamedLakeCivilization::SetNamedLakeReference(const NamedLake* namedLakeReference) { m_NamedLakeReference = namedLakeReference; }

    // Linux XP2 RVA 0x2df2cd0
    [[nodiscard]] const char* NamedLakeCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x2df2ce0
    [[nodiscard]] const NamedLake* NamedLakeCivilization::GetNamedLakeReference() const { return m_NamedLakeReference; }

}
