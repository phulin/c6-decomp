#include <EASTL/algorithm.h>
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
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
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Game {

uint Culture::ms_uiComponentIndex = ~0u;
uint Culture::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2977a90
void Culture::Reset() {
    ClearCivics();
}

// Linux XP2 RVA 0x29772c0
const GameCore::Game::Culture & Culture::Get() {
    return *static_cast<const Culture*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29772e0
GameCore::Game::Culture & Culture::Edit() {
    return *static_cast<Culture*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2977300
void Culture::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2977a60
void Culture::Uninitialize() {
    m_kGreatWorks.edit().clear();
    ClearCivics();
}

} // namespace GameCore::Game

namespace GameCore {
GreatWorkSlotTypes GREATWORKSLOT_ART;
GreatWorkSlotTypes GREATWORKSLOT_ARTIFACT;
GreatWorkSlotTypes GREATWORKSLOT_CATHEDRAL;
GreatWorkSlotTypes GREATWORKSLOT_MUSIC;
GreatWorkSlotTypes GREATWORKSLOT_PALACE;
GreatWorkSlotTypes GREATWORKSLOT_RELIC;
GreatWorkSlotTypes GREATWORKSLOT_WRITING;
GreatWorkSlotTypes GREATWORKSLOT_HERO;
GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;
GreatWorkObjectTypes GREATWORKOBJECT_SCULPTURE;
GreatWorkObjectTypes GREATWORKOBJECT_PORTRAIT;
GreatWorkObjectTypes GREATWORKOBJECT_LANDSCAPE;
GreatWorkObjectTypes GREATWORKOBJECT_RELIGIOUS;
GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
GreatWorkObjectTypes GREATWORKOBJECT_WRITING;
GreatWorkObjectTypes GREATWORKOBJECT_MUSIC;
GreatWorkObjectTypes GREATWORKOBJECT_RELIC;
GreatWorkObjectTypes GREATWORKOBJECT_HERO;
GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
} // namespace GameCore

namespace GameCore::Game {

// Linux XP2 RVA 0x29778d0
void Culture::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_kGreatWorks.edit().clear();
    GREATWORKSLOT_ART = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_ART);
    GREATWORKSLOT_ARTIFACT = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_ARTIFACT);
    GREATWORKSLOT_CATHEDRAL = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_CATHEDRAL);
    GREATWORKSLOT_MUSIC = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_MUSIC);
    GREATWORKSLOT_PALACE = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_PALACE);
    GREATWORKSLOT_RELIC = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_RELIC);
    GREATWORKSLOT_WRITING = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_WRITING);
    GREATWORKSLOT_HERO = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_HERO);
    GREATWORKSLOT_PRODUCT = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_PRODUCT);
    GREATWORKOBJECT_SCULPTURE = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_SCULPTURE);
    GREATWORKOBJECT_PORTRAIT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PORTRAIT);
    GREATWORKOBJECT_LANDSCAPE = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_LANDSCAPE);
    GREATWORKOBJECT_RELIGIOUS = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIGIOUS);
    GREATWORKOBJECT_ARTIFACT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_ARTIFACT);
    GREATWORKOBJECT_WRITING = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_WRITING);
    GREATWORKOBJECT_MUSIC = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_MUSIC);
    GREATWORKOBJECT_RELIC = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIC);
    GREATWORKOBJECT_HERO = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_HERO);
    GREATWORKOBJECT_PRODUCT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PRODUCT);
}

// Linux XP2 RVA 0x2977160
void Culture::ValidateCivics() {
    const auto& definitions = Definitions::GetCivicDefinitions();
    auto nodesEnd = eastl::remove_if(m_vCivicNodes.edit().begin(), m_vCivicNodes.edit().end(),
        // Linux XP2 RVA 0x297a1d0
        [&definitions](CivicNode& node) {
            return !definitions.Find(static_cast<unsigned>(node.GetType()));
        });
    m_vCivicNodes.edit().erase(nodesEnd, m_vCivicNodes.edit().end());
    auto activeEnd = eastl::remove_if(m_vActiveCivics.edit().begin(), m_vActiveCivics.edit().end(),
        // Linux XP2 RVA 0x297a290
        [&definitions](CivicTypes type) {
            return !definitions.Find(static_cast<unsigned>(type));
        });
    m_vActiveCivics.edit().erase(activeEnd, m_vActiveCivics.edit().end());
    for (auto& node : m_vCivicNodes.edit()) {
        auto& prerequisites = node.m_vPrereqs;
        auto end = eastl::remove_if(prerequisites.begin(), prerequisites.end(),
            // Linux XP2 RVA 0x297a350
            [&definitions](CivicTypes type) {
                return !definitions.Find(static_cast<unsigned>(type));
            });
        prerequisites.erase(end, prerequisites.end());
    }
}

} // namespace GameCore::Game
