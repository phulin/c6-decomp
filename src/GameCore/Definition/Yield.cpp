#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f7d0
void Yield::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x221f7f0
void Yield::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221f810
void Yield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2277a70
Yield::Yield() = default;

// Linux XP2 RVA 0x2281e60
// Linux XP2 RVA 0x2281ec0
Yield::~Yield() = default;

// Linux XP2 RVA 0x231f490
void Yield::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
