#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/Trade.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Trade = 2;

// Linux XP2 RVA 0x2c48500
OStream& operator<<(OStream& stream, const GameCore::Unit::Trade& value) {
    stream << CurrentVersion_Unit_Trade;
    stream << value.m_kOriginTradeCity;
    stream << value.m_kDestinationTradeCity;
    stream << value.m_vDomainPlunderImmunities;
    return stream;
}

// Linux XP2 RVA 0x2c48550
IStream& operator>>(IStream& stream, GameCore::Unit::Trade& value) {
    int version;
    stream >> version;
    stream >> value.m_kOriginTradeCity;
    stream >> value.m_kDestinationTradeCity;
    if (version >= 2) stream >> value.m_vDomainPlunderImmunities;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "au/GameCore/Unit/Trade.cpp.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c485a0
Trade::Trade() : m_pUnit(nullptr), m_vDomainPlunderImmunities{} {
    Reset();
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
    Reporting::Event::Send(0xf210a56cu, m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c48670
bool Trade::IsOnActiveRoute() const {
    if (!(m_pUnit != nullptr)) return false;
    if (m_kOriginTradeCity.IsInvalid() || m_kDestinationTradeCity.IsInvalid()) return false;
    if (!Context::Globals::GetGame()) return false;
    return GameCore::Trade::Manager::Get().HasOutgoingRoute(m_kOriginTradeCity, m_kDestinationTradeCity,
                                                          m_pUnit->GetComponentID());
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c488f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Trade & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
