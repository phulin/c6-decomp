#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "GameCore/City/TourismModifier.hpp"
#include "GameCore/City/GreatWorkYieldModifier.hpp"
#include "GameCore/City/FreePowerSource.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "GameCore/City/ReligionInCity.hpp"
#include "Serialization/Sequence.inl"
#include "Serialization/StaticArray.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "au/Serialization/ContainerInstances.cpp.h"

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Operation::TeamDefinition&);
IStream& operator>>(IStream&, GameCore::AI::Operation::TeamDefinition&);
OStream& operator<<(OStream&, const GameCore::AI::Trade::CityTradeConnection&);
IStream& operator>>(IStream&, GameCore::AI::Trade::CityTradeConnection&);
OStream& operator<<(OStream&, const GameCore::City::GreatWorkSlot&);
IStream& operator>>(IStream&, GameCore::City::GreatWorkSlot&);
OStream& operator<<(OStream&, const GameCore::City::YieldChangeFromFeatures&);
IStream& operator>>(IStream&, GameCore::City::YieldChangeFromFeatures&);
OStream& operator<<(OStream&, const GameCore::City::TourismModifier&);
IStream& operator>>(IStream&, GameCore::City::TourismModifier&);
OStream& operator<<(OStream&, const GameCore::City::GreatWorkYieldModifier&);
IStream& operator>>(IStream&, GameCore::City::GreatWorkYieldModifier&);
OStream& operator<<(OStream&, const GameCore::City::FreePowerSource&);
IStream& operator>>(IStream&, GameCore::City::FreePowerSource&);
OStream& operator<<(OStream&, const GameCore::City::TemporaryPowerSource&);
IStream& operator>>(IStream&, GameCore::City::TemporaryPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::RequiredPowerSource&);
IStream& operator>>(IStream&, GameCore::City::RequiredPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::GeneratedPowerSource&);
IStream& operator>>(IStream&, GameCore::City::GeneratedPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::ReligionInCity&);
IStream& operator>>(IStream&, GameCore::City::ReligionInCity&);
} // namespace Serialization

// Linux XP2 RVA 0x2165970
template Serialization::OStream& Serialization::operator<< <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21b6c10
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2165880
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2868970
template Serialization::OStream& Serialization::operator<< <GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x28c5190
template Serialization::OStream& Serialization::operator<< <GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> > const&);
// Linux XP2 RVA 0x28bfd20
template Serialization::OStream& Serialization::operator<< <GameCore::City::FreePowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x2882af0
template Serialization::OStream& Serialization::operator<< <GameCore::City::TourismModifier>(Serialization::OStream&, eastl::vector<GameCore::City::TourismModifier, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfde0
template Serialization::OStream& Serialization::operator<< <GameCore::City::RequiredPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfe40
template Serialization::OStream& Serialization::operator<< <GameCore::City::GeneratedPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfd80
template Serialization::OStream& Serialization::operator<< <GameCore::City::TemporaryPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x2882b50
template Serialization::OStream& Serialization::operator<< <GameCore::City::GreatWorkYieldModifier>(Serialization::OStream&, eastl::vector<GameCore::City::GreatWorkYieldModifier, eastl::allocator> const&);
// Linux XP2 RVA 0x2868a00
template Serialization::OStream& Serialization::operator<< <GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x28c8910
template Serialization::OStream& Serialization::operator<< <bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >(Serialization::OStream&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&);
// Linux XP2 RVA 0x28a2450
template Serialization::OStream& Serialization::operator<< <int, 64ul>(Serialization::OStream&, Types::StaticArray<int, 64ul> const&);
// Linux XP2 RVA 0x2165a90
template Serialization::IStream& Serialization::operator>><Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x21b6c70
template Serialization::IStream& Serialization::operator>><GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2165900
template Serialization::IStream& Serialization::operator>><GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2868bd0
template Serialization::IStream& Serialization::operator>><GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x28c51f0
template Serialization::IStream& Serialization::operator>><GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >&);
// Linux XP2 RVA 0x28c0960
template Serialization::IStream& Serialization::operator>><GameCore::City::FreePowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28834d0
template Serialization::IStream& Serialization::operator>><GameCore::City::TourismModifier>(Serialization::IStream&, eastl::vector<GameCore::City::TourismModifier, eastl::allocator>&);
// Linux XP2 RVA 0x28c1300
template Serialization::IStream& Serialization::operator>><GameCore::City::RequiredPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28c1810
template Serialization::IStream& Serialization::operator>><GameCore::City::GeneratedPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28c0de0
template Serialization::IStream& Serialization::operator>><GameCore::City::TemporaryPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x2883c90
template Serialization::IStream& Serialization::operator>><GameCore::City::GreatWorkYieldModifier>(Serialization::IStream&, eastl::vector<GameCore::City::GreatWorkYieldModifier, eastl::allocator>&);
// Linux XP2 RVA 0x286ae20
template Serialization::IStream& Serialization::operator>><GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x28c8970
template Serialization::IStream& Serialization::operator>><bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >(Serialization::IStream&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >&);
// Linux XP2 RVA 0x289d2c0
template Serialization::IStream& Serialization::operator>><int, 64ul>(Serialization::IStream&, Types::StaticArray<int, 64ul>&);
