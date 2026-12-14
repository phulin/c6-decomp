#include "GameCore/AI/TradeKnowledge.hpp"

// XP2 test 0x1fffcc0 TradeKnowledge::Initialize
// XP2 test 0x1fffcd0 TradeKnowledge::Uninitialize
// XP2 test 0x1fffce0 TradeKnowledge::IncrementTurn
// XP2 test 0x1fffcf0 TradeKnowledge::CalculateBestTradeRouteValue
// XP2 test 0x2000340 TradeKnowledge::DoTurnActivate
// XP2 test 0x2000350 TradeKnowledge::Reset
// XP2 test 0x2000360 TradeKnowledge::toString
// XP2 test 0x2004750 TradeKnowledge::GetBestTradeCity
// XP2 test 0x21b1070 TradeKnowledge::operator=

#include <stdexcept>

namespace GameCore::AI {
struct TradeKnowledgeTest {
    static CityTradeInfo& BestCity(TradeKnowledge& trade) {
        if (trade.m_owner != PlayerTypes{-1}) throw std::runtime_error("trade knowledge owner");
        return trade.m_bestTradeCity;
    }
};
} // namespace GameCore::AI

namespace Simulation::Test {
void CheckCityTradeInfo(GameCore::AI::CityTradeInfo&, GameCore::Definition::Repository&);

void CheckTradeKnowledge(GameCore::Definition::Repository& repo) {
    GameCore::AI::TradeKnowledge trade;
    CheckCityTradeInfo(GameCore::AI::TradeKnowledgeTest::BestCity(trade), repo);
}
} // namespace Simulation::Test
