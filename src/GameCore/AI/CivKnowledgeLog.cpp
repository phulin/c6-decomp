#include "FixedPointT.inl"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/TradeKnowledge.inl"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "String/Basic.hpp"
#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"

namespace GameCore::Definition {
// Find comes before At, which uses the same vector access.
template const Yield* DefinitionCollectionWithTypeIndex<Yield>::Find(uint32_t) const;
}

// Emitted first, so that the compiler knows they cannot throw.
template Types::ptr64<FixedPointT<8>>::operator FixedPointT<8>*() const;
template Types::ptr64<GameCore::AI::BarbarianKnowledge>::operator GameCore::AI::BarbarianKnowledge*() const;
template Types::ptr64<GameCore::AI::WarKnowledge>::operator GameCore::AI::WarKnowledge*() const;
template const GameCore::AI::BarbarianKnowledge* Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1, 0>>::begin() const;
template const GameCore::AI::WarKnowledge* Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1, 0>>::begin() const;
template const FixedPointT<8>& Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0>>::operator[](size_t) const;

namespace GameCore::AI {

// Linux XP2 RVA 0x2002070
void CivKnowledge::LogCivKnowledge() const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x17115e42u);
    if (!log || !log->IsEnabled()) return;
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    ::String::Basic yields("");
    ::String::Basic text;
    for (size_t i = 0; i < Definitions::GetYieldDefinitions().GetCount(); ++i) {
        text.Format("%s %3.2f +/- %3.2f,", Definitions::GetYieldDefinitions().At(static_cast<uint>(i))->GetYieldType(),
                    m_yieldAverage[i].AsFloat(), m_yieldError[i].AsFloat());
        yields += text;
    }
    log->Message("%d, %d, START LOG, , %s", gameTurn, m_owner, yields.c_str());
    const CityTradeInfo& trade = m_tradeKnowledge.GetBestTradeCity();
    log->Message("%d, %d, TRADE, TO %d, VAL %3.2f", gameTurn, m_owner, trade.m_kToCity.GetPlayer(),
                 trade.m_xTotalValue.AsFloat());
    for (const CityKnowledge& city : m_knownCities) city.LogCityKnowledge(gameTurn, m_owner, log);
    for (const ArmyKnowledge& army : m_playerArmies) army.LogArmyKnowledge(gameTurn, m_owner, log);
    for (const BarbarianKnowledge& camp : m_barbarians) camp.LogBarbarianKnowledge(gameTurn, m_owner, log);
    for (const WarKnowledge& war : m_warKnowledge) war.LogWarKnowledge(gameTurn, m_owner, log);
}

} // namespace GameCore::AI
