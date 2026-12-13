#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_GreatPersonPoint : public IProperties {
public:
    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x21d52b0
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPoint
    // XP2 declaration 0x22270b0
    Building_GreatPersonPoint();
    // XP2 declaration 0x2279540
    // XP2 declaration 0x2279570
    virtual ~Building_GreatPersonPoint();  // virtual slot 0
    // No separate body
    Building_GreatPersonPoint(const GameCore::Definition::Building_GreatPersonPoint &);
    // No separate body
    Building_GreatPersonPoint(GameCore::Definition::Building_GreatPersonPoint &&);
    // No separate body
    GameCore::Definition::Building_GreatPersonPoint & operator=(const GameCore::Definition::Building_GreatPersonPoint &);
    // No separate body
    GameCore::Definition::Building_GreatPersonPoint & operator=(GameCore::Definition::Building_GreatPersonPoint &&);
    // XP2 declaration 0x2284dd0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2227110
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b17d0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21edcf0
    void SetBuildingType(const char * buildingType);
    // No separate body
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21edd10
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2227120
    void SetPointsPerTurn(int32 pointsPerTurn);
    // XP2 declaration 0x2b146a0  stock definition
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287610
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x21d52a0  stock definition
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x22876a0
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x231b010
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x20
    String::Basic m_GreatPersonClassType;  // offset 0x28
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x30
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Building_GreatPersonPointBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22875d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287600
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPointCollectionBuilder
namespace GameCore::Definition {
class Building_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21edd30
    static GameCore::Definition::Building_GreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eddf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ede00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder
namespace GameCore::Definition {
class Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287620
    static const char * GetPropertySql();
    // XP2 declaration 0x2287680
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};
}
#endif // XP2 scaffold
