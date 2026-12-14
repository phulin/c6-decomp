#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::FreeCities {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x294dd90
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x294de10
    static GameCore::FreeCities::Manager * CreateComponent();
    // XP2 declaration 0x294ede0
    // XP2 declaration 0x294ee70
    virtual ~Manager();
    // XP2 declaration 0x2cead50
    const GameCore::Player::Instance & GetPlayer() const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const int"> BARBARIAN_TRIBEMANAGER_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::FreeCities::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::FreeCities::Manager>"> m_priority;  // 0xb0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::FreeCities::Instance, Types::LinearAlloc::Default<1, 0> >, GameCore::FreeCities::Manager>"> m_freeCities;  // 0xc8
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_player;  // 0xf0
    xp2::Type<"GameCore::Message::Handle"> m_cityLocationHandle;  // 0xf8
    xp2::Type<"GameCore::Message::Handle"> m_cityTransferredHandle;  // 0x108
    xp2::Type<"GameCore::Message::Handle"> m_improvementPillagedHandle;  // 0x118
    xp2::Type<"GameCore::Message::Handle"> m_buildingPillagedHandle;  // 0x128
    xp2::Type<"GameCore::Message::Handle"> m_districtPillagedHandle;  // 0x138
    xp2::Type<"GameCore::Message::Handle"> m_combatOccurredHandle;  // 0x148
};

} // namespace xp2::GameCore::FreeCities
