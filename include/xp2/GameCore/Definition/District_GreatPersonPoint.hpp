#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District_GreatPersonPoint : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5930
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5950
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2230910
    District_GreatPersonPoint();
    // XP2 declaration 0x2230970
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230980
    void SetPointsPerTurn(int32_t pointsPerTurn);
    // XP2 declaration 0x227b230
    // XP2 declaration 0x227b260
    virtual ~District_GreatPersonPoint();
    // XP2 declaration 0x228e7c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228fbf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fc20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x22c3f50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bac0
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
