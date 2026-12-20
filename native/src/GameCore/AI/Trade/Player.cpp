#include "GameCore/AI/Trade/Player.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Trade/TradeAiRecruiter.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b50b0
Player::Player() {
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
    m_turnsSinceRailroadTree = -1;
    m_bestTechDrivenRoad = RouteTypes{-1};
}

// Linux XP2 RVA 0x21b50e0
bool Player::Initialize(GameCore::Player::Instance * player, GameCore::IDType econControlId) {
    if (!m_Initialized) {
        m_player = player;
        m_controlId = econControlId;
        m_turnsSinceRailroadTree = -1;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x21b5100
void Player::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
}

// Linux XP2 RVA 0x21b51a0
void Player::UnlockNewRoute(GameCore::RouteTypes route) {
    if (m_bestTechDrivenRoad < route) m_bestTechDrivenRoad = route;
}

} // namespace GameCore::AI::Trade

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b50d0
Player::~Player() = default;

} // namespace GameCore::AI::Trade
