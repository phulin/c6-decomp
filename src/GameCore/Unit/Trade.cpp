#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Unit/Trade.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Trade/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c485a0
Trade::Trade() : m_pUnit(nullptr), m_vDomainPlunderImmunities{} {
    Reset();
}

// Linux XP2 RVA 0x2429480
Player::CityID Trade::GetLastDestinationTradeCity() const {
    return m_kDestinationTradeCity;
}

// Linux XP2 RVA 0x2809ce0
Player::CityID Trade::GetLastOriginTradeCity() const {
    return m_kOriginTradeCity;
}

// Linux XP2 RVA 0x2c48630
void Trade::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c485f0
void Trade::Reset() {
    m_kOriginTradeCity.Reset();
    m_kDestinationTradeCity.Reset();
    m_vDomainPlunderImmunities.fill(0);
}

// Linux XP2 RVA 0x2c487d0
bool Trade::IsImmuneToPlunder(DomainTypes eDomain) const {
    return m_vDomainPlunderImmunities[static_cast<int>(eDomain)] > 0;
}

// Linux XP2 RVA 0x2c487f0
void Trade::IncrementPlunderImmunity(DomainTypes eDomain) {
    ++m_vDomainPlunderImmunities[static_cast<int>(eDomain)];
}

// Linux XP2 RVA 0x2c48810
void Trade::DecrementPlunderImmunity(DomainTypes eDomain) {
    const int index = static_cast<int>(eDomain);
    --m_vDomainPlunderImmunities[index];
    if (m_vDomainPlunderImmunities[index] < 0) m_vDomainPlunderImmunities[index] = 0;
}

// Linux XP2 RVA 0x2c48750
void Trade::SetActiveRoute(Player::CityID kOriginTradeCity, Player::CityID kDestinationTradeCity) {
    if (!kOriginTradeCity.IsValid() || !kDestinationTradeCity.IsValid()) return;
    m_kOriginTradeCity = kOriginTradeCity;
    m_kDestinationTradeCity = kDestinationTradeCity;
    Reporting::Event::Send(Reporting::Event::Type(0xf210a56cu), m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c48670
bool Trade::IsOnActiveRoute() const {
    if (!(m_pUnit != nullptr)) return false;
    if (m_kOriginTradeCity.IsInvalid() || m_kDestinationTradeCity.IsInvalid()) return false;
    if (!Context::Globals::GetGame()) return false;
    return GameCore::Trade::Manager::Get().HasOutgoingRoute(m_kOriginTradeCity, m_kDestinationTradeCity,
                                                          m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c48860
AutoVariableString Trade::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_kOriginTradeCity.GetOwner(): %i, m_kOriginTradeCity.GetID(): %i, m_kDestinationTradeCity.GetOwner(): %i, m_kDestinationTradeCity.GetID(): %i",
        m_kOriginTradeCity.GetOwner(), m_kOriginTradeCity.GetID(),
        m_kDestinationTradeCity.GetOwner(), m_kDestinationTradeCity.GetID());
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c488f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Trade & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
