#include "GameCore/Definition/government_slot.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21faf30
void GovernmentSlot::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
    m_GovernmentSlotTypeHash = governmentSlotType ? c6::initialization::MakeHash(governmentSlotType) : 0;
}

// Linux XP2 RVA 0x21faf70
void GovernmentSlot::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2236350
GovernmentSlot::GovernmentSlot() = default;

// Linux XP2 RVA 0x227c600
// Linux XP2 RVA 0x227c630
GovernmentSlot::~GovernmentSlot() = default;

// Linux XP2 RVA 0x231c430
void GovernmentSlot::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29c6000
const char* GovernmentSlot::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
