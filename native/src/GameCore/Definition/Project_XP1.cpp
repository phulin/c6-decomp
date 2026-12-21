#include "String/BasicT.inl"
#include "GameCore/Definition/Project_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d6180
float GameCore::Definition::Project_XP1::GetIdentityPerCitizenChange() const {
    return m_IdentityPerCitizenChange;
}

// Linux XP2 RVA 0x21d72d0
uint32 GameCore::Definition::Project_XP1::GetTypeHash() const {
    return m_ProjectTypeHash;
}

// Linux XP2 RVA 0x2243850
void GameCore::Definition::Project_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2243860
void GameCore::Definition::Project_XP1::SetIdentityPerCitizenChange(float identityPerCitizenChange) {
    this->m_IdentityPerCitizenChange = identityPerCitizenChange;
}

// Linux XP2 RVA 0x2243870
void GameCore::Definition::Project_XP1::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}

// Linux XP2 RVA 0x22f2a90
void GameCore::Definition::Project_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285fd30
bool GameCore::Definition::Project_XP1::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206f00
void Project_XP1::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d640
void Project_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d670
const char * Project_XP1::GetTypeName() const {
    return m_ProjectType.c_str();
}

// Linux XP2 RVA 0x2243810
Project_XP1::Project_XP1() = default;

// Linux XP2 RVA 0x227ee00
// Linux XP2 RVA 0x227ee30
Project_XP1::~Project_XP1() = default;

} // namespace GameCore::Definition
