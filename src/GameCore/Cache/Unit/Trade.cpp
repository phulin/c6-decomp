#include "GameCore/Cache/Unit/Trade.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "c6/trade/trade_unit.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2809b80
Trade::Trade(GameCore::Cache::Unit::Instance* pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2809b90
void Trade::Initialize(const GameCore::Unit::Trade* pkUnitTrade, bool) {
    Update(pkUnitTrade, false, false);
}

// Linux XP2 RVA 0x2809ba0
void Trade::Update(const GameCore::Unit::Trade* pkUnitTrade, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        decltype(m_Variants) check;
        Fill(pkUnitTrade, &check);
    }
    Fill(pkUnitTrade, &m_Variants);
}

// Linux XP2 RVA 0x2809bf0
void Trade::Fill(const GameCore::Unit::Trade* pkUnitTrade, GameCore::UnitTrade::Reflection::Variants1* pkBuffer) {
    const auto origin = pkUnitTrade->GetLastOriginTradeCity();
    pkBuffer->m_kOriginTradeCity = GameCore::Player::CityID(static_cast<GameCore::PlayerTypes>(origin.owner), origin.id);
    const auto destination = pkUnitTrade->GetLastDestinationTradeCity();
    pkBuffer->m_kDestinationTradeCity = GameCore::Player::CityID(static_cast<GameCore::PlayerTypes>(destination.owner), destination.id);
}

// Linux XP2 RVA 0x2809c40
void Trade::Update(const GameCore::Cache::UnitTrade::EventStream::Entry& kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x2809c50
GameCore::Player::CityID Trade::GetLastOriginTradeCityComponentID() const {
    return m_Variants.m_kOriginTradeCity;
}

// Linux XP2 RVA 0x2809c70
GameCore::Player::CityID Trade::GetLastDestinationTradeCityComponentID() const {
    return m_Variants.m_kDestinationTradeCity;
}

} // namespace GameCore::Cache::Unit
