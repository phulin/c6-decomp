#include "GameCore/Game/History/Moment.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 8;

// Linux XP2 RVA 0x29df6f0
OStream& operator<<(OStream& stream, const GameCore::Game::History::Moment& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_eTypeHash);
    stream << value.m_iTurn;
    stream << value.m_kActionPlot;
    stream << value.m_eActingPlayerID;
    stream << value.m_iID;
    stream << value.m_bHasEverBeenCommemorated;
    stream << value.m_eGameEra;
    stream << value.m_vExtraData;
    stream << value.m_kCityName;
    stream << value.m_kUnitCitizenName;
    stream << value.m_kOtherCityName;
    stream << value.m_iEraScore;
    return stream;
}

} // namespace Serialization
