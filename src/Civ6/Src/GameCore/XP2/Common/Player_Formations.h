#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Formation { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Formations; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Formations &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Formations &);
}

namespace GameCore::Player {

class Formations {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Formations &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Formations &);
    using FormationList = RecycledIDContainer<GameCore::Formation::Instance, 8, 16>;
protected:
    GameCore::Player::Instance * m_pkParent;
    GameCore::Player::Formations::FormationList m_kFormations;
public:
    // XP2 declaration 0x2b04dd0
    Formations(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x2b04de0
    ~Formations();
    // XP2 declaration 0x2b04e00
    void Initialize(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x2b04e10
    void Uninitialize();
    // XP2 declaration 0x2b04df0
    void Reset();
    // XP2 declaration 0x2b04e20
    GameCore::Formation::Instance * Create(const uint iUnitID);
    // XP2 declaration 0x2b04ed0
    GameCore::Formation::Instance * CreateAt(GameCore::IDType listID);
    // XP2 declaration 0x2b04ee0
    void Destroy(GameCore::Formation::Instance * pkFormation);
    // XP2 declaration 0x2b04f10
    GameCore::Formation::Instance * Find(GameCore::IDType id) const;
    RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x2ba1850
    RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator Begin();
    RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::const_iterator End() const;
    // XP2 declaration 0x2ba1840
    RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator End();
    const GameCore::Player::Formations::FormationList & GetList() const;
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator Formations::End() {
    return m_kFormations.End();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator Formations::Begin() {
    return m_kFormations.Begin();
}
}
