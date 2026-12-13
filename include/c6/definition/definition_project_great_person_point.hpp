#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Project_GreatPersonPoint : public IProperties {
public:
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x21d60b0
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::uint32_t m_PointProgressionModelHash{};
    std::int32_t m_PointProgressionParam1{};
    std::int32_t m_Points{};

    // Linux XP2 RVA 0x2b148a0
    [[nodiscard]] std::uint32_t GetPointProgressionModelHash() const { return m_PointProgressionModelHash; }
    // Linux XP2 RVA 0x21d60d0
    [[nodiscard]] std::int32_t GetPointProgressionParam1() const { return m_PointProgressionParam1; }
    // Linux XP2 RVA 0x21d60c0
    [[nodiscard]] std::int32_t GetPoints() const { return m_Points; }

#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPoint
    // XP2 declaration 0x2243250
    Project_GreatPersonPoint();
    // XP2 declaration 0x227ecf0
    // XP2 declaration 0x227ed30
    virtual ~Project_GreatPersonPoint();  // virtual slot 0
    // No separate body
    Project_GreatPersonPoint(const GameCore::Definition::Project_GreatPersonPoint &);
    // No separate body
    Project_GreatPersonPoint(GameCore::Definition::Project_GreatPersonPoint &&);
    // No separate body
    GameCore::Definition::Project_GreatPersonPoint & operator=(const GameCore::Definition::Project_GreatPersonPoint &);
    // No separate body
    GameCore::Definition::Project_GreatPersonPoint & operator=(GameCore::Definition::Project_GreatPersonPoint &&);
    // XP2 declaration 0x229b020
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22432d0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1c40
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x22069a0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // No separate body
    const char * GetPointProgressionModel() const;
    // XP2 declaration 0x22069c0
    void SetPointProgressionModel(const char * pointProgressionModel);
    // XP2 declaration 0x22432e0
    void SetPointProgressionParam1(int32 pointProgressionParam1);
    // XP2 declaration 0x22432f0
    void SetPoints(int32 points);
    // No separate body
    const char * GetProjectType() const;
    // XP2 declaration 0x2206a00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x229b920
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // No separate body
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b950
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x231d5a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GreatPersonClassType;  // offset 0x28
    String::Basic m_PointProgressionModel;  // offset 0x30
    String::Basic m_ProjectType;  // offset 0x38
    const GameCore::Definition::Project * m_ProjectReference;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPointCollectionBuilder
namespace GameCore::Definition {
class Project_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x2206a20
    static GameCore::Definition::Project_GreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206b20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206b30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder
namespace GameCore::Definition {
class Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b8e0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b910
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder
namespace GameCore::Definition {
class Project_GreatPersonPointProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b930
    static const char * GetPropertySql();
    // XP2 declaration 0x229b940
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::Project * projectReference);
};
}
#endif // XP2 scaffold
