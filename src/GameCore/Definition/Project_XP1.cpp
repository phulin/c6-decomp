#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206f00
void Project_XP1::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x2243810
Project_XP1::Project_XP1() = default;

// Linux XP2 RVA 0x227ee00
// Linux XP2 RVA 0x227ee30
Project_XP1::~Project_XP1() = default;

// Linux XP2 RVA 0x231d640
void Project_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d670
const char* Project_XP1::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2243850
    void Project_XP1::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f2a90
    void Project_XP1::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2243860
    void Project_XP1::SetIdentityPerCitizenChange(float identityPerCitizenChange) { m_IdentityPerCitizenChange = identityPerCitizenChange; }

    // Linux XP2 RVA 0x2243870
    void Project_XP1::SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }

    // Linux XP2 RVA 0x21d6180
    [[nodiscard]] float Project_XP1::GetIdentityPerCitizenChange() const { return m_IdentityPerCitizenChange; }

    // Linux XP2 RVA 0x285fd30
    [[nodiscard]] bool Project_XP1::IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    // Linux XP2 RVA 0x21d72d0
    [[nodiscard]] std::uint32_t Project_XP1::GetTypeHash() const { return m_ProjectTypeHash; }

}
