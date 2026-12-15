#include "GameCore/Definition/UnitCapture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c7f0
void UnitCapture::SetBecomesUnitType(const char* becomesUnitType) {
    m_BecomesUnitType = becomesUnitType ? becomesUnitType : "";
}

// Linux XP2 RVA 0x221c810
void UnitCapture::SetCapturedUnitType(const char* capturedUnitType) {
    m_CapturedUnitType = capturedUnitType ? capturedUnitType : "";
}

// Linux XP2 RVA 0x2275680
UnitCapture::UnitCapture() = default;

// Linux XP2 RVA 0x22815d0
// Linux XP2 RVA 0x2281600
UnitCapture::~UnitCapture() = default;

// Linux XP2 RVA 0x231ef80
void UnitCapture::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2324030
    [[nodiscard]] std::int32_t UnitCapture::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22756e0
    void UnitCapture::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2313380
    void UnitCapture::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2324dd0
    void UnitCapture::SetBecomeUnitReference(const Unit* becomeUnitReference) { m_BecomeUnitReference = becomeUnitReference; }

    // Linux XP2 RVA 0x21d65e0
    [[nodiscard]] const Unit* UnitCapture::GetBecomeUnitReference() const { return m_BecomeUnitReference; }

}
