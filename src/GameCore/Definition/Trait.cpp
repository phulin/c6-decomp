#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Trait.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Trait.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x221a140
void Trait::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221a1a0
void Trait::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221a200
void Trait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
        m_TraitTypeHash = GameCore::Utilities::MakeHash(traitType);
    } else {
        m_TraitType.Empty();
        m_TraitTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231ea90
const char * Trait::GetTypeName() const {
    return m_TraitType.c_str();
}







// Linux XP2 RVA 0x2915680
const TraitModifierReferenceCollection & Trait::GetModifierCollection() const {
    return m_ModifierCollection;
}



} // namespace GameCore::Definition
