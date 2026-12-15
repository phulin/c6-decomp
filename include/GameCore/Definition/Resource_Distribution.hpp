#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {

class Resource_Distribution : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetAverage(std::int32_t average);
    void SetContinents(std::int32_t continents);
    void SetPercentAdjusted(std::int32_t percentAdjusted);
    void SetPlentiful(std::int32_t plentiful);
    void SetScarce(std::int32_t scarce);

    Resource_Distribution();
    virtual ~Resource_Distribution();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_Average;  // 0x18
    std::int32_t m_Continents;  // 0x1c
    std::int32_t m_PercentAdjusted;  // 0x20
    std::int32_t m_Plentiful;  // 0x24
    std::int32_t m_Scarce;  // 0x28
};

} // namespace GameCore::Definition
