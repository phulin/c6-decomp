#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameCulture_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameTechs_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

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
