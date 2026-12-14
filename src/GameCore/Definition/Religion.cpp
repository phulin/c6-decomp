#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a070
void Religion::SetColor(const char* color) {
    m_Color = color ? color : "";
}

// Linux XP2 RVA 0x220a090
void Religion::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x220a0b0
void Religion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x220a0d0
void Religion::SetReligionType(const char* religionType) {
    m_ReligionType = religionType ? religionType : "";
    m_ReligionTypeHash = religionType ? GameCore::Utilities::MakeHash(religionType) : 0;
}

// Linux XP2 RVA 0x2246310
Religion::Religion() = default;

// Linux XP2 RVA 0x227f970
// Linux XP2 RVA 0x227f9b0
Religion::~Religion() = default;

// Linux XP2 RVA 0x231dc90
void Religion::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
