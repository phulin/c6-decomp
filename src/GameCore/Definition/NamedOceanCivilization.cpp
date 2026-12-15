#include "GameCore/Definition/NamedOceanCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203f70
void NamedOceanCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2203f90
void NamedOceanCivilization::SetNamedOceanType(const char* namedOceanType) {
    m_NamedOceanType = namedOceanType ? namedOceanType : "";
}

// Linux XP2 RVA 0x22404e0
NamedOceanCivilization::NamedOceanCivilization() = default;

// Linux XP2 RVA 0x227e490
// Linux XP2 RVA 0x227e4c0
NamedOceanCivilization::~NamedOceanCivilization() = default;

// Linux XP2 RVA 0x231d220
void NamedOceanCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a2b0
    [[nodiscard]] std::int32_t NamedOceanCivilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2240540
    void NamedOceanCivilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22eb7f0
    void NamedOceanCivilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a320
    void NamedOceanCivilization::SetNamedOceanReference(const NamedOcean* namedOceanReference) { m_NamedOceanReference = namedOceanReference; }

    // Linux XP2 RVA 0x2df2e10
    [[nodiscard]] const char* NamedOceanCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x2df2e20
    [[nodiscard]] const NamedOcean* NamedOceanCivilization::GetNamedOceanReference() const { return m_NamedOceanReference; }

}
