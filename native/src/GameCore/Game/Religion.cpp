#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15ff0
void Religion::Reset() {
    m_kReligions.edit().clear();
    m_iMinimumFaithForNextPantheon = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->RELIGION_PANTHEON_MIN_FAITH());
    m_nextPantheonFounder = -1;
}

// Linux XP2 RVA 0x2a16060
void Religion::Uninitialize() {
    m_kReligions.edit().clear();
    m_nextPantheonFounder = -1;
    m_iMinimumFaithForNextPantheon = 0x7fffffff;
}

// Linux XP2 RVA 0x2a16e70
bool Religion::HasBeenFounded(ReligionTypes type) const {
    auto religion = m_kReligions.get().begin();
    while (religion != m_kReligions.get().end()) {
        if (religion->m_eReligion == type) return true;
        ++religion;
    }
    return false;
}

uint Religion::ms_uiComponentIndex = ~0u;
uint Religion::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a170a0
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    const auto& classes = GameCore::Definitions::GetBeliefClassDefinitions();
    const auto* belief = GameCore::Definitions::GetBeliefDefinitions().At(std::uint32_t(eBelief));
    if (!belief) return false;
    const auto count = GetNumBeliefsOfClass(belief->GetBeliefClassTypeHash(), eReligion);
    const auto index = belief->GetBeliefClassTypeReference()->GetCollectionIndex();
    return count >= classes.At(index)->GetMaxInReligion();
}

// Linux XP2 RVA 0x2a15c30
const GameCore::Game::Religion & Religion::Get() {
    return *static_cast<const Religion*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a15c50
GameCore::Game::Religion & Religion::Edit() {
    return *static_cast<Religion*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a15c70
void Religion::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a16cf0
GameCore::Game::ReligionData * Religion::GetReligion(GameCore::ReligionTypes eReligion) {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.edit().at(i);
        if (religion.m_eReligion == eReligion) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16e00
const GameCore::Game::ReligionData * Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes ePlayer) const {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.get().at(i);
        if (religion.m_eFounder == ePlayer) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16d90
const GameCore::Game::ReligionData * Religion::GetReligion(GameCore::ReligionTypes eReligion) const {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.get().at(i);
        if (religion.m_eReligion == eReligion) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20a0df0
const GameCore::Game::ReligionList & Religion::GetReligions() const {
    return m_kReligions.get();
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2767400
int GameCore::Game::Religion::GetMinimumFaithNextPantheon() const { return m_iMinimumFaithForNextPantheon.get(); }

namespace GameCore::Game {

// Linux XP2 RVA 0x2a160c0
void Religion::DoTurn() {
    const int previous = m_nextPantheonFounder.get();
    m_nextPantheonFounder = -1;
    FixedPoint best(0);
    const auto& players = Player::Manager::GetInstance().GetAliveMajors();
    auto player = players.begin();
    const auto end = players.end();
    while (player != end) {
        const auto& religion = (*player)->GetReligion();
        if (religion.HasCreatedPantheon() || static_cast<int>((*player)->GetID()) == previous) {
            ++player;
            continue;
        }
        const auto faith = religion.GetFaithBalance();
        if (m_nextPantheonFounder == -1 || faith > best) {
            m_nextPantheonFounder = static_cast<int>((*player)->GetID());
            best = faith;
        }
        ++player;
    }
    if (m_nextPantheonFounder == -1 && previous != -1 &&
        !Context::Globals::GetPlayer(static_cast<PlayerTypes>(previous)).GetReligion().HasCreatedPantheon())
        m_nextPantheonFounder = previous;
}

// Linux XP2 RVA 0x2a17120
int Religion::GetNumBeliefsOfClass(unsigned hash, ReligionTypes type) const {
    const auto& definitions = Definitions::GetBeliefDefinitions();
    int count = 0;
    auto row = m_kReligions.get().begin();
    while (row != m_kReligions.get().end()) {
        if (row->m_eReligion == type) {
            for (auto index : row->m_Beliefs) {
                const auto* belief = definitions.At(static_cast<unsigned>(index));
                if (belief && belief->GetBeliefClassTypeHash() == hash) ++count;
            }
        }
        ++row;
    }
    return count;
}

} // namespace GameCore::Game
