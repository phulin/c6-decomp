#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Government_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernmentTypeHash;
    int32 m_Favor;
    ::String::Basic m_GovernmentType;
public:
    // XP2 declaration 0x22367f0
    Government_XP2() = default;
    // XP2 declaration 0x227c6f0
    // XP2 declaration 0x227c720
    virtual ~Government_XP2();
    Government_XP2(const GameCore::Definition::Government_XP2 &);
    Government_XP2(GameCore::Definition::Government_XP2 &&);
    GameCore::Definition::Government_XP2 & operator=(const GameCore::Definition::Government_XP2 &);
    GameCore::Definition::Government_XP2 & operator=(GameCore::Definition::Government_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236830
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d1fe0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d6fc0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c3a0
    const char * GetTypeName() const;
    // XP2 declaration 0x21d5bf0
    int32 GetFavor() const;
    // XP2 declaration 0x2236840
    void SetFavor(int32 favor);
    const char * GetGovernmentType() const;
    uint32 GetGovernmentTypeHash() const;
    // XP2 declaration 0x21fb2e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x231c370
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
