#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fc200
    void SetActionIcon(const char * actionIcon);
    // XP2 declaration 0x21fc220
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21fc240
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21fc280
    void SetIconString(const char * iconString);
    // XP2 declaration 0x21fc2a0
    void SetName(const char * name);
    // XP2 declaration 0x21fc2c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x21fc320
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x22376a0
    GreatPersonClass();
    // XP2 declaration 0x22377b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22377c0
    void SetIsAvailableInTimeline(bool availableInTimeline);
    // XP2 declaration 0x22377d0
    void SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals);
    // XP2 declaration 0x22377e0
    // DWARF: void SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances);
    void SetMaxPlayerInstances(const xp2::Type<"GameCore::Optional<int>"> & maxPlayerInstances);
    // XP2 declaration 0x227cb90
    // XP2 declaration 0x227cc00
    virtual ~GreatPersonClass();
    // XP2 declaration 0x2287690
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295b80
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2295e60
    void SetExclusionReference(GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
    // XP2 declaration 0x2295f20
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x2295f50
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x22d7810
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c6d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2c970d0
    const char * GetIconString() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatPersonClassTypeHash;  // 0x18
    uint32_t m_UnitTypeHash;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_MaxPlayerInstances;  // 0x20
    String::Basic m_ActionIcon;  // 0x28
    String::Basic m_DistrictType;  // 0x30
    String::Basic m_GreatPersonClassType;  // 0x38
    String::Basic m_IconString;  // 0x40
    String::Basic m_Name;  // 0x48
    String::Basic m_UnitType;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PseudoYieldType;  // 0x58
    bool m_AvailableInTimeline;  // 0x68
    bool m_GenerateDuplicateIndividuals;  // 0x68
    const GameCore::Definition::District * m_DistrictReference;  // 0x70
    GameCore::Definition::ExcludedGreatPersonClassReferenceCollection m_ExclusionReference;  // 0x78
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // 0x90
    const GameCore::Definition::Unit * m_UnitReference;  // 0x98
};

} // namespace xp2::GameCore::Definition
