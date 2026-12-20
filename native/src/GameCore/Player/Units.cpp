#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Units.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance * Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe4da0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::begin() {
    return m_kUnits.begin();
}

// Linux XP2 RVA 0x1fe4db0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::end() {
    return m_kUnits.end();
}

// Linux XP2 RVA 0x2036bb0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return m_kUnits.begin();
}

// Linux XP2 RVA 0x2036bc0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return m_kUnits.end();
}

// Linux XP2 RVA 0x20bd020
const GameCore::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}

// Linux XP2 RVA 0x24230f0
void Units::ChangeExtraSpreadCharges(int iChange) {
    m_iExtraSpreadCharges = m_iExtraSpreadCharges.get() + iChange;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2d9e7a0
bool GameCore::Player::Units::IsSettlingDisabled() const { return m_bNoSettlingCities.get(); }

// Linux XP2 RVA 0x2bf55a0
bool GameCore::Player::Units::IsNoForeignHeal() const { return m_bNoForeignHeal.get(); }

// Linux XP2 RVA 0x2bf55b0
bool GameCore::Player::Units::IsNoNeutralHeal() const { return m_bNoNeutralHeal.get(); }

// Linux XP2 RVA 0x2705c80
GameCore::YieldTypes GameCore::Player::Units::GetBannedProductionYield() const { return m_eBannedProductionYield.get(); }

// Linux XP2 RVA 0x285f7c0
GameCore::YieldTypes GameCore::Player::Units::GetFavoredProductionYield() const { return m_eFavoredProductionYield.get(); }

// Linux XP2 RVA 0x2c2c380
int GameCore::Player::Units::GetEmbarkedMovementModifier() const { return m_iEmbarkedMovementModifier.get(); }

// Linux XP2 RVA 0x2c45830
int GameCore::Player::Units::GetRockBandAlbumSalesModifier() const { return m_iRockBandAlbumSalesModifier.get(); }

// Linux XP2 RVA 0x24254a0
uint GameCore::Player::Units::GetPeakUnits() const { return m_uiPeakUnits; }
