#include "GameCore/Player/FeatureUnlock.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a812a0
FeatureUnlock::FeatureUnlock()
    : m_eFeature(FeatureTypes(-1)), m_eCivic(CivicTypes(-1)) {}

} // namespace GameCore::Player
