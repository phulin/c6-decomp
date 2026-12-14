#include "GameCore/Definition/Kind.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201270
void Kind::SetKind(const char* kind) {
    m_Kind = kind ? kind : "";
}

// Linux XP2 RVA 0x223d900
Kind::Kind() = default;

// Linux XP2 RVA 0x227dac0
// Linux XP2 RVA 0x227daf0
Kind::~Kind() = default;

// Linux XP2 RVA 0x231cc80
void Kind::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
