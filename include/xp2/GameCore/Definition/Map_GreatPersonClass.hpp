#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Map_GreatPersonClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2202420
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2202440
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x223e990
    Map_GreatPersonClass();
    // XP2 declaration 0x223e9f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223ea00
    // DWARF: void SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances);
    void SetMaxWorldInstances(const xp2::Type<"GameCore::Optional<int>"> & maxWorldInstances);
    // XP2 declaration 0x227de90
    // XP2 declaration 0x227dec0
    virtual ~Map_GreatPersonClass();
    // XP2 declaration 0x2299950
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299c70
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x2299cf0
    void SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference);
    // XP2 declaration 0x22e4900
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ce10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    xp2::Type<"GameCore::Optional<int>"> m_MaxWorldInstances;  // 0x18
    String::Basic m_GreatPersonClassType;  // 0x20
    String::Basic m_MapSizeType;  // 0x28
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;  // 0x30
    const GameCore::Definition::Map * m_MapSizeReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
