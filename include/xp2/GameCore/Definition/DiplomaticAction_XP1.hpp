#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticAction_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f2d40
    void SetAllianceType(const char * allianceType);
    // XP2 declaration 0x21f2da0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x21f2de0
    void SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType);
    // XP2 declaration 0x222c2c0
    DiplomaticAction_XP1();
    // XP2 declaration 0x222c340
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222c350
    void SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd);
    // XP2 declaration 0x222c360
    void SetIsRequiresBrokenPromise(bool requiresBrokenPromise);
    // XP2 declaration 0x222c370
    void SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment);
    // XP2 declaration 0x227a720
    // XP2 declaration 0x227a760
    virtual ~DiplomaticAction_XP1();
    // XP2 declaration 0x228c090
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228c0b0
    void SetAllianceReference(const GameCore::Definition::Alliance * allianceReference);
    // XP2 declaration 0x228c0e0
    void SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
    // XP2 declaration 0x22be3a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b830
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DiplomaticActionTypeHash;  // 0x18
    String::Basic m_DiplomaticActionType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AllianceType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequiresGoldenAgeCommemorationType;  // 0x38
    bool m_RequiresAllianceSoonToEnd;  // 0x48
    bool m_RequiresBrokenPromise;  // 0x48
    bool m_RequiresDifferentLateGovernment;  // 0x48
    const GameCore::Definition::Alliance * m_AllianceReference;  // 0x50
    const GameCore::Definition::CommemorationType * m_RequiresGoldenAgeCommemorationTypeReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
