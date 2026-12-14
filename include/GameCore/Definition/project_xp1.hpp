#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_XP1 : public IProperties {
public:
    std::string m_ProjectType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2243850
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f2a90
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2243860
    void SetIdentityPerCitizenChange(float identityPerCitizenChange) { m_IdentityPerCitizenChange = identityPerCitizenChange; }
    // Linux XP2 RVA 0x2243870
    void SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }

    float m_IdentityPerCitizenChange{};
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x21d6180
    [[nodiscard]] float GetIdentityPerCitizenChange() const { return m_IdentityPerCitizenChange; }
    // Linux XP2 RVA 0x285fd30
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ProjectTypeHash{};

    // Linux XP2 RVA 0x21d72d0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2243810
    static void Construct();
    // XP2 declaration 0x227ee00
    // XP2 declaration 0x227ee30
    void Destruct();
    // XP2 declaration 0x231d640
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
