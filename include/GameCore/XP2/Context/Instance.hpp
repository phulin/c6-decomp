#pragma once

#include "Serialization/GameStream.hpp"
#include "Simulation/Components/Game.hpp"

namespace GameCore::XP2::Context {

struct Instance : GameCore::Context::Instance {
    Instance() = default;
    using GameCore::Context::Instance::Instance;
    Simulation::Components::Resolve resolve;
    std::function<GameCore::Game::CreateComponentFunc(std::string_view)> resolve_game;
    std::function<Simulation::Components::MapFactory(std::string_view)> resolve_map;
    void RegisterComponents(Simulation::Components::Hash) override;

public:
    // XP2 declaration 0x2d769b0
    static void Construct();
    GameCore::Game::Instance * CreateGame() override;
    // XP2 declaration 0x2d76a50
    GameCore::Cache::Context::Instance * CreateCacheContext();
    // XP2 declaration 0x2d76ad0
    ::Types::GUID GetDLLGUID() const;
    // XP2 declaration 0x2d76ae0
    const char * GetDLLVersion() const;
    // XP2 declaration 0x2d76af0
    void GetSerializationVersion(unsigned int * puiMajor, unsigned int * puiMinor, const char ** ppszExtended) const;
    // XP2 declaration 0x2d76b50
    void Destruct();
};

} // namespace GameCore::XP2::Context
