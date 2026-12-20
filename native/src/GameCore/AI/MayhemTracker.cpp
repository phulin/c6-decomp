#include "GameCore/AI/MayhemTracker.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2988a20
float GameCore::AI::MayhemTracker::GetMayhem() const {
    return m_currentMayhem;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20f46c0
MayhemTracker::MayhemTracker()
    : m_currentMayhem(0.0f) {}

// Linux XP2 RVA 0x20f46e0
void MayhemTracker::Reset(GameCore::AI::GlobalAi &) {
    m_currentMayhem = 0.0f;
}

// Linux XP2 RVA 0x20f5870
void MayhemTracker::LogCapture(const GameCore::Unit::Instance *, const GameCore::Unit::Instance *) {
    m_currentMayhem += static_cast<float>(Context::Globals::GetParameters()->MAYHEM_CAPTURE_CIVILIAN());
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f46d0
MayhemTracker::~MayhemTracker() = default;

} // namespace GameCore::AI
