#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217e80
void StartBiasRiver::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x226ea10
StartBiasRiver::StartBiasRiver() = default;

// Linux XP2 RVA 0x22804f0
// Linux XP2 RVA 0x2280520
StartBiasRiver::~StartBiasRiver() = default;

// Linux XP2 RVA 0x231e4b0
void StartBiasRiver::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e4e0
const char* StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228a920
    [[nodiscard]] std::int32_t StartBiasRiver::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226ea50
    void StartBiasRiver::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2305ac0
    void StartBiasRiver::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2305ff0
    [[nodiscard]] std::uint32_t StartBiasRiver::GetTypeHash() const { return m_CivilizationTypeHash; }

    // Linux XP2 RVA 0x226ea60
    void StartBiasRiver::SetTier(std::int32_t tier) { m_Tier = tier; }

    // Linux XP2 RVA 0x2321050
    void StartBiasRiver::SetCivilizationReference(const Civilization* civilizationReference) { m_CivilizationReference = civilizationReference; }

    [[nodiscard]] const Civilization* StartBiasRiver::civilization_reference() const { return m_CivilizationReference; }

}
