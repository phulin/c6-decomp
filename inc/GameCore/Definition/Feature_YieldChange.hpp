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

class Feature_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_FeatureType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2234ed0
    Feature_YieldChange() = default;
    // XP2 declaration 0x227c040
    // XP2 declaration 0x227c070
    virtual ~Feature_YieldChange();
    Feature_YieldChange(const GameCore::Definition::Feature_YieldChange &);
    Feature_YieldChange(GameCore::Definition::Feature_YieldChange &&);
    GameCore::Definition::Feature_YieldChange & operator=(const GameCore::Definition::Feature_YieldChange &);
    GameCore::Definition::Feature_YieldChange & operator=(GameCore::Definition::Feature_YieldChange &&);
    // XP2 declaration 0x2293650
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2234f30
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cd270
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x2bf6a40
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9800
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21d6750
    int32 GetYieldChange() const;
    // XP2 declaration 0x2234f40
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bf6a50
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x21f9840
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x21d6760
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2293a40
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231c070
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
