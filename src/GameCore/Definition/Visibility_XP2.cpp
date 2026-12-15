#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f0f0
void Visibility_XP2::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
    m_VisibilityTypeHash = visibilityType ? GameCore::Utilities::MakeHash(visibilityType) : 0;
}

// Linux XP2 RVA 0x22777d0
Visibility_XP2::Visibility_XP2() = default;

// Linux XP2 RVA 0x2281d00
// Linux XP2 RVA 0x2281d30
Visibility_XP2::~Visibility_XP2() = default;

// Linux XP2 RVA 0x231f320
void Visibility_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f350
const char* Visibility_XP2::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2277810
    void Visibility_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23180e0
    void Visibility_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2318610
    [[nodiscard]] std::uint32_t Visibility_XP2::GetTypeHash() const { return m_VisibilityTypeHash; }

    // Linux XP2 RVA 0x2277820
    void Visibility_XP2::SetIsEspionageViewAll(bool espionageViewAll) { m_EspionageViewAll = espionageViewAll; }

    // Linux XP2 RVA 0x2277830
    void Visibility_XP2::SetIsEspionageViewCapital(bool espionageViewCapital) { m_EspionageViewCapital = espionageViewCapital; }

}
