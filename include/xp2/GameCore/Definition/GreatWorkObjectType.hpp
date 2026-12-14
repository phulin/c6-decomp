#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWorkObjectType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x203b900
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x21fda60
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x21fdaa0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x21fdac0
    void SetName(const char * name);
    // XP2 declaration 0x21fdae0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x2238f90
    GreatWorkObjectType();
    // XP2 declaration 0x2239030
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2239040
    void SetValue(int32_t value);
    // XP2 declaration 0x227ced0
    // XP2 declaration 0x227cf20
    virtual ~GreatWorkObjectType();
    // XP2 declaration 0x2287770
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22968c0
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x22968f0
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x22da9d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c890
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatWorkObjectTypeHash;  // 0x18
    int32_t m_Value;  // 0x1c
    String::Basic m_GreatWorkObjectType;  // 0x20
    String::Basic m_IconString;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_PseudoYieldType;  // 0x38
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;  // 0x40
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
