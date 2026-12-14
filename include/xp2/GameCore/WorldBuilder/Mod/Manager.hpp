#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class Manager {
public:
    // XP2 declaration 0x2d465a0
    const GameCore::WorldBuilder::Mod::LocalizationStringTable & GetLocalizationStrings() const;
    // XP2 declaration 0x2d67ca0
    Manager();
    // XP2 declaration 0x2d67d00
    ~Manager();
    // XP2 declaration 0x2d67d30
    void Initialize();
    // XP2 declaration 0x2d68140
    void Uninitialize();
    // XP2 declaration 0x2d68150
    GameCore::WorldBuilder::Mod::MetaData & EditMetaData();
    // XP2 declaration 0x2d68160
    GameCore::WorldBuilder::Mod::MapSettings & EditMapSettings();
    // XP2 declaration 0x2d68170
    GameCore::WorldBuilder::Mod::WorldBuilderSettings & EditWorldBuilderSettings();
    // XP2 declaration 0x2d68180
    GameCore::WorldBuilder::Mod::LocalizationStringTable & EditLocalizationStrings();
    // XP2 declaration 0x2d68190
    static GameCore::WorldBuilder::Mod::Manager & GetInstance();
    // XP2 declaration 0x2d69ff0
    const GameCore::WorldBuilder::Mod::MetaData & GetMetaData() const;
    // XP2 declaration 0x2d6a000
    const GameCore::WorldBuilder::Mod::MapSettings & GetMapSettings() const;
    // XP2 declaration 0x2d6a010
    const GameCore::WorldBuilder::Mod::WorldBuilderSettings & GetWorldBuilderSettings() const;
private:
    xp2::Type<"GameCore::WorldBuilder::Mod::MetaData"> m_kMetaData;  // 0x0
    xp2::Type<"GameCore::WorldBuilder::Mod::MapSettings"> m_kMapSettings;  // 0x48
    xp2::Type<"GameCore::WorldBuilder::Mod::WorldBuilderSettings"> m_kWorldBuilderSettings;  // 0x68
    xp2::Type<"GameCore::WorldBuilder::Mod::LocalizationStringTable"> m_kLocalizationStrings;  // 0x78
};

} // namespace xp2::GameCore::WorldBuilder::Mod
