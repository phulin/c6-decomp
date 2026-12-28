#pragma once

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "FixedPointT.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/BasicT.hpp"
#include "Types/Vector.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore { struct PlotCoord; }

namespace Serialization {

// Borrowed XP2 namespace overloads absent from the generated class headers.
template<class T, class A>
OStream& operator<<(OStream&, const ::Types::Vector<T, A>&);
template<class T, class A>
IStream& operator>>(IStream&, ::Types::Vector<T, A>&);
template<class A, String::Encoding E>
OStream& operator<<(OStream&, const String::BasicT<A, E>&);
template<class A, String::Encoding E>
IStream& operator>>(IStream&, String::BasicT<A, E>&);
OStream& operator<<(OStream&, const GameCore::PlotCoord&);
IStream& operator>>(IStream&, GameCore::PlotCoord&);
OStream& operator<<(OStream&, const FixedPointT<8>&);
IStream& operator>>(IStream&, FixedPointT<8>&);

OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned>& value);

} // namespace Serialization
