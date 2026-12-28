#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/UniqueUnitClaimData.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CommemorationTypes.hpp"
#include "GameCore/DiscussionTypes.hpp"
#include "GameCore/Emergency/EmergencySignal.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Game/Fallout/NuclearReactors.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Governor/GrievenceScoreModifier.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/TouristCount.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/Unit/EspionageBonus.hpp"
#include "GameCore/Unit/EspionageTimeReduction.hpp"
#include "GameCore/Unit/InitiationYieldPopulation.hpp"
#include "Serialization/Array.inl"
#include "Serialization/GameContainers.inl"
#include "Serialization/StaticArray.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameContainerInstances.cpp.h"

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Emergency::Instance&);
IStream& operator>>(IStream&, GameCore::Emergency::Instance&);
OStream& operator<<(OStream&, const GameCore::Emergency::EmergencySignal&);
IStream& operator>>(IStream&, GameCore::Emergency::EmergencySignal&);
OStream& operator<<(OStream&, const GameCore::Player::OldPromiseData_Do_Not_Use&);
IStream& operator>>(IStream&, GameCore::Player::OldPromiseData_Do_Not_Use&);
OStream& operator<<(OStream&, const GameCore::PromiseTypes&);
IStream& operator>>(IStream&, GameCore::PromiseTypes&);
OStream& operator<<(OStream&, const GameCore::Barbarian::Instance::ClanPlayerStats&);
IStream& operator>>(IStream&, GameCore::Barbarian::Instance::ClanPlayerStats&);
OStream& operator<<(OStream&, const GameCore::Barbarian::UniqueUnitClaimData&);
IStream& operator>>(IStream&, GameCore::Barbarian::UniqueUnitClaimData&);
OStream& operator<<(OStream&, const GameCore::BeliefTypes&);
IStream& operator>>(IStream&, GameCore::BeliefTypes&);
OStream& operator<<(OStream&, const GameCore::BuildingTypes&);
IStream& operator>>(IStream&, GameCore::BuildingTypes&);
OStream& operator<<(OStream&, const GameCore::CommemorationTypes&);
IStream& operator>>(IStream&, GameCore::CommemorationTypes&);
OStream& operator<<(OStream&, const GameCore::DiscussionTypes&);
IStream& operator>>(IStream&, GameCore::DiscussionTypes&);
OStream& operator<<(OStream&, const GameCore::Game::Fallout::NuclearReactors&);
IStream& operator>>(IStream&, GameCore::Game::Fallout::NuclearReactors&);
OStream& operator<<(OStream&, const GameCore::Game::HistoricalEvent&);
IStream& operator>>(IStream&, GameCore::Game::HistoricalEvent&);
OStream& operator<<(OStream&, const GameCore::Governor::GrievenceScoreModifier&);
IStream& operator>>(IStream&, GameCore::Governor::GrievenceScoreModifier&);
OStream& operator<<(OStream&, const GameCore::GovernorTypes&);
IStream& operator>>(IStream&, GameCore::GovernorTypes&);
OStream& operator<<(OStream&, const GameCore::Player::ComponentID&);
IStream& operator>>(IStream&, GameCore::Player::ComponentID&);
OStream& operator<<(OStream&, const GameCore::Player::DiplomaticModifierTracker&);
IStream& operator>>(IStream&, GameCore::Player::DiplomaticModifierTracker&);
OStream& operator<<(OStream&, const GameCore::Player::IncursionData&);
IStream& operator>>(IStream&, GameCore::Player::IncursionData&);
OStream& operator<<(OStream&, const GameCore::Player::TouristCount&);
IStream& operator>>(IStream&, GameCore::Player::TouristCount&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::PlotCoord&);
IStream& operator>>(IStream&, GameCore::PlotCoord&);
OStream& operator<<(OStream&, const GameCore::Unit::EspionageBonus&);
IStream& operator>>(IStream&, GameCore::Unit::EspionageBonus&);
OStream& operator<<(OStream&, const GameCore::Unit::EspionageTimeReduction&);
IStream& operator>>(IStream&, GameCore::Unit::EspionageTimeReduction&);
OStream& operator<<(OStream&, const GameCore::Unit::InitiationYieldPopulation&);
IStream& operator>>(IStream&, GameCore::Unit::InitiationYieldPopulation&);
} // namespace Serialization

// Linux XP2 RVA 0x2829050
template Serialization::OStream& Serialization::operator<< <GameCore::Barbarian::Instance::ClanPlayerStats>(Serialization::OStream&, eastl::vector<GameCore::Barbarian::Instance::ClanPlayerStats, eastl::allocator> const&);
// Linux XP2 RVA 0x263ccc0
template Serialization::OStream& Serialization::operator<< <GameCore::Barbarian::UniqueUnitClaimData>(Serialization::OStream&, eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator> const&);
// Linux XP2 RVA 0x2a17590
template Serialization::OStream& Serialization::operator<< <GameCore::BeliefTypes>(Serialization::OStream&, eastl::vector<GameCore::BeliefTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2a175f0
template Serialization::OStream& Serialization::operator<< <GameCore::BuildingTypes>(Serialization::OStream&, eastl::vector<GameCore::BuildingTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x299d300
template Serialization::OStream& Serialization::operator<< <GameCore::CommemorationTypes>(Serialization::OStream&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2c4ec10
template Serialization::OStream& Serialization::operator<< <GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x29aa720
template Serialization::OStream& Serialization::operator<< <GameCore::Game::Fallout::NuclearReactors>(Serialization::OStream&, eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator> const&);
// Linux XP2 RVA 0x2a13260
template Serialization::OStream& Serialization::operator<< <GameCore::Game::HistoricalEvent>(Serialization::OStream&, eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator> const&);
// Linux XP2 RVA 0x2118c10
template Serialization::OStream& Serialization::operator<< <GameCore::GovernorTypes>(Serialization::OStream&, eastl::vector<GameCore::GovernorTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2828f90
template Serialization::OStream& Serialization::operator<< <GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2ab5210
template Serialization::OStream& Serialization::operator<< <GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2a7de60
template Serialization::OStream& Serialization::operator<< <GameCore::Player::TouristCount>(Serialization::OStream&, eastl::vector<GameCore::Player::TouristCount, eastl::allocator> const&);
// Linux XP2 RVA 0x2dce4b0
template Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes>(Serialization::OStream&, eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2de9850
template Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator> const&);
// Linux XP2 RVA 0x2c167a0
template Serialization::OStream& Serialization::operator<< <GameCore::Unit::EspionageBonus>(Serialization::OStream&, eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator> const&);
// Linux XP2 RVA 0x2c16800
template Serialization::OStream& Serialization::operator<< <GameCore::Unit::EspionageTimeReduction>(Serialization::OStream&, eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator> const&);
// Linux XP2 RVA 0x2c442d0
template Serialization::OStream& Serialization::operator<< <GameCore::Unit::InitiationYieldPopulation>(Serialization::OStream&, eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator> const&);
// Linux XP2 RVA 0x2adc7c0
template Serialization::OStream& Serialization::operator<< <std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul> >(Serialization::OStream&, eastl::map<std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul>, eastl::less<std::int64_t>, eastl::allocator> const&);
// Linux XP2 RVA 0x2adc880
template Serialization::OStream& Serialization::operator<< <std::int64_t, Types::StaticArray<bool, 64ul> >(Serialization::OStream&, eastl::map<std::int64_t, Types::StaticArray<bool, 64ul>, eastl::less<std::int64_t>, eastl::allocator> const&);
// Linux XP2 RVA 0x2adc820
template Serialization::OStream& Serialization::operator<< <std::int64_t, Types::StaticArray<unsigned int, 64ul> >(Serialization::OStream&, eastl::map<std::int64_t, Types::StaticArray<unsigned int, 64ul>, eastl::less<std::int64_t>, eastl::allocator> const&);
// Linux XP2 RVA 0x2addc70
template Serialization::OStream& Serialization::operator<< <unsigned int, GameCore::Player::DiplomaticModifierTracker>(Serialization::OStream&, eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator> const&);
// Linux XP2 RVA 0x2d1fe70
template Serialization::OStream& Serialization::operator<< <unsigned int>(Serialization::OStream&, eastl::vector<unsigned int, eastl::allocator> const&);
// Linux XP2 RVA 0x282a820
template Serialization::IStream& Serialization::operator>><GameCore::Barbarian::Instance::ClanPlayerStats>(Serialization::IStream&, eastl::vector<GameCore::Barbarian::Instance::ClanPlayerStats, eastl::allocator>&);
// Linux XP2 RVA 0x263e470
template Serialization::IStream& Serialization::operator>><GameCore::Barbarian::UniqueUnitClaimData>(Serialization::IStream&, eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>&);
// Linux XP2 RVA 0x2a17650
template Serialization::IStream& Serialization::operator>><GameCore::BeliefTypes>(Serialization::IStream&, eastl::vector<GameCore::BeliefTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2a17660
template Serialization::IStream& Serialization::operator>><GameCore::BuildingTypes>(Serialization::IStream&, eastl::vector<GameCore::BuildingTypes, eastl::allocator>&);
// Linux XP2 RVA 0x299e7b0
template Serialization::IStream& Serialization::operator>><GameCore::CommemorationTypes>(Serialization::IStream&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2c510c0
template Serialization::IStream& Serialization::operator>><GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x29aa7c0
template Serialization::IStream& Serialization::operator>><GameCore::Game::Fallout::NuclearReactors>(Serialization::IStream&, eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>&);
// Linux XP2 RVA 0x2a13d60
template Serialization::IStream& Serialization::operator>><GameCore::Game::HistoricalEvent>(Serialization::IStream&, eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator>&);
// Linux XP2 RVA 0x2a38800
template Serialization::IStream& Serialization::operator>><GameCore::Governor::GrievenceScoreModifier>(Serialization::IStream&, eastl::vector<GameCore::Governor::GrievenceScoreModifier, eastl::allocator>&);
// Linux XP2 RVA 0x2119960
template Serialization::IStream& Serialization::operator>><GameCore::GovernorTypes>(Serialization::IStream&, eastl::vector<GameCore::GovernorTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2829130
template Serialization::IStream& Serialization::operator>><GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2ab5270
template Serialization::IStream& Serialization::operator>><GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2a7dec0
template Serialization::IStream& Serialization::operator>><GameCore::Player::TouristCount>(Serialization::IStream&, eastl::vector<GameCore::Player::TouristCount, eastl::allocator>&);
// Linux XP2 RVA 0x2938620
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2dce510
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes>(Serialization::IStream&, eastl::vector<GameCore::PlayerTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2de98c0
template Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator>&);
// Linux XP2 RVA 0x2c16860
template Serialization::IStream& Serialization::operator>><GameCore::Unit::EspionageBonus>(Serialization::IStream&, eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>&);
// Linux XP2 RVA 0x2c172c0
template Serialization::IStream& Serialization::operator>><GameCore::Unit::EspionageTimeReduction>(Serialization::IStream&, eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>&);
// Linux XP2 RVA 0x2c44530
template Serialization::IStream& Serialization::operator>><GameCore::Unit::InitiationYieldPopulation>(Serialization::IStream&, eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>&);
// Linux XP2 RVA 0x2adc940
template Serialization::IStream& Serialization::operator>><std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul> >(Serialization::IStream&, eastl::map<std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul>, eastl::less<std::int64_t>, eastl::allocator>&);
// Linux XP2 RVA 0x2adc960
template Serialization::IStream& Serialization::operator>><std::int64_t, Types::StaticArray<bool, 64ul> >(Serialization::IStream&, eastl::map<std::int64_t, Types::StaticArray<bool, 64ul>, eastl::less<std::int64_t>, eastl::allocator>&);
// Linux XP2 RVA 0x2adc950
template Serialization::IStream& Serialization::operator>><std::int64_t, Types::StaticArray<unsigned int, 64ul> >(Serialization::IStream&, eastl::map<std::int64_t, Types::StaticArray<unsigned int, 64ul>, eastl::less<std::int64_t>, eastl::allocator>&);
// Linux XP2 RVA 0x2b981b0
template Serialization::IStream& Serialization::operator>><short>(Serialization::IStream&, eastl::vector<short, eastl::allocator>&);
// Linux XP2 RVA 0x2adeaf0
template Serialization::IStream& Serialization::operator>><unsigned int, GameCore::Player::DiplomaticModifierTracker>(Serialization::IStream&, eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>&);
// Linux XP2 RVA 0x2c026b0
template Serialization::IStream& Serialization::operator>><unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >(Serialization::IStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&);
// Linux XP2 RVA 0x2d1fce0
template Serialization::IStream& Serialization::operator>><unsigned int>(Serialization::IStream&, eastl::vector<unsigned int, eastl::allocator>&);
// Linux XP2 RVA 0x28290b0
template Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes, 1>(Serialization::OStream&, GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> const&);
// Linux XP2 RVA 0x2938690
template Serialization::OStream& Serialization::operator<< <GameCore::Emergency::EmergencySignal>(Serialization::OStream&, eastl::list<GameCore::Emergency::EmergencySignal, eastl::allocator> const&);
// Linux XP2 RVA 0x2938630
template Serialization::OStream& Serialization::operator<< <GameCore::Emergency::Instance>(Serialization::OStream&, eastl::list<GameCore::Emergency::Instance, eastl::allocator> const&);
// Linux XP2 RVA 0x282b5d0
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes, 1>(Serialization::IStream&, GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>&);
// Linux XP2 RVA 0x2abc770
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator> >(Serialization::IStream&, eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>&);
// Linux XP2 RVA 0x293a210
template Serialization::IStream& Serialization::operator>><GameCore::Emergency::EmergencySignal>(Serialization::IStream&, eastl::list<GameCore::Emergency::EmergencySignal, eastl::allocator>&);
// Linux XP2 RVA 0x2939c20
template Serialization::IStream& Serialization::operator>><GameCore::Emergency::Instance>(Serialization::IStream&, eastl::list<GameCore::Emergency::Instance, eastl::allocator>&);
// Linux XP2 RVA 0x2a42ae0
template Serialization::OStream& Serialization::operator<< <unsigned short>(Serialization::OStream&, eastl::vector<unsigned short, eastl::allocator> const&);
// Linux XP2 RVA 0x2a42b40
template Serialization::IStream& Serialization::operator>><unsigned short>(Serialization::IStream&, eastl::vector<unsigned short, eastl::allocator>&);
