#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class TechnologyRandomCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Cost;
    ::String::Basic m_TechnologyType;
    const GameCore::Definition::Technology * m_TechnologyReference;
public:
    // XP2 declaration 0x2271d10
    TechnologyRandomCost() = default;
    // XP2 declaration 0x2280c30
    // XP2 declaration 0x2280c60
    virtual ~TechnologyRandomCost();
    TechnologyRandomCost(const GameCore::Definition::TechnologyRandomCost &);
    TechnologyRandomCost(GameCore::Definition::TechnologyRandomCost &&);
    GameCore::Definition::TechnologyRandomCost & operator=(const GameCore::Definition::TechnologyRandomCost &);
    GameCore::Definition::TechnologyRandomCost & operator=(GameCore::Definition::TechnologyRandomCost &&);
    // XP2 declaration 0x23227f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2271d50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230b190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a2e570
    int32 GetCost() const;
    // XP2 declaration 0x2271d60
    void SetCost(int32 cost);
    const char * GetTechnologyType() const;
    // XP2 declaration 0x22199e0
    void SetTechnologyType(const char * technologyType);
    // XP2 declaration 0x2a2e550
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x2322810
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e950
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
