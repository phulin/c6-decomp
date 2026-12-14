#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216ec0
void SavingType::SetSavingType(const char* savingType) {
    m_SavingType = savingType ? savingType : "";
    m_SavingTypeHash = savingType ? GameCore::Utilities::MakeHash(savingType) : 0;
}

// Linux XP2 RVA 0x226dbc0
SavingType::SavingType() = default;

// Linux XP2 RVA 0x2280170
// Linux XP2 RVA 0x22801a0
SavingType::~SavingType() = default;

// Linux XP2 RVA 0x231e1c0
void SavingType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e1f0
const char* SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

} // namespace GameCore::Definition
