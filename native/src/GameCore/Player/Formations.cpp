#include "GameCore/Player/Formations.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

#include "RecycledIDContainer.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04df0
void Formations::Reset() { m_kFormations.Clear(); }

// Linux XP2 RVA 0x2b04e10
void Formations::Uninitialize() { Reset(); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04de0
Formations::~Formations() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04dd0
Formations::Formations(GameCore::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2b04e00
void Formations::Initialize(GameCore::Player::Instance * pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2b04ed0
GameCore::Formation::Instance * Formations::CreateAt(GameCore::IDType listID) {
    return m_kFormations.AddAt(listID);
}

// Linux XP2 RVA 0x2b04f10
GameCore::Formation::Instance * Formations::Find(GameCore::IDType id) const {
    return m_kFormations.Find(id);
}

// Linux XP2 RVA 0x2ba1840
RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator Formations::End() {
    return m_kFormations.End();
}

// Linux XP2 RVA 0x2ba1850
RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator Formations::Begin() {
    return m_kFormations.Begin();
}

// Linux XP2 RVA 0x2b04ee0
void Formations::Destroy(Formation::Instance* formation) {
    if (formation) m_kFormations.Remove(formation->GetID());
}

} // namespace GameCore::Player
