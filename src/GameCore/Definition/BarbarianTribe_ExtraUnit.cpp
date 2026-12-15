#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea630
void BarbarianTribe_ExtraUnit::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? GameCore::Utilities::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x21ea670
void BarbarianTribe_ExtraUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2222910
BarbarianTribe_ExtraUnit::BarbarianTribe_ExtraUnit() = default;

// Linux XP2 RVA 0x22789c0
// Linux XP2 RVA 0x22789f0
BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit() = default;

// Linux XP2 RVA 0x231ad60
void BarbarianTribe_ExtraUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2222970
    void BarbarianTribe_ExtraUnit::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ac900
    void BarbarianTribe_ExtraUnit::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2222980
    void BarbarianTribe_ExtraUnit::SetNumber(std::int32_t number) { m_Number = number; }

    // Linux XP2 RVA 0x28298d0
    [[nodiscard]] const char* BarbarianTribe_ExtraUnit::GetUnitType() const { return m_UnitType.c_str(); }

    // Linux XP2 RVA 0x28298e0
    [[nodiscard]] std::int32_t BarbarianTribe_ExtraUnit::GetNumber() const { return m_Number; }

    // Linux XP2 RVA 0x28298b0
    [[nodiscard]] std::uint32_t BarbarianTribe_ExtraUnit::GetTribeTypeHash() const { return m_TribeTypeHash; }

}
