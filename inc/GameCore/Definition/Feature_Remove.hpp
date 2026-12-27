#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Feature_Remove final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Yield;
    ::String::Basic m_FeatureType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Feature * m_FeatureReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2234b40
    Feature_Remove() = default;
    // XP2 declaration 0x227bf50
    // XP2 declaration 0x227bf80
    virtual ~Feature_Remove();
    Feature_Remove(const GameCore::Definition::Feature_Remove &);
    Feature_Remove(GameCore::Definition::Feature_Remove &&);
    GameCore::Definition::Feature_Remove & operator=(const GameCore::Definition::Feature_Remove &);
    GameCore::Definition::Feature_Remove & operator=(GameCore::Definition::Feature_Remove &&);
    // XP2 declaration 0x2292e60
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2234ba0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cbf20
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x21f9430
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21d67c0
    int32 GetYield() const;
    // XP2 declaration 0x2234bb0
    void SetYield(int32 yield);
    const char * GetYieldType() const;
    // XP2 declaration 0x21f9450
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x22939c0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x21d67b0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x22939f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bfa0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
