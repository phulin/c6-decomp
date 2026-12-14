#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CivilizationCitizenName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21efc90
    void SetCitizenName(const char * citizenName);
    // XP2 declaration 0x21efcb0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x222a420
    CivilizationCitizenName();
    // XP2 declaration 0x222a480
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222a490
    void SetIsFemale(bool female);
    // XP2 declaration 0x222a4a0
    void SetIsModern(bool modern);
    // XP2 declaration 0x2279fb0
    // XP2 declaration 0x2279fe0
    virtual ~CivilizationCitizenName();
    // XP2 declaration 0x22897a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22b7d00
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b390
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CitizenName;  // 0x18
    String::Basic m_CivilizationType;  // 0x20
    bool m_Female;  // 0x28
    bool m_Modern;  // 0x28
};

} // namespace xp2::GameCore::Definition
