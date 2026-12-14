#include "GameCore/Definition/unit_capture.hpp"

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
