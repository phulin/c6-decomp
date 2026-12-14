#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class SecretSocietyManager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2dcc240
    virtual ~SecretSocietyManager();
private:
    // XP2 declaration 0x2dcc690
    void InitializeLogging();
    // XP2 declaration 0x2dccf70
    void LogEvent(GameCore::SecretSocietyTypes eSociety, String::Basic sEvent);
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const int"> GAME_SECRETSOCIETYMANAGER_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::SecretSocietyManager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::SecretSociety, eastl::allocator>, GameCore::Game::SecretSocietyManager>"> m_vSecretSocieties;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_kOnGovernorAppointedHandle;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_kOnGameEraChangedHandle;  // 0xf0
    xp2::Type<"GameCore::Message::Handle"> m_kOnFindWonderHandle;  // 0x100
    xp2::Type<"GameCore::Message::Handle"> m_kOnImprovementDestroyedByUnitHandle;  // 0x110
    xp2::Type<"GameCore::Message::Handle"> m_kOnPlayerGaveInfluenceTokenHandle;  // 0x120
    xp2::Type<"GameCore::Message::Handle"> m_kOnUnitTriggerGoodyHutHandle;  // 0x130
    xp2::Type<"GameCore::Message::Handle"> m_kOnDiplomaticVisibilityChangedHandle;  // 0x140
};

} // namespace xp2::GameCore::Game
