#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class MutuallyExclusiveBuilding : public IProperties {
public:
    const Building* m_MutuallyExclusiveBuildingReference{};

    // Linux XP2 RVA 0x1fe5320
    [[nodiscard]] const Building* GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuilding
    // XP2 declaration 0x223f4f0
    MutuallyExclusiveBuilding();
    // XP2 declaration 0x227e180
    // XP2 declaration 0x227e1b0
    virtual ~MutuallyExclusiveBuilding();  // virtual slot 0
    // No separate body
    MutuallyExclusiveBuilding(const GameCore::Definition::MutuallyExclusiveBuilding &);
    // No separate body
    MutuallyExclusiveBuilding(GameCore::Definition::MutuallyExclusiveBuilding &&);
    // No separate body
    GameCore::Definition::MutuallyExclusiveBuilding & operator=(const GameCore::Definition::MutuallyExclusiveBuilding &);
    // No separate body
    GameCore::Definition::MutuallyExclusiveBuilding & operator=(GameCore::Definition::MutuallyExclusiveBuilding &&);
    // XP2 declaration 0x22854d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f550
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8830
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuilding() const;
    // XP2 declaration 0x2203500
    void SetBuilding(const char * building);
    // No separate body
    const char * GetMutuallyExclusiveBuilding() const;
    // XP2 declaration 0x2203520
    void SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding);
    // No separate body
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2299e30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2299e60
    void SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
    // XP2 declaration 0x231d0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Building;  // offset 0x18
    String::Basic m_MutuallyExclusiveBuilding;  // offset 0x20
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class MutuallyExclusiveBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e20
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder
namespace GameCore::Definition {
class MutuallyExclusiveBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2203540
    static GameCore::Definition::MutuallyExclusiveBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22035e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22035f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e50
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
};
}
#endif // XP2 scaffold
