#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Project_XP1 : public IProperties {
public:
    std::uint32_t m_ProjectTypeHash{};

    // Linux XP2 RVA 0x21d72d0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP1
    // XP2 declaration 0x2243810
    Project_XP1();
    // XP2 declaration 0x227ee00
    // XP2 declaration 0x227ee30
    virtual ~Project_XP1();  // virtual slot 0
    // No separate body
    Project_XP1(const GameCore::Definition::Project_XP1 &);
    // No separate body
    Project_XP1(GameCore::Definition::Project_XP1 &&);
    // No separate body
    GameCore::Definition::Project_XP1 & operator=(const GameCore::Definition::Project_XP1 &);
    // No separate body
    GameCore::Definition::Project_XP1 & operator=(GameCore::Definition::Project_XP1 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243850
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f2a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d670
    const char * GetTypeName() const;
    // XP2 declaration 0x21d6180  stock definition
    float GetIdentityPerCitizenChange() const;
    // XP2 declaration 0x2243860
    void SetIdentityPerCitizenChange(float identityPerCitizenChange);
    // No separate body
    const char * GetProjectType() const;
    // No separate body
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x2206f00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x285fd30  stock definition
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x2243870
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x231d640
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    float m_IdentityPerCitizenChange;  // offset 0x1c
    String::Basic m_ProjectType;  // offset 0x20
    bool m_UnlocksFromEffect : 1;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP1CollectionBuilder
namespace GameCore::Definition {
class Project_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2206f40
    static GameCore::Definition::Project_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207000
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207010
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
