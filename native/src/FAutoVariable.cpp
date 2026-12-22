#include "GameCore/ParentPtr.inl"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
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
#include "Localization/String.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "FAutoVariable.inl"

// Host stream overloads imported by the XP2 DLL.
namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&);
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
