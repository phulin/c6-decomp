#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f0f0
void Visibility_XP2::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
    m_VisibilityTypeHash = visibilityType ? GameCore::Utilities::MakeHash(visibilityType) : 0;
}

// Linux XP2 RVA 0x22777d0
Visibility_XP2::Visibility_XP2() = default;

// Linux XP2 RVA 0x2281d00
// Linux XP2 RVA 0x2281d30
Visibility_XP2::~Visibility_XP2() = default;

// Linux XP2 RVA 0x231f320
void Visibility_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f350
const char* Visibility_XP2::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition
