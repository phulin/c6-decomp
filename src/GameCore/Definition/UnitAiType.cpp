#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c640
void UnitAiType::SetAiType(const char* aiType) {
    m_AiType = aiType ? aiType : "";
    m_AiTypeHash = aiType ? GameCore::Utilities::MakeHash(aiType) : 0;
}

// Linux XP2 RVA 0x22755f0
UnitAiType::UnitAiType() = default;

// Linux XP2 RVA 0x2281580
// Linux XP2 RVA 0x22815b0
UnitAiType::~UnitAiType() = default;

// Linux XP2 RVA 0x231ef20
void UnitAiType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ef50
const char* UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

} // namespace GameCore::Definition
