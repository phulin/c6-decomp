#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game::Economic {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2646990
    virtual ~Manager();
    // XP2 declaration 0x26471e0
    void HandleLogging(String::Basic sEventType, GameCore::ResourceTypes eResource, int iAmount, GameCore::PlayerTypes ePlayer);
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_ECONOMIC_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Economic::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::Economic::ResourceMonopolySummary, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::Economic::Manager>"> m_aResourceMonopolies;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Economic::Manager>"> m_aMapResources;  // 0xd8
    xp2::Type<"FAutoVariable<eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>, GameCore::Game::Economic::Manager>"> m_aPlayerControlledResources;  // 0x108
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>, GameCore::Game::Economic::Manager>"> m_aPlayerIndustries;  // 0x138
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>, GameCore::Game::Economic::Manager>"> m_aPlayerCorporations;  // 0x168
    int m_iNumResources;  // 0x198
    xp2::Type<"GameCore::Message::Handle"> m_kOnImprovementConstructedHandle;  // 0x1a0
    xp2::Type<"GameCore::Message::Handle"> m_kOnImprovementPillagedHandle;  // 0x1b0
    xp2::Type<"GameCore::Message::Handle"> m_kOnImprovementRepairedHandle;  // 0x1c0
    xp2::Type<"GameCore::Message::Handle"> m_kOnImprovementDestroyedHandle;  // 0x1d0
    xp2::Type<"GameCore::Message::Handle"> m_kOnImprovementDestroyedByUnitHandle;  // 0x1e0
    xp2::Type<"GameCore::Message::Handle"> m_kOnTechResearchedHandle;  // 0x1f0
    xp2::Type<"GameCore::Message::Handle"> m_kOnCityTransferredHandle;  // 0x200
    xp2::Type<"GameCore::Message::Handle"> m_kOnResourceVisibilityChanged;  // 0x210
};

} // namespace xp2::GameCore::Game::Economic
