#include "GameCore/Definition/target_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x213d7a0
const char* TargetType::GetTargetType() const {
    return m_TargetType.c_str();
}

// Linux XP2 RVA 0x22193e0
void TargetType::SetTargetType(const char* targetType) {
    m_TargetType = targetType ? targetType : "";
    m_TargetTypeHash = targetType ? c6::initialization::MakeHash(targetType) : 0;
}

// Linux XP2 RVA 0x2270970
TargetType::TargetType() = default;

// Linux XP2 RVA 0x2280a10
// Linux XP2 RVA 0x2280a40
TargetType::~TargetType() = default;

// Linux XP2 RVA 0x231e800
void TargetType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e830
const char* TargetType::GetTypeName() const {
    return m_TargetType.c_str();
}

} // namespace GameCore::Definition
