#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_TourismBomb_XP2 : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_TourismBombValue{};

    // Linux XP2 RVA 0x2bf3c50
    [[nodiscard]] std::int32_t GetTourismBombValue() const { return m_TourismBombValue; }
    // Linux XP2 RVA 0x22b2620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BuildingTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_TourismBomb_XP2
    // XP2 declaration 0x2227820
    Building_TourismBomb_XP2();
    // XP2 declaration 0x2279680
    // XP2 declaration 0x22796b0
    virtual ~Building_TourismBomb_XP2();  // virtual slot 0
    // No separate body
    Building_TourismBomb_XP2(const GameCore::Definition::Building_TourismBomb_XP2 &);
    // No separate body
    Building_TourismBomb_XP2(GameCore::Definition::Building_TourismBomb_XP2 &&);
    // No separate body
    GameCore::Definition::Building_TourismBomb_XP2 & operator=(const GameCore::Definition::Building_TourismBomb_XP2 &);
    // No separate body
    GameCore::Definition::Building_TourismBomb_XP2 & operator=(GameCore::Definition::Building_TourismBomb_XP2 &&);
    // XP2 declaration 0x2287b10
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2227860
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b20f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b070
    const char * GetTypeName() const;
    // No separate body
    const char * GetBuildingType() const;
    // No separate body
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee260
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2227870
    void SetTourismBombValue(int32 tourismBombValue);
    // No separate body
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287b30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x231b040
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x20
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Building_TourismBomb_XP2BuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ae0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287b20
    static void AssignProperty(GameCore::Definition::Building_TourismBomb_XP2 * building_TourismBomb_XP2, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder
namespace GameCore::Definition {
class Building_TourismBomb_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ee2a0
    static GameCore::Definition::Building_TourismBomb_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee340
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee350
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
