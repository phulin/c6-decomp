#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "Serialization/TradeGraphStream.hpp"

namespace Serialization {

OStream& operator<<(OStream&, GameCore::Barbarian::Manager const&);
IStream& operator>>(IStream&, GameCore::Barbarian::Manager&);

OStream& operator<<(OStream&, GameCore::Barbarian::Instance const&);
IStream& operator>>(IStream&, GameCore::Barbarian::Instance&);

OStream& operator<<(OStream&, GameCore::Barbarian::Instance::ClanPlayerStats const&);
IStream& operator>>(IStream&, GameCore::Barbarian::Instance::ClanPlayerStats&);

OStream& operator<<(OStream&, GameCore::Barbarian::CampLocation const&);
IStream& operator>>(IStream&, GameCore::Barbarian::CampLocation&);

OStream& operator<<(OStream&, GameCore::Barbarian::ClansManager const&);
IStream& operator>>(IStream&, GameCore::Barbarian::ClansManager&);

OStream& operator<<(OStream&, GameCore::Barbarian::UniqueUnitClaimData const&);
IStream& operator>>(IStream&, GameCore::Barbarian::UniqueUnitClaimData&);

OStream& operator<<(OStream&, GameCore::FreeCities::Manager const&);
IStream& operator>>(IStream&, GameCore::FreeCities::Manager&);

OStream& operator<<(OStream&, GameCore::FreeCities::Instance const&);
IStream& operator>>(IStream&, GameCore::FreeCities::Instance&);

} // namespace Serialization
