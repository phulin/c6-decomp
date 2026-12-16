#pragma once

#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Quests::QuestData&);
IStream& operator>>(IStream&, GameCore::Quests::QuestData&);
OStream& operator<<(OStream&, const GameCore::Quests::Manager&);
IStream& operator>>(IStream&, GameCore::Quests::Manager&);
OStream& operator<<(OStream&, const GameCore::Emergency::Instance&);
IStream& operator>>(IStream&, GameCore::Emergency::Instance&);
OStream& operator<<(OStream&, const GameCore::Emergency::EmergencySignal&);
IStream& operator>>(IStream&, GameCore::Emergency::EmergencySignal&);
OStream& operator<<(OStream&, const GameCore::Emergency::Manager&);
IStream& operator>>(IStream&, GameCore::Emergency::Manager&);

} // namespace Serialization
