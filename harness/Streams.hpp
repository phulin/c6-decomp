#pragma once

#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
// Element types that the recorded containers only forward declare.
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "Serialization/IStream.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "Serialization/OStream.hpp"

// Host stream operators used by FAutoVariable members.
namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&);
} // namespace Data
