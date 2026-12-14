#include "GameCore/Lua/XP2/IGameDiplomacy.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb120
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameDiplomacy>();
}

// Linux XP2 RVA 0x2ceb190
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IGameDiplomacy::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetGrievanceLogEntries", lGetGrievanceLogEntries);
    GameCore::Lua::detail::setMethod(L, t, "GetGrievanceChangePerTurn", lGetGrievanceChangePerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetGrievanceChangeTooltip", lGetGrievanceChangeTooltip);
}

// XP2 pending 0x2ceb230
int32_t IGameDiplomacy::lGetGrievanceLogEntries(lua_State * L) {
    /* XP2 assembly
    0x2ceb230: push   rbp
    0x2ceb231: push   r15
    0x2ceb233: push   r14
    0x2ceb235: push   r13
    0x2ceb237: push   r12
    0x2ceb239: push   rbx
    0x2ceb23a: sub    rsp,0x168
    0x2ceb241: mov    r15,rdi
    0x2ceb244: mov    esi,0x1
    0x2ceb249: mov    edx,0x1
    0x2ceb24e: call   1eb3c10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb253: mov    rbp,rax
    0x2ceb256: mov    esi,0x2
    0x2ceb25b: mov    rdi,r15
    0x2ceb25e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ceb263: mov    r13d,eax
    0x2ceb266: mov    esi,0x3
    0x2ceb26b: mov    rdi,r15
    0x2ceb26e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ceb273: mov    r14d,eax
    0x2ceb276: mov    rdi,rbp
    0x2ceb279: call   1f25b70 <GameCore::Game::DiplomaticRelations::GetNumGrievanceLogEntries() const@plt>
    0x2ceb27e: lea    rdi,[rsp+0x18]
    0x2ceb283: xor    ebx,ebx
    0x2ceb285: xor    ecx,ecx
    0x2ceb287: mov    QWORD PTR [rsp+0x30],r15
    0x2ceb28c: mov    rsi,r15
    0x2ceb28f: mov    edx,eax
    0x2ceb291: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ceb296: lea    r12,[rsp+0x90]
    0x2ceb29e: mov    DWORD PTR [rsp+0xc],0x0
    0x2ceb2a6: mov    QWORD PTR [rsp+0x28],rbp
    0x2ceb2ab: mov    DWORD PTR [rsp+0x10],r13d
    0x2ceb2b0: jmp    2ceb2cc
    0x2ceb2b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ceb2c0: mov    ebx,DWORD PTR [rsp+0x14]
    0x2ceb2c4: add    ebx,0x1
    0x2ceb2c7: mov    rbp,QWORD PTR [rsp+0x28]
    0x2ceb2cc: mov    rdi,rbp
    0x2ceb2cf: call   1f25b70 <GameCore::Game::DiplomaticRelations::GetNumGrievanceLogEntries() const@plt>
    0x2ceb2d4: cmp    ebx,eax
    0x2ceb2d6: jge    2ceb4bc
    0x2ceb2dc: mov    rdi,rbp
    0x2ceb2df: mov    DWORD PTR [rsp+0x14],ebx
    0x2ceb2e3: mov    esi,ebx
    0x2ceb2e5: call   1e7f740 <GameCore::Game::DiplomaticRelations::GetGrievanceLogEntryByIndex(int) const@plt>
    0x2ceb2ea: mov    r15,rax
    0x2ceb2ed: mov    eax,DWORD PTR [r15]
    0x2ceb2f0: cmp    eax,r13d
    0x2ceb2f3: mov    rsi,QWORD PTR [rsp+0x30]
    0x2ceb2f8: jne    2ceb300
    0x2ceb2fa: cmp    DWORD PTR [r15+0x4],r14d
    0x2ceb2fe: je     2ceb30b
    0x2ceb300: cmp    eax,r14d
    0x2ceb303: jne    2ceb2c0
    0x2ceb305: cmp    DWORD PTR [r15+0x4],r13d
    0x2ceb309: jne    2ceb2c0
    0x2ceb30b: xor    edx,edx
    0x2ceb30d: mov    ecx,0x6
    0x2ceb312: mov    rbx,r12
    0x2ceb315: mov    rdi,rbx
    0x2ceb318: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ceb31d: mov    r13d,r14d
    0x2ceb320: lea    rbp,[rsp+0x80]
    0x2ceb328: mov    rdi,rbp
    0x2ceb32b: mov    rsi,rbx
    0x2ceb32e: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2ceb333: lea    rbx,[rsp+0xd0]
    0x2ceb33b: lea    r14,[rsp+0xb8]
    0x2ceb343: mov    rdi,rbx
    0x2ceb346: lea    rsi,[rsp+0x18]
    0x2ceb34b: mov    edx,DWORD PTR [rsp+0xc]
    0x2ceb34f: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2ceb354: mov    rdi,rbx
    0x2ceb357: mov    rsi,rbp
    0x2ceb35a: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2ceb35f: mov    rdi,rbx
    0x2ceb362: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb367: mov    rdi,rbp
    0x2ceb36a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb36f: mov    ebx,DWORD PTR [r15]
    0x2ceb372: mov    rdi,r14
    0x2ceb375: mov    rsi,r12
    0x2ceb378: lea    rdx,[rip+0x249029]        # 2f343a8 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0xe8>
    0x2ceb37f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceb384: mov    rdi,r14
    0x2ceb387: mov    esi,ebx
    0x2ceb389: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceb38e: mov    rdi,r14
    0x2ceb391: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb396: mov    ebx,DWORD PTR [r15+0x4]
    0x2ceb39a: lea    rdi,[rsp+0x68]
    0x2ceb39f: mov    rsi,r12
    0x2ceb3a2: lea    rdx,[rip+0x24c909]        # 2f37cb2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x112>
    0x2ceb3a9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceb3ae: lea    rbp,[rsp+0x68]
    0x2ceb3b3: mov    rdi,rbp
    0x2ceb3b6: mov    esi,ebx
    0x2ceb3b8: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceb3bd: mov    rdi,rbp
    0x2ceb3c0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb3c5: mov    ebx,DWORD PTR [r15+0xc]
    0x2ceb3c9: lea    rdi,[rsp+0x50]
    0x2ceb3ce: mov    rsi,r12
    0x2ceb3d1: lea    rdx,[rip+0x1ad7de]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2ceb3d8: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceb3dd: lea    rbp,[rsp+0x50]
    0x2ceb3e2: mov    rdi,rbp
    0x2ceb3e5: mov    esi,ebx
    0x2ceb3e7: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceb3ec: mov    rdi,rbp
    0x2ceb3ef: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb3f4: mov    ebx,DWORD PTR [r15+0x8]
    0x2ceb3f8: lea    rdi,[rsp+0x38]
    0x2ceb3fd: mov    rsi,r12
    0x2ceb400: lea    rdx,[rip+0x13f0da]        # 2e2a4e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c1>
    0x2ceb407: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceb40c: lea    rbp,[rsp+0x38]
    0x2ceb411: mov    rdi,rbp
    0x2ceb414: mov    esi,ebx
    0x2ceb416: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceb41b: mov    rdi,rbp
    0x2ceb41e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb423: lea    rdi,[r15+0x10]
    0x2ceb427: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2ceb42c: lea    r14,[rsp+0xe8]
    0x2ceb434: mov    rdi,r14
    0x2ceb437: mov    rsi,rax
    0x2ceb43a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2ceb43f: add    r15,0x18
    0x2ceb443: mov    rdi,r15
    0x2ceb446: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x2ceb44b: lea    rbp,[rsp+0xa0]
    0x2ceb453: test   al,al
    0x2ceb455: jne    2ceb46a
    0x2ceb457: mov    rdi,r15
    0x2ceb45a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2ceb45f: mov    rdi,r14
    0x2ceb462: mov    rsi,rax
    0x2ceb465: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2ceb46a: mov    rdi,r14
    0x2ceb46d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ceb472: mov    rbx,rax
    0x2ceb475: mov    rdi,rbp
    0x2ceb478: mov    rsi,r12
    0x2ceb47b: lea    rdx,[rip+0x223642]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x2ceb482: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceb487: mov    rdi,rbp
    0x2ceb48a: mov    rsi,rbx
    0x2ceb48d: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2ceb492: add    DWORD PTR [rsp+0xc],0x1
    0x2ceb497: mov    rdi,rbp
    0x2ceb49a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb49f: mov    rdi,r14
    0x2ceb4a2: call   1e2f960 <Localization::String::~String()@plt>
    0x2ceb4a7: mov    rdi,r12
    0x2ceb4aa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb4af: mov    r14d,r13d
    0x2ceb4b2: mov    r13d,DWORD PTR [rsp+0x10]
    0x2ceb4b7: jmp    2ceb2c0
    0x2ceb4bc: lea    rdi,[rsp+0x18]
    0x2ceb4c1: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2ceb4c6: lea    rdi,[rsp+0x18]
    0x2ceb4cb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb4d0: mov    eax,0x1
    0x2ceb4d5: add    rsp,0x168
    0x2ceb4dc: pop    rbx
    0x2ceb4dd: pop    r12
    0x2ceb4df: pop    r13
    0x2ceb4e1: pop    r14
    0x2ceb4e3: pop    r15
    0x2ceb4e5: pop    rbp
    0x2ceb4e6: ret
    0x2ceb4e7: jmp    2ceb579
    0x2ceb4ec: mov    rbx,rax
    0x2ceb4ef: lea    rdi,[rsp+0xa0]
    0x2ceb4f7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb4fc: jmp    2ceb56a
    0x2ceb4fe: mov    rbx,rax
    0x2ceb501: lea    rdi,[rsp+0x38]
    0x2ceb506: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb50b: jmp    2ceb581
    0x2ceb50d: mov    rbx,rax
    0x2ceb510: lea    rdi,[rsp+0x50]
    0x2ceb515: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb51a: jmp    2ceb581
    0x2ceb51c: mov    rbx,rax
    0x2ceb51f: lea    rdi,[rsp+0x68]
    0x2ceb524: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb529: jmp    2ceb581
    0x2ceb52b: mov    rbx,rax
    0x2ceb52e: lea    rdi,[rsp+0xb8]
    0x2ceb536: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb53b: jmp    2ceb581
    0x2ceb53d: mov    rbx,rax
    0x2ceb540: lea    rdi,[rsp+0xd0]
    0x2ceb548: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb54d: jmp    2ceb552
    0x2ceb54f: mov    rbx,rax
    0x2ceb552: lea    rdi,[rsp+0x80]
    0x2ceb55a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb55f: jmp    2ceb581
    0x2ceb561: jmp    2ceb579
    0x2ceb563: jmp    2ceb57e
    0x2ceb565: jmp    2ceb579
    0x2ceb567: mov    rbx,rax
    0x2ceb56a: lea    rdi,[rsp+0xe8]
    0x2ceb572: call   1e2f960 <Localization::String::~String()@plt>
    0x2ceb577: jmp    2ceb581
    0x2ceb579: mov    rbx,rax
    0x2ceb57c: jmp    2ceb58e
    0x2ceb57e: mov    rbx,rax
    0x2ceb581: lea    rdi,[rsp+0x90]
    0x2ceb589: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb58e: lea    rdi,[rsp+0x18]
    0x2ceb593: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb598: mov    rdi,rbx
    0x2ceb59b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ceb230);
}

// XP2 pending 0x2ceb5a0
int32_t IGameDiplomacy::lGetGrievanceChangePerTurn(lua_State * L) {
    /* XP2 assembly
    0x2ceb5a0: push   rbp
    0x2ceb5a1: push   r14
    0x2ceb5a3: push   rbx
    0x2ceb5a4: mov    rbx,rdi
    0x2ceb5a7: mov    esi,0x1
    0x2ceb5ac: mov    edx,0x1
    0x2ceb5b1: call   1eb3c10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb5b6: mov    r14,rax
    0x2ceb5b9: mov    esi,0x2
    0x2ceb5be: mov    rdi,rbx
    0x2ceb5c1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ceb5c6: mov    ebp,eax
    0x2ceb5c8: mov    esi,0x3
    0x2ceb5cd: mov    rdi,rbx
    0x2ceb5d0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ceb5d5: mov    rdi,r14
    0x2ceb5d8: mov    esi,ebp
    0x2ceb5da: mov    edx,eax
    0x2ceb5dc: call   1ee8bb0 <GameCore::Game::DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2ceb5e1: mov    rdi,rbx
    0x2ceb5e4: mov    esi,eax
    0x2ceb5e6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ceb5eb: mov    eax,0x1
    0x2ceb5f0: pop    rbx
    0x2ceb5f1: pop    r14
    0x2ceb5f3: pop    rbp
    0x2ceb5f4: ret
    */
    xp2::unimplemented(0x2ceb5a0);
}

// XP2 pending 0x2ceb600
int32_t IGameDiplomacy::lGetGrievanceChangeTooltip(lua_State * L) {
    /* XP2 assembly
    0x2ceb600: push   rbp
    0x2ceb601: push   r15
    0x2ceb603: push   r14
    0x2ceb605: push   rbx
    0x2ceb606: push   rax
    0x2ceb607: mov    rbx,rdi
    0x2ceb60a: mov    esi,0x1
    0x2ceb60f: mov    edx,0x1
    0x2ceb614: call   1eb3c10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb619: mov    r14,rax
    0x2ceb61c: mov    esi,0x2
    0x2ceb621: mov    rdi,rbx
    0x2ceb624: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ceb629: mov    ebp,eax
    0x2ceb62b: mov    esi,0x3
    0x2ceb630: mov    rdi,rbx
    0x2ceb633: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ceb638: mov    r15,rsp
    0x2ceb63b: mov    rdi,r15
    0x2ceb63e: mov    rsi,r14
    0x2ceb641: mov    edx,ebp
    0x2ceb643: mov    ecx,eax
    0x2ceb645: call   1e9da90 <GameCore::Game::DiplomaticRelations::GetGrievanceChangeTooltip(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2ceb64a: mov    rdi,r15
    0x2ceb64d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2ceb652: mov    rdi,rbx
    0x2ceb655: mov    rsi,rax
    0x2ceb658: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ceb65d: mov    rdi,rsp
    0x2ceb660: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2ceb665: mov    eax,0x1
    0x2ceb66a: add    rsp,0x8
    0x2ceb66e: pop    rbx
    0x2ceb66f: pop    r14
    0x2ceb671: pop    r15
    0x2ceb673: pop    rbp
    0x2ceb674: ret
    0x2ceb675: mov    rbx,rax
    0x2ceb678: mov    rdi,rsp
    0x2ceb67b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2ceb680: mov    rdi,rbx
    0x2ceb683: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ceb600);
}

// Linux XP2 RVA 0x2ceb6c0
IGameDiplomacy::IGameDiplomacy() = default;

} // namespace GameCore::Lua::XP2
