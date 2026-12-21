#include <EASTL/algorithm.h>
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Techs.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c8b0
void Techs::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    ClearTechs();
}

uint Techs::ms_uiComponentIndex = ~0u;
uint Techs::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a2c8c0
void Techs::Uninitialize() { ClearTechs(); }

// Linux XP2 RVA 0x2a2d110
void Techs::Reset() {
    ClearTechs();
}

// Linux XP2 RVA 0x2a2c3f0
const GameCore::Game::Techs & Techs::Get() {
    return *static_cast<const Techs*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a2c410
GameCore::Game::Techs & Techs::Edit() {
    return *static_cast<Techs*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a2c430
void Techs::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c290
void Techs::ValidateTechs() {
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    auto nodesEnd = eastl::remove_if(m_vTechNodes.edit().begin(), m_vTechNodes.edit().end(),
        // Linux XP2 RVA 0x2a2e040
        [&definitions](TechNode& node) {
            return !definitions.Find(static_cast<unsigned>(node.GetType()));
        });
    m_vTechNodes.edit().erase(nodesEnd, m_vTechNodes.edit().end());
    auto activeEnd = eastl::remove_if(m_vActiveTechs.edit().begin(), m_vActiveTechs.edit().end(),
        // Linux XP2 RVA 0x2a2e100
        [&definitions](TechTypes type) {
            return !definitions.Find(static_cast<unsigned>(type));
        });
    m_vActiveTechs.edit().erase(activeEnd, m_vActiveTechs.edit().end());
    for (auto& node : m_vTechNodes.edit()) {
        auto& prerequisites = node.m_vPrereqs;
        auto end = eastl::remove_if(prerequisites.begin(), prerequisites.end(),
            // Linux XP2 RVA 0x2a2e1c0
            [&definitions](TechTypes type) {
                return !definitions.Find(static_cast<unsigned>(type));
            });
        prerequisites.erase(end, prerequisites.end());
    }
}

} // namespace GameCore::Game
