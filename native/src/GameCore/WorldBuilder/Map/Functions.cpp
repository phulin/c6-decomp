#include "Database/IDatabaseQuery1.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"

namespace Platform {
int _stricmp(const char*, const char*);
}

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d636d0
static void ApplyMapAttribute(GameCore::Configuration::Game::Instance& kConfig,
                              const char* pszName, const char*) {
    (void)kConfig.EditMapConfiguration();
    if (Platform::_stricmp(pszName, "MapScript"))
        (void)Platform::_stricmp(pszName, "Ruleset");
}

// Linux XP2 RVA 0x2d635a0
bool ReadMapConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase,
                          GameCore::Configuration::Game::Instance& kConfig) {
    GameCore::Configuration::Map::Instance& kMapConfig = kConfig.EditMapConfiguration();
    bool bSuccess = false;
    {
        if (Database::QueryPtr pQuery{pkDatabase->Query(
                "SELECT MapSizeType from Map Where ID = ? LIMIT 1", -1)}) {
            pQuery->BindText(1, "Default", -1);
            if (pQuery->Step()) {
                int i = 0;
                kMapConfig.SetMapSize(static_cast<GameCore::MapSizeTypes>(
                    GameCore::Utilities::MakeHash(pQuery->GetText(i++))));
                bSuccess = true;
            }
        }
    }
    Database::QueryPtr pQuery(pkDatabase->Query(
        "SELECT Name, Value from MapAttributes", -1));
    while (pQuery && pQuery->Step()) {
        int i = 0;
        const char* name = pQuery->GetText(i++);
        ApplyMapAttribute(kConfig, name, pQuery->GetText(i++));
    }
    return bSuccess;
}

} // namespace GameCore::WorldBuilder::Map
