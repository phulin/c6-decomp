#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Types/Vector.inl"

namespace GameCore::Emergency {

// Linux XP2 RVA 0x292a390
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x292a3b0
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x292d0c0
const Game::Instance * Manager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x292b2c0
Game::Instance * Manager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x292c440
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x292c1b0
void Manager::DetachScoreListeners() {
    for (auto& handle : m_scoreHandles) handle.Unsubscribe();
    m_scoreHandles.clear();
}

// Linux XP2 RVA 0x292ebc0
const Instance * Manager::GetEmergency(const GameEffects::EmergencyReference emergency) const {
    const auto& [target, type, turn] = emergency;
    return turn == -1 ? GetEmergency(target, type) : GetEmergency(target, type, turn);
}

// Linux XP2 RVA 0x292ea00
Instance * Manager::EditEmergency(const GameEffects::EmergencyReference emergency) {
    const auto& [target, type, turn] = emergency;
    return turn == -1 ? EditEmergency(target, type) : EditEmergency(target, type, turn);
}

// Linux XP2 RVA 0x2933560
void Manager::PrepareEmergencyForCongress(PlayerTypes eTarget, EmergencyTypes eEmergencyType) {
    ExpandEmergencyInvitees(EditEmergency(eTarget, eEmergencyType));
}

// Linux XP2 RVA 0x292ea20
const Instance * Manager::GetEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType) const {
    for (auto& entry : m_Emergencies)
        if (entry.GetTarget() == eTarget && (int(eEmergencyType) == -1 || entry.GetType() == eEmergencyType) &&
            !entry.IsExpired()) return &entry;
    for (auto& entry : m_tempEmergencies)
        if (entry.GetTarget() == eTarget && entry.GetType() == eEmergencyType) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x292e830
Instance * Manager::EditEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType) {
    for (auto& entry : m_Emergencies)
        if (entry.GetTarget() == eTarget && (int(eEmergencyType) == -1 || entry.GetType() == eEmergencyType) &&
            !entry.IsExpired()) return &entry;
    for (auto& entry : m_tempEmergencies)
        if (entry.GetTarget() == eTarget && entry.GetType() == eEmergencyType) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x292eb20
const Instance * Manager::GetEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType, int iStartingTurn) const {
    for (auto& entry : m_Emergencies)
        if (entry.GetTarget() == eTarget && (int(eEmergencyType) == -1 || entry.GetType() == eEmergencyType) &&
            entry.GetStartingTurn() == iStartingTurn) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x292e950
Instance * Manager::EditEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType, int iStartingTurn) {
    for (auto& entry : m_Emergencies)
        if (entry.GetTarget() == eTarget && (int(eEmergencyType) == -1 || entry.GetType() == eEmergencyType) &&
            entry.GetStartingTurn() == iStartingTurn) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x292ebe0
void Manager::GetPlayersEmergencies(::Types::Vector<const Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, PlayerTypes eMember) const {
    arrayToFill.clear();
    for (auto& entry : m_Emergencies)
        if (!entry.IsExpired() && entry.ContainsPlayerID(eMember)) arrayToFill.push_back(&entry);
}

// Linux XP2 RVA 0x292eee0
void Manager::EditPlayersEmergencies(::Types::Vector<Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, PlayerTypes eMember) {
    arrayToFill.clear();
    for (auto& entry : m_Emergencies)
        if (!entry.IsExpired() && entry.ContainsPlayerID(eMember)) arrayToFill.push_back(&entry);
}

// Linux XP2 RVA 0x292ecf0
::Types::Vector<const Instance *, ::Types::LinearAlloc::Default<1, 0> > Manager::GetPlayersEmergencies(PlayerTypes eMember, EmergencyTypes eEmergency) const {
    EmergencyItemConstReferences result;
    for (const auto& entry : m_Emergencies)
        if (!entry.IsExpired() && (int(eEmergency) == -1 || entry.GetType() == eEmergency) &&
            entry.ContainsPlayerID(eMember)) result.push_back(&entry);
    return result;
}

// Linux XP2 RVA 0x292edf0
::Types::Vector<const Instance *, ::Types::LinearAlloc::Default<1, 0> > Manager::GetPlayersCompletedEmergencies(PlayerTypes eMember, EmergencyTypes eEmergency) const {
    EmergencyItemConstReferences result;
    for (const auto& entry : m_Emergencies)
        if (entry.GetType() == eEmergency && entry.ContainsPlayerID(eMember) && entry.IsComplete())
            result.push_back(&entry);
    return result;
}

// Linux XP2 RVA 0x292efa0
void Manager::GetCurrentEmergencies(Manager::EmergencyItemConstReferences & arrayToFill) const {
    arrayToFill.clear();
    for (const auto& entry : m_Emergencies) {
        if (entry.IsComplete() && (entry.GetEndingTurn() != GetParent()->GetCurrentGameTurn() - 1 ||
                                   entry.GetEndingTurn() == entry.GetStartingTurn())) continue;
        if (entry.GetEndingTurn() != -1) arrayToFill.push_back(&entry);
    }
}

// Linux XP2 RVA 0x292f080
void Manager::GetPendingEmergencies(Manager::EmergencyItemConstReferences & arrayToFill) const {
    arrayToFill.clear();
    for (const auto& entry : m_Emergencies) {
        if (entry.IsComplete() && (entry.GetEndingTurn() != GetParent()->GetCurrentGameTurn() - 1 ||
                                   entry.GetEndingTurn() == entry.GetStartingTurn())) continue;
        if (entry.GetEndingTurn() == -1) arrayToFill.push_back(&entry);
    }
}

} // namespace GameCore::Emergency
