#pragma once

#include "Libraries.hpp"

#include "GameCore/WorldBuilder/Mod/LocalizationStringTable.hpp"
#include "GameCore/WorldBuilder/Mod/MapSettings.hpp"
#include "GameCore/WorldBuilder/Mod/MetaData.hpp"
#include "GameCore/WorldBuilder/Mod/WorldBuilderSettings.hpp"

namespace GameCore::WorldBuilder::Mod {

class Manager {
    GameCore::WorldBuilder::Mod::MetaData m_kMetaData;
    GameCore::WorldBuilder::Mod::MapSettings m_kMapSettings;
    GameCore::WorldBuilder::Mod::WorldBuilderSettings m_kWorldBuilderSettings;
    GameCore::WorldBuilder::Mod::LocalizationStringTable m_kLocalizationStrings;
public:
    // XP2 declaration 0x2d67ca0
    Manager() = default;
    // XP2 declaration 0x2d67d00
    ~Manager() = default;
    // XP2 declaration 0x2d67d30
    void Initialize();
    // XP2 declaration 0x2d68140
    void Uninitialize();
    // XP2 declaration 0x2d69ff0
    const GameCore::WorldBuilder::Mod::MetaData & GetMetaData() const;
    // XP2 declaration 0x2d68150
    GameCore::WorldBuilder::Mod::MetaData & EditMetaData();
    // XP2 declaration 0x2d6a000
    const GameCore::WorldBuilder::Mod::MapSettings & GetMapSettings() const;
    // XP2 declaration 0x2d68160
    GameCore::WorldBuilder::Mod::MapSettings & EditMapSettings();
    // XP2 declaration 0x2d6a010
    const GameCore::WorldBuilder::Mod::WorldBuilderSettings & GetWorldBuilderSettings() const;
    // XP2 declaration 0x2d68170
    GameCore::WorldBuilder::Mod::WorldBuilderSettings & EditWorldBuilderSettings();
    // XP2 declaration 0x2d465a0
    const GameCore::WorldBuilder::Mod::LocalizationStringTable & GetLocalizationStrings() const;
    // XP2 declaration 0x2d68180
    GameCore::WorldBuilder::Mod::LocalizationStringTable & EditLocalizationStrings();
    // XP2 declaration 0x2d68190
    static GameCore::WorldBuilder::Mod::Manager & GetInstance();
private:
    Manager(const GameCore::WorldBuilder::Mod::Manager &);
    GameCore::WorldBuilder::Mod::Manager & operator=(const GameCore::WorldBuilder::Mod::Manager &);
};

} // namespace GameCore::WorldBuilder::Mod
