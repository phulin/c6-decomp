#include "GameCore/Definition/NamedSeaCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204410
void NamedSeaCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2204430
void NamedSeaCivilization::SetNamedSeaType(const char* namedSeaType) {
    m_NamedSeaType = namedSeaType ? namedSeaType : "";
}

// Linux XP2 RVA 0x2240b20
NamedSeaCivilization::NamedSeaCivilization() = default;

// Linux XP2 RVA 0x227e5f0
// Linux XP2 RVA 0x227e620
NamedSeaCivilization::~NamedSeaCivilization() = default;

// Linux XP2 RVA 0x231d2c0
void NamedSeaCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a4d0
    [[nodiscard]] std::int32_t NamedSeaCivilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2240b80
    void NamedSeaCivilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ece50
    void NamedSeaCivilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a540
    void NamedSeaCivilization::SetNamedSeaReference(const NamedSea* namedSeaReference) { m_NamedSeaReference = namedSeaReference; }

    // Linux XP2 RVA 0x2df2f50
    [[nodiscard]] const char* NamedSeaCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x2df2f60
    [[nodiscard]] const NamedSea* NamedSeaCivilization::GetNamedSeaReference() const { return m_NamedSeaReference; }

}
