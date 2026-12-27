#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Kind final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Hash;
    ::String::Basic m_Kind;
public:
    // XP2 declaration 0x223d900
    Kind() = default;
    // XP2 declaration 0x227dac0
    // XP2 declaration 0x227daf0
    virtual ~Kind();
    Kind(const GameCore::Definition::Kind &);
    Kind(GameCore::Definition::Kind &&);
    GameCore::Definition::Kind & operator=(const GameCore::Definition::Kind &);
    GameCore::Definition::Kind & operator=(GameCore::Definition::Kind &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d940
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1f50
    void SetCollectionIndex(uint32 index);
    int32 GetHash() const;
    // XP2 declaration 0x223d950
    void SetHash(int32 hash);
    const char * GetKind() const;
    // XP2 declaration 0x2201270
    void SetKind(const char * kind);
    // XP2 declaration 0x231cc80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
