#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernorReplace : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fbfe0
    void SetReplacesGovernorType(const char * replacesGovernorType);
    // XP2 declaration 0x21fc000
    void SetUniqueGovernorType(const char * uniqueGovernorType);
    // XP2 declaration 0x22373d0
    GovernorReplace();
    // XP2 declaration 0x2237430
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227cae0
    // XP2 declaration 0x227cb10
    virtual ~GovernorReplace();
    // XP2 declaration 0x2295ae0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295b00
    void SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference);
    // XP2 declaration 0x2295b30
    void SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference);
    // XP2 declaration 0x22d74f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ReplacesGovernorType;  // 0x18
    String::Basic m_UniqueGovernorType;  // 0x20
    const GameCore::Definition::Governor * m_BaseGovernorReference;  // 0x28
    const GameCore::Definition::Governor * m_ReplacementGovernorReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
