#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class District_GreatPersonPoint : public IProperties {
public:
    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x21d5960
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPoint
    // XP2 declaration 0x2230910
    District_GreatPersonPoint();
    // XP2 declaration 0x227b230
    // XP2 declaration 0x227b260
    virtual ~District_GreatPersonPoint();  // virtual slot 0
    // No separate body
    District_GreatPersonPoint(const GameCore::Definition::District_GreatPersonPoint &);
    // No separate body
    District_GreatPersonPoint(GameCore::Definition::District_GreatPersonPoint &&);
    // No separate body
    GameCore::Definition::District_GreatPersonPoint & operator=(const GameCore::Definition::District_GreatPersonPoint &);
    // No separate body
    GameCore::Definition::District_GreatPersonPoint & operator=(GameCore::Definition::District_GreatPersonPoint &&);
    // XP2 declaration 0x228e7c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2230970
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3f50
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5930
    void SetDistrictType(const char * districtType);
    // No separate body
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21f5950
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2230980
    void SetPointsPerTurn(int32 pointsPerTurn);
    // XP2 declaration 0x2b14600  stock definition
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228fbf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x21d5950  stock definition
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x228fc20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x231bac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DistrictType;  // offset 0x20
    String::Basic m_GreatPersonClassType;  // offset 0x28
    const GameCore::Definition::District * m_DistrictReference;  // offset 0x30
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPointCollectionBuilder
namespace GameCore::Definition {
class District_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21f5970
    static GameCore::Definition::District_GreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5a40
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class District_GreatPersonPointDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fbb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fbe0
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder
namespace GameCore::Definition {
class District_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc00
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc10
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};
}
#endif // XP2 scaffold
