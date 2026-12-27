#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Flavor();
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
