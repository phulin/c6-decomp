#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/TradeKnowledge.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1ffd1e0
OStream& operator<<(OStream& stream, const GameCore::AI::TradeKnowledge& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_owner;
    stream << value.m_bestTradeCity.m_kFromCity;
    stream << value.m_bestTradeCity.m_kToCity;
    stream << value.m_bestTradeCity.m_kTradeYieldValuesForOriginCity;
    stream << value.m_bestTradeCity.m_kTradeYieldValuesForDestinationCity;
    stream << value.m_bestTradeCity.m_eBestYieldForDestinationCity;
    stream << value.m_bestTradeCity.m_eBestYieldForOriginCity;
    stream << value.m_bestTradeCity.m_xTotalValue;
    return stream;
}

// Linux XP2 RVA 0x1ffd270
IStream& operator>>(IStream& stream, GameCore::AI::TradeKnowledge& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_owner;
    stream >> value.m_bestTradeCity.m_kFromCity;
    stream >> value.m_bestTradeCity.m_kToCity;
    stream >> value.m_bestTradeCity.m_kTradeYieldValuesForOriginCity;
    stream >> value.m_bestTradeCity.m_kTradeYieldValuesForDestinationCity;
    stream >> value.m_bestTradeCity.m_eBestYieldForDestinationCity;
    stream >> value.m_bestTradeCity.m_eBestYieldForOriginCity;
    stream >> value.m_bestTradeCity.m_xTotalValue;
    return stream;
}

} // namespace Serialization
