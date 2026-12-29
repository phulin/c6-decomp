#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Player { class Quests; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Quests &);
}

namespace GameCore::Player {

class Quests {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Quests &);
    FAutoArchiveClassContainer<GameCore::Player::Quests> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
public:
    // XP2 declaration 0x2b5ccc0
    Quests();
    // XP2 declaration 0x2b5cc30
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b5cd30
    void Uninitialize();
    // XP2 declaration 0x2b5cd20
    void Reset();
    // XP2 declaration 0x2b5cdb0
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b5cd40
    void DoTurn();
    // XP2 declaration 0x2b5cd50
    bool CanProposeQuests() const;
    // XP2 declaration 0x2b5cd70
    bool CanCompleteQuests() const;
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
inline const GameCore::Player::Instance & GameCore::Player::Quests::GetPlayer() const {
    return *m_pPlayer;
}
