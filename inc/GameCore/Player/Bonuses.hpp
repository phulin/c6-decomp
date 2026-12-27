#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/GovernmentBonusTypes.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/CreateComponentFunc.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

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
