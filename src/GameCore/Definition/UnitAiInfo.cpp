#include "GameCore/Definition/UnitAiInfo.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c520
void UnitAiInfo::SetAiType(const char* aiType) {
    m_AiType = aiType ? aiType : "";
    m_AiTypeHash = aiType ? c6::initialization::MakeHash(aiType) : 0;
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

// XP2 pending 0x231eef0
void UnitAiInfo::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eef0: ret
    */
    xp2::unimplemented(0x231eef0);
}

// Linux XP2 RVA 0x2702be0
const char* UnitAiInfo::GetUnitType() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition
