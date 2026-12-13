#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class District_CitizenGreatPersonPoint : public IProperties {
public:
    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x2b14670
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenGreatPersonPoint
    // XP2 declaration 0x2230410
    District_CitizenGreatPersonPoint();
    // XP2 declaration 0x227b190
    // XP2 declaration 0x227b1c0
    virtual ~District_CitizenGreatPersonPoint();  // virtual slot 0
    // No separate body
    District_CitizenGreatPersonPoint(const GameCore::Definition::District_CitizenGreatPersonPoint &);
    // No separate body
    District_CitizenGreatPersonPoint(GameCore::Definition::District_CitizenGreatPersonPoint &&);
    // No separate body
    GameCore::Definition::District_CitizenGreatPersonPoint & operator=(const GameCore::Definition::District_CitizenGreatPersonPoint &);
    // No separate body
    GameCore::Definition::District_CitizenGreatPersonPoint & operator=(GameCore::Definition::District_CitizenGreatPersonPoint &&);
    // XP2 declaration 0x228dd40
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2230470
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3950
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5690
    void SetDistrictType(const char * districtType);
    // No separate body
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21f56b0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2230480
    void SetPointsPerTurn(int32 pointsPerTurn);
    // XP2 declaration 0x2b14650  stock definition
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228faf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2b14660  stock definition
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x228fb20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x231baa0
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
// GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder
namespace GameCore::Definition {
class District_CitizenGreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21f56d0
    static GameCore::Definition::District_CitizenGreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5790
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f57a0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class District_CitizenGreatPersonPointDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fae0
    static void AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder
namespace GameCore::Definition {
class District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fb00
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb10
    static void AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};
}
#endif // XP2 scaffold
