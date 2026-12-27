#include "AutoVariableString.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "au/GameCore/City/FeatureAppealModifier.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x288a120
AutoVariableString FeatureAppealModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eFeature=%i, m_iModifier=%i", m_eFeature, m_iModifier);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x288c2e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureAppealModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
