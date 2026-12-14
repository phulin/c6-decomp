#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Configuration::Game {

class Instance {
public:
    // XP2 declaration 0x28e45f0
    // DWARF: Instance(GameCore::Configuration::Game::Instance::MapType * pkVariants, bool bOwnsValues);
    Instance(xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> * pkVariants, bool bOwnsValues);
    // XP2 declaration 0x28e4730
    // DWARF: GameCore::Configuration::Game::Instance::MapType * DisconnectValues();
    xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> * DisconnectValues();
    // XP2 declaration 0x28e4750
    const char * GetRuleSet() const;
    // XP2 declaration 0x28e4770
    void SetRuleSet(const char * pszRuleset);
    // XP2 declaration 0x28e4850
    GameCore::TurnTimerTypes GetTurnTimerType() const;
    // XP2 declaration 0x28e4d20
    bool IsLAN() const;
    // XP2 declaration 0x28e4e60
    GameCore::Configuration::GameModeTypes GetGameMode() const;
    // XP2 declaration 0x28e4f50
    unsigned int GetAvailablePlayerCount() const;
    // XP2 declaration 0x28e5080
    unsigned int GetInUsePlayerCount() const;
    // XP2 declaration 0x28e50d0
    unsigned int GetHumanPlayerCount() const;
    // XP2 declaration 0x28e5120
    unsigned int GetAIPlayerCount() const;
    // XP2 declaration 0x28e51c0
    unsigned int GetObserverCount() const;
    // XP2 declaration 0x28e5210
    bool IsValidTeam(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e5270
    unsigned int GetTeamPlayerCount(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e52f0
    // DWARF: Localization::String GetTeamName(GameCore::TeamTypes eTeam) const;
    xp2::Type<"Localization::String"> GetTeamName(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e5650
    // DWARF: std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > GetRequiredMods() const;
    xp2::Type<"std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > >"> GetRequiredMods() const;
    // XP2 declaration 0x28e57e0
    // DWARF: std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > GetEnabledMods() const;
    xp2::Type<"std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > >"> GetEnabledMods() const;
    // XP2 declaration 0x2c7e600
    // DWARF: const GameCore::Configuration::Game::Instance::MapType & GetRootValues() const;
    const xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> & GetRootValues() const;
private:
    xp2::Type<"GameCore::Configuration::Game::Instance::MapTypeManager"> m_kVariantManager;  // 0x0
    xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> * m_pkRootVariants;  // 0x80
    xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> * m_pkGameVariants;  // 0x88
    GameCore::Configuration::Game::PlayerInstanceList m_aPlayerConfigurations;  // 0x90
    xp2::Type<"GameCore::Configuration::Player::Instance"> m_kEmptyPlayerConfiguration;  // 0x8b8
    GameCore::Configuration::Game::PlayerIDList m_aParticipantIDs;  // 0x8d8
    GameCore::Configuration::Game::PlayerList m_aParticipants;  // 0xa00
    xp2::Type<"GameCore::Configuration::Map::Instance"> m_kMapConfiguration;  // 0xc28
    xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> m_kEmptyConfigurationMap;  // 0xc38
    bool m_bOwnsValues;  // 0xc90
};

} // namespace xp2::GameCore::Configuration::Game
