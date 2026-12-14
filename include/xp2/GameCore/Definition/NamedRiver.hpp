#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedRiver : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2204080
    void SetName(const char * name);
    // XP2 declaration 0x22040a0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2240650
    NamedRiver();
    // XP2 declaration 0x22406c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e4e0
    // XP2 declaration 0x227e520
    virtual ~NamedRiver();
    // XP2 declaration 0x229a360
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a380
    void SetRiverCivilizations(GameCore::Definition::CivilizationReferenceCollection && riverCivilizations);
    // XP2 declaration 0x22ebb10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d230
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d260
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NamedRiverTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_NamedRiverType;  // 0x28
    GameCore::Definition::CivilizationReferenceCollection m_RiverCivilizations;  // 0x30
};

} // namespace xp2::GameCore::Definition
