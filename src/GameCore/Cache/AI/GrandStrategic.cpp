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













} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {


} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {
GrandStrategic::~GrandStrategic() = default;
}

void GameCore::Cache::AI::GrandStrategic::Uninitialize() {
}
