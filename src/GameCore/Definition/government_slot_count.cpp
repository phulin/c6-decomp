#include "GameCore/Definition/government_slot_count.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb180
void Government_SlotCount::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
}

// Linux XP2 RVA 0x21fb1a0
void Government_SlotCount::SetGovernmentType(const char* governmentType) {
    m_GovernmentType = governmentType ? governmentType : "";
    m_GovernmentTypeHash = governmentType ? c6::initialization::MakeHash(governmentType) : 0;
}

// Linux XP2 RVA 0x2236570
Government_SlotCount::Government_SlotCount() = default;

// Linux XP2 RVA 0x227c6a0
// Linux XP2 RVA 0x227c6d0
Government_SlotCount::~Government_SlotCount() = default;

// Linux XP2 RVA 0x231c340
void Government_SlotCount::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
