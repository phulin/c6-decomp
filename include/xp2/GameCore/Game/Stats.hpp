#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class Stats : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2a1b770
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a1b7f0
    static GameCore::Game::Stats * CreateComponent();
    // XP2 declaration 0x2a1bc40
    // XP2 declaration 0x2a1bd80
    virtual ~Stats();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Stats>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Stats>"> m_aiNumUnitsConstructed;  // 0xb0
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>, GameCore::Game::Stats>"> m_wondersBuilt;  // 0xe0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Stats>"> m_TotalAlliancesFormed;  // 0x110
    xp2::Type<"FAutoVariable<int, GameCore::Game::Stats>"> m_TotalEmergencyAlliancesFormed;  // 0x128
    xp2::Type<"FAutoVariable<int, GameCore::Game::Stats>"> m_TotalFreeCities;  // 0x140
    xp2::Type<"FAutoVariable<int, GameCore::Game::Stats>"> m_SmallestEmergencyAllianceSize;  // 0x158
    xp2::Type<"FAutoVariable<int, GameCore::Game::Stats>"> m_LargestEmergencyAllianceSize;  // 0x170
    xp2::Type<"FAutoVariable<float, GameCore::Game::Stats>"> m_AverageEmergencyAllianceSize;  // 0x188
    xp2::Type<"FAutoVariable<int, GameCore::Game::Stats>"> m_NumUnitsKilled;  // 0x1a0
    const GameCore::Game::Instance * m_pGame;  // 0x1b8
    xp2::Type<"GameCore::Message::Handle"> m_buildingConstructedHandle;  // 0x1c0
};

} // namespace xp2::GameCore::Game
