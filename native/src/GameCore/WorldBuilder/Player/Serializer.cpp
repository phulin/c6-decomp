#include "Database/IDatabaseQuery1.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "String/Tokenizer.hpp"

#include <cstring>

namespace Platform {
int _stricmp(const char*, const char*);
long strtol(const char*, char**, int);
}

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d701f0
static GameCore::SlotStatus GetSlotType(const char* text) {
    if (!Platform::_stricmp(text, "Open")) return GameCore::SlotStatus(0);
    if (!Platform::_stricmp(text, "AI")) return GameCore::SlotStatus(1);
    if (!Platform::_stricmp(text, "Closed")) return GameCore::SlotStatus(2);
    if (!Platform::_stricmp(text, "Human")) return GameCore::SlotStatus(3);
    if (Platform::_stricmp(text, "Taken")) return GameCore::SlotStatus(3);
    return GameCore::SlotStatus(!Platform::_stricmp(text, "Observer") ? 4 : 0);
}

// Linux XP2 RVA 0x2d70290
static GameCore::PlotCoord GetPositionFromText(const char* text) {
    GameCore::PlotCoord position;
    if (text && Platform::_stricmp(text, "INVALID")) {
        String::Tokenizer tokenizer;
        tokenizer.SetString(text);
        tokenizer.SetSeparatorCharacters(",");
        auto item = tokenizer.Begin({});
        if (item != tokenizer.End({})) {
            position.x = static_cast<int>(Platform::strtol(*item, nullptr, 10));
            ++item;
            if (item != tokenizer.End({}))
                position.y = static_cast<int>(Platform::strtol(*item, nullptr, 10));
            else
                position.SetInvalid();
        }
    }
    return position;
}

// Linux XP2 RVA 0x2d703d0
static GameCore::PlayerColorTypes GetPlayerColorFromText(const char* text) {
    GameCore::PlotCoord position;
    if (!text || !*text || !Platform::_stricmp(text, "INVALID") ||
        !Platform::_stricmp(text, "RANDOM"))
        return GameCore::PlayerColorTypes(-1);
    if (!Platform::_stricmp(text, "UNDEFINED")) return GameCore::PlayerColorTypes(0);
    return GameCore::PlayerColorTypes(Utilities::MakeHash(text));
}

// Linux XP2 RVA 0x2d70b00
static bool ApplyPlayerAttribute(GameCore::Configuration::Player::Instance& slot,
                                 const char* type, const char* name, const char*) {
    bool bResult = false;
    if (!Platform::_stricmp(type, "Era")) {
        slot.SetStartingEraTypeName(name);
        bResult = true;
    }
    return bResult;
}

// Linux XP2 RVA 0x2d70440
static bool ReadAttributes(GameCore::WorldBuilder::IDatabasePtr db,
                           GameCore::Configuration::Player::Instance& slot) {
    bool bResult = false;
    if (SerializationDatabase::ColumnExists(db, "PlayerAttributes", "Type")) {
        Database::QueryPtr pQuery(db->Query(
            "SELECT Type, Name, Value from PlayerAttributes WHERE ID=?", -1));
        if (pQuery) {
            pQuery->Bind(1, static_cast<int>(slot.GetID()));
            const char* szType;
            const char* szName;
            while (pQuery->Step()) {
                szType = pQuery->GetText(0);
                szName = pQuery->GetText(1);
                ApplyPlayerAttribute(slot, szType, szName, pQuery->GetText(2));
            }
            bResult = true;
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x2d6fed0
bool Serializer::ReadConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    auto& kManager = GameCore::Player::Manager::GetInstance();
    kManager.Initialize();
    for (auto& player : kConfig.EditPlayers()) player.UnInitialize();

    const auto& leaders = Definitions::GetLeaderDefinitions();
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    Database::QueryPtr pQuery(pkDatabase->Query(
        "SELECT ID, CivilizationType, LeaderType, CivilizationLevelType, AgendaType, Status, "
        "Handicap, StartingPosition, Color, Initialized from Players order by ID", -1));
    GameCore::PlayerTypes ePlayer;
    while (pQuery->Step()) {
        const char* civilization = pQuery->GetText(1);
        const char* leader = pQuery->GetText(2);
        const int civIndex = civilizations.FindIndex(civilization);
        const int leaderIndex = leaders.FindIndex(leader);
        const int i = pQuery->GetInt(0);
        ePlayer = static_cast<GameCore::PlayerTypes>(i);
        if (!kManager.IsValidRange(ePlayer)) continue;
        auto& kPlayerConfig = kConfig.EditPlayerConfiguration(i);

        if ((civIndex < 0 && std::strcmp(civilization, "UNDEFINED") &&
             std::strcmp(civilization, "RANDOM")) ||
            (leaderIndex < 0 && std::strcmp(leader, "UNDEFINED") &&
             std::strcmp(civilization, "RANDOM"))) {
            kPlayerConfig.SetSlotStatus(GameCore::SlotStatus(2));
            continue;
        }

        kPlayerConfig.SetCivilizationTypeName(pQuery->GetText(1));
        kPlayerConfig.SetLeaderTypeName(pQuery->GetText(2));
        kPlayerConfig.SetCivilizationLevelTypeName(pQuery->GetText(3));
        kPlayerConfig.SetCivilizationDefaults();
        kPlayerConfig.SetAgendaTypeName(pQuery->GetText(4));
        kPlayerConfig.SetSlotStatus(GetSlotType(pQuery->GetText(5)));
        const char* handicap = pQuery->GetText(6);
        if (handicap)
            kPlayerConfig.SetHandicapTypeID(
                static_cast<GameCore::HandicapTypes>(Utilities::MakeHash(handicap)));
        else
            kPlayerConfig.SetHandicapTypeID(GameCore::HandicapTypes(-1));
        kPlayerConfig.SetStartingPosition(GetPositionFromText(pQuery->GetText(7)));
        kPlayerConfig.SetColor(GetPlayerColorFromText(pQuery->GetText(8)));
        ReadAttributes(pkDatabase, kPlayerConfig);
    }
    return true;
}

// Linux XP2 RVA 0x2d70540
bool Serializer::ReadRequiredConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    bool bResult = false;
    auto& kManager = GameCore::Player::Manager::GetInstance();
    kManager.Initialize();
    {
        Database::QueryPtr pQuery(pkDatabase->Query(
            "SELECT ID, StartingPosition from Players order by ID", -1));
        GameCore::PlayerTypes ePlayer;
        while (pQuery->Step()) {
            const int i = pQuery->GetInt(0);
            ePlayer = static_cast<GameCore::PlayerTypes>(i);
            if (!kManager.IsValidRange(ePlayer)) continue;
            auto& kPlayerConfig = kConfig.EditPlayerConfiguration(i);
            kPlayerConfig.SetStartingPosition(GetPositionFromText(pQuery->GetText(1)));
        }
    }
    bResult = true;
    return bResult;
}

} // namespace GameCore::WorldBuilder::Player
