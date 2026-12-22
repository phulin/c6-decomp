#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2c9a940
OStream& operator<<(OStream& stream, const GameCore::Quests::QuestData& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_eState);
    stream << value.m_eClient;
    stream << value.m_eActor;
    stream << value.m_eType;
    stream << value.m_iID;
    stream << value.m_iTurnStarted;
    stream << value.m_iTurnCompleted;
    return stream;
}

} // namespace Serialization
