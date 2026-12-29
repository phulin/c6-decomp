#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
inline bool GameCore::AI::CityKnowledge::IsOccupied() const {
    return m_isOccupied;
}
inline int GameCore::AI::CityKnowledge::GetPopulation() const {
    return m_population;
}
inline bool GameCore::AI::CityKnowledge::IsOriginalCapitalCity() const {
    return m_isOriginalCapital;
}
inline bool GameCore::AI::CityKnowledge::IsCapitalCity() const {
    return m_isCapital;
}
namespace GameCore::AI {
inline void CityKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}
}
namespace GameCore::AI {
inline int CityKnowledge::GetNumDefensiveDistricts() const {
    return int(m_cityDefenses.size());
}
}
namespace GameCore::AI {
inline GameCore::Player::CityID CityKnowledge::GetId() const {
    return m_id;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CityKnowledge::GetLoyaltyChange() const {
    return m_loyaltyChangePerTurn;
}
}
namespace GameCore::AI {
inline GameCore::PlayerTypes CityKnowledge::GetNextHighestIdentity() const {
    return m_nextCivIdentity;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CityKnowledge::GetLoyalty() const {
    return m_currentLoyalty;
}
}
namespace GameCore::AI {
inline GameCore::ReligionTypes CityKnowledge::GetReligion() const {
    return m_cityReligion;
}
}
namespace GameCore::AI {
inline int CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    return m_expectedYield[int(yieldType)];
}
}
inline const ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CityKnowledge::GetCityGreatWorks() const { return m_greatWorksInCity; }
inline const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GameCore::AI::CityKnowledge::GetOwnedResources() const { return m_ownedResources; }
namespace GameCore::AI {
inline int CityKnowledge::GetNumDistricts() const {
    return int(std::count(m_cityDistricts.begin(), m_cityDistricts.end(), 1));
}
}
