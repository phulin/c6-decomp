#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedSeaCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2204410
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2204430
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2240b20
    NamedSeaCivilization();
    // XP2 declaration 0x2240b80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e5f0
    // XP2 declaration 0x227e620
    virtual ~NamedSeaCivilization();
    // XP2 declaration 0x229a4d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a540
    void SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference);
    // XP2 declaration 0x22ece50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d2c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationType;  // 0x18
    String::Basic m_NamedSeaType;  // 0x20
    const GameCore::Definition::NamedSea * m_NamedSeaReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
