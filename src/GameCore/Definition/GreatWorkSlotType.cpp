#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc40
void GreatWorkSlotType::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? GameCore::Utilities::MakeHash(greatWorkSlotType) : 0;
}

// Linux XP2 RVA 0x2239280
GreatWorkSlotType::GreatWorkSlotType() = default;

// Linux XP2 RVA 0x227cf40
// Linux XP2 RVA 0x227cf70
GreatWorkSlotType::~GreatWorkSlotType() = default;

// Linux XP2 RVA 0x231c8e0
void GreatWorkSlotType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c910
const char* GreatWorkSlotType::GetTypeName() const {
    return m_GreatWorkSlotType.c_str();
}

} // namespace GameCore::Definition
