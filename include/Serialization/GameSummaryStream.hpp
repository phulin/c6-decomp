#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::GameSummary { class Instance; class Repository; }
namespace GameCore::Shared { class GameSummaryRepository; }

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::GameSummary::Instance&);
IStream& operator>>(IStream&, GameCore::GameSummary::Instance&);
OStream& operator<<(OStream&, const GameCore::GameSummary::Repository&);
IStream& operator>>(IStream&, GameCore::GameSummary::Repository&);
OStream& operator<<(OStream&, const GameCore::Shared::GameSummaryRepository&);
IStream& operator>>(IStream&, GameCore::Shared::GameSummaryRepository&);
} // namespace Serialization
