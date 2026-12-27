#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Improvement_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x223d630
    Improvement_YieldChange() = default;
    // XP2 declaration 0x227da20
    // XP2 declaration 0x227da50
    virtual ~Improvement_YieldChange();
    Improvement_YieldChange(const GameCore::Definition::Improvement_YieldChange &);
    Improvement_YieldChange(GameCore::Definition::Improvement_YieldChange &&);
    GameCore::Definition::Improvement_YieldChange & operator=(const GameCore::Definition::Improvement_YieldChange &);
    GameCore::Definition::Improvement_YieldChange & operator=(GameCore::Definition::Improvement_YieldChange &&);
    // XP2 declaration 0x22986d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223d690
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1420
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2201050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21d5da0
    int32 GetYieldChange() const;
    // XP2 declaration 0x223d6a0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2201070
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2299000
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x21d5db0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2299030
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231cbf0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
