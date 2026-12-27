#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Project_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ProjectTypeHash;
    float m_IdentityPerCitizenChange;
    ::String::Basic m_ProjectType;
    bool m_UnlocksFromEffect : 1;
public:
    // XP2 declaration 0x2243810
    Project_XP1() = default;
    // XP2 declaration 0x227ee00
    // XP2 declaration 0x227ee30
    virtual ~Project_XP1();
    Project_XP1(const GameCore::Definition::Project_XP1 &);
    Project_XP1(GameCore::Definition::Project_XP1 &&);
    GameCore::Definition::Project_XP1 & operator=(const GameCore::Definition::Project_XP1 &);
    GameCore::Definition::Project_XP1 & operator=(GameCore::Definition::Project_XP1 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243850
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f2a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d72d0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d670
    const char * GetTypeName() const;
    // XP2 declaration 0x21d6180
    float GetIdentityPerCitizenChange() const;
    // XP2 declaration 0x2243860
    void SetIdentityPerCitizenChange(float identityPerCitizenChange);
    const char * GetProjectType() const;
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x2206f00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x285fd30
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x2243870
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x231d640
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
