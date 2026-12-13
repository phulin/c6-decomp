#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Victory : public IProperties {
public:
    std::string m_RequirementSetId{};
    std::string m_VictoryType{};
    bool m_EnabledByDefault{};
    bool m_RequiresMultipleTeams{};

    // Linux XP2 RVA 0x2a34a80
    [[nodiscard]] const char* GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
    // Linux XP2 RVA 0x231f290
    [[nodiscard]] const char* GetTypeName() const { return m_VictoryType.c_str(); }
    // Linux XP2 RVA 0x2a349f0
    [[nodiscard]] bool IsEnabledByDefault() const { return m_EnabledByDefault; }
    // Linux XP2 RVA 0x2a34ad0
    [[nodiscard]] bool IsRequiresMultipleTeams() const { return m_RequiresMultipleTeams; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VictoryTypeHash{};

    // Linux XP2 RVA 0x206df20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x23175b0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VictoryTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Victory
    // XP2 declaration 0x2277620
    Victory();
    // XP2 declaration 0x2281c30
    // XP2 declaration 0x2281c90
    virtual ~Victory();  // virtual slot 0
    // No separate body
    Victory(const GameCore::Definition::Victory &);
    // No separate body
    Victory(GameCore::Definition::Victory &&);
    // No separate body
    GameCore::Definition::Victory & operator=(const GameCore::Definition::Victory &);
    // No separate body
    GameCore::Definition::Victory & operator=(GameCore::Definition::Victory &&);
    // XP2 declaration 0x2321aa0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277700
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2317080
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBlurb() const;
    // XP2 declaration 0x221ec10
    void SetBlurb(const char * blurb);
    // XP2 declaration 0x206df30
    int32 GetCriticalPercentage() const;
    // XP2 declaration 0x2277710
    void SetCriticalPercentage(int32 criticalPercentage);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221ec30
    void SetDescription(const char * description);
    // XP2 declaration 0x2277720
    void SetIsEnabledByDefault(bool enabledByDefault);
    // No separate body
    const char * GetIcon() const;
    // XP2 declaration 0x221ec90
    void SetIcon(const char * icon);
    // XP2 declaration 0x295c900
    const char * GetName() const;
    // XP2 declaration 0x221ecf0
    void SetName(const char * name);
    // No separate body
    GameCore::Optional<bool> IsOneMoreTurn() const;
    // XP2 declaration 0x2277730
    void SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn);
    // XP2 declaration 0x221ed10
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x2277740
    void SetIsRequiresMultipleTeams(bool requiresMultipleTeams);
    // XP2 declaration 0x2907470
    const char * GetVictoryType() const;
    // XP2 declaration 0x20a0f60
    uint32 GetVictoryTypeHash() const;
    // XP2 declaration 0x221ed30
    void SetVictoryType(const char * victoryType);
    // XP2 declaration 0x231f260
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_CriticalPercentage;  // offset 0x1c
    String::Basic m_Blurb;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Icon;  // offset 0x50
    GameCore::Optional<bool> m_OneMoreTurn;  // offset 0x61
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::VictoryCollectionBuilder
namespace GameCore::Definition {
class VictoryCollectionBuilder {
public:
    // XP2 declaration 0x221ed70
    static GameCore::Definition::Victory * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ef90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221efa0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
