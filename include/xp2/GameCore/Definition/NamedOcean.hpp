#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedOcean : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203e30
    void SetName(const char * name);
    // XP2 declaration 0x2203e50
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2240330
    NamedOcean();
    // XP2 declaration 0x22403a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e430
    // XP2 declaration 0x227e470
    virtual ~NamedOcean();
    // XP2 declaration 0x229a250
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a270
    void SetOceanCivilizations(GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
    // XP2 declaration 0x22eafe0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d1e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d210
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NamedOceanTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_NamedOceanType;  // 0x28
    GameCore::Definition::CivilizationReferenceCollection m_OceanCivilizations;  // 0x30
};

} // namespace xp2::GameCore::Definition
