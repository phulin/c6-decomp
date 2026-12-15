#include "GameCore/Definition/NamedDesertCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203880
void NamedDesertCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x22038a0
void NamedDesertCivilization::SetNamedDesertType(const char* namedDesertType) {
    m_NamedDesertType = namedDesertType ? namedDesertType : "";
}

// Linux XP2 RVA 0x223fb80
NamedDesertCivilization::NamedDesertCivilization() = default;

// Linux XP2 RVA 0x227e280
// Linux XP2 RVA 0x227e2b0
NamedDesertCivilization::~NamedDesertCivilization() = default;

// Linux XP2 RVA 0x231d130
void NamedDesertCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2299f80
    [[nodiscard]] std::int32_t NamedDesertCivilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223fbe0
    void NamedDesertCivilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e9660
    void NamedDesertCivilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2299ff0
    void NamedDesertCivilization::SetNamedDesertReference(const NamedDesert* namedDesertReference) { m_NamedDesertReference = namedDesertReference; }

    // Linux XP2 RVA 0x2df2a70
    [[nodiscard]] const char* NamedDesertCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x2df2a80
    [[nodiscard]] const NamedDesert* NamedDesertCivilization::GetNamedDesertReference() const { return m_NamedDesertReference; }

}
