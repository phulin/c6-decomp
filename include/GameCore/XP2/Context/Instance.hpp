#pragma once

#include "Simulation/Components/Context.hpp"

namespace GameCore::XP2::Context {

struct Instance : Simulation::Components::Context {
    void RegisterComponents(Simulation::Components::Hash) override;

public:
    // XP2 declaration 0x2d769b0
    static void Construct();
    // XP2 declaration 0x2d769d0
    GameCore::Game::Instance * CreateGame();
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
