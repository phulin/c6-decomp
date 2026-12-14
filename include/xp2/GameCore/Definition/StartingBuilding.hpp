#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartingBuilding : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2218740
    void SetBuilding(const char * building);
    // XP2 declaration 0x2218760
    void SetDistrict(const char * district);
    // XP2 declaration 0x22187c0
    void SetEra(const char * era);
    // XP2 declaration 0x22187e0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x226f5c0
    StartingBuilding();
    // XP2 declaration 0x226f650
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226f660
    void SetIsMinorOnly(bool minorOnly);
    // XP2 declaration 0x22806d0
    // XP2 declaration 0x2280710
    virtual ~StartingBuilding();
    // XP2 declaration 0x2286010
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2307c30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e680
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23211d0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2321200
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // XP2 declaration 0x2321230
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2321260
    void SetEraReference(const GameCore::Definition::Era * eraReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_Building;  // 0x18
    String::Basic m_Era;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_District;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinDifficulty;  // 0x38
    bool m_MinorOnly;  // 0x48
    const GameCore::Definition::Building * m_BuildingReference;  // 0x50
    const GameCore::Definition::Difficulty * m_DifficultyReference;  // 0x58
    const GameCore::Definition::District * m_DistrictReference;  // 0x60
    const GameCore::Definition::Era * m_EraReference;  // 0x68
};

} // namespace xp2::GameCore::Definition
