#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Defeat : public IProperties {
public:
    std::string m_DefeatType{};
    std::string m_RequirementSetId{};
    bool m_EnabledByDefault{};
    bool m_Global{};

    // Linux XP2 RVA 0x2a34a10
    [[nodiscard]] const char* GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
    // Linux XP2 RVA 0x231b690
    [[nodiscard]] const char* GetTypeName() const { return m_DefeatType.c_str(); }
    // Linux XP2 RVA 0x2a349e0
    [[nodiscard]] bool IsEnabledByDefault() const { return m_EnabledByDefault; }
    // Linux XP2 RVA 0x2a34a00
    [[nodiscard]] bool IsGlobal() const { return m_Global; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DefeatTypeHash{};

    // Linux XP2 RVA 0x295c750
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22bc020
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DefeatTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Defeat
    // XP2 declaration 0x222b5c0
    Defeat();
    // XP2 declaration 0x227a4d0
    // XP2 declaration 0x227a510
    virtual ~Defeat();  // virtual slot 0
    // No separate body
    Defeat(const GameCore::Definition::Defeat &);
    // No separate body
    Defeat(GameCore::Definition::Defeat &&);
    // No separate body
    GameCore::Definition::Defeat & operator=(const GameCore::Definition::Defeat &);
    // No separate body
    GameCore::Definition::Defeat & operator=(GameCore::Definition::Defeat &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b660
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22bbaf0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBlurb() const;
    // XP2 declaration 0x21f1cd0
    void SetBlurb(const char * blurb);
    // No separate body
    const char * GetDefeatType() const;
    // No separate body
    uint32 GetDefeatTypeHash() const;
    // XP2 declaration 0x21f1cf0
    void SetDefeatType(const char * defeatType);
    // XP2 declaration 0x222b670
    void SetIsEnabledByDefault(bool enabledByDefault);
    // XP2 declaration 0x222b680
    void SetIsGlobal(bool global);
    // XP2 declaration 0x295c8c0
    const char * GetName() const;
    // XP2 declaration 0x21f1d30
    void SetName(const char * name);
    // No separate body
    GameCore::Optional<bool> IsOneMoreTurn() const;
    // XP2 declaration 0x222b690
    void SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn);
    // XP2 declaration 0x21f1d50
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x231b660
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Blurb;  // offset 0x20
    String::Basic m_Name;  // offset 0x30
    GameCore::Optional<bool> m_OneMoreTurn;  // offset 0x41
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefeatCollectionBuilder
namespace GameCore::Definition {
class DefeatCollectionBuilder {
public:
    // XP2 declaration 0x21f1d70
    static GameCore::Definition::Defeat * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1f00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1f10
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
