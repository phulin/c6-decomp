#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8110
void Era_XP2::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x2232f10
Era_XP2::Era_XP2() = default;

// Linux XP2 RVA 0x227bab0
// Linux XP2 RVA 0x227bae0
Era_XP2::~Era_XP2() = default;

// Linux XP2 RVA 0x231be50
void Era_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231be80
const char* Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
