#include "AutoVariableString.hpp"
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a7efa0
GreatWorkObjectTourismModifier::GreatWorkObjectTourismModifier()
    : m_eGreatWorkObjectType(GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE), m_iTourismMod(0), m_bNoTourism(false) {}

// Linux XP2 RVA 0x2a81ca0
AutoVariableString GreatWorkObjectTourismModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("GreatWorkObject: %i, Tourism: %i", m_eGreatWorkObjectType, m_iTourismMod);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d0c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatWorkObjectTourismModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
