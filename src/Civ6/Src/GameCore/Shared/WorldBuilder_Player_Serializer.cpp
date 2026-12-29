#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Remapping.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "CivTech/Libs/String/Common/String_Tokenizer.h"

#include <cstring>
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace Platform {
int _stricmp(const char*, const char*);
long strtol(const char*, char**, int);
double strtod(const char*, char**);
}

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d701f0
static GameCore::SlotStatus GetSlotType(const char* text) {
    if (!Platform::_stricmp(text, "Open")) return GameCore::SlotStatus(0);
    if (!Platform::_stricmp(text, "AI")) return GameCore::SlotStatus(1);
    if (!Platform::_stricmp(text, "Closed")) return GameCore::SlotStatus(2);
    if (!Platform::_stricmp(text, "Human")) return GameCore::SlotStatus(3);
    if (!Platform::_stricmp(text, "Taken")) return GameCore::SlotStatus(!Platform::_stricmp(text, "Observer") ? 4 : 0);
    return GameCore::SlotStatus(3);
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
            while (pQuery->Step()) {
                ApplyPlayerAttribute(slot, pQuery->GetText(0), pQuery->GetText(1), pQuery->GetText(2));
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
    while (pQuery->Step()) {
        const char* civilization = pQuery->GetText(1);
        const char* leader = pQuery->GetText(2);
        const int civIndex = civilizations.FindIndex(civilization);
        const int leaderIndex = leaders.FindIndex(leader);
        const int i = pQuery->GetInt(0);
        GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(i);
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
        while (pQuery->Step()) {
            const int i = pQuery->GetInt(0);
            GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(i);
            if (!kManager.IsValidRange(ePlayer)) continue;
            auto& kPlayerConfig = kConfig.EditPlayerConfiguration(i);
            kPlayerConfig.SetStartingPosition(GetPositionFromText(pQuery->GetText(1)));
        }
    }
    bResult = true;
    return bResult;
}

// Linux XP2 RVA 0x2d708f0
static void ApplyPlayerAttribute(GameCore::Player::Instance& player, const char* type, const char* name,
                                 const char* value) {
    if (!Platform::_stricmp(type, "Era")) {
        const EraTypes era = GameCore::Types::GetIndex(static_cast<EraTypes>(Utilities::MakeHash(name)));
        if (era != EraTypes(-1)) player.EditEras().SetStartingEra(era);
    }
    if (!Platform::_stricmp(type, "Tech")) {
        const TechTypes tech = GameCore::Types::GetIndex(static_cast<TechTypes>(Utilities::MakeHash(name)));
        if (tech != TechTypes(-1) && static_cast<int>(Platform::strtol(value, nullptr, 10)) == 100)
            player.EditTechs().SetTech(tech, true);
    }
    if (!Platform::_stricmp(type, "Civic")) {
        const CivicTypes civic = GameCore::Types::GetIndex(static_cast<CivicTypes>(Utilities::MakeHash(name)));
        if (civic != CivicTypes(-1) && static_cast<int>(Platform::strtol(value, nullptr, 10)) == 100)
            player.EditCulture().SetCivic(civic, true);
    }
    if (!Platform::_stricmp(type, "Treasury") && !Platform::_stricmp(name, "Balance")) {
        const float balance = static_cast<float>(Platform::strtod(value, nullptr));
        if (balance > 0.0f) player.EditTreasury().SetGoldBalance(FixedPoint(balance));
    }
    if (!Platform::_stricmp(type, "Religion") && !Platform::_stricmp(name, "Balance")) {
        const float balance = static_cast<float>(Platform::strtod(value, nullptr));
        if (balance > 0.0f) player.EditReligion().SetFaithBalance(FixedPoint(balance));
    }
}

// Linux XP2 RVA 0x2d6fd60
static void ReadAttributes(IDatabasePtr db, GameCore::Player::Instance& player) {
    if (SerializationDatabase::ColumnExists(db, "PlayerAttributes", "Type")) {
        Database::QueryPtr pQuery(db->Query("SELECT Type, Name, Value from PlayerAttributes WHERE ID=?", -1));
        if (pQuery) {
            const Remapping::Entry* remap;
            int id;
            remap = Remapping::Manager::FindTarget(player.GetID());
            id = remap ? remap->uiWorldBuilderPlayerID : static_cast<uint>(player.GetID());
            pQuery->Bind(1, id);
            while (pQuery->Step())
                ApplyPlayerAttribute(player, pQuery->GetText(0), pQuery->GetText(1), pQuery->GetText(2));
        }
    }
}

// Linux XP2 RVA 0x2d6fd00
bool Serializer::ReadGameStateAttributes(IDatabasePtr pkDatabase) {
    auto& players = GameCore::Player::Manager::GetInstance();
    for (PlayerTypes player = PlayerTypes(0); players.IsValidRange(player); player = PlayerTypes(static_cast<int>(player) + 1)) {
        if (players.IsValid(player)) ReadAttributes(pkDatabase, players.GetPlayer(player));
    }
    return true;
}

// Linux XP2 RVA 0x2d70620
bool Serializer::GetRemappingList(IDatabasePtr pkDatabase, Remapping::RemapList& kList) {
    const auto& leaders = Definitions::GetLeaderDefinitions();
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    Database::QueryPtr pQuery(pkDatabase->Query(
        "SELECT ID, CivilizationType, LeaderType, CivilizationLevelType, Status, Initialized from Players order by ID",
        -1));
    while (pQuery->Step()) {
        const char* civilization = pQuery->GetText(1);
        const char* leader = pQuery->GetText(2);
        const int civIndex = civilizations.FindIndex(civilization);
        const int leaderIndex = leaders.FindIndex(leader);
        if ((civIndex < 0 && std::strcmp(civilization, "UNDEFINED") && std::strcmp(civilization, "RANDOM")) ||
            (leaderIndex < 0 && std::strcmp(leader, "UNDEFINED") && std::strcmp(civilization, "RANDOM")))
            continue;
        Remapping::Entry entry;
        entry.uiWorldBuilderPlayerID = pQuery->GetInt(0);
        entry.szCivilizationType = pQuery->GetText(1);
        entry.szLeaderType = pQuery->GetText(2);
        entry.szCivilizationLevelType = pQuery->GetText(3);
        entry.eTargetPlayer = PlayerTypes(-1);
        if ((entry.szCivilizationType.GetLength() != 0 && entry.szCivilizationType.Compare("RANDOM") != 0 &&
             entry.szCivilizationType.Compare("UNDEFINED") != 0) ||
            (entry.szLeaderType.GetLength() != 0 && entry.szLeaderType.Compare("RANDOM") != 0 &&
             entry.szLeaderType.Compare("UNDEFINED") != 0))
            kList.push_back(entry);
    }
    return true;
}

// Linux XP2 RVA 0x2d708d0
PlayerTypes Serializer::SerializedIDToPlayerID(int id) {
    if (const auto* entry = Remapping::Manager::FindSource(id)) return entry->eTargetPlayer;
    return PlayerTypes(id);
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d708c0
int Serializer::PlayerIDToSerializedID(GameCore::PlayerTypes ePlayer) {
    return static_cast<int>(ePlayer);
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6fe60
bool Serializer::Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    ReadConfiguration(pkDatabase, *GameCore::Context::Globals::EditConfiguration());
    GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type(0xf3dc11e8, 0xcac2606), GameCore::Context::Globals::EditConfiguration()->EditRootValues());
    GameCore::Game::Initializer::InitializePlayers(GameCore::Context::Globals::EditGame(), *GameCore::Context::Globals::EditConfiguration());
    ReadGameStateAttributes(pkDatabase);
    return true;
}

// Linux XP2 RVA 0x2d6fcd0
bool Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    int i2 = 0;
    do {
        GameCore::WorldBuilder::Player::WritePlayer(pkDatabase, static_cast<GameCore::PlayerTypes>(i2));
        ++i2;
    } while (i2 != 64);
    return true;
}

} // namespace GameCore::WorldBuilder::Player
