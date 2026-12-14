#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ExcludedAdjacency : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f82f0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x21f8310
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2232fb0
    ExcludedAdjacency();
    // XP2 declaration 0x2233010
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bb00
    // XP2 declaration 0x227bb30
    virtual ~ExcludedAdjacency();
    // XP2 declaration 0x2292820
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2292840
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22c9ce0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231be90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_TraitType;  // 0x18
    String::Basic m_YieldChangeId;  // 0x20
    const GameCore::Definition::Trait * m_TraitReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
