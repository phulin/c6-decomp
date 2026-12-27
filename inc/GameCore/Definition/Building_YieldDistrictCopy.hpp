#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Building_YieldDistrictCopy final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_BuildingType;
    ::String::Basic m_NewYieldType;
    ::String::Basic m_OldYieldType;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Yield * m_NewYieldTypeReference;
    const GameCore::Definition::Yield * m_OldYieldTypeReference;
public:
    // XP2 declaration 0x2227fa0
    Building_YieldDistrictCopy() = default;
    // XP2 declaration 0x22797c0
    // XP2 declaration 0x2279800
    virtual ~Building_YieldDistrictCopy();
    Building_YieldDistrictCopy(const GameCore::Definition::Building_YieldDistrictCopy &);
    Building_YieldDistrictCopy(GameCore::Definition::Building_YieldDistrictCopy &&);
    GameCore::Definition::Building_YieldDistrictCopy & operator=(const GameCore::Definition::Building_YieldDistrictCopy &);
    GameCore::Definition::Building_YieldDistrictCopy & operator=(GameCore::Definition::Building_YieldDistrictCopy &&);
    // XP2 declaration 0x2286db0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2228020
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3720
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ee8f0
    void SetBuildingType(const char * buildingType);
    const char * GetNewYieldType() const;
    // XP2 declaration 0x21ee910
    void SetNewYieldType(const char * newYieldType);
    const char * GetOldYieldType() const;
    // XP2 declaration 0x21ee930
    void SetOldYieldType(const char * oldYieldType);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287cc0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2869a80
    const GameCore::Definition::Yield * GetNewYieldTypeReference() const;
    // XP2 declaration 0x2287cf0
    void SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference);
    // XP2 declaration 0x2869a70
    const GameCore::Definition::Yield * GetOldYieldTypeReference() const;
    // XP2 declaration 0x2287d20
    void SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference);
    // XP2 declaration 0x231b0e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
