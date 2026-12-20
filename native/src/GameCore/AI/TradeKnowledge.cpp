#include "GameCore/AI/TradeKnowledge.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffc90
TradeKnowledge::TradeKnowledge()
    : m_owner{-1} {}

// Linux XP2 RVA 0x1fffcc0
void TradeKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_owner = player;
}

// Linux XP2 RVA 0x1fffcd0
void TradeKnowledge::Uninitialize() {
    m_owner = PlayerTypes{-1};
}

// Linux XP2 RVA 0x2000350
void TradeKnowledge::Reset() {
    m_bestTradeCity.Clear();
}

// Linux XP2 RVA 0x2004750
const GameCore::AI::CityTradeInfo & TradeKnowledge::GetBestTradeCity() const {
    return m_bestTradeCity;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffcb0
TradeKnowledge::~TradeKnowledge() = default;

} // namespace GameCore::AI
