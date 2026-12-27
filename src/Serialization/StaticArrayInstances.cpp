#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definitions/GetDiscussionDefinitions.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/MinorCivBonusTypes.hpp"
#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Serialization/Sequence.inl"
#include "Serialization/StaticArray.inl"
#include "Types/Vector.inl"
#include "au/Serialization/StaticArrayInstances.cpp.h"

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::BuildingTypes&);
IStream& operator>>(IStream&, GameCore::BuildingTypes&);
OStream& operator<<(OStream&, const GameCore::DistrictTypes&);
IStream& operator>>(IStream&, GameCore::DistrictTypes&);
OStream& operator<<(OStream&, const GameCore::FeatureTypes&);
IStream& operator>>(IStream&, GameCore::FeatureTypes&);
OStream& operator<<(OStream&, const GameCore::GovernmentTypes&);
IStream& operator>>(IStream&, GameCore::GovernmentTypes&);
OStream& operator<<(OStream&, const GameCore::GovernorTypes&);
IStream& operator>>(IStream&, GameCore::GovernorTypes&);
OStream& operator<<(OStream&, const GameCore::GreatPersonClassTypes&);
IStream& operator>>(IStream&, GameCore::GreatPersonClassTypes&);
OStream& operator<<(OStream&, const GameCore::GreatWorkObjectTypes&);
IStream& operator>>(IStream&, GameCore::GreatWorkObjectTypes&);
OStream& operator<<(OStream&, const GameCore::MinorCivBonusTypes&);
IStream& operator>>(IStream&, GameCore::MinorCivBonusTypes&);
OStream& operator<<(OStream&, const GameCore::Player::CasusBelliData&);
IStream& operator>>(IStream&, GameCore::Player::CasusBelliData&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::PolicyTypes&);
IStream& operator>>(IStream&, GameCore::PolicyTypes&);
OStream& operator<<(OStream&, const GameCore::ProjectTypes&);
IStream& operator>>(IStream&, GameCore::ProjectTypes&);
OStream& operator<<(OStream&, const GameCore::ReligionTypes&);
IStream& operator>>(IStream&, GameCore::ReligionTypes&);
OStream& operator<<(OStream&, const GameCore::ResourceTypes&);
IStream& operator>>(IStream&, GameCore::ResourceTypes&);
OStream& operator<<(OStream&, const GameCore::UnitOperationTypes&);
IStream& operator>>(IStream&, GameCore::UnitOperationTypes&);
OStream& operator<<(OStream&, const GameCore::UnitPromotionClassTypes&);
IStream& operator>>(IStream&, GameCore::UnitPromotionClassTypes&);
OStream& operator<<(OStream&, const GameCore::YieldTypes&);
IStream& operator>>(IStream&, GameCore::YieldTypes&);
} // namespace Serialization

// Linux XP2 RVA 0x2c60c90
template Serialization::OStream& Serialization::operator<< <GameCore::BuildingTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fe80
template Serialization::OStream& Serialization::operator<< <GameCore::DistrictTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60e30
template Serialization::OStream& Serialization::operator<< <GameCore::FeatureTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60180
template Serialization::OStream& Serialization::operator<< <GameCore::GovernmentTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul> const&);
// Linux XP2 RVA 0x2c609e0
template Serialization::OStream& Serialization::operator<< <GameCore::GovernorTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60620
template Serialization::OStream& Serialization::operator<< <GameCore::GreatPersonClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60480
template Serialization::OStream& Serialization::operator<< <GameCore::GreatWorkObjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul> const&);
// Linux XP2 RVA 0x2ad60f0
template Serialization::OStream& Serialization::operator<< <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul> const&);
// Linux XP2 RVA 0x2c60810
template Serialization::OStream& Serialization::operator<< <GameCore::MinorCivBonusTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul> const&);
// Linux XP2 RVA 0x2acc300
template Serialization::OStream& Serialization::operator<< <GameCore::Player::CasusBelliData, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::Player::CasusBelliData, 64ul> const&);
// Linux XP2 RVA 0x2c5f860
template Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60000
template Serialization::OStream& Serialization::operator<< <GameCore::PolicyTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60330
template Serialization::OStream& Serialization::operator<< <GameCore::ProjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fa10
template Serialization::OStream& Serialization::operator<< <GameCore::ReligionTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fb70
template Serialization::OStream& Serialization::operator<< <GameCore::ResourceTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60fe0
template Serialization::OStream& Serialization::operator<< <GameCore::UnitOperationTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul> const&);
// Linux XP2 RVA 0x2c5fd20
template Serialization::OStream& Serialization::operator<< <GameCore::UnitPromotionClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60b60
template Serialization::OStream& Serialization::operator<< <GameCore::YieldTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::YieldTypes, 64ul> const&);
// Linux XP2 RVA 0x2c60c50
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5fe40
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60df0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60140
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c609a0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c605e0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60440
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c607d0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5f820
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5ffc0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c602f0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5f9d0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5fb30
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60fa0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c5fce0
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2c60b20
template Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&);
// Linux XP2 RVA 0x2ac0e60
template Serialization::OStream& Serialization::operator<< <bool, 64ul>(Serialization::OStream&, Types::StaticArray<bool, 64ul> const&);
// Linux XP2 RVA 0x2c48940
template Serialization::OStream& Serialization::operator<< <int, 5ul>(Serialization::OStream&, Types::StaticArray<int, 5ul> const&);
// Linux XP2 RVA 0x2adda40
template Serialization::OStream& Serialization::operator<< <unsigned int, 64ul>(Serialization::OStream&, Types::StaticArray<unsigned int, 64ul> const&);
// Linux XP2 RVA 0x2c60d00
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::BuildingTypes, 64ul>, Types::StaticArray<GameCore::BuildingTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fef0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::DistrictTypes, 64ul>, Types::StaticArray<GameCore::DistrictTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&);
// Linux XP2 RVA 0x2c60ea0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::FeatureTypes, 64ul>, Types::StaticArray<GameCore::FeatureTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&);
// Linux XP2 RVA 0x2c60220
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernmentTypes, 64ul>, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&);
// Linux XP2 RVA 0x2c60a80
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernorTypes, 64ul>, Types::StaticArray<GameCore::GovernorTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&);
// Linux XP2 RVA 0x2c606c0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&);
// Linux XP2 RVA 0x2c604f0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&);
// Linux XP2 RVA 0x2c608b0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&);
// Linux XP2 RVA 0x2c5f8e0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PlayerTypes, 64ul>, Types::StaticArray<GameCore::PlayerTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&);
// Linux XP2 RVA 0x2c60070
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PolicyTypes, 64ul>, Types::StaticArray<GameCore::PolicyTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&);
// Linux XP2 RVA 0x2c603a0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ProjectTypes, 64ul>, Types::StaticArray<GameCore::ProjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fa90
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ReligionTypes, 64ul>, Types::StaticArray<GameCore::ReligionTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fbf0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ResourceTypes, 64ul>, Types::StaticArray<GameCore::ResourceTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&);
// Linux XP2 RVA 0x2c61050
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitOperationTypes, 64ul>, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&);
// Linux XP2 RVA 0x2c5fdc0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&);
// Linux XP2 RVA 0x2c60bd0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::YieldTypes, 64ul>, Types::StaticArray<GameCore::YieldTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::YieldTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::YieldTypes, 64ul>&);
// Linux XP2 RVA 0x2c60cd0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fec0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60e70
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c601f0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60a50
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60690
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c604c0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60880
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60040
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60370
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c61020
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fd90
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c60ba0
template Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2ab4f40
template Serialization::IStream& Serialization::operator>><GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>(Serialization::IStream&, Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>&);
// Linux XP2 RVA 0x2ab9710
template Serialization::IStream& Serialization::operator>><GameCore::Player::CasusBelliData, 64ul>(Serialization::IStream&, Types::StaticArray<GameCore::Player::CasusBelliData, 64ul>&);
// Linux XP2 RVA 0x2c5f8a0
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fa50
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2c5fbb0
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&);
// Linux XP2 RVA 0x2ab4440
template Serialization::IStream& Serialization::operator>><bool, 64ul>(Serialization::IStream&, Types::StaticArray<bool, 64ul>&);
// Linux XP2 RVA 0x2c48980
template Serialization::IStream& Serialization::operator>><int, 5ul>(Serialization::IStream&, Types::StaticArray<int, 5ul>&);
// Linux XP2 RVA 0x2ade3b0
template Serialization::IStream& Serialization::operator>><unsigned int, 64ul>(Serialization::IStream&, Types::StaticArray<unsigned int, 64ul>&);
