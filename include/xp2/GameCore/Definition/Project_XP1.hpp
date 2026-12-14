#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2206f00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2243810
    Project_XP1();
    // XP2 declaration 0x2243850
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2243860
    void SetIdentityPerCitizenChange(float identityPerCitizenChange);
    // XP2 declaration 0x2243870
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x227ee00
    // XP2 declaration 0x227ee30
    virtual ~Project_XP1();
    // XP2 declaration 0x22f2a90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d640
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d670
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ProjectTypeHash;  // 0x18
    float m_IdentityPerCitizenChange;  // 0x1c
    String::Basic m_ProjectType;  // 0x20
    bool m_UnlocksFromEffect;  // 0x28
};

} // namespace xp2::GameCore::Definition
