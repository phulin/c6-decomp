#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Player_ComponentAccessor.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Bonuses; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Bonuses &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Bonuses &);
}

namespace GameCore::Player {

class Bonuses : public GameCore::Player::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Bonuses &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Bonuses &);
protected:
    static uint ms_uiComponentIndex;
private:
    FAutoArchiveClassContainer<GameCore::Player::Bonuses> m_syncArchive;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses> m_iFlatBonuses;
    const GameCore::Player::Instance * m_pPlayer;
public:
    // XP2 declaration 0x2a56460
    static const GameCore::Player::Bonuses & Get(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a56490
    static const GameCore::Player::Bonuses & Get(const GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2a564b0
    static const GameCore::Player::Bonuses & Get(const GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2a564d0
    static GameCore::Player::Bonuses & Edit(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a56500
    static GameCore::Player::Bonuses & Edit(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2a56520
    static GameCore::Player::Bonuses & Edit(GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2a56540
    static void Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a565b0
    static GameCore::Player::Bonuses * Create();
    // XP2 declaration 0x2a56620
    Bonuses();
    // XP2 declaration 0x2a56710
    // XP2 declaration 0x2a56780
    virtual ~Bonuses();
    // XP2 declaration 0x2a567a0
    GameCore::Player::Bonuses & operator=(const GameCore::Player::Bonuses & rhs);
    // XP2 declaration 0x2a567c0
    virtual void Initialize(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2a56840
    virtual void Uninitialize();
    // XP2 declaration 0x2a56850
    virtual void Reset();
    // XP2 declaration 0x2a568b0
    int GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x2a56910
    void ChangeFlatBonus(GameCore::GovernmentBonusTypes eBonus, int iDelta);
    // XP2 declaration 0x2a56900
    int GetTotalBonus(GameCore::GovernmentBonusTypes eBonus) const;
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
namespace GameCore::Player {
inline const GameCore::Player::Bonuses & Bonuses::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Bonuses *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Player {
inline GameCore::Player::Bonuses & Bonuses::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Bonuses *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}
}
