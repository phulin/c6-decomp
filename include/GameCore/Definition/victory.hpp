#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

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

public:
    // XP2 declaration 0x206df30
    int32_t GetCriticalPercentage() const;
    // XP2 declaration 0x20a0f60
    uint32_t GetVictoryTypeHash() const;
    // XP2 declaration 0x221ec10
    void SetBlurb(const char * blurb);
    // XP2 declaration 0x221ec30
    void SetDescription(const char * description);
    // XP2 declaration 0x221ec90
    void SetIcon(const char * icon);
    // XP2 declaration 0x221ecf0
    void SetName(const char * name);
    // XP2 declaration 0x221ed10
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x221ed30
    void SetVictoryType(const char * victoryType);
    // XP2 declaration 0x2277620
    static void Construct();
    // XP2 declaration 0x2277700
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277710
    void SetCriticalPercentage(int32_t criticalPercentage);
    // XP2 declaration 0x2277720
    void SetIsEnabledByDefault(bool enabledByDefault);
    // XP2 declaration 0x2277730
    // DWARF: void SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn);
    void SetIsOneMoreTurn(const ::xp2::Type<"GameCore::Optional<bool>"> & oneMoreTurn);
    // XP2 declaration 0x2277740
    void SetIsRequiresMultipleTeams(bool requiresMultipleTeams);
    // XP2 declaration 0x2281c30
    // XP2 declaration 0x2281c90
    void Destruct();
    // XP2 declaration 0x2317080
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f260
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2321aa0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2907470
    const char * GetVictoryType() const;
    // XP2 declaration 0x295c900
    const char * GetName() const;
};
}
