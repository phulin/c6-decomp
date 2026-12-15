#include "GameCore/Definition/NamedMountainCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203d20
void NamedMountainCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2203d40
void NamedMountainCivilization::SetNamedMountainType(const char* namedMountainType) {
    m_NamedMountainType = namedMountainType ? namedMountainType : "";
}

// Linux XP2 RVA 0x22401c0
NamedMountainCivilization::NamedMountainCivilization() = default;

// Linux XP2 RVA 0x227e3e0
// Linux XP2 RVA 0x227e410
NamedMountainCivilization::~NamedMountainCivilization() = default;

// Linux XP2 RVA 0x231d1d0
void NamedMountainCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a1a0
    [[nodiscard]] std::int32_t NamedMountainCivilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2240220
    void NamedMountainCivilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22eacc0
    void NamedMountainCivilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a210
    void NamedMountainCivilization::SetNamedMountainReference(const NamedMountain* namedMountainReference) { m_NamedMountainReference = namedMountainReference; }

    // Linux XP2 RVA 0x2df2ba0
    [[nodiscard]] const char* NamedMountainCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x2df2bb0
    [[nodiscard]] const NamedMountain* NamedMountainCivilization::GetNamedMountainReference() const { return m_NamedMountainReference; }

}
