#include <cstdlib>
#include <cstring>
#include <strings.h>
#include "Database/Interfaces.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameCore/WorldBuilder/SerializationDatabase.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d701f0
static SlotStatus GetSlotType(const char* text) {
    if (!strcasecmp(text, "Open")) return SlotStatus(0);
    if (!strcasecmp(text, "AI")) return SlotStatus(1);
    if (!strcasecmp(text, "Closed")) return SlotStatus(2);
    if (!strcasecmp(text, "Human")) return SlotStatus(3);
    // XP2 only reaches its Observer comparison after matching Taken.
    if (strcasecmp(text, "Taken")) return SlotStatus(3);
    return SlotStatus(!strcasecmp(text, "Observer") ? 4 : 0);
}

// Linux XP2 RVA 0x2d703d0
static PlayerColorTypes GetPlayerColorFromText(const char* text) {
    if (!text || !*text || !strcasecmp(text, "INVALID") || !strcasecmp(text, "RANDOM"))
        return PlayerColorTypes(-1);
    if (!strcasecmp(text, "UNDEFINED")) return PlayerColorTypes(0);
    return PlayerColorTypes(Utilities::MakeHash(text));
}

// Linux XP2 RVA 0x2d70290
static PlotCoord GetPositionFromText(const char* text) {
    auto position = PlotCoord::Default();
    if (!text || !strcasecmp(text, "INVALID")) return position;
    const char* first = text + std::strspn(text, ",");
    if (!*first) return position;
    position.x = static_cast<int>(std::strtol(first, nullptr, 10));
    const char* second = first + std::strcspn(first, ",");
    second += std::strspn(second, ",");
    if (*second) position.y = static_cast<int>(std::strtol(second, nullptr, 10));
    else position.SetInvalid();
    return position;
}

// XP2 pending 0x2d6fcd0
bool Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d6fcd0: push   rbp
    0x2d6fcd1: push   rbx
    0x2d6fcd2: push   rax
    0x2d6fcd3: mov    rbx,rdi
    0x2d6fcd6: xor    ebp,ebp
    0x2d6fcd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d6fce0: mov    rdi,rbx
    0x2d6fce3: mov    esi,ebp
    0x2d6fce5: call   1f02ea0 <GameCore::WorldBuilder::Player::WritePlayer(Database::IDatabaseConnection1*, GameCore::PlayerTypes)@plt>
    0x2d6fcea: add    ebp,0x1
    0x2d6fced: cmp    ebp,0x40
    0x2d6fcf0: jne    2d6fce0
    0x2d6fcf2: mov    al,0x1
    0x2d6fcf4: add    rsp,0x8
    0x2d6fcf8: pop    rbx
    0x2d6fcf9: pop    rbp
    0x2d6fcfa: ret
    */
    xp2::unimplemented(0x2d6fcd0);
}

// XP2 pending 0x2d6fd00
bool Serializer::ReadGameStateAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d6fd00: push   rbp
    0x2d6fd01: push   r14
    0x2d6fd03: push   rbx
    0x2d6fd04: mov    r14,rdi
    0x2d6fd07: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6fd0c: mov    rbx,rax
    0x2d6fd0f: xor    ebp,ebp
    0x2d6fd11: xor    esi,esi
    0x2d6fd13: mov    rdi,rbx
    0x2d6fd16: jmp    2d6fd28
    0x2d6fd18: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d6fd20: add    ebp,0x1
    0x2d6fd23: mov    rdi,rbx
    0x2d6fd26: mov    esi,ebp
    0x2d6fd28: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6fd2d: test   al,al
    0x2d6fd2f: je     2d6fd56
    0x2d6fd31: mov    rdi,rbx
    0x2d6fd34: mov    esi,ebp
    0x2d6fd36: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6fd3b: test   al,al
    0x2d6fd3d: je     2d6fd20
    0x2d6fd3f: mov    rdi,rbx
    0x2d6fd42: mov    esi,ebp
    0x2d6fd44: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d6fd49: mov    rdi,r14
    0x2d6fd4c: mov    rsi,rax
    0x2d6fd4f: call   2d6fd60 <GameCore::WorldBuilder::Player::ReadAttributes(Database::IDatabaseConnection1*, GameCore::Player::Instance&)>
    0x2d6fd54: jmp    2d6fd20
    0x2d6fd56: mov    al,0x1
    0x2d6fd58: pop    rbx
    0x2d6fd59: pop    r14
    0x2d6fd5b: pop    rbp
    0x2d6fd5c: ret
    */
    xp2::unimplemented(0x2d6fd00);
}

// XP2 pending 0x2d6fe60
bool Serializer::Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d6fe60: push   r14
    0x2d6fe62: push   rbx
    0x2d6fe63: push   rax
    0x2d6fe64: mov    r14,rdi
    0x2d6fe67: call   1f4b360 <GameCore::Context::Globals::EditConfiguration()@plt>
    0x2d6fe6c: mov    rdi,r14
    0x2d6fe6f: mov    rsi,rax
    0x2d6fe72: call   1e27820 <GameCore::WorldBuilder::Player::Serializer::ReadConfiguration(Database::IDatabaseConnection1*, GameCore::Configuration::Game::Instance&)@plt>
    0x2d6fe77: mov    rdi,rsp
    0x2d6fe7a: mov    esi,0xf3dc11e8
    0x2d6fe7f: mov    edx,0xcac2606
    0x2d6fe84: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6fe89: call   1f4b360 <GameCore::Context::Globals::EditConfiguration()@plt>
    0x2d6fe8e: mov    rdi,rax
    0x2d6fe91: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6fe96: mov    rdi,QWORD PTR [rsp]
    0x2d6fe9a: mov    rsi,rax
    0x2d6fe9d: call   1fb3ff0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, Data::TypedVariantMap&)@plt>
    0x2d6fea2: call   1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>
    0x2d6fea7: mov    rbx,rax
    0x2d6feaa: call   1f4b360 <GameCore::Context::Globals::EditConfiguration()@plt>
    0x2d6feaf: mov    rdi,rbx
    0x2d6feb2: mov    rsi,rax
    0x2d6feb5: call   1fb78d0 <GameCore::Game::Initializer::InitializePlayers(GameCore::Game::Instance*, GameCore::Configuration::Game::Instance&)@plt>
    0x2d6feba: mov    rdi,r14
    0x2d6febd: call   1f4e930 <GameCore::WorldBuilder::Player::Serializer::ReadGameStateAttributes(Database::IDatabaseConnection1*)@plt>
    0x2d6fec2: mov    al,0x1
    0x2d6fec4: add    rsp,0x8
    0x2d6fec8: pop    rbx
    0x2d6fec9: pop    r14
    0x2d6fecb: ret
    */
    xp2::unimplemented(0x2d6fe60);
}

// These local helpers have bool results in DWARF. Both callers discard them,
// and XP2 emits only the side effects.
// Linux XP2 RVA 0x2d70b00
static bool ApplyPlayerAttribute(GameCore::Configuration::Player::Instance& slot, const char* type,
                                 const char* name, const char*) {
    if (!type || strcasecmp(type, "Era")) return false;
    slot.SetStartingEraTypeName(name);
    return true;
}

// Linux XP2 RVA 0x2d70440
static bool ReadAttributes(IDatabasePtr db, GameCore::Configuration::Player::Instance& slot) {
    if (!SerializationDatabase::ColumnExists(db, "PlayerAttributes", "Type")) return false;
    std::unique_ptr<Database::IDatabaseQuery1> rows(db->Query(
        "SELECT Type, Name, Value from PlayerAttributes WHERE ID=?", -1));
    if (!rows) return false;
    rows->Bind(1, slot.GetID());
    while (rows->Step()) {
        const char* type = rows->GetText(0);
        const char* name = rows->GetText(1);
        ApplyPlayerAttribute(slot, type, name, rows->GetText(2));
    }
    return true;
}

// Linux XP2 RVA 0x2d6fed0
bool Serializer::ReadConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig) {
    auto& game = Context::Globals::GetContext()->GetStream().game;
    game.InitializePlayerManager();
    for (auto& player : kConfig.EditPlayers()) player.UnInitialize();
    const auto& leaders = Definitions::GetLeaderDefinitions();
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    std::unique_ptr<Database::IDatabaseQuery1> rows(pkDatabase->Query(
        "SELECT ID, CivilizationType, LeaderType, CivilizationLevelType, AgendaType, Status, "
        "Handicap, StartingPosition, Color, Initialized from Players order by ID", -1));
    if (!rows) return false;
    while (rows->Step()) {
        const char* civilization = rows->GetText(1);
        const char* leader = rows->GetText(2);
        const int civIndex = civilizations.FindIndex(civilization);
        const int leaderIndex = leaders.FindIndex(leader);
        const unsigned int id = rows->GetInt(0);
        if (id >= game.player_to_index.size()) continue;
        auto& slot = kConfig.EditPlayerConfiguration(id);
        // Both fallback branches compare RANDOM against column 1.
        const bool random = !std::strcmp(civilization, "RANDOM");
        if ((!random && civIndex < 0 && std::strcmp(civilization, "UNDEFINED")) ||
            (!random && leaderIndex < 0 && std::strcmp(leader, "UNDEFINED"))) {
            slot.SetSlotStatus(2, &kConfig);
            continue;
        }
        slot.SetCivilizationTypeName(rows->GetText(1));
        slot.SetLeaderTypeName(rows->GetText(2));
        slot.SetCivilizationLevelTypeName(rows->GetText(3));
        slot.SetCivilizationDefaults();
        slot.SetAgendaTypeName(rows->GetText(4));
        slot.SetSlotStatus(static_cast<int>(GetSlotType(rows->GetText(5))), &kConfig);
        const char* handicap = rows->GetText(6);
        slot.SetHandicapTypeID(handicap ? Utilities::MakeHash(handicap) : Simulation::Initialization::none, kConfig);
        slot.SetStartingPosition(GetPositionFromText(rows->GetText(7)));
        slot.SetColor(static_cast<unsigned int>(GetPlayerColorFromText(rows->GetText(8))));
        ReadAttributes(pkDatabase, slot);
    }
    return true;
}

// Linux XP2 RVA 0x2d70540
bool Serializer::ReadRequiredConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig) {
    auto& game = Context::Globals::GetContext()->GetStream().game;
    game.InitializePlayerManager();
    std::unique_ptr<Database::IDatabaseQuery1> rows(pkDatabase->Query(
        "SELECT ID, StartingPosition from Players order by ID", -1));
    if (!rows) return false;
    while (rows->Step()) {
        const unsigned int id = rows->GetInt(0);
        if (id >= game.player_to_index.size()) continue;
        auto& slot = kConfig.EditPlayerConfiguration(id);
        slot.SetStartingPosition(GetPositionFromText(rows->GetText(1)));
    }
    return true;
}

// XP2 pending 0x2d70620
bool Serializer::GetRemappingList(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Player::Remapping::RemapList & kList) {
    /* XP2 assembly
    0x2d70620: push   rbp
    0x2d70621: push   r15
    0x2d70623: push   r14
    0x2d70625: push   r13
    0x2d70627: push   r12
    0x2d70629: push   rbx
    0x2d7062a: sub    rsp,0x38
    0x2d7062e: mov    QWORD PTR [rsp+0x8],rsi
    0x2d70633: mov    rbx,rdi
    0x2d70636: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2d7063b: mov    QWORD PTR [rsp+0x10],rax
    0x2d70640: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2d70645: mov    r12,rax
    0x2d70648: mov    rax,QWORD PTR [rbx]
    0x2d7064b: lea    rsi,[rip+0x21c543]        # 2f8cb95 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Player::CommandSetStartPos>+0x215>
    0x2d70652: mov    edx,0xffffffff
    0x2d70657: mov    rdi,rbx
    0x2d7065a: call   QWORD PTR [rax+0x18]
    0x2d7065d: mov    rbx,rax
    0x2d70660: jmp    2d70678
    0x2d70662: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d70670: mov    rdi,r15
    0x2d70673: call   1e2f190 <GameCore::WorldBuilder::Player::Remapping::Entry::~Entry()@plt>
    0x2d70678: mov    rax,QWORD PTR [rbx]
    0x2d7067b: mov    rdi,rbx
    0x2d7067e: call   QWORD PTR [rax+0x20]
    0x2d70681: test   al,al
    0x2d70683: je     2d70873
    0x2d70689: mov    rax,QWORD PTR [rbx]
    0x2d7068c: mov    esi,0x1
    0x2d70691: mov    rdi,rbx
    0x2d70694: call   QWORD PTR [rax+0xe8]
    0x2d7069a: mov    rbp,rax
    0x2d7069d: mov    rax,QWORD PTR [rbx]
    0x2d706a0: mov    esi,0x2
    0x2d706a5: mov    rdi,rbx
    0x2d706a8: call   QWORD PTR [rax+0xe8]
    0x2d706ae: mov    r14,rax
    0x2d706b1: mov    rdi,r12
    0x2d706b4: mov    rsi,rbp
    0x2d706b7: call   1f11f70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::FindIndex(char const*) const@plt>
    0x2d706bc: mov    r15d,eax
    0x2d706bf: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d706c4: mov    rsi,r14
    0x2d706c7: call   1efe660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::FindIndex(char const*) const@plt>
    0x2d706cc: mov    r13d,eax
    0x2d706cf: test   r15d,r15d
    0x2d706d2: js     2d70800
    0x2d706d8: test   r13d,r13d
    0x2d706db: js     2d70840
    0x2d706e1: lea    r15,[rsp+0x18]
    0x2d706e6: mov    rdi,r15
    0x2d706e9: call   1e531b0 <GameCore::WorldBuilder::Player::Remapping::Entry::Entry()@plt>
    0x2d706ee: mov    rax,QWORD PTR [rbx]
    0x2d706f1: xor    esi,esi
    0x2d706f3: mov    rdi,rbx
    0x2d706f6: call   QWORD PTR [rax+0xf8]
    0x2d706fc: lea    rbp,[rsp+0x20]
    0x2d70701: lea    r14,[rsp+0x28]
    0x2d70706: mov    DWORD PTR [rsp+0x1c],eax
    0x2d7070a: mov    rax,QWORD PTR [rbx]
    0x2d7070d: mov    esi,0x1
    0x2d70712: mov    rdi,rbx
    0x2d70715: call   QWORD PTR [rax+0xe8]
    0x2d7071b: mov    rdi,rbp
    0x2d7071e: mov    rsi,rax
    0x2d70721: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d70726: mov    rax,QWORD PTR [rbx]
    0x2d70729: mov    esi,0x2
    0x2d7072e: mov    rdi,rbx
    0x2d70731: call   QWORD PTR [rax+0xe8]
    0x2d70737: mov    rdi,r14
    0x2d7073a: mov    rsi,rax
    0x2d7073d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d70742: mov    rax,QWORD PTR [rbx]
    0x2d70745: mov    esi,0x3
    0x2d7074a: mov    rdi,rbx
    0x2d7074d: call   QWORD PTR [rax+0xe8]
    0x2d70753: lea    rdi,[rsp+0x30]
    0x2d70758: mov    rsi,rax
    0x2d7075b: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d70760: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x2d70768: mov    rdi,rbp
    0x2d7076b: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2d70770: test   rax,rax
    0x2d70773: je     2d707a0
    0x2d70775: mov    rdi,rbp
    0x2d70778: lea    rsi,[rip+0x1ccd3c]        # 2f3d4bb <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x23fb>
    0x2d7077f: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x2d70784: test   eax,eax
    0x2d70786: je     2d707a0
    0x2d70788: mov    rdi,rbp
    0x2d7078b: lea    rsi,[rip+0x1b55e8]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x2d70792: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x2d70797: test   eax,eax
    0x2d70799: jne    2d707df
    0x2d7079b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d707a0: mov    rdi,r14
    0x2d707a3: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2d707a8: test   rax,rax
    0x2d707ab: je     2d70670
    0x2d707b1: mov    rdi,r14
    0x2d707b4: lea    rsi,[rip+0x1ccd00]        # 2f3d4bb <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x23fb>
    0x2d707bb: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x2d707c0: test   eax,eax
    0x2d707c2: je     2d70670
    0x2d707c8: mov    rdi,r14
    0x2d707cb: lea    rsi,[rip+0x1b55a8]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x2d707d2: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x2d707d7: test   eax,eax
    0x2d707d9: je     2d70670
    0x2d707df: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d707e4: mov    rsi,r15
    0x2d707e7: call   1f41260 <std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::push_back(GameCore::WorldBuilder::Player::Remapping::Entry const&)@plt>
    0x2d707ec: jmp    2d70670
    0x2d707f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d70800: mov    rdi,rbp
    0x2d70803: lea    rsi,[rip+0x1b5570]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x2d7080a: call   1fb52f0 <strcmp@plt>
    0x2d7080f: test   eax,eax
    0x2d70811: je     2d706d8
    0x2d70817: mov    rdi,rbp
    0x2d7081a: lea    rsi,[rip+0x1ccc9a]        # 2f3d4bb <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x23fb>
    0x2d70821: call   1fb52f0 <strcmp@plt>
    0x2d70826: test   eax,eax
    0x2d70828: jne    2d70678
    0x2d7082e: jmp    2d706d8
    0x2d70833: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d70840: mov    rdi,r14
    0x2d70843: lea    rsi,[rip+0x1b5530]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x2d7084a: call   1fb52f0 <strcmp@plt>
    0x2d7084f: test   eax,eax
    0x2d70851: je     2d706e1
    0x2d70857: mov    rdi,rbp
    0x2d7085a: lea    rsi,[rip+0x1ccc5a]        # 2f3d4bb <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x23fb>
    0x2d70861: call   1fb52f0 <strcmp@plt>
    0x2d70866: test   eax,eax
    0x2d70868: jne    2d70678
    0x2d7086e: jmp    2d706e1
    0x2d70873: mov    rdi,rbx
    0x2d70876: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d7087b: mov    al,0x1
    0x2d7087d: add    rsp,0x38
    0x2d70881: pop    rbx
    0x2d70882: pop    r12
    0x2d70884: pop    r13
    0x2d70886: pop    r14
    0x2d70888: pop    r15
    0x2d7088a: pop    rbp
    0x2d7088b: ret
    0x2d7088c: jmp    2d70896
    0x2d7088e: jmp    2d70896
    0x2d70890: jmp    2d70896
    0x2d70892: jmp    2d70896
    0x2d70894: jmp    2d70896
    0x2d70896: mov    rbp,rax
    0x2d70899: jmp    2d708a8
    0x2d7089b: mov    rbp,rax
    0x2d7089e: lea    rdi,[rsp+0x18]
    0x2d708a3: call   1e2f190 <GameCore::WorldBuilder::Player::Remapping::Entry::~Entry()@plt>
    0x2d708a8: mov    rdi,rbx
    0x2d708ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d708b0: mov    rdi,rbp
    0x2d708b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d70620);
}

// XP2 pending 0x2d708c0
int Serializer::PlayerIDToSerializedID(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d708c0: mov    eax,edi
    0x2d708c2: ret
    */
    xp2::unimplemented(0x2d708c0);
}

// XP2 pending 0x2d708d0
GameCore::PlayerTypes Serializer::SerializedIDToPlayerID(int id) {
    /* XP2 assembly
    0x2d708d0: push   rbx
    0x2d708d1: mov    ebx,edi
    0x2d708d3: call   1e5c330 <GameCore::WorldBuilder::Player::Remapping::Manager::FindSource(unsigned int)@plt>
    0x2d708d8: test   rax,rax
    0x2d708db: je     2d708df
    0x2d708dd: mov    ebx,DWORD PTR [rax]
    0x2d708df: mov    eax,ebx
    0x2d708e1: pop    rbx
    0x2d708e2: ret
    */
    xp2::unimplemented(0x2d708d0);
}

} // namespace GameCore::WorldBuilder::Player
