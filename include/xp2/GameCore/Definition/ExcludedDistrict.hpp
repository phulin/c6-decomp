#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ExcludedDistrict : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f8400
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f8420
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2233120
    ExcludedDistrict();
    // XP2 declaration 0x2233180
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bb50
    // XP2 declaration 0x227bb80
    virtual ~ExcludedDistrict();
    // XP2 declaration 0x228e440
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2292890
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22c9fe0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bea0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_DistrictType;  // 0x18
    String::Basic m_TraitType;  // 0x20
    const GameCore::Definition::Trait * m_TraitReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
