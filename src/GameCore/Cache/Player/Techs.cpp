#include "GameCore/Optional.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "au/GameCore/Cache/Player/Techs.cpp.h"

#ifdef _MSC_VER
#include "Types/Vector.inl"
#endif

namespace GameCore::Cache::Player {

#ifdef _MSC_VER
bool Techs::IsResearchingTech(TechTypes tech) const {
    const auto& queue = m_kValues.m_kResearchQueue;
    if (queue.empty()) return false;
    return queue.front() == tech;
}
#endif

// Linux XP2 RVA 0x27ec6a0
void Techs::Uninitialize() {
    m_kValues.m_kResearchQueue.clear();
}

// Linux XP2 RVA 0x27ec9d0
void Techs::Update(const GameCore::Cache::PlayerTechs::EventStream::Entry & event, bool) {
    const auto& values = event.m_kValues;
    m_kValues.m_kResearchQueue = values.m_kResearchQueue;
    m_kValues.m_kVariants = values.m_kVariants;
    m_kValues.m_abBoostTriggered = values.m_abBoostTriggered;
    m_kValues.m_abCanTriggerBoost = values.m_abCanTriggerBoost;
    m_kValues.m_abHasTech = values.m_abHasTech;
    m_kValues.m_abTechRevealed = values.m_abTechRevealed;
    m_kValues.m_axResearchProgress = values.m_axResearchProgress;
    m_TurnsLeftForTech = event.m_TurnsLeftForTech;
    m_kValues.m_ScienceYield = values.m_ScienceYield;
}

// Linux XP2 RVA 0x27ecb40
int Techs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    const auto index = static_cast<int>(eTech);
    if (index < 0 || index >= static_cast<int>(m_TurnsLeftForTech.size())) return -1;
    return m_TurnsLeftForTech[index];
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {







} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ec5d0
Techs::Techs(GameCore::Cache::Player::Instance* pkPlayer) : m_pkPlayer(pkPlayer) {}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ecb70
bool Techs::CanResearch(GameCore::TechTypes eTech) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTechs().CanResearch(eTech);
}

// Linux XP2 RVA 0x27ecb10
int Techs::GetResearchCost(GameCore::TechTypes eTech) const {
    if (eTech != static_cast<GameCore::TechTypes>(-1)) return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTechs().GetResearchCost(eTech);
    return 0;
}

// Linux XP2 RVA 0x27eca90
std::string Techs::GetScienceYieldToolTip() const {
    return m_kValues.m_ScienceYield.GenerateToolTip();
}

} // namespace GameCore::Cache::Player
