#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GreatWork_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_GreatWorkType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2239640
    GreatWork_YieldChange() = default;
    // XP2 declaration 0x227d090
    // XP2 declaration 0x227d0c0
    virtual ~GreatWork_YieldChange();
    GreatWork_YieldChange(const GameCore::Definition::GreatWork_YieldChange &);
    GreatWork_YieldChange(GameCore::Definition::GreatWork_YieldChange &&);
    GameCore::Definition::GreatWork_YieldChange & operator=(const GameCore::Definition::GreatWork_YieldChange &);
    GameCore::Definition::GreatWork_YieldChange & operator=(GameCore::Definition::GreatWork_YieldChange &&);
    // XP2 declaration 0x22965a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22396a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da3b0
    void SetCollectionIndex(uint32 index);
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x21fe280
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x20592f0
    int32 GetYieldChange() const;
    // XP2 declaration 0x22396b0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21fe2a0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2059300
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2296a30
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231c850
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
