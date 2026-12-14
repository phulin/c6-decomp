#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedDesert : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203740
    void SetName(const char * name);
    // XP2 declaration 0x2203760
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x223f9d0
    NamedDesert();
    // XP2 declaration 0x223fa40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e220
    // XP2 declaration 0x227e260
    virtual ~NamedDesert();
    // XP2 declaration 0x2299f20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299f40
    void SetDesertCivilizations(GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
    // XP2 declaration 0x22e8e50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d0f0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d120
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NamedDesertTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_NamedDesertType;  // 0x28
    GameCore::Definition::CivilizationReferenceCollection m_DesertCivilizations;  // 0x30
};

} // namespace xp2::GameCore::Definition
