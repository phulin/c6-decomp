#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Capabilities/Functions.hpp"
#include "GameCore/XP2/Context/Instance.hpp"

#include <iostream>
#include <stdexcept>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct RestoreContext {
    GameCore::Context::Instance* saved = GameCore::Context::Globals::ms_pkCurrentContext;
    ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = saved; }
};

} // namespace

int main() {
    try {
        RestoreContext guard;
        GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
        check(!GameCore::Game::Capabilities::HasInstance(), "null context has no capabilities instance");

        GameCore::XP2::Context::Instance context;
        GameCore::Context::Globals::ms_pkCurrentContext = &context;
        check(GameCore::Game::Capabilities::HasInstance(), "context with capabilities returns true");

        context.m_pkCapabilities.reset();
        check(!GameCore::Game::Capabilities::HasInstance(), "context with null capabilities returns false");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2965920 GetInstance
