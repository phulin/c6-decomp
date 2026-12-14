#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221efb0
void Visibility::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221efd0
void Visibility::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
    m_VisibilityTypeHash = visibilityType ? GameCore::Utilities::MakeHash(visibilityType) : 0;
}

// Linux XP2 RVA 0x2277750
Visibility::Visibility() = default;

// Linux XP2 RVA 0x2281cb0
// Linux XP2 RVA 0x2281ce0
Visibility::~Visibility() = default;

// Linux XP2 RVA 0x231f2c0
void Visibility::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f2f0
const char* Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition
