#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PseudoYield; }

#include "GameCore/Definition/BuildingReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GreatWorkObjectType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkObjectTypeHash;
    int32 m_Value;
    ::String::Basic m_GreatWorkObjectType;
    ::String::Basic m_IconString;
    ::String::Basic m_Name;
    ::String::Basic m_PseudoYieldType;
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;
public:
    // XP2 declaration 0x2238f90
    GreatWorkObjectType() = default;
    // XP2 declaration 0x227ced0
    // XP2 declaration 0x227cf20
    virtual ~GreatWorkObjectType();
    GreatWorkObjectType(const GameCore::Definition::GreatWorkObjectType &);
    GreatWorkObjectType(GameCore::Definition::GreatWorkObjectType &&);
    GameCore::Definition::GreatWorkObjectType & operator=(const GameCore::Definition::GreatWorkObjectType &);
    GameCore::Definition::GreatWorkObjectType & operator=(GameCore::Definition::GreatWorkObjectType &&);
    // XP2 declaration 0x2287770
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2239030
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x203b950
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da9d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203be90
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c40
    const char * GetTypeName() const;
    // XP2 declaration 0x2c603d0
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x2c60410
    uint32 GetGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fda60
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x29d3e70
    const char * GetIconString() const;
    // XP2 declaration 0x21fdaa0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x29d3e60
    const char * GetName() const;
    // XP2 declaration 0x21fdac0
    void SetName(const char * name);
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x21fdae0
    void SetPseudoYieldType(const char * pseudoYieldType);
    int32 GetValue() const;
    // XP2 declaration 0x2239040
    void SetValue(int32 value);
    // XP2 declaration 0x2b627e0
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollection() const;
    // XP2 declaration 0x22968c0
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x203b900
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x22968f0
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x231c890
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
