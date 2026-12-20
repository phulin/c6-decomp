#include "GameCore/Player/HeroClaimData.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x269ee50
HeroClaimData::HeroClaimData()
    : m_eHeroClass(HeroClassTypes::NO_HERO_CLASS), m_eClaimEra(EraTypes::NO_ERA),
      m_iClaimTurn(-1), m_eLastAppearanceEra(EraTypes::NO_ERA) {}

} // namespace GameCore::Player
