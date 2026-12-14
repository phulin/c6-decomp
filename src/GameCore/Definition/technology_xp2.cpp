#include "GameCore/Definition/technology_xp2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2271e70
Technology_XP2::Technology_XP2() = default;

// Linux XP2 RVA 0x2280c80
// Linux XP2 RVA 0x2280cb0
Technology_XP2::~Technology_XP2() = default;

// Linux XP2 RVA 0x231e8c0
void Technology_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e8f0
const char* Technology_XP2::GetTypeName() const {
    return m_TechnologyType.c_str();
}

} // namespace GameCore::Definition
