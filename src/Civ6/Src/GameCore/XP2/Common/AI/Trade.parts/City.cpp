#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "au/GameCore/AI/Trade/City.cpp.h"

#include <algorithm>

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b49d0
City::City()
    : m_city(nullptr), m_curTradeRoutes(0), m_curTradeUnits(0) {}

// Linux XP2 RVA 0x21b4a30
void City::Initialize(GameCore::City::Instance * city) { this->m_city = city; }

// Linux XP2 RVA 0x21b4a40
void City::Update() {
    const GameCore::Player::Instance & owningPlayer =
        GameCore::Context::Globals::GetPlayer(m_city->GetOwner());
    const auto & cityKnowedge = owningPlayer.GetTargets().GetKnowledgeBase().GetKnownCities();
    const auto & cityLocation = m_city->GetLocation();
    const auto & visibility = owningPlayer.GetVisibility();
    const bool checkAllCities = m_tradeConnectedCities.size() == 0;
    const int RAILROAD_PLACEMENT_VALUE = 5;
    int checkedPaths = 0;
    const GameCore::Trade::Manager & tradeManager = GameCore::Trade::Manager::Get();

    for (const auto & knownCity : cityKnowedge) {
        auto it = std::find_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
            [knownCity](const CityTradeConnection & connection) {
                return connection.TradeCity == knownCity.GetId();
            });
        auto knownFailure = std::find(m_knownFailedConnections.begin(), m_knownFailedConnections.end(),
                                      knownCity.GetId());
        if (m_knownFailedConnections.end() != knownFailure) continue;

        if (it == m_tradeConnectedCities.end()) {
            const GameCore::City::Instance * const otherCity =
                GameCore::City::CManager::GetCity(knownCity.GetId());
            if (otherCity == m_city) continue;
            if (!otherCity) {
                m_tradeConnectedCities.erase(
                    std::remove_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
                        [knownCity](const CityTradeConnection & connection) {
                            return connection.TradeCity == knownCity.GetId();
                        }),
                    m_tradeConnectedCities.end());
                continue;
            }
            if (!visibility.IsRevealed(otherCity->GetLocation())) continue;
            if (!checkAllCities && checkedPaths++ > PATH_CHECKS_PER_TURN - 1) continue;

            if (GameCore::Trade::Movement::TestPath(
                    owningPlayer.GetID(), cityLocation, otherCity->GetLocation(), 1, nullptr)) {
                m_tradeConnectedCities.push_back(CityTradeConnection(knownCity.GetId()));
            } else {
                m_knownFailedConnections.push_back(knownCity.GetId());
            }
        } else {
            if (knownCity.GetOwner() == m_city->GetOwner()
                && knownCity.GetId() != m_city->GetComponentID() && !it->RailConnection) {
                if (tradeManager.BestPathConnectingValue(m_city->GetComponentID(), knownCity.GetId()) >=
                    RAILROAD_PLACEMENT_VALUE) {
                    it->RailConnection = true;
                    it->RailValue = 0;
                } else {
                    const int population = std::max(m_city->GetPopulation(), knownCity.GetPopulation());
                    it->RailValue = int(unsigned(population) * 100);
                }
            }
        }
    }

    if (checkedPaths == 0) m_knownFailedConnections.clear();
}

// Linux XP2 RVA 0x21b4fa0
bool City::HasTradePathTo(const GameCore::Player::CityID & city) const {
    return std::find_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
        // Linux XP2 RVA 0x21b5f20
        [city](const CityTradeConnection& connection) { return connection.TradeCity == city; })
        != m_tradeConnectedCities.end();
}

// Linux XP2 RVA 0x21b5020
void City::StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID &) {
    if (origin == m_city->GetComponentID()) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) + 1);
}

// Linux XP2 RVA 0x21b5060
void City::EndTradeRouteFrom(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Player::CityID cityID) {
    if (m_city && m_city->GetComponentID() == cityID) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) - 1);
}

} // namespace GameCore::AI::Trade

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b48e0
AutoVariableString City::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Trade Routes: %i, Cities: ", m_curTradeRoutes);
    return AutoVariableString("");
}

} // namespace GameCore::AI::Trade

// Linux XP2 RVA 0x21b4890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Trade::City & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Trade {
City::~City() = default;
}
