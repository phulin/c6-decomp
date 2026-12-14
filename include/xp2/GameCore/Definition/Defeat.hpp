#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Defeat : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f1cd0
    void SetBlurb(const char * blurb);
    // XP2 declaration 0x21f1cf0
    void SetDefeatType(const char * defeatType);
    // XP2 declaration 0x21f1d30
    void SetName(const char * name);
    // XP2 declaration 0x21f1d50
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x222b5c0
    Defeat();
    // XP2 declaration 0x222b660
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b670
    void SetIsEnabledByDefault(bool enabledByDefault);
    // XP2 declaration 0x222b680
    void SetIsGlobal(bool global);
    // XP2 declaration 0x222b690
    // DWARF: void SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn);
    void SetIsOneMoreTurn(const xp2::Type<"GameCore::Optional<bool>"> & oneMoreTurn);
    // XP2 declaration 0x227a4d0
    // XP2 declaration 0x227a510
    virtual ~Defeat();
    // XP2 declaration 0x22bbaf0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b660
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295c8c0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DefeatTypeHash;  // 0x18
    String::Basic m_Blurb;  // 0x20
    String::Basic m_DefeatType;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_RequirementSetId;  // 0x38
    bool m_EnabledByDefault;  // 0x40
    bool m_Global;  // 0x40
    xp2::Type<"GameCore::Optional<bool>"> m_OneMoreTurn;  // 0x41
};

} // namespace xp2::GameCore::Definition
