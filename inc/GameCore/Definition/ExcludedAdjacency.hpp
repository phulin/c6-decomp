#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class ExcludedAdjacency final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_TraitType;
    ::String::Basic m_YieldChangeId;
    const GameCore::Definition::Trait * m_TraitReference;
public:
    // XP2 declaration 0x2232fb0
    ExcludedAdjacency() = default;
    // XP2 declaration 0x227bb00
    // XP2 declaration 0x227bb30
    virtual ~ExcludedAdjacency();
    ExcludedAdjacency(const GameCore::Definition::ExcludedAdjacency &);
    ExcludedAdjacency(GameCore::Definition::ExcludedAdjacency &&);
    GameCore::Definition::ExcludedAdjacency & operator=(const GameCore::Definition::ExcludedAdjacency &);
    GameCore::Definition::ExcludedAdjacency & operator=(GameCore::Definition::ExcludedAdjacency &&);
    // XP2 declaration 0x2292820
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2233010
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c9ce0
    void SetCollectionIndex(uint32 index);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f82f0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2a41490
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21f8310
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2a414b0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2292840
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231be90
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
