#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/Cache/AiGrandStrategic/EventStream/Entry.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "au/GameCore/Cache/AI/GrandStrategic.cpp.h"

// Linux XP2 RVA 0x2706520
void GameCore::Cache::AI::GrandStrategic::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706410
GrandStrategic::GrandStrategic(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27065f0
void GrandStrategic::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry &, bool) {}

// Linux XP2 RVA 0x2706600
void GrandStrategic::Update(const GameCore::Cache::AiGrandStrategic::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x276eed0
const ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedSettlingScores() const {
    return m_kValues.m_kVariants.BestSettlingScores;
}

// Linux XP2 RVA 0x276eee0
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedSettlingSpots() const {
    return m_kValues.m_kVariants.BestSettlingSpots;
}

// Linux XP2 RVA 0x276ef20
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedCivicScores() const {
    return m_kValues.m_kVariants.BestCivicsScores;
}

// Linux XP2 RVA 0x276ef30
const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedCivics() const {
    return m_kValues.m_kVariants.BestCivicsToResearch;
}

// Linux XP2 RVA 0x276ef40
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedTechScores() const {
    return m_kValues.m_kVariants.BestTechScores;
}

// Linux XP2 RVA 0x276ef50
const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedTechs() const {
    return m_kValues.m_kVariants.BestTechsToResearch;
}

} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {


} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {
GrandStrategic::~GrandStrategic() = default;
}
