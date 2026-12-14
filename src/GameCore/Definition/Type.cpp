#include "GameCore/Definition/Type.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ae00
void Type::SetKind(const char* kind) {
    m_Kind = kind ? kind : "";
}

// Linux XP2 RVA 0x221ae20
void Type::SetType(const char* type) {
    m_Type = type ? type : "";
    m_TypeHash = type ? GameCore::Utilities::MakeHash(type) : 0;
}

// Linux XP2 RVA 0x22732b0
Type::Type() = default;

// Linux XP2 RVA 0x2281140
// Linux XP2 RVA 0x2281170
Type::~Type() = default;

// Linux XP2 RVA 0x231ec40
void Type::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ec70
const char* Type::GetTypeName() const {
    return m_Type.c_str();
}

} // namespace GameCore::Definition
