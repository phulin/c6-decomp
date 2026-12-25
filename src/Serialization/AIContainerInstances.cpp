#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/ExplorationInfo.hpp"
#include "GameCore/AI/GreatWorkCollectionAnalysis.hpp"
#include "GameCore/AI/MilitaryDefense.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "Serialization/GameContainers.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::AiTarget&);
IStream& operator>>(IStream&, GameCore::AI::AiTarget&);
OStream& operator<<(OStream&, const GameCore::AI::BarbarianKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::BarbarianKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::CityKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::CityKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::CitySiteEvaluation&);
IStream& operator>>(IStream&, GameCore::AI::CitySiteEvaluation&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticActionHandler&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticActionHandler&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticState&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticState&);
OStream& operator<<(OStream&, const GameCore::AI::ExplorationInfo&);
IStream& operator>>(IStream&, GameCore::AI::ExplorationInfo&);
OStream& operator<<(OStream&, const GameCore::AI::GreatWorkCollectionAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::GreatWorkCollectionAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::MilitaryDefense&);
IStream& operator>>(IStream&, GameCore::AI::MilitaryDefense&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::TeamRequirement&);
IStream& operator>>(IStream&, GameCore::AI::Operation::TeamRequirement&);
OStream& operator<<(OStream&, const GameCore::AI::PlayerKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::PlayerKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::UnitInfo&);
IStream& operator>>(IStream&, GameCore::AI::UnitInfo&);
OStream& operator<<(OStream&, const GameCore::AI::WarKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::WarKnowledge&);
} // namespace Serialization

// Linux XP2 RVA 0x21abd50
template Serialization::OStream& Serialization::operator<< <GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004c90
template Serialization::OStream& Serialization::operator<< <GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004c30
template Serialization::OStream& Serialization::operator<< <GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x208c410
template Serialization::OStream& Serialization::operator<< <GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> > const&);
// Linux XP2 RVA 0x2096760
template Serialization::OStream& Serialization::operator<< <GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> > const&);
// Linux XP2 RVA 0x214da60
template Serialization::OStream& Serialization::operator<< <GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21657f0
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004cf0
template Serialization::OStream& Serialization::operator<< <GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2005500
template Serialization::OStream& Serialization::operator<< <GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004d90
template Serialization::OStream& Serialization::operator<< <GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21abe80
template Serialization::OStream& Serialization::operator<< <unsigned int, GameCore::AI::ExplorationInfo>(Serialization::OStream&, eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator> const&);
// Linux XP2 RVA 0x21abdb0
template Serialization::IStream& Serialization::operator>><GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20047d0
template Serialization::IStream& Serialization::operator>><GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20047c0
template Serialization::IStream& Serialization::operator>><GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2126500
template Serialization::IStream& Serialization::operator>><GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x208c470
template Serialization::IStream& Serialization::operator>><GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >&);
// Linux XP2 RVA 0x20967c0
template Serialization::IStream& Serialization::operator>><GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >&);
// Linux XP2 RVA 0x203d160
template Serialization::IStream& Serialization::operator>><GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x214df80
template Serialization::IStream& Serialization::operator>><GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2165850
template Serialization::IStream& Serialization::operator>><GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2008bb0
template Serialization::IStream& Serialization::operator>><GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20056f0
template Serialization::IStream& Serialization::operator>><GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2008f30
template Serialization::IStream& Serialization::operator>><GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20025d0
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x21ac090
template Serialization::IStream& Serialization::operator>><unsigned int, GameCore::AI::ExplorationInfo>(Serialization::IStream&, eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>&);
// Linux XP2 RVA 0x21abf00
template Serialization::IStream& Serialization::operator>><int, 16>(Serialization::IStream&, Types::StaticBitField<int, 16>&);
