#include "GameCore/Definition/Resource_Distribution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226c8e0
Resource_Distribution::Resource_Distribution() = default;

// Linux XP2 RVA 0x227fe20
Resource_Distribution::~Resource_Distribution() = default;

// Linux XP2 RVA 0x231de90
void Resource_Distribution::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x226c900
    void Resource_Distribution::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fe4f0
    void Resource_Distribution::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226c910
    void Resource_Distribution::SetAverage(std::int32_t average) { m_Average = average; }

    // Linux XP2 RVA 0x226c920
    void Resource_Distribution::SetContinents(std::int32_t continents) { m_Continents = continents; }

    // Linux XP2 RVA 0x226c930
    void Resource_Distribution::SetPercentAdjusted(std::int32_t percentAdjusted) { m_PercentAdjusted = percentAdjusted; }

    // Linux XP2 RVA 0x226c940
    void Resource_Distribution::SetPlentiful(std::int32_t plentiful) { m_Plentiful = plentiful; }

    // Linux XP2 RVA 0x226c950
    void Resource_Distribution::SetScarce(std::int32_t scarce) { m_Scarce = scarce; }

}
