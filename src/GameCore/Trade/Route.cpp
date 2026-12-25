#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Trade/Route.hpp"
#include "FixedPointT.inl"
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
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c11b40
String::Basic Route::toLogString() const {
    String::Basic retValue("");
    String::Basic temp("");
    retValue.Format("Resource %d (x%d)", static_cast<int>(m_eResourceType), m_iResourceQuantity);
    retValue.Append(",Origin Yields");
    const uint numYields = Definitions::GetYieldDefinitions().GetCount();
    for (uint i = 0; i < numYields; ++i) {
        temp.Format(",%.2f", GetOriginYieldAmount(static_cast<YieldTypes>(i)).AsFloat());
        retValue.Append(temp);
    }
    retValue.Append(",Destination Yields");
    for (uint i = 0; i < numYields; ++i) {
        temp.Format(",%.2f", GetDestinationYieldAmount(static_cast<YieldTypes>(i)).AsFloat());
        retValue.Append(temp);
    }
    return retValue;
}

// Linux XP2 RVA 0x2c117a0
Route::~Route() = default;

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c0db10
int GameCore::Trade::Route::GetID() const { return m_iID; }

// Linux XP2 RVA 0x2c11a20
GameCore::ResourceTypes GameCore::Trade::Route::GetResourceTypeAttached() const { return m_eResourceType; }

// Linux XP2 RVA 0x2c11a30
int GameCore::Trade::Route::GetResourceAmountAttached() const { return m_iResourceQuantity; }

// Linux XP2 RVA 0x2c0d2b0
void GameCore::Trade::Route::SetFinalizing() { m_bFinalizing = true; }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c116d0
Route::Route()
    : m_iID(-1), m_iStartTurn(-1), m_eResourceType(ResourceTypes::NO_RESOURCE),
      m_iResourceQuantity(0), m_bFinalizing(false) {
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    m_axOriginYields.assign(count, FixedPoint(0));
    m_axDestinationYields.assign(count, FixedPoint(0));
}

// Linux XP2 RVA 0x2c117c0
void Route::Initialize(int id, int startTurn, Player::UnitID traderUnit, Player::CityID origin, Player::CityID destination) {
    m_iID = id;
    m_iStartTurn = startTurn;
    m_kTraderUnit = traderUnit;
    m_Origin = origin;
    m_Destination = destination;
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    m_axOriginYields.assign(count, FixedPoint(0));
    m_axDestinationYields.assign(count, FixedPoint(0));
    m_bFinalizing = false;
}

// Linux XP2 RVA 0x2c11a40
void Route::SetResourceAttached(ResourceTypes type, int amount) {
    m_eResourceType = type;
    m_iResourceQuantity = amount;
}

// Linux XP2 RVA 0x2bfd7f0
Player::UnitID Route::GetTraderUnit() const {
    return m_kTraderUnit;
}

// Linux XP2 RVA 0x20e3620
Player::CityID Route::GetOriginCity() const {
    return m_Origin;
}

// Linux XP2 RVA 0x2c11860
void Route::AdjustOriginYieldAmount(YieldTypes yield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axOriginYields.size())
        m_axOriginYields[index] = m_axOriginYields[index] + xChange;
}

// Linux XP2 RVA 0x2c11920
FixedPoint Route::GetOriginYieldAmount(YieldTypes yield) const {
    return Rules::Economic::Get().CalculateTradeRouteOriginYield(m_Origin, m_Destination, yield, m_eResourceType, false);
}

// Linux XP2 RVA 0x2c11cb0
FixedPoint Route::GetOriginYieldBonus(YieldTypes yield) const {
    FixedPoint bonus(0);
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axOriginYields.size()) bonus += m_axOriginYields[index];
    return bonus;
}

// Linux XP2 RVA 0x20e35b0
Player::CityID Route::GetDestinationCity() const {
    return m_Destination;
}

// Linux XP2 RVA 0x2c118c0
void Route::AdjustDestinationYieldAmount(YieldTypes yield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axDestinationYields.size())
        m_axDestinationYields[index] = m_axDestinationYields[index] + xChange;
}

// Linux XP2 RVA 0x2c119a0
FixedPoint Route::GetDestinationYieldAmount(YieldTypes yield) const {
    return Rules::Economic::Get().CalculateTradeRouteDestinationYield(m_Origin, m_Destination, yield, m_eResourceType, false);
}

// Linux XP2 RVA 0x2c11d00
FixedPoint Route::GetDestinationYieldBonus(YieldTypes yield) const {
    FixedPoint bonus(0);
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axDestinationYields.size()) bonus += m_axDestinationYields[index];
    return bonus;
}

// Linux XP2 RVA 0x2c11a50
AutoVariableString Route::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iID = %i, m_iStartTurn = %i, m_kTraderUnit.GetOwner() = %i, m_kTraderUnit.GetID() = %i, m_eResourceType = %i, m_iResourceQuantity = %i, m_Origin.GetOwner() = %i, m_Origin.GetID() = %i, m_Destination.GetOwner() = %i, m_Destination.GetID() = %i",
        m_iID, m_iStartTurn, m_kTraderUnit.GetOwner(), m_kTraderUnit.GetID(), m_eResourceType,
        m_iResourceQuantity, m_Origin.GetOwner(), m_Origin.GetID(), m_Destination.GetOwner(),
        m_Destination.GetID());
    return text;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c11d50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Route & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
