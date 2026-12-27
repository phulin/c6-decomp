#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class SavingType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_SavingTypeHash;
    ::String::Basic m_SavingType;
public:
    // XP2 declaration 0x226dbc0
    SavingType() = default;
    // XP2 declaration 0x2280170
    // XP2 declaration 0x22801a0
    virtual ~SavingType();
    SavingType(const GameCore::Definition::SavingType &);
    SavingType(GameCore::Definition::SavingType &&);
    GameCore::Definition::SavingType & operator=(const GameCore::Definition::SavingType &);
    GameCore::Definition::SavingType & operator=(GameCore::Definition::SavingType &&);
    // XP2 declaration 0x210d560
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226dc00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210d550
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23020d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23025f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e1f0
    const char * GetTypeName() const;
    const char * GetSavingType() const;
    uint32 GetSavingTypeHash() const;
    // XP2 declaration 0x2216ec0
    void SetSavingType(const char * savingType);
    // XP2 declaration 0x231e1c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
