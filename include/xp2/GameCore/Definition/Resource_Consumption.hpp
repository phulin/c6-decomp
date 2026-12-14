#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource_Consumption : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226c610
    Resource_Consumption();
    // XP2 declaration 0x227fdd0
    // XP2 declaration 0x227fe00
    virtual ~Resource_Consumption();
    // XP2 declaration 0x231de30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ResourceTypeHash;  // 0x18
    int32_t m_BaseExtractionRate;  // 0x1c
    int32_t m_CO2perkWh;  // 0x20
    int32_t m_ImprovedExtractionRate;  // 0x24
    int32_t m_PowerProvided;  // 0x28
    int32_t m_StockpileCap;  // 0x2c
    String::Basic m_ResourceType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ObsoleteTech;  // 0x38
    bool m_Accumulate;  // 0x48
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x50
    const GameCore::Definition::Technology * m_TechnologyReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
