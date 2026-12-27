#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { class GreatWorkCollectionAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GreatWorkCollectionAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GreatWorkCollectionAnalysis &);
}

namespace GameCore::AI {

class GreatWorkCollectionAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GreatWorkCollectionAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GreatWorkCollectionAnalysis &);
    GameCore::Player::CityID m_homeCity;
    GameCore::BuildingTypes m_building;
    GameCore::GreatWorkObjectTypes m_collectionType;
    bool m_collectionComplete;
    GameCore::Player::CityID m_moveToCity;
    GameCore::BuildingTypes m_moveToBuilding;
    GameCore::Player::CityID m_moveFromCity;
    GameCore::GreatWorkListIndex m_neededGreatWork;
    int m_destinationSlot;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > m_ownedGreatWorks;
    ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > m_greatWorksInBuilding;
    bool m_isInvalid;
public:
    // XP2 declaration 0x202af40
    GreatWorkCollectionAnalysis();
    // XP2 declaration 0x202a540
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
