#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Resource::Manager
namespace GameCore::Map::Resource {
class Manager {
public:
    // XP2 declaration 0x2bcb9e0
    static bool IsResourceVisible(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcba00
    static bool IsResourceVisible(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcbed0
    static bool MoveHiddenResource(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bcc040
    static int ScorePlotForResourceMove(GameCore::Map::Plot::Instance * pkOriginPlot, const GameCore::Map::Plot::Instance * pkTargetPlot, uint uiIndex);
    // XP2 declaration 0x2bcc1d0
    static bool CanAccessResourceForUnitProduction(const GameCore::City::Instance & kProductionCity, GameCore::DomainTypes eProductionDomain, GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2bcc6d0
    static bool CanAccessResourceForUnitUpgrade(const GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcc860
    static bool HasResourceInTerritory(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
};
}
#endif // XP2 scaffold
