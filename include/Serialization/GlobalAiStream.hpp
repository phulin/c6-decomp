#pragma once

#include "XP2/Types.hpp"

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::GlobalAi&);
IStream& operator>>(IStream&, GameCore::AI::GlobalAi&);

OStream& operator<<(OStream&, const GameCore::AI::MayhemTracker&);
IStream& operator>>(IStream&, GameCore::AI::MayhemTracker&);

OStream& operator<<(OStream&, const GameCore::AI::Control::Factory&);
IStream& operator>>(IStream&, GameCore::AI::Control::Factory&);

OStream& operator<<(OStream&, const GameCore::AI::Control::ControlPriority&);
IStream& operator>>(IStream&, GameCore::AI::Control::ControlPriority&);

OStream& operator<<(OStream&, const GameCore::AI::EspionageManager&);
IStream& operator>>(IStream&, GameCore::AI::EspionageManager&);

OStream& operator<<(OStream&, const GameCore::AI::ReligiousManager&);
IStream& operator>>(IStream&, GameCore::AI::ReligiousManager&);

OStream& operator<<(OStream&, const GameCore::AI::Espionage&);
IStream& operator>>(IStream&, GameCore::AI::Espionage&);

OStream& operator<<(OStream&, const GameCore::AI::Religious&);
IStream& operator>>(IStream&, GameCore::AI::Religious&);

OStream& operator<<(OStream&, const GameCore::AI::EspionageCityAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::EspionageCityAnalysis&);

OStream& operator<<(OStream&, const GameCore::AI::CityReligionAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::CityReligionAnalysis&);

OStream& operator<<(OStream&, const GameCore::AI::BeliefAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::BeliefAnalysis&);

} // namespace Serialization
