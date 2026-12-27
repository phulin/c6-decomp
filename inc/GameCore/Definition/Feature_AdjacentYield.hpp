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

class Feature_AdjacentYield final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_FeatureType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2234970
    Feature_AdjacentYield() = default;
    // XP2 declaration 0x227beb0
    // XP2 declaration 0x227bee0
    virtual ~Feature_AdjacentYield();
    Feature_AdjacentYield(const GameCore::Definition::Feature_AdjacentYield &);
    Feature_AdjacentYield(GameCore::Definition::Feature_AdjacentYield &&);
    GameCore::Definition::Feature_AdjacentYield & operator=(const GameCore::Definition::Feature_AdjacentYield &);
    GameCore::Definition::Feature_AdjacentYield & operator=(GameCore::Definition::Feature_AdjacentYield &&);
    // XP2 declaration 0x2292ae0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22349d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cb3f0
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x21f9220
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2bf6ad0
    int32 GetYieldChange() const;
    // XP2 declaration 0x22349e0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21f9240
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2bf6ac0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2293970
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bf30
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
