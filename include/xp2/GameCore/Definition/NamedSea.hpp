#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedSea : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22042d0
    void SetName(const char * name);
    // XP2 declaration 0x22042f0
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2240970
    NamedSea();
    // XP2 declaration 0x22409e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e590
    // XP2 declaration 0x227e5d0
    virtual ~NamedSea();
    // XP2 declaration 0x229a470
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a490
    void SetSeaCivilizations(GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
    // XP2 declaration 0x22ec640
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d280
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d2b0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NamedSeaTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_NamedSeaType;  // 0x28
    GameCore::Definition::CivilizationReferenceCollection m_SeaCivilizations;  // 0x30
};

} // namespace xp2::GameCore::Definition
