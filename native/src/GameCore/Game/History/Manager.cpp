#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::Game::History {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29d9f00
const GameCore::Game::History::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29d9f20
GameCore::Game::History::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29d9f40
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29da450
void Manager::Uninitialize() {
    UnsubscribeFromSignals();
    Reset();
}

// Linux XP2 RVA 0x29dafd0
void Manager::Reset() {
    m_vkMomentList.edit().clear();
    m_iTotalMomentsRecorded = 0;
    m_vSignalHandlers.clear();
}

// Linux XP2 RVA 0x29db0d0
const GameCore::Game::Instance * Manager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x29dafc0
GameCore::Game::Instance * Manager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x29da520
const GameCore::Game::History::MomentList & Manager::GetMomentList() const {
    return m_vkMomentList.get();
}

// Linux XP2 RVA 0x29da530
const GameCore::Game::History::Moment * Manager::GetMomentByID(int iID) const {
    if (iID >= 0 && iID < static_cast<int>(m_vkMomentList.get().size())) {
        auto& moment = m_vkMomentList.get()[iID];
        if (moment.GetID() == iID) return &moment;
    }
    for (auto& moment : m_vkMomentList.get())
        if (moment.GetID() == iID) return &moment;
    return nullptr;
}

// Linux XP2 RVA 0x29db020
GameCore::Game::History::Moment * Manager::EditMomentByID(int iID) {
    if (iID >= 0 && iID < static_cast<int>(m_vkMomentList.get().size())) {
        auto& moment = m_vkMomentList.edit()[iID];
        if (moment.GetID() == iID) return &moment;
    }
    for (auto& moment : m_vkMomentList.edit())
        if (moment.GetID() == iID) return &moment;
    return nullptr;
}

} // namespace GameCore::Game::History
