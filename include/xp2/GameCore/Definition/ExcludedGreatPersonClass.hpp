#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ExcludedGreatPersonClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f8510
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21f8530
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2233290
    ExcludedGreatPersonClass();
    // XP2 declaration 0x22332f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bba0
    // XP2 declaration 0x227bbd0
    virtual ~ExcludedGreatPersonClass();
    // XP2 declaration 0x22928d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22928f0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22ca2e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231beb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_GreatPersonClassType;  // 0x18
    String::Basic m_TraitType;  // 0x20
    const GameCore::Definition::Trait * m_TraitReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
