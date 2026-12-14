#include "GameCore/Definition/great_work_object_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fda60
void GreatWorkObjectType::SetGreatWorkObjectType(const char* greatWorkObjectType) {
    m_GreatWorkObjectType = greatWorkObjectType ? greatWorkObjectType : "";
    m_GreatWorkObjectTypeHash = greatWorkObjectType ? c6::initialization::MakeHash(greatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fdaa0
void GreatWorkObjectType::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x21fdac0
void GreatWorkObjectType::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fdae0
void GreatWorkObjectType::SetPseudoYieldType(const char* pseudoYieldType) {
    m_PseudoYieldType = pseudoYieldType ? pseudoYieldType : "";
}

// Linux XP2 RVA 0x2238f90
GreatWorkObjectType::GreatWorkObjectType() = default;

// Linux XP2 RVA 0x227ced0
// Linux XP2 RVA 0x227cf20
GreatWorkObjectType::~GreatWorkObjectType() = default;

// Linux XP2 RVA 0x231c890
void GreatWorkObjectType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
