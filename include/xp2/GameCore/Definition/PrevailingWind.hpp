#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class PrevailingWind : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2205c70
    void SetDirectionType(const char * directionType);
    // XP2 declaration 0x2241f40
    PrevailingWind();
    // XP2 declaration 0x2241f80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2241f90
    void SetMaximumLatitude(int32_t maximumLatitude);
    // XP2 declaration 0x2241fa0
    void SetMinimumLatitude(int32_t minimumLatitude);
    // XP2 declaration 0x2241fb0
    void SetWeight(int32_t weight);
    // XP2 declaration 0x227ea40
    // XP2 declaration 0x227ea70
    virtual ~PrevailingWind();
    // XP2 declaration 0x22f0e30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d550
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_MaximumLatitude;  // 0x18
    int32_t m_MinimumLatitude;  // 0x1c
    int32_t m_Weight;  // 0x20
    String::Basic m_DirectionType;  // 0x28
};

} // namespace xp2::GameCore::Definition
