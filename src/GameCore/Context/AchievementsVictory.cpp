#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "MSVC2012.inl"
#include "Path/FixedBuffer.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"

namespace Path {
void GetFileTitle(const wchar_t*, wchar_t*, std::size_t);
}
namespace Platform {
int strcmp(const char*, const char*);
}

// Achievements for how a game was won.
namespace GameCore::Context {

using StringMap = std::MSVC2012::unordered_map<std::string, std::string, std::MSVC2012::hash<std::string>,
    std::equal_to<std::string>, std::allocator<std::pair<const std::string, std::string>>>;

// Linux XP2 RVA 0x28f85b0
void Achievements::OnTeamVictorious(TeamTypes team, VictoryTypes victory) {
    if (!CanUnlockAchievements()) return;
    for (Player::Instance* const& major : Globals::GetPlayerManager().GetWasEverAliveMajors()) {
        if (major->GetTeam() != team) continue;
        const auto player = major->GetID();
        Check_VictoryDifficultyAchievements(player);
        Check_VictoryLeaderAchievements(player);
        Check_VictoryMapSizeAchievements(player);
        Check_VictoryMapTypeAchievements(player);
        Check_VictoryStartEraAchievements(player);
        Check_VictoryTypeAchievements(player, victory);
        Check_VictoryUniqueAchievements(player, victory);
    }
}

// Linux XP2 RVA 0x28f2310
void Achievements::Check_VictoryDifficultyAchievements(PlayerTypes player) {
    std::string difficulty;
    const auto& configuration = m_Context->GetConfiguration();
    const auto handicap = configuration.GetPlayerConfiguration(static_cast<uint>(player)).GetHandicapTypeID();
    const auto* definition = Definitions::GetDifficultyDefinitions().Find(static_cast<uint>(handicap));
    if (definition) difficulty = definition->GetDifficultyType();

    if (IsRegularGame()) {
        static const std::vector<std::pair<std::string, std::string>> cheevos = {
            {"DIFFICULTY_DEITY", "NEW_ACHIEVEMENT_2_7"},
            {"DIFFICULTY_IMMORTAL", "NEW_ACHIEVEMENT_2_6"},
            {"DIFFICULTY_EMPEROR", "NEW_ACHIEVEMENT_2_5"},
            {"DIFFICULTY_KING", "NEW_ACHIEVEMENT_2_4"},
            {"DIFFICULTY_PRINCE", "NEW_ACHIEVEMENT_2_3"},
            {"DIFFICULTY_WARLORD", "NEW_ACHIEVEMENT_2_2"},
            {"DIFFICULTY_CHIEFTAIN", "NEW_ACHIEVEMENT_2_1"},
            {"DIFFICULTY_SETTLER", "NEW_ACHIEVEMENT_2_0"},
        };
        // A win also counts for every easier difficulty.
        bool reached = false;
        for (const auto& cheevo : cheevos) {
            if (cheevo.first == difficulty) reached = true;
            if (reached) UnlockAchievement(player, cheevo.second.c_str());
        }
    } else if (IsRuleset("RULESET_SCENARIO_VIKINGS")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC1_ACHIEVEMENT_07");
    } else if (IsRuleset("RULESET_SCENARIO_POLAND")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC2_ACHIEVEMENT_06");
    } else if (IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC3_ACHIEVEMENT_07");
    } else if (IsRuleset("RULESET_SCENARIO_ALEXANDER")) {
        UnlockAchievement(player, "DLC4_ACHIEVEMENT_06");
        if (difficulty == "DIFFICULTY_DEITY") {
            auto& alexander = Globals::EditPlayer(player);
            std::unique_ptr<Database::IDatabaseQuery1> ranking(Globals::GetContext()->GetGameplayDatabase()->Query(
                "SELECT Score from HistoricRankings where HistoricLeader=\"LOC_ALEXANDER_ENDGAME_RANKING_LEADER_1_NAME\"", -1));
            if (ranking) {
                ranking->Step();
                const int score = ranking->GetInt(0);
                if (alexander.EditScoring().CalculateScore(true) >= score) UnlockAchievement(player, "DLC4_ACHIEVEMENT_07");
            }
        }
    } else if (IsRuleset("RULESET_SCENARIO_NUBIA")) {
        if (difficulty == "DIFFICULTY_DEITY") {
            static StringMap cheevos = {
                {"LEADER_CLEOPATRA", "DLC5_ACHIEVEMENT_07"},
                {"LEADER_AMANITORE", "DLC5_ACHIEVEMENT_08"},
            };
            std::string leader;
            const auto& playerConfiguration = m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player));
            const auto* leaderDefinition = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(playerConfiguration.GetLeaderTypeID()));
            if (leaderDefinition) leader = leaderDefinition->GetLeaderType();
            const auto cheevo = cheevos.find(leader);
            if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
        }
    } else if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "DLC6_ACHIEVEMENT_04");
    } else if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        if (difficulty == "DIFFICULTY_DEITY") UnlockAchievement(player, "VSV_ACHIEVEMENT_49");
    }
}

// Linux XP2 RVA 0x28f3150
void Achievements::Check_VictoryLeaderAchievements(PlayerTypes player) {
    std::string leader;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player));
    const auto& leaders = Definitions::GetLeaderDefinitions();
    const auto* definition = leaders.Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (definition) leader = definition->GetLeaderType();

    if (IsRegularGame()) {
        static StringMap cheevos = {
            {"LEADER_BARBAROSSA", "NEW_ACHIEVEMENT_2_12"},
            {"LEADER_CATHERINE_DE_MEDICI", "NEW_ACHIEVEMENT_2_13"},
            {"LEADER_CATHERINE_DE_MEDICI_ALT", "NEW_ACHIEVEMENT_2_13"},
            {"LEADER_CLEOPATRA", "NEW_ACHIEVEMENT_2_14"},
            {"LEADER_GANDHI", "NEW_ACHIEVEMENT_2_15"},
            {"LEADER_GILGAMESH", "NEW_ACHIEVEMENT_2_16"},
            {"LEADER_GORGO", "NEW_ACHIEVEMENT_2_17"},
            {"LEADER_HARDRADA", "NEW_ACHIEVEMENT_2_18"},
            {"LEADER_HOJO", "NEW_ACHIEVEMENT_2_19"},
            {"LEADER_MONTEZUMA", "NEW_ACHIEVEMENT_2_20"},
            {"LEADER_MVEMBA", "NEW_ACHIEVEMENT_2_21"},
            {"LEADER_PEDRO", "NEW_ACHIEVEMENT_2_22"},
            {"LEADER_PERICLES", "NEW_ACHIEVEMENT_2_23"},
            {"LEADER_PETER_GREAT", "NEW_ACHIEVEMENT_2_24"},
            {"LEADER_PHILIP_II", "NEW_ACHIEVEMENT_2_25"},
            {"LEADER_QIN", "NEW_ACHIEVEMENT_2_26"},
            {"LEADER_SALADIN", "NEW_ACHIEVEMENT_2_27"},
            {"LEADER_TOMYRIS", "NEW_ACHIEVEMENT_2_28"},
            {"LEADER_TRAJAN", "NEW_ACHIEVEMENT_2_29"},
            {"LEADER_T_ROOSEVELT", "NEW_ACHIEVEMENT_2_30"},
            {"LEADER_T_ROOSEVELT_ROUGHRIDER", "NEW_ACHIEVEMENT_2_30"},
            {"LEADER_VICTORIA", "NEW_ACHIEVEMENT_2_31"},
            {"LEADER_JADWIGA", "DLC2_ACHIEVEMENT_01"},
            {"LEADER_JOHN_CURTIN", "DLC3_ACHIEVEMENT_01"},
            {"LEADER_ALEXANDER", "DLC4_ACHIEVEMENT_01"},
            {"LEADER_CYRUS", "DLC4_ACHIEVEMENT_02"},
            {"LEADER_AMANITORE", "DLC5_ACHIEVEMENT_01"},
            {"LEADER_JAYAVARMAN", "DLC6_ACHIEVEMENT_01"},
            {"LEADER_GITARJA", "DLC6_ACHIEVEMENT_02"},
            {"LEADER_CHANDRAGUPTA", "RAF_ACHIEVEMENT_02"},
            {"LEADER_GENGHIS_KHAN", "RAF_ACHIEVEMENT_04"},
            {"LEADER_LAUTARO", "RAF_ACHIEVEMENT_08"},
            {"LEADER_POUNDMAKER", "RAF_ACHIEVEMENT_09"},
            {"LEADER_ROBERT_THE_BRUCE", "RAF_ACHIEVEMENT_06"},
            {"LEADER_SEONDEOK", "RAF_ACHIEVEMENT_05"},
            {"LEADER_SHAKA", "RAF_ACHIEVEMENT_01"},
            {"LEADER_TAMAR", "RAF_ACHIEVEMENT_07"},
            {"LEADER_WILHELMINA", "RAF_ACHIEVEMENT_03"},
            {"LEADER_MANSA_MUSA", "VSV_ACHIEVEMENT_01"},
            {"LEADER_PACHACUTI", "VSV_ACHIEVEMENT_02"},
            {"LEADER_DIDO", "VSV_ACHIEVEMENT_03"},
            {"LEADER_SULEIMAN", "VSV_ACHIEVEMENT_04"},
            {"LEADER_KRISTINA", "VSV_ACHIEVEMENT_05"},
            {"LEADER_LAURIER", "VSV_ACHIEVEMENT_06"},
            {"LEADER_ELEANOR_ENGLAND", "VSV_ACHIEVEMENT_07"},
            {"LEADER_ELEANOR_FRANCE", "VSV_ACHIEVEMENT_07"},
            {"LEADER_MATTHIAS_CORVINUS", "VSV_ACHIEVEMENT_08"},
            {"LEADER_KUPE", "VSV_ACHIEVEMENT_09"},
            {"LEADER_LADY_SIX_SKY", "STK1_ACHIEVEMENT_01"},
            {"LEADER_SIMON_BOLIVAR", "STK1_ACHIEVEMENT_02"},
            {"LEADER_MENELIK", "STK2_ACHIEVEMENT_01"},
            {"LEADER_BASIL", "STK3_ACHIEVEMENT_01"},
            {"LEADER_AMBIORIX", "STK3_ACHIEVEMENT_02"},
            {"LEADER_HAMMURABI", "STK4_ACHIEVEMENT_01"},
            {"LEADER_LADY_TRIEU", "STK5_ACHIEVEMENT_01"},
            {"LEADER_KUBLAI_KHAN_CHINA", "STK5_ACHIEVEMENT_02"},
            {"LEADER_KUBLAI_KHAN_MONGOLIA", "STK5_ACHIEVEMENT_02"},
            {"LEADER_JOAO_III", "STK6_ACHIEVEMENT_01"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
        if (Game::Capabilities::Manager::Get().HasCapability(0x5fbfd802u)) UnlockAchievement(player, "STK1_ACHIEVEMENT_05");
    } else if (IsRuleset("RULESET_SCENARIO_VIKINGS")) {
        static StringMap cheevos = {
            {"LEADER_CNUT", "DLC1_ACHIEVEMENT_04"},
            {"LEADER_HARDRADA", "DLC1_ACHIEVEMENT_05"},
            {"LEADER_OLOF", "DLC1_ACHIEVEMENT_06"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_POLAND")) {
        static StringMap cheevos = {
            {"LEADER_POTOCKI", "DLC2_ACHIEVEMENT_03"},
            {"LEADER_RADZIWILL", "DLC2_ACHIEVEMENT_04"},
            {"LEADER_OSTROGSKI", "DLC2_ACHIEVEMENT_05"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        static StringMap cheevos = {
            {"LEADER_QUEENSLAND", "DLC3_ACHIEVEMENT_03"},
            {"LEADER_WESTERN_AUSTRALIA", "DLC3_ACHIEVEMENT_06"},
            {"LEADER_SCENARIO_VICTORIA", "DLC3_ACHIEVEMENT_05"},
            {"LEADER_SOUTH_AUSTRALIA", "DLC3_ACHIEVEMENT_04"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_NUBIA")) {
        UnlockAchievement(player, "DLC5_ACHIEVEMENT_06");
    } else if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        UnlockAchievement(player, "DLC6_ACHIEVEMENT_03");
    } else if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        static StringMap cheevos = {
            {"LEADER_BLACKDEATH_SCENARIO_ENGLAND", "VSV_ACHIEVEMENT_36"},
            {"LEADER_BLACKDEATH_SCENARIO_FRANCE", "VSV_ACHIEVEMENT_37"},
            {"LEADER_BLACKDEATH_SCENARIO_CASTILE", "VSV_ACHIEVEMENT_38"},
            {"LEADER_BLACKDEATH_SCENARIO_HOLY_ROMAN_EMPIRE", "VSV_ACHIEVEMENT_39"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    } else if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        static StringMap cheevos = {
            {"LEADER_WARMACHINE_SCENARIO_FRANCE", "VSV_ACHIEVEMENT_43"},
            {"LEADER_WARMACHINE_SCENARIO_GERMANY", "VSV_ACHIEVEMENT_44"},
        };
        const auto cheevo = cheevos.find(leader);
        if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
    }
}

// Linux XP2 RVA 0x28f6320
void Achievements::Check_VictoryMapSizeAchievements(PlayerTypes player) {
    if (!IsRegularGame()) return;
    const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
    const auto* definition = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
    if (!definition) return;
    const char* sizeType = definition->GetMapSizeType();
    static StringMap cheevos = {
        {"MAPSIZE_DUEL", "NEW_ACHIEVEMENT_3_25"},
        {"MAPSIZE_TINY", "NEW_ACHIEVEMENT_3_26"},
        {"MAPSIZE_SMALL", "NEW_ACHIEVEMENT_3_27"},
        {"MAPSIZE_STANDARD", "NEW_ACHIEVEMENT_3_28"},
        {"MAPSIZE_LARGE", "NEW_ACHIEVEMENT_3_29"},
        {"MAPSIZE_HUGE", "NEW_ACHIEVEMENT_3_30"},
    };
    const auto cheevo = cheevos.find(sizeType);
    if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
}

// Linux XP2 RVA 0x28f6830
void Achievements::Check_VictoryMapTypeAchievements(PlayerTypes player) {
    if (!IsRegularGame()) return;
    const auto& configuration = m_Context->GetConfiguration();
    Path::FixedBuffer script;
    configuration.GetMapConfiguration().GetScript(script.GetBufferWriter(), script.GetBufferSize());
    if (script.GetLength() == 0) return;
    Path::FixedBuffer title;
    Path::GetFileTitle(script.c_str(), title.GetBufferWriter(), title.GetBufferSize());
    const std::vector<std::tuple<Path::FixedBuffer, std::string>> cheevos = {
        {L"Continents", "NEW_ACHIEVEMENT_3_31"},
        {L"InlandSea", "NEW_ACHIEVEMENT_4_0"},
        {L"Island_Plates", "NEW_ACHIEVEMENT_4_1"},
        {L"Shuffle", "NEW_ACHIEVEMENT_4_2"},
        {L"Pangaea", "NEW_ACHIEVEMENT_4_3"},
        {L"Fractal", "NEW_ACHIEVEMENT_4_4"},
        {L"Archipelago", "RAF_ACHIEVEMENT_10"},
        {L"Archipelago_XP2", "RAF_ACHIEVEMENT_10"},
    };
    for (auto cheevo : cheevos) {
        if (std::get<0>(cheevo) == title) UnlockAchievement(player, std::get<1>(cheevo).c_str());
    }
}

// Linux XP2 RVA 0x28f6eb0
void Achievements::Check_VictoryStartEraAchievements(PlayerTypes player) {
    if (!IsRegularGame()) return;
    const auto start = m_Context->GetConfiguration().GetStartEra();
    const auto* definition = Definitions::GetEraDefinitions().Find(static_cast<uint>(start));
    if (!definition) return;
    const std::string era(definition->GetEraType());
    static StringMap cheevos = {
        {"ERA_ANCIENT", "NEW_ACHIEVEMENT_4_28"},
        {"ERA_CLASSICAL", "NEW_ACHIEVEMENT_4_29"},
        {"ERA_MEDIEVAL", "NEW_ACHIEVEMENT_4_30"},
        {"ERA_RENAISSANCE", "NEW_ACHIEVEMENT_4_31"},
        {"ERA_INDUSTRIAL", "NEW_ACHIEVEMENT_5_0"},
        {"ERA_MODERN", "NEW_ACHIEVEMENT_5_1"},
        {"ERA_ATOMIC", "NEW_ACHIEVEMENT_5_2"},
        {"ERA_INFORMATION", "NEW_ACHIEVEMENT_5_3"},
    };
    const auto cheevo = cheevos.find(era);
    if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
}

// Linux XP2 RVA 0x28f74d0
void Achievements::Check_VictoryTypeAchievements(PlayerTypes player, VictoryTypes victory) {
    if (!IsRegularGame()) return;
    const auto* definition = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
    if (!definition) return;
    const std::string type(definition->GetVictoryType());
    static StringMap cheevos = {
        {"VICTORY_TECHNOLOGY", "NEW_ACHIEVEMENT_2_8"},
        {"VICTORY_RELIGIOUS", "NEW_ACHIEVEMENT_2_9"},
        {"VICTORY_CULTURE", "NEW_ACHIEVEMENT_2_10"},
        {"VICTORY_CONQUEST", "NEW_ACHIEVEMENT_2_11"},
        {"VICTORY_DIPLOMATIC", "VSV_ACHIEVEMENT_10"},
    };
    const auto cheevo = cheevos.find(type);
    if (cheevo != cheevos.end()) UnlockAchievement(player, cheevo->second.c_str());
}

// Linux XP2 RVA 0x28f7930
void Achievements::Check_VictoryUniqueAchievements(PlayerTypes player, VictoryTypes victory) {
    if (Globals::GetConfiguration()->IsNetworkMultiplayer() && IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        for (const PlayerTypes& major : Globals::GetPlayerManager().GetWasEverAliveMajorIDs()) {
            UnlockAchievement(major, "DLC3_ACHIEVEMENT_08");
        }
    } else if (IsRegularGame()) {
        const auto* culture = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
        if (culture && Platform::strcmp(culture->GetVictoryType(), "VICTORY_CULTURE") == 0) {
            const auto& configuration = m_Context->GetConfiguration();
            const auto& winner = configuration.GetPlayerConfiguration(static_cast<uint>(player));
            const auto leader = winner.GetLeaderTypeID();
            const auto team = winner.GetTeam();
            for (const PlayerTypes& major : Globals::GetPlayerManager().GetWasEverAliveMajorIDs()) {
                if (major == player) continue;
                const auto& other = configuration.GetPlayerConfiguration(static_cast<uint>(major));
                if (other.GetTeam() != team && other.GetLeaderTypeID() == leader) {
                    UnlockAchievement(player, "NEW_ACHIEVEMENT_4_26");
                    break;
                }
            }
            const auto& leaders = Definitions::GetLeaderDefinitions();
            const auto* leaderDefinition = leaders.Find(static_cast<uint>(winner.GetLeaderTypeID()));
            if (leaderDefinition && Platform::strcmp(leaderDefinition->GetLeaderType(), "LEADER_GENGHIS_KHAN") == 0) {
                UnlockAchievement(player, "RAF_ACHIEVEMENT_12");
            }
        }

        const auto* conquest = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
        if (conquest && Platform::strcmp(conquest->GetVictoryType(), "VICTORY_CONQUEST") == 0) {
            const auto& configuration = m_Context->GetConfiguration();
            const auto size = configuration.GetMapConfiguration().GetMapSize();
            const auto* map = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (map && Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_HUGE") == 0) {
                Path::FixedBuffer script;
                configuration.GetMapConfiguration().GetScript(script.GetBufferWriter(), script.GetBufferSize());
                if (script.GetLength() != 0) {
                    Path::FixedBuffer title;
                    Path::GetFileTitle(script.c_str(), title.GetBufferWriter(), title.GetBufferSize());
                    if (title == L"Island_Plates") UnlockAchievement(player, "NEW_ACHIEVEMENT_4_27");
                }
            }
        }

        const auto& winner = Globals::GetPlayer(player);
        const auto* religious = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
        if (religious && Platform::strcmp(religious->GetVictoryType(), "VICTORY_RELIGIOUS") == 0) {
            for (Player::Instance* const& minor : Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
                if (minor->GetInfluence().GetSuzerain() != winner.GetID()) continue;
                const auto type = Globals::GetPlayer(minor->GetID()).GetCivilizationType();
                const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(type));
                if (!civilization
                    || Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ZANZIBAR") != 0) continue;
                if (!winner.GetReligion().HasCreatedReligion()) continue;
                const auto created = winner.GetReligion().GetReligionTypeCreated();
                const auto* religion = Definitions::GetReligionDefinitions().Find(static_cast<uint>(created));
                if (religion && Platform::strcmp(religion->GetReligionType(), "RELIGION_ZOROASTRIANISM") == 0) {
                    UnlockAchievement(winner.GetID(), "NEW_ACHIEVEMENT_4_25");
                }
            }
        }

        if (m_bDarwin && m_bNewton) {
            const auto* science = Definitions::GetVictoryDefinitions().Find(static_cast<uint>(victory));
            if (science && Platform::strcmp(science->GetVictoryType(), "VICTORY_TECHNOLOGY") == 0) {
                const auto& scientist = Globals::GetPlayer(player);
                for (auto city = scientist.GetCities().Begin(); city != scientist.GetCities().End(); ++city) {
                    const auto type = Globals::GetPlayer(city->GetOriginalOwner()).GetCivilizationType();
                    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(type));
                    if (civilization
                        && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0
                        && city->GetOriginalOwner() != city->GetOwner()) {
                        UnlockAchievement(scientist.GetID(), "NEW_ACHIEVEMENT_4_24");
                        break;
                    }
                }
            }
        }

        Globals::GetGame();
        if (Game::Eras::Get().HasDarkAge(player)) UnlockAchievement(player, "RAF_ACHIEVEMENT_33");

        if (Game::Economic::Manager::Get().IsAllowedToUse(player)) {
            const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
            const auto* map = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (map
                && (Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_STANDARD") == 0
                    || Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_LARGE") == 0
                    || Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_HUGE") == 0)
                && Game::Economic::Manager::Get().GetNumIndustries(player, false) >= 5
                && Game::Economic::Manager::Get().GetNumCorporations(player, false) <= 0) {
                UnlockAchievement(player, "STK5_ACHIEVEMENT_04");
            }
        }
    } else if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        if (Globals::GetGame()->GetCurrentGameTurn() > 80) UnlockAchievement(player, "VSV_ACHIEVEMENT_40");
        if (m_aiCitiesConquered[static_cast<int>(player)] > 4) UnlockAchievement(player, "VSV_ACHIEVEMENT_41");
    } else if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player));
        const auto& leaders = Definitions::GetLeaderDefinitions();
        const auto* leader = leaders.Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_WARMACHINE_SCENARIO_GERMANY") == 0
            && Globals::GetGame()->GetCurrentGameTurn() < 26) {
            UnlockAchievement(player, "VSV_ACHIEVEMENT_46");
        }
        if (m_aiUnitsTrained[static_cast<int>(player)] == 0) UnlockAchievement(player, "VSV_ACHIEVEMENT_45");
    }
}

} // namespace GameCore::Context
