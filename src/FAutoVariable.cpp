#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/IndexListDestructor.inl"
#include "GameCore/ParentPtr.inl"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/CultureAi_GreatWorks.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AI/Operation/OperationTarget.hpp"
#include "GameCore/AI/StateVector.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "Localization/String.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "FAutoVariable.inl"
#include "au/FAutoVariable.cpp.h"

// Host stream overloads imported by the XP2 DLL.
namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&);
}

namespace GameCore::AI {
namespace BehaviorTree { class BehaviorTree; }
namespace Operation { class Operation; }
class CityBuild;
class CultureAi;
class Diplomatic;
class Homeland;
class Targets;
}
namespace GameCore::Unit { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Game { class Instance; }

using PlayerProperties = FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>;
using UnitProperties = FAutoVariable<Data::VariantMap, GameCore::Unit::IInstance>;
using Citizens = FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>;

template Data::TypedVariantMap& PlayerProperties::edit();
template void PlayerProperties::reset();
template void PlayerProperties::load(Serialization::IStream&);
template void PlayerProperties::loadDelta(Serialization::IStream&);
template void PlayerProperties::dummyLoadDelta(Serialization::IStream&);
template void PlayerProperties::save(Serialization::OStream&) const;
template void PlayerProperties::saveDelta(Serialization::OStream&) const;
template void PlayerProperties::clearDelta();
template void UnitProperties::load(Serialization::IStream&);
template void UnitProperties::save(Serialization::OStream&) const;
template void Citizens::load(Serialization::IStream&);
template void Citizens::dummyLoadDelta(Serialization::IStream&);
template void Citizens::reset();
template void FAutoVariable<GameCore::City::Gold, GameCore::City::Instance>::reset();
template void FAutoVariable<GameCore::City::Culture, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28ad800
template void FAutoVariable<GameCore::City::Growth, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28ae4e0
template void FAutoVariable<GameCore::City::Combat, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28aefd0
template void FAutoVariable<GameCore::City::Religion, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28b2a90
template void FAutoVariable<GameCore::City::Resources, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28b35c0
template void FAutoVariable<GameCore::City::Trade, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28b6660
template void FAutoVariable<GameCore::City::Power, GameCore::City::Instance>::reset();
template GameCore::Random& FAutoVariable<GameCore::Random, GameCore::Game::Instance>::edit();
template const AutoVariableString& FAutoVariable<GameCore::Random, GameCore::Game::Instance>::name() const;
template void FAutoVariable<GameCore::Random, GameCore::Game::Instance>::setStackTraceRemark();
template size_t FAutoVariable<GameCore::Random, GameCore::Game::Instance>::GetReleaseMemSize() const;
template void FAutoVariable<GameCore::Random, GameCore::Game::Instance>::SetDeltaDesyncCallback(desyncCallbackFunction);
template uint32 FAutoVariable<GameCore::Random, GameCore::Game::Instance>::calculateDataHash(const void*, size_t) const;
template uint32 FAutoVariable<GameCore::Random, GameCore::Game::Instance>::calculateDataHash() const;

// Linux XP2 RVA 0x26925a0
template void FAutoVariable<GameCore::Random, GameCore::Game::Instance>::reset();
// Linux XP2 RVA 0x283add0
template void FAutoVariable<GameCore::Barbarian::ClansManager, GameCore::Barbarian::Manager>::reset();
// Linux XP2 RVA 0x2943440
template void FAutoVariable<GameCore::Pathfinder::ResultNodeArray, GameCore::Formation::Instance>::reset();
// Linux XP2 RVA 0x2ac9880
template void FAutoVariable<GameCore::Player::DiplomacyBlackboard, GameCore::Player::Diplomacy>::reset();
// Linux XP2 RVA 0x2c3a6f0
template void FAutoVariable<GameCore::Unit::Espionage, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3b190
template void FAutoVariable<GameCore::Unit::Experience, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3bcd0
template void FAutoVariable<GameCore::Unit::GreatPerson, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3c790
template void FAutoVariable<GameCore::Unit::Religion, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3d230
template void FAutoVariable<GameCore::Unit::RockBand, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3ddd0
template void FAutoVariable<GameCore::Unit::Trade, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3e8d0
template void FAutoVariable<GameCore::Unit::Operations::OperationQueue, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c405b0
template void FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>::reset();

// Linux XP2 RVA 0x2c2d280
template void CopyAssignment(FAutoVariable<GameCore::Unit::RockBand, GameCore::Unit::Instance>&,
                             const GameCore::Unit::RockBand&);
// Linux XP2 RVA 0x2c2d570
template void CopyAssignment(FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>&,
                             const GameCore::Unit::Hero&);

// Linux XP2 RVA 0x1ff1b70
template void FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>::reset();

// Linux XP2 RVA 0x20437e0
template void FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::reset();

// Linux XP2 RVA 0x2046a00
template void FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::reset();

// Linux XP2 RVA 0x2075450
template void FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::reset();

// Linux XP2 RVA 0x20763d0
template void FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::reset();

// Linux XP2 RVA 0x213f670
template void FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::reset();

// Linux XP2 RVA 0x216d4e0
template void FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::reset();

// Linux XP2 RVA 0x21b0c40
template void FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::reset();

// Linux XP2 RVA 0x26c05f0
template void FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>::reset();

// Linux XP2 RVA 0x203dde0
template void CopyAssignment(FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>&,
                             const GameCore::AI::CultureAi_GreatWorks&);
