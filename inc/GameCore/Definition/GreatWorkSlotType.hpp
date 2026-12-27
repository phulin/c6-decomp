#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GreatWorkSlotType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkSlotTypeHash;
    ::String::Basic m_GreatWorkSlotType;
public:
    // XP2 declaration 0x2239280
    GreatWorkSlotType() = default;
    // XP2 declaration 0x227cf40
    // XP2 declaration 0x227cf70
    virtual ~GreatWorkSlotType();
    GreatWorkSlotType(const GameCore::Definition::GreatWorkSlotType &);
    GreatWorkSlotType(GameCore::Definition::GreatWorkSlotType &&);
    GameCore::Definition::GreatWorkSlotType & operator=(const GameCore::Definition::GreatWorkSlotType &);
    GameCore::Definition::GreatWorkSlotType & operator=(GameCore::Definition::GreatWorkSlotType &&);
    // XP2 declaration 0x22969d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22392c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x205ae00
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22db1e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22db710
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c910
    const char * GetTypeName() const;
    const char * GetGreatWorkSlotType() const;
    uint32 GetGreatWorkSlotTypeHash() const;
    // XP2 declaration 0x21fdc40
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x231c8e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
