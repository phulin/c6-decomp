#include "GameCore/Player/Formations.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariableAccess.inl"

#include "RecycledIDContainer.inl"
#include "au/GameCore/Player/Formations.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2b04e10
void Formations::Uninitialize() { Reset(); }

} // namespace GameCore::Player

namespace GameCore::Player {


} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04dd0
Formations::Formations(GameCore::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2b04e00
void Formations::Initialize(GameCore::Player::Instance * pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2b04e20
GameCore::Formation::Instance * Formations::Create(const uint iUnitID) {
    GameCore::Formation::Instance * formation;
    const GameCore::IDType id = m_kFormations.Add(&formation);
    if (formation) {
        formation->Initialize(m_pkParent);
        const GameCore::PlayerTypes ownerID = m_pkParent->GetID();
        CopyAssignment(formation->m_id, id);
        CopyAssignment(formation->m_eOwner, ownerID);
        formation->AddUnit(iUnitID);
        formation->GetAutoArchive().SetID(formation->GetComponentID().GetBits());
    }
    return formation;
}

// Linux XP2 RVA 0x2b04ed0
GameCore::Formation::Instance * Formations::CreateAt(GameCore::IDType listID) {
    return m_kFormations.AddAt(listID);
}

// Linux XP2 RVA 0x2b04f10
GameCore::Formation::Instance * Formations::Find(GameCore::IDType id) const {
    return m_kFormations.Find(id);
}





// Linux XP2 RVA 0x2b04ee0
void Formations::Destroy(Formation::Instance* formation) {
    if (formation) {
        const auto id = formation->GetID();
        m_kFormations.Remove(id);
    }
}

} // namespace GameCore::Player

namespace GameCore::Player {
Formations::~Formations() = default;
}
