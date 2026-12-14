#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c520
void UnitAiInfo::SetAiType(const char* aiType) {
    m_AiType = aiType ? aiType : "";
    m_AiTypeHash = aiType ? GameCore::Utilities::MakeHash(aiType) : 0;
}

// Linux XP2 RVA 0x221c560
void UnitAiInfo::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x2275480
UnitAiInfo::UnitAiInfo() = default;

// Linux XP2 RVA 0x2281530
// Linux XP2 RVA 0x2281560
UnitAiInfo::~UnitAiInfo() = default;

// Linux XP2 RVA 0x231eef0
void UnitAiInfo::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x2702be0
const char* UnitAiInfo::GetUnitType() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition
