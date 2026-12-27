#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class CivicRandomCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Cost;
    ::String::Basic m_CivicType;
    const GameCore::Definition::Civic * m_CivicReference;
public:
    // XP2 declaration 0x2229780
    CivicRandomCost() = default;
    // XP2 declaration 0x2279c80
    // XP2 declaration 0x2279cb0
    virtual ~CivicRandomCost();
    CivicRandomCost(const GameCore::Definition::CivicRandomCost &);
    CivicRandomCost(GameCore::Definition::CivicRandomCost &&);
    GameCore::Definition::CivicRandomCost & operator=(const GameCore::Definition::CivicRandomCost &);
    GameCore::Definition::CivicRandomCost & operator=(GameCore::Definition::CivicRandomCost &&);
    // XP2 declaration 0x22896a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22297c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b71e0
    void SetCollectionIndex(uint32 index);
    const char * GetCivicType() const;
    // XP2 declaration 0x21ef720
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x297ace0
    int32 GetCost() const;
    // XP2 declaration 0x22297d0
    void SetCost(int32 cost);
    // XP2 declaration 0x297acc0
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x22896c0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x231b320
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
