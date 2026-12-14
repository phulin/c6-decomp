#include "GameCore/Definition/great_work_valid_sub_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe120
void GreatWork_ValidSubType::SetGreatWorkObjectType(const char* greatWorkObjectType) {
    m_GreatWorkObjectType = greatWorkObjectType ? greatWorkObjectType : "";
    m_GreatWorkObjectTypeHash = greatWorkObjectType ? c6::initialization::MakeHash(greatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fe160
void GreatWork_ValidSubType::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? c6::initialization::MakeHash(greatWorkSlotType) : 0;
}

// Linux XP2 RVA 0x22393d0
GreatWork_ValidSubType::GreatWork_ValidSubType() = default;

// Linux XP2 RVA 0x227d040
// Linux XP2 RVA 0x227d070
GreatWork_ValidSubType::~GreatWork_ValidSubType() = default;

// Linux XP2 RVA 0x231c840
void GreatWork_ValidSubType::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
