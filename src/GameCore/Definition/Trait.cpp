#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a140
void Trait::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221a1a0
void Trait::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221a200
void Trait::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
    m_TraitTypeHash = traitType ? GameCore::Utilities::MakeHash(traitType) : 0;
}

// Linux XP2 RVA 0x2272960
Trait::Trait() = default;

// Linux XP2 RVA 0x2280ee0
// Linux XP2 RVA 0x2280f20
Trait::~Trait() = default;

// Linux XP2 RVA 0x231ea60
void Trait::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ea90
const char* Trait::GetTypeName() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x263d5c0
const char* Trait::GetTraitType() const {
    return m_TraitType.c_str();
}

} // namespace GameCore::Definition
