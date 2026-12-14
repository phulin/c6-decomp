#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedMountain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203be0
    void SetName(const char * name);
    // XP2 declaration 0x2203c00
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x2240010
    NamedMountain();
    // XP2 declaration 0x2240080
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e380
    // XP2 declaration 0x227e3c0
    virtual ~NamedMountain();
    // XP2 declaration 0x229a140
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a160
    void SetMountainCivilizations(GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
    // XP2 declaration 0x22ea4b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d190
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d1c0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NamedMountainTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_NamedMountainType;  // 0x28
    GameCore::Definition::CivilizationReferenceCollection m_MountainCivilizations;  // 0x30
};

} // namespace xp2::GameCore::Definition
