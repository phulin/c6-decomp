#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Map; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Map_GreatPersonClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    GameCore::Optional<int> m_MaxWorldInstances;
    ::String::Basic m_GreatPersonClassType;
    ::String::Basic m_MapSizeType;
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;
    const GameCore::Definition::Map * m_MapSizeReference;
public:
    // XP2 declaration 0x223e990
    Map_GreatPersonClass() = default;
    // XP2 declaration 0x227de90
    // XP2 declaration 0x227dec0
    virtual ~Map_GreatPersonClass();
    Map_GreatPersonClass(const GameCore::Definition::Map_GreatPersonClass &);
    Map_GreatPersonClass(GameCore::Definition::Map_GreatPersonClass &&);
    GameCore::Definition::Map_GreatPersonClass & operator=(const GameCore::Definition::Map_GreatPersonClass &);
    GameCore::Definition::Map_GreatPersonClass & operator=(GameCore::Definition::Map_GreatPersonClass &&);
    // XP2 declaration 0x2299950
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223e9f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e4900
    void SetCollectionIndex(uint32 index);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x2202420
    void SetGreatPersonClassType(const char * greatPersonClassType);
    const char * GetMapSizeType() const;
    // XP2 declaration 0x2202440
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x29d4150
    GameCore::Optional<int> GetMaxWorldInstances() const;
    // XP2 declaration 0x223ea00
    void SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances);
    // XP2 declaration 0x29d4170
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x2299c70
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    const GameCore::Definition::Map * GetMapSizeReference() const;
    // XP2 declaration 0x2299cf0
    void SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference);
    // XP2 declaration 0x231ce10
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
