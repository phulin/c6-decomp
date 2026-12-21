#include "String/BasicT.inl"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2277810
void GameCore::Definition::Visibility_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277820
void GameCore::Definition::Visibility_XP2::SetIsEspionageViewAll(bool espionageViewAll) {
    this->m_EspionageViewAll = espionageViewAll;
}

// Linux XP2 RVA 0x2277830
void GameCore::Definition::Visibility_XP2::SetIsEspionageViewCapital(bool espionageViewCapital) {
    this->m_EspionageViewCapital = espionageViewCapital;
}

// Linux XP2 RVA 0x23180e0
void GameCore::Definition::Visibility_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2318610
uint32 GameCore::Definition::Visibility_XP2::GetTypeHash() const {
    return m_VisibilityTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f0f0
void Visibility_XP2::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
        m_VisibilityTypeHash = GameCore::Utilities::MakeHash(visibilityType);
    } else {
        m_VisibilityType.Empty();
        m_VisibilityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f320
void Visibility_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f350
const char * Visibility_XP2::GetTypeName() const {
    return m_VisibilityType.c_str();
}

// Linux XP2 RVA 0x22777d0
Visibility_XP2::Visibility_XP2() = default;

// Linux XP2 RVA 0x2281d00
// Linux XP2 RVA 0x2281d30
Visibility_XP2::~Visibility_XP2() = default;

} // namespace GameCore::Definition
