#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Type final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TypeHash;
    int32 m_Hash;
    ::String::Basic m_Kind;
    ::String::Basic m_Type;
public:
    // XP2 declaration 0x22732b0
    Type() = default;
    // XP2 declaration 0x2281140
    // XP2 declaration 0x2281170
    virtual ~Type();
    Type(const GameCore::Definition::Type &);
    Type(GameCore::Definition::Type &&);
    GameCore::Definition::Type & operator=(const GameCore::Definition::Type &);
    GameCore::Definition::Type & operator=(GameCore::Definition::Type &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2273310
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230eeb0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230f3e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ec70
    const char * GetTypeName() const;
    int32 GetHash() const;
    // XP2 declaration 0x2273320
    void SetHash(int32 hash);
    const char * GetKind() const;
    // XP2 declaration 0x221ae00
    void SetKind(const char * kind);
    const char * GetType() const;
    // XP2 declaration 0x221ae20
    void SetType(const char * type);
    // XP2 declaration 0x231ec40
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
