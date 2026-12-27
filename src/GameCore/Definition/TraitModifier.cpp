#include "String/BasicT.inl"
#include "GameCore/Definition/TraitModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TraitModifier.cpp.h"







// Linux XP2 RVA 0x29156b0
uint32 GameCore::Definition::TraitModifier::GetModifierIdHash() const {
    return m_ModifierIdHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a380
void TraitModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
        m_ModifierIdHash = GameCore::Utilities::MakeHash(modifierId);
    } else {
        m_ModifierId.Empty();
        m_ModifierIdHash = 0;
    }
}







} // namespace GameCore::Definition
