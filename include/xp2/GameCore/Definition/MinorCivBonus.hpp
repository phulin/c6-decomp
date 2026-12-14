#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class MinorCivBonus : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2202740
    void SetMinorCivBonusType(const char * minorCivBonusType);
    // XP2 declaration 0x2202780
    void SetName(const char * name);
    // XP2 declaration 0x223ecc0
    MinorCivBonus();
    // XP2 declaration 0x223ed20
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227df30
    // XP2 declaration 0x227df60
    virtual ~MinorCivBonus();
    // XP2 declaration 0x22e5c80
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cf00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295e370
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MinorCivBonusTypeHash;  // 0x18
    String::Basic m_MinorCivBonusType;  // 0x20
    String::Basic m_Name;  // 0x28
};

} // namespace xp2::GameCore::Definition
