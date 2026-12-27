#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseConnection1; }
namespace GameCore::Game::Capabilities { class Instance; }
namespace GameCore::Game::Capabilities { class PlayerAllowances; }
namespace GameCore::Game { class IInstance; }

#include "GameCore/AllowanceTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Capabilities {

class Manager {
    using SharedPlayerAllowances = std::list<GameCore::Game::Capabilities::PlayerAllowances, std::allocator<GameCore::Game::Capabilities::PlayerAllowances> >;
    std::vector<GameCore::Game::Capabilities::Instance, std::allocator<GameCore::Game::Capabilities::Instance> > m_Capabilities;
    GameCore::Game::Capabilities::Manager::SharedPlayerAllowances m_kSharedPlayerAllowances;
public:
    // XP2 declaration 0x2965360
    Manager(::Database::IDatabaseConnection1 * pDatabase);
    Manager(const GameCore::Game::Capabilities::Manager &);
    GameCore::Game::Capabilities::Manager & operator=(const GameCore::Game::Capabilities::Manager &);
    // XP2 declaration 0x290deb0
    ~Manager() = default;
    // XP2 declaration 0x2965520
    void Initialize(GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x29653b0
    void Initialize(::Database::IDatabaseConnection1 * pDatabase);
    // XP2 declaration 0x29656e0
    bool HasCapability(const char * szCapability) const;
    // XP2 declaration 0x2965700
    bool HasCapability(uint32_t uiCapabilityHash) const;
    // XP2 declaration 0x2965730
    GameCore::AllowanceTypes GetAllowance(GameCore::PlayerTypes ePlayer, const char * szCapability) const;
    // XP2 declaration 0x2965760
    GameCore::AllowanceTypes GetAllowance(GameCore::PlayerTypes ePlayer, uint32_t uiCapabilityHash) const;
    // XP2 declaration 0x29657c0
    static const GameCore::Game::Capabilities::Manager & Get();
    // XP2 declaration 0x29658e0
    static const GameCore::Game::Capabilities::Manager & GetInstance();
    // XP2 declaration 0x2965850
    static GameCore::Game::Capabilities::Manager & Edit();
    // XP2 declaration 0x29658f0
    static bool HasInstance();
private:
    // XP2 declaration 0x2965530
    void IntializePlayerAllowances();
    // XP2 declaration 0x2965670
    const GameCore::Game::Capabilities::PlayerAllowances * GetSharedAllowance(const GameCore::Game::Capabilities::PlayerAllowances & kAllownaces);
};

} // namespace GameCore::Game::Capabilities
