#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Building_TourismBomb_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    int32 m_TourismBombValue;
    ::String::Basic m_BuildingType;
    const GameCore::Definition::Building * m_BuildingReference;
public:
    // XP2 declaration 0x2227820
    Building_TourismBomb_XP2() = default;
    // XP2 declaration 0x2279680
    // XP2 declaration 0x22796b0
    virtual ~Building_TourismBomb_XP2();
    Building_TourismBomb_XP2(const GameCore::Definition::Building_TourismBomb_XP2 &);
    Building_TourismBomb_XP2(GameCore::Definition::Building_TourismBomb_XP2 &&);
    GameCore::Definition::Building_TourismBomb_XP2 & operator=(const GameCore::Definition::Building_TourismBomb_XP2 &);
    GameCore::Definition::Building_TourismBomb_XP2 & operator=(GameCore::Definition::Building_TourismBomb_XP2 &&);
    // XP2 declaration 0x2287b10
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2227860
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b20f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b2620
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b070
    const char * GetTypeName() const;
    const char * GetBuildingType() const;
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee260
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2bf3c50
    int32 GetTourismBombValue() const;
    // XP2 declaration 0x2227870
    void SetTourismBombValue(int32 tourismBombValue);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287b30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x231b040
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
