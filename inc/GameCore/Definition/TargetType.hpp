#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class TargetType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TargetTypeHash;
    ::String::Basic m_TargetType;
public:
    // XP2 declaration 0x2270970
    TargetType() = default;
    // XP2 declaration 0x2280a10
    // XP2 declaration 0x2280a40
    virtual ~TargetType();
    TargetType(const GameCore::Definition::TargetType &);
    TargetType(GameCore::Definition::TargetType &&);
    GameCore::Definition::TargetType & operator=(const GameCore::Definition::TargetType &);
    GameCore::Definition::TargetType & operator=(GameCore::Definition::TargetType &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22709b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2169a20
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309660
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2169c40
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e830
    const char * GetTypeName() const;
    // XP2 declaration 0x213d7a0
    const char * GetTargetType() const;
    uint32 GetTargetTypeHash() const;
    // XP2 declaration 0x22193e0
    void SetTargetType(const char * targetType);
    // XP2 declaration 0x231e800
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
