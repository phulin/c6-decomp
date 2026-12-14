#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District_CitizenGreatPersonPoint : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5690
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f56b0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2230410
    District_CitizenGreatPersonPoint();
    // XP2 declaration 0x2230470
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230480
    void SetPointsPerTurn(int32_t pointsPerTurn);
    // XP2 declaration 0x227b190
    // XP2 declaration 0x227b1c0
    virtual ~District_CitizenGreatPersonPoint();
    // XP2 declaration 0x228dd40
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228faf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fb20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x22c3950
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231baa0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PointsPerTurn;  // 0x18
    String::Basic m_DistrictType;  // 0x20
    String::Basic m_GreatPersonClassType;  // 0x28
    const GameCore::Definition::District * m_DistrictReference;  // 0x30
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
