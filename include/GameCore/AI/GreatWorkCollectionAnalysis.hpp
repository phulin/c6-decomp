#pragma once

#include "Serialization/AIRecordStream.hpp"

#include "AutoVariableString.hpp"
#include "GameCore/Player/CityID.hpp"
#include <vector>

namespace GameCore::AI {

class GreatWorkCollectionAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const GreatWorkCollectionAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, GreatWorkCollectionAnalysis&);

public:
    // XP2 declaration 0x202a540
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    GreatWorkCollectionAnalysis();
    ~GreatWorkCollectionAnalysis();
    // XP2 declaration 0x203d2f0
    GreatWorkCollectionAnalysis(const GameCore::AI::GreatWorkCollectionAnalysis &);
    // XP2 declaration 0x203d3f0
    GreatWorkCollectionAnalysis(GameCore::AI::GreatWorkCollectionAnalysis &&);
private:
    GameCore::Player::CityID m_homeCity;  // 0x0
    GameCore::BuildingTypes m_building;  // 0x8
    GameCore::GreatWorkObjectTypes m_collectionType;  // 0xc
    bool m_collectionComplete;  // 0x10
    GameCore::Player::CityID m_moveToCity;  // 0x18
    GameCore::BuildingTypes m_moveToBuilding;  // 0x20
    GameCore::Player::CityID m_moveFromCity;  // 0x28
    GameCore::GreatWorkListIndex m_neededGreatWork;  // 0x30
    int m_destinationSlot;  // 0x34
    std::vector<unsigned int> m_ownedGreatWorks;  // 0x38
    std::vector<GameCore::GreatWorkListIndex> m_greatWorksInBuilding;  // 0x50
    bool m_isInvalid;  // 0x68
};

} // namespace GameCore::AI
