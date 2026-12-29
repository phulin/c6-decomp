#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Flavor final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FlavorTypeHash;
    ::String::Basic m_FlavorType;
public:
    // XP2 declaration 0x2235050
    Flavor() = default;
    // XP2 declaration 0x227c090
    // XP2 declaration 0x227c0c0
    Flavor(const GameCore::Definition::Flavor &);
    Flavor(GameCore::Definition::Flavor &&);
    GameCore::Definition::Flavor & operator=(const GameCore::Definition::Flavor &);
    GameCore::Definition::Flavor & operator=(GameCore::Definition::Flavor &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235090
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cd590
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cdac0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c0d0
    const char * GetTypeName() const;
    const char * GetFlavorType() const;
    uint32 GetFlavorTypeHash() const;
    // XP2 declaration 0x21f9970
    void SetFlavorType(const char * flavorType);
    // XP2 declaration 0x231c0a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Flavor; }

namespace GameCore::Definition {

class FlavorCollectionBuilder {
public:
    // XP2 declaration 0x21f99b0
    static GameCore::Definition::Flavor * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9a40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Flavor::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Flavor::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Flavor::GetTypeHash() const {
    return m_FlavorTypeHash;
}
namespace GameCore::Definition {
inline void Flavor::SetFlavorType(const char * flavorType) {
    if (flavorType) {
        m_FlavorType = flavorType;
        m_FlavorTypeHash = GameCore::Utilities::MakeHash(flavorType);
    } else {
        m_FlavorType.Empty();
        m_FlavorTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Flavor::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * FlavorCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Flavors";
}
}
namespace GameCore::Definition {
inline const char * FlavorCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FlavorType FROM Flavors ORDER BY rowid";
}
}
