#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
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
GrandStrategic::~GrandStrategic() = default;
}

void GameCore::Cache::AI::GrandStrategic::Uninitialize() {
}
