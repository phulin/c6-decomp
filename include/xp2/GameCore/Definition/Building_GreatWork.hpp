#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_GreatWork : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d5300
    const GameCore::Definition::GreatWorkObjectTypeReferenceCollection & GetValidObjectTypes() const;
    // XP2 declaration 0x21ede30
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ede50
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x21ede90
    void SetThemingBonusDescription(const char * themingBonusDescription);
    // XP2 declaration 0x2227330
    Building_GreatWork();
    // XP2 declaration 0x22273c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22273d0
    void SetNonUniquePersonTourism(int32_t nonUniquePersonTourism);
    // XP2 declaration 0x22273e0
    void SetNonUniquePersonYield(int32_t nonUniquePersonYield);
    // XP2 declaration 0x22273f0
    void SetNumSlots(int32_t numSlots);
    // XP2 declaration 0x2227400
    void SetIsThemingSameEras(bool themingSameEras);
    // XP2 declaration 0x2227410
    void SetIsThemingSameObjectType(bool themingSameObjectType);
    // XP2 declaration 0x2227420
    void SetThemingTourismMultiplier(int32_t themingTourismMultiplier);
    // XP2 declaration 0x2227430
    void SetIsThemingUniqueCivs(bool themingUniqueCivs);
    // XP2 declaration 0x2227440
    void SetIsThemingUniquePerson(bool themingUniquePerson);
    // XP2 declaration 0x2227450
    void SetThemingYieldMultiplier(int32_t themingYieldMultiplier);
    // XP2 declaration 0x22795a0
    // XP2 declaration 0x22795e0
    virtual ~Building_GreatWork();
    // XP2 declaration 0x2285150
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22879b0
    void SetValidObjectTypes(GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
    // XP2 declaration 0x22b1ad0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b020
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatWorkSlotTypeHash;  // 0x18
    int32_t m_NonUniquePersonTourism;  // 0x1c
    int32_t m_NonUniquePersonYield;  // 0x20
    int32_t m_NumSlots;  // 0x24
    int32_t m_ThemingTourismMultiplier;  // 0x28
    int32_t m_ThemingYieldMultiplier;  // 0x2c
    String::Basic m_BuildingType;  // 0x30
    String::Basic m_GreatWorkSlotType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ThemingBonusDescription;  // 0x40
    bool m_ThemingSameEras;  // 0x50
    bool m_ThemingSameObjectType;  // 0x50
    bool m_ThemingUniqueCivs;  // 0x50
    bool m_ThemingUniquePerson;  // 0x50
    GameCore::Definition::GreatWorkObjectTypeReferenceCollection m_ValidObjectTypes;  // 0x58
};

} // namespace xp2::GameCore::Definition
