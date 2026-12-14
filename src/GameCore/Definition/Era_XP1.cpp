#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7f40
void Era_XP1::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x2232e80
Era_XP1::Era_XP1() = default;

// Linux XP2 RVA 0x227ba60
// Linux XP2 RVA 0x227ba90
Era_XP1::~Era_XP1() = default;

// Linux XP2 RVA 0x231bdf0
void Era_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231be20
const char* Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
