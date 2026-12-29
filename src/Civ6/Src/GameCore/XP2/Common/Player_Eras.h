#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Player { class Eras; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Eras &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Eras &);
}

namespace GameCore::Player {

class Eras {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Eras &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Eras &);
    FAutoArchiveClassContainer<GameCore::Player::Eras> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pkPlayer;
    FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras> m_eEra;
    FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras> m_eGameEra;
public:
    // XP2 declaration 0x2aee4c0
    Eras(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2aee600
    ~Eras();
    // XP2 declaration 0x2aee6c0
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2aee680
    void Uninitialize();
    // XP2 declaration 0x2aee750
    void Reset();
    // XP2 declaration 0x24235f0
    GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x2aee770
    void SetEra(GameCore::EraTypes eEra);
    // XP2 declaration 0x2aee920
    void SetStartingEra(GameCore::EraTypes eEra);
    // XP2 declaration 0x2036940
    GameCore::EraTypes GetGameEra() const;
    // XP2 declaration 0x2aee980
    bool HasGoldenAge() const;
    // XP2 declaration 0x2aeea00
    bool HasDarkAge() const;
    // XP2 declaration 0x2aeea80
    void DoTurnActivate();
private:
    // XP2 declaration 0x2aeead0
    GameCore::EraTypes CalculateEra();
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Player {
inline GameCore::EraTypes Eras::GetGameEra() const {
    return m_eGameEra.get();
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x24235f0
inline GameCore::EraTypes Eras::GetEra() const {
    return m_eEra.get();
}

} // namespace GameCore::Player
