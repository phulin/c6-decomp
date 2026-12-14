#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Victory : public GameCore::Definition::IProperties {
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
    Victory();
    // XP2 declaration 0x2277700
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277710
    void SetCriticalPercentage(int32_t criticalPercentage);
    // XP2 declaration 0x2277720
    void SetIsEnabledByDefault(bool enabledByDefault);
    // XP2 declaration 0x2277730
    // DWARF: void SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn);
    void SetIsOneMoreTurn(const xp2::Type<"GameCore::Optional<bool>"> & oneMoreTurn);
    // XP2 declaration 0x2277740
    void SetIsRequiresMultipleTeams(bool requiresMultipleTeams);
    // XP2 declaration 0x2281c30
    // XP2 declaration 0x2281c90
    virtual ~Victory();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_VictoryTypeHash;  // 0x18
    int32_t m_CriticalPercentage;  // 0x1c
    String::Basic m_Blurb;  // 0x20
    String::Basic m_Name;  // 0x28
    String::Basic m_RequirementSetId;  // 0x30
    String::Basic m_VictoryType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Icon;  // 0x50
    bool m_EnabledByDefault;  // 0x60
    bool m_RequiresMultipleTeams;  // 0x60
    xp2::Type<"GameCore::Optional<bool>"> m_OneMoreTurn;  // 0x61
};

} // namespace xp2::GameCore::Definition
