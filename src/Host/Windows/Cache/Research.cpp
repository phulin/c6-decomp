#include "GameCore/Cache/Game/Culture.hpp"
#include "GameCore/Cache/Game/Techs.hpp"
#include "GameCore/Exports/GameCulture.hpp"
#include "GameCore/Exports/GameTechs.hpp"
#include "GameCore/GameCulture/Reflection/CivicNode1.hpp"
#include "GameCore/GameTechs/Reflection/TechNode1.hpp"
#include "auto/GameCore/Game/Culture.inl"
#include "auto/GameCore/Game/Techs.inl"
#include "FixedPointT.inl"

namespace GameCore::Exports {

int GameCulture::GetActiveCivics(Interfaces::CivicList* output) const {
    if (!m_pkGameCulture) return 0;
    if (output) {
        output->clear();
        output->reserve(m_pkGameCulture->GetNumCivics());
        for (auto civic : *m_pkGameCulture) output->push_back(civic);
    }
    return m_pkGameCulture->GetNumCivics();
}

int GameTechs::GetActiveTechs(Interfaces::TechList* output) const {
    if (!m_pkGameTechs) return 0;
    if (output) {
        output->clear();
        output->reserve(m_pkGameTechs->GetNumTechs());
        for (auto tech : *m_pkGameTechs) output->push_back(tech);
    }
    return m_pkGameTechs->GetNumTechs();
}

} // namespace GameCore::Exports

namespace GameCore::Cache::Game {

const Culture::CivicNodeList& Culture::GetActiveCivicNodes() const { return m_kValues.m_vActiveCivicNodes; }
const Techs::TechNodeList& Techs::GetActiveTechNodes() const { return m_kValues.m_vActiveTechNodes; }

} // namespace GameCore::Cache::Game

bool GameCore::GameCulture::Reflection::CivicNode1::operator==(const CivicNode1& rhs) const {
    return m_eType == rhs.m_eType && m_xCost == rhs.m_xCost && m_vPrereqs == rhs.m_vPrereqs;
}

bool GameCore::GameTechs::Reflection::TechNode1::operator==(const TechNode1& rhs) const {
    return m_eType == rhs.m_eType && m_xCost == rhs.m_xCost && m_vPrereqs == rhs.m_vPrereqs;
}
