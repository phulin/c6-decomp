#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_GreatPersonPoint : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21edcf0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21edd10
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x22270b0
    Building_GreatPersonPoint();
    // XP2 declaration 0x2227110
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227120
    void SetPointsPerTurn(int32_t pointsPerTurn);
    // XP2 declaration 0x2279540
    // XP2 declaration 0x2279570
    virtual ~Building_GreatPersonPoint();
    // XP2 declaration 0x2284dd0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287610
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x22876a0
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x22b17d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b010
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PointsPerTurn;  // 0x18
    String::Basic m_BuildingType;  // 0x20
    String::Basic m_GreatPersonClassType;  // 0x28
    const GameCore::Definition::Building * m_BuildingReference;  // 0x30
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
