#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "au/GameCore/AI/CivKnowledgeLog.cpp.h"

namespace GameCore::Definition {
// Find comes before At, which uses the same vector access.
template const Yield* DefinitionCollectionWithTypeIndex<Yield>::Find(uint32_t) const;
}

// Emitted first, so that the compiler knows they cannot throw.
// (conversion instantiation removed)
// (conversion instantiation removed)
// (conversion instantiation removed)
template const GameCore::AI::BarbarianKnowledge* ::Types::Vector<GameCore::AI::BarbarianKnowledge, ::Types::LinearAlloc::Default<1, 0>>::begin() const;
template const GameCore::AI::WarKnowledge* ::Types::Vector<GameCore::AI::WarKnowledge, ::Types::LinearAlloc::Default<1, 0>>::begin() const;
template const FixedPointT<8>& ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>::operator[](size_t) const;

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
