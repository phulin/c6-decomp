#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Map; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Map_GreatPersonClass; }

namespace GameCore::Definition {

class Map_GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x2202460
    static GameCore::Definition::Map_GreatPersonClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202580
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
inline void GameCore::Definition::Map_GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Map_GreatPersonClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Map_GreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
    } else {
        m_MapSizeType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference) { m_MapSizeReference = mapSizeReference; }
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonClass * Map_GreatPersonClass::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Map_GreatPersonClass::GetMaxWorldInstances() const {
    return m_MaxWorldInstances;
}
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances) {
    m_MaxWorldInstances = maxWorldInstances;
}
}
