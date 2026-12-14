#include "xp2/GameCore/Trade/Manager.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2c05290
GameCore::Trade::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2c05290: push   rbp
    0x2c05291: push   r14
    0x2c05293: push   rbx
    0x2c05294: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c05299: mov    ebp,eax
    0x2c0529b: lea    rdx,[rip+0x36abb7]        # 2f6fe59 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0xa9>
    0x2c052a2: mov    edi,0x280
    0x2c052a7: mov    ecx,0x61
    0x2c052ac: mov    r8d,0x33
    0x2c052b2: xor    r9d,r9d
    0x2c052b5: mov    esi,ebp
    0x2c052b7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c052bc: mov    rbx,rax
    0x2c052bf: mov    rdi,rbx
    0x2c052c2: call   1e97b00 <GameCore::Trade::Manager::Manager()@plt>
    0x2c052c7: mov    rax,rbx
    0x2c052ca: pop    rbx
    0x2c052cb: pop    r14
    0x2c052cd: pop    rbp
    0x2c052ce: ret
    0x2c052cf: mov    r14,rax
    0x2c052d2: lea    rdx,[rip+0x36ab80]        # 2f6fe59 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0xa9>
    0x2c052d9: mov    ecx,0x61
    0x2c052de: mov    r8d,0x33
    0x2c052e4: xor    r9d,r9d
    0x2c052e7: mov    rdi,rbx
    0x2c052ea: mov    esi,ebp
    0x2c052ec: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c052f1: mov    rdi,r14
    0x2c052f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c05290);
}

// XP2 pending 0x2c05570
Manager::~Manager() {
    /* XP2 assembly
    0x2c05570: push   rbx
    0x2c05571: mov    rbx,rdi
    0x2c05574: call   1f36250 <GameCore::Trade::Manager::~Manager()@plt>
    0x2c05579: mov    rdi,rbx
    0x2c0557c: pop    rbx
    0x2c0557d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c05570);
}

// XP2 pending 0x2c055e0
void Manager::InitializeLogging() const {
    /* XP2 assembly
    0x2c055e0: push   r15
    0x2c055e2: push   r14
    0x2c055e4: push   rbx
    0x2c055e5: sub    rsp,0x10
    0x2c055e9: lea    rsi,[rip+0x36aa10]        # 2f70000 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x250>
    0x2c055f0: lea    r14,[rsp+0x8]
    0x2c055f5: mov    rdi,r14
    0x2c055f8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c055fd: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c05602: mov    rbx,rax
    0x2c05605: mov    rax,QWORD PTR [rbx]
    0x2c05608: mov    r15,QWORD PTR [rax+0x40]
    0x2c0560c: mov    rdi,r14
    0x2c0560f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c05614: lea    rdx,[rip+0x36aac1]        # 2f700dc <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x32c>
    0x2c0561b: mov    esi,0x8fb4f0c7
    0x2c05620: xor    ecx,ecx
    0x2c05622: mov    rdi,rbx
    0x2c05625: mov    r8,rax
    0x2c05628: call   r15
    0x2c0562b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c05630: mov    rcx,QWORD PTR [rax]
    0x2c05633: mov    esi,0x8fb4f0c7
    0x2c05638: mov    edx,0x1
    0x2c0563d: mov    rdi,rax
    0x2c05640: call   QWORD PTR [rcx+0x28]
    0x2c05643: lea    rdi,[rsp+0x8]
    0x2c05648: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0564d: add    rsp,0x10
    0x2c05651: pop    rbx
    0x2c05652: pop    r14
    0x2c05654: pop    r15
    0x2c05656: ret
    0x2c05657: mov    rbx,rax
    0x2c0565a: lea    rdi,[rsp+0x8]
    0x2c0565f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c05664: mov    rdi,rbx
    0x2c05667: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c055e0);
}

// XP2 pending 0x2c06420
void Manager::LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const {
    /* XP2 assembly
    0x2c06420: push   r14
    0x2c06422: push   rbx
    0x2c06423: sub    rsp,0x18
    0x2c06427: mov    r14,rcx
    0x2c0642a: mov    rbx,rdx
    0x2c0642d: lea    rdi,[rsp+0x10]
    0x2c06432: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c06437: lea    rdi,[rsp+0x8]
    0x2c0643c: mov    rsi,rbx
    0x2c0643f: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c06444: mov    rbx,rsp
    0x2c06447: mov    rdi,rbx
    0x2c0644a: mov    rsi,r14
    0x2c0644d: call   1f9acf0 <GameCore::Trade::Route::toLogString() const@plt>
    0x2c06452: mov    rdi,rbx
    0x2c06455: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0645a: lea    rsi,[rip+0x369bec]        # 2f7004d <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x29d>
    0x2c06461: lea    rdx,[rsp+0x10]
    0x2c06466: lea    rcx,[rsp+0x8]
    0x2c0646b: mov    r8,rax
    0x2c0646e: call   1e54b80 <GameCore::Trade::Manager::LogEvent(char const*, GameCore::Player::CityID, GameCore::Player::CityID, char const*) const@plt>
    0x2c06473: mov    rdi,rsp
    0x2c06476: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0647b: add    rsp,0x18
    0x2c0647f: pop    rbx
    0x2c06480: pop    r14
    0x2c06482: ret
    0x2c06483: mov    rbx,rax
    0x2c06486: mov    rdi,rsp
    0x2c06489: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0648e: mov    rdi,rbx
    0x2c06491: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c06420);
}

// XP2 pending 0x2c0bf20
xp2::Type<"FAutoArchive"> * Manager::CreateEdge(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x2c0bf20: push   r14
    0x2c0bf22: push   rbx
    0x2c0bf23: push   rax
    0x2c0bf24: mov    r14,rsi
    0x2c0bf27: mov    rbx,rdi
    0x2c0bf2a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0bf2f: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2c0bf34: lea    rdi,[rax+0xc8]
    0x2c0bf3b: mov    rsi,rbx
    0x2c0bf3e: mov    rdx,r14
    0x2c0bf41: add    rsp,0x8
    0x2c0bf45: pop    rbx
    0x2c0bf46: pop    r14
    0x2c0bf48: jmp    1e620f0 <GameCore::Trade::Graph::CreateEdge(FAutoArchiveHeader&, Serialization::IStream&)@plt>
    */
    xp2::unimplemented(0x2c0bf20);
}

// XP2 pending 0x2c0bf50
bool Manager::DestroyEdge(xp2::Type<"FAutoArchiveHeader"> & destroyArchive) {
    /* XP2 assembly
    0x2c0bf50: push   rbx
    0x2c0bf51: mov    rbx,rdi
    0x2c0bf54: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0bf59: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2c0bf5e: lea    rdi,[rax+0xc8]
    0x2c0bf65: mov    rsi,rbx
    0x2c0bf68: pop    rbx
    0x2c0bf69: jmp    1ec27a0 <GameCore::Trade::Graph::DestroyEdge(FAutoArchiveHeader&)@plt>
    */
    xp2::unimplemented(0x2c0bf50);
}

// XP2 pending 0x2c0bf70
void Manager::EdgeVertexesChanged(xp2::Type<"FAutoVariableBase"> * desyncedVariableBase) {
    /* XP2 assembly
    0x2c0bf70: push   rbx
    0x2c0bf71: mov    rbx,rdi
    0x2c0bf74: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0bf79: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2c0bf7e: lea    rdi,[rax+0xc8]
    0x2c0bf85: mov    rsi,rbx
    0x2c0bf88: pop    rbx
    0x2c0bf89: jmp    1e3cf30 <GameCore::Trade::Graph::EdgeVertexesChanged(FAutoVariableBase*)@plt>
    */
    xp2::unimplemented(0x2c0bf70);
}

// XP2 pending 0x2c0bf90
void Manager::LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const {
    /* XP2 assembly
    0x2c0bf90: push   r15
    0x2c0bf92: push   r14
    0x2c0bf94: push   r12
    0x2c0bf96: push   rbx
    0x2c0bf97: sub    rsp,0x28
    0x2c0bf9b: mov    r14,r8
    0x2c0bf9e: mov    r15,rcx
    0x2c0bfa1: mov    r12,rdx
    0x2c0bfa4: mov    ebx,esi
    0x2c0bfa6: lea    rsi,[rip+0x1f0da5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c0bfad: mov    rdi,rsp
    0x2c0bfb0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c0bfb5: cmp    ebx,0x7
    0x2c0bfb8: ja     2c0bfe0
    0x2c0bfba: mov    eax,ebx
    0x2c0bfbc: lea    rcx,[rip+0x36335d]        # 2f6f320 <typeinfo name for FAutoVariable<int, GameCore::Trade::Graph>+0x30>
    0x2c0bfc3: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2c0bfc7: add    rax,rcx
    0x2c0bfca: jmp    rax
    0x2c0bfcc: lea    rsi,[rip+0x36fbab]        # 2f7bb7e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30e>
    0x2c0bfd3: mov    rdi,rsp
    0x2c0bfd6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0bfdb: jmp    2c0c066
    0x2c0bfe0: lea    rsi,[rip+0x302b9a]        # 2f0eb81 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x291>
    0x2c0bfe7: mov    rdi,rsp
    0x2c0bfea: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0bfef: jmp    2c0c066
    0x2c0bff1: lea    rsi,[rip+0x364063]        # 2f7005b <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2ab>
    0x2c0bff8: mov    rdi,rsp
    0x2c0bffb: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c000: jmp    2c0c066
    0x2c0c002: lea    rsi,[rip+0x36d4b9]        # 2f794c2 <Serialization::CurrentVersion+0x2b2>
    0x2c0c009: mov    rdi,rsp
    0x2c0c00c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c011: jmp    2c0c066
    0x2c0c013: lea    rsi,[rip+0x36404a]        # 2f70064 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2b4>
    0x2c0c01a: mov    rdi,rsp
    0x2c0c01d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c022: jmp    2c0c066
    0x2c0c024: lea    rsi,[rip+0x364048]        # 2f70073 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2c3>
    0x2c0c02b: mov    rdi,rsp
    0x2c0c02e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c033: jmp    2c0c066
    0x2c0c035: lea    rsi,[rip+0x20abe0]        # 2e16c1c <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1ac>
    0x2c0c03c: mov    rdi,rsp
    0x2c0c03f: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c044: jmp    2c0c066
    0x2c0c046: lea    rsi,[rip+0x364035]        # 2f70082 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2d2>
    0x2c0c04d: mov    rdi,rsp
    0x2c0c050: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c055: jmp    2c0c066
    0x2c0c057: lea    rsi,[rip+0x364031]        # 2f7008f <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2df>
    0x2c0c05e: mov    rdi,rsp
    0x2c0c061: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c066: lea    rsi,[rip+0x1f0ce5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c0c06d: lea    rdi,[rsp+0x8]
    0x2c0c072: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c0c077: mov    rdi,rsp
    0x2c0c07a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c07f: mov    rcx,rax
    0x2c0c082: lea    rsi,[rip+0x364019]        # 2f700a2 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2f2>
    0x2c0c089: lea    rdi,[rsp+0x8]
    0x2c0c08e: xor    eax,eax
    0x2c0c090: mov    rdx,rcx
    0x2c0c093: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c0c098: lea    rdi,[rsp+0x8]
    0x2c0c09d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c0a2: mov    rbx,rax
    0x2c0c0a5: lea    rdi,[rsp+0x20]
    0x2c0c0aa: mov    rsi,r12
    0x2c0c0ad: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0c0b2: lea    rdi,[rsp+0x18]
    0x2c0c0b7: mov    rsi,r15
    0x2c0c0ba: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0c0bf: lea    rdi,[rsp+0x10]
    0x2c0c0c4: mov    rsi,r14
    0x2c0c0c7: call   1f9acf0 <GameCore::Trade::Route::toLogString() const@plt>
    0x2c0c0cc: lea    rdi,[rsp+0x10]
    0x2c0c0d1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c0d6: lea    rdx,[rsp+0x20]
    0x2c0c0db: lea    rcx,[rsp+0x18]
    0x2c0c0e0: mov    rsi,rbx
    0x2c0c0e3: mov    r8,rax
    0x2c0c0e6: call   1e54b80 <GameCore::Trade::Manager::LogEvent(char const*, GameCore::Player::CityID, GameCore::Player::CityID, char const*) const@plt>
    0x2c0c0eb: lea    rdi,[rsp+0x10]
    0x2c0c0f0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c0f5: lea    rdi,[rsp+0x8]
    0x2c0c0fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c0ff: mov    rdi,rsp
    0x2c0c102: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c107: add    rsp,0x28
    0x2c0c10b: pop    rbx
    0x2c0c10c: pop    r12
    0x2c0c10e: pop    r14
    0x2c0c110: pop    r15
    0x2c0c112: ret
    0x2c0c113: jmp    2c0c12e
    0x2c0c115: mov    rbx,rax
    0x2c0c118: jmp    2c0c13b
    0x2c0c11a: mov    rbx,rax
    0x2c0c11d: jmp    2c0c13b
    0x2c0c11f: mov    rbx,rax
    0x2c0c122: lea    rdi,[rsp+0x10]
    0x2c0c127: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c12c: jmp    2c0c131
    0x2c0c12e: mov    rbx,rax
    0x2c0c131: lea    rdi,[rsp+0x8]
    0x2c0c136: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c13b: mov    rdi,rsp
    0x2c0c13e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c143: mov    rdi,rbx
    0x2c0c146: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c0bf90);
}

// XP2 pending 0x2c0c740
void Manager::LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const {
    /* XP2 assembly
    0x2c0c740: push   rbp
    0x2c0c741: push   r15
    0x2c0c743: push   r14
    0x2c0c745: push   r13
    0x2c0c747: push   r12
    0x2c0c749: push   rbx
    0x2c0c74a: sub    rsp,0x18
    0x2c0c74e: mov    r14,r8
    0x2c0c751: mov    r13,rcx
    0x2c0c754: mov    rbp,rdx
    0x2c0c757: mov    r15,rsi
    0x2c0c75a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c0c75f: mov    rcx,QWORD PTR [rax]
    0x2c0c762: mov    esi,0x8fb4f0c7
    0x2c0c767: mov    rdi,rax
    0x2c0c76a: call   QWORD PTR [rcx+0x48]
    0x2c0c76d: mov    rbx,rax
    0x2c0c770: test   rbx,rbx
    0x2c0c773: je     2c0c863
    0x2c0c779: mov    rax,QWORD PTR [rbx]
    0x2c0c77c: mov    rdi,rbx
    0x2c0c77f: call   QWORD PTR [rax+0x38]
    0x2c0c782: test   al,al
    0x2c0c784: je     2c0c863
    0x2c0c78a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0c78f: mov    rdi,rax
    0x2c0c792: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c0c797: mov    DWORD PTR [rsp+0x14],eax
    0x2c0c79b: mov    rdi,rbp
    0x2c0c79e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2c0c7a3: mov    r12,rax
    0x2c0c7a6: mov    rdi,r13
    0x2c0c7a9: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2c0c7ae: mov    rbp,rax
    0x2c0c7b1: lea    rsi,[rip+0x1f059a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c0c7b8: lea    rdi,[rsp+0x8]
    0x2c0c7bd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c0c7c2: test   r12,r12
    0x2c0c7c5: je     2c0c7e8
    0x2c0c7c7: mov    rax,QWORD PTR [r12]
    0x2c0c7cb: mov    rdi,r12
    0x2c0c7ce: call   QWORD PTR [rax+0x30]
    0x2c0c7d1: mov    r13,rax
    0x2c0c7d4: test   rbp,rbp
    0x2c0c7d7: je     2c0c7f4
    0x2c0c7d9: mov    rax,QWORD PTR [rbp+0x0]
    0x2c0c7dd: mov    rdi,rbp
    0x2c0c7e0: call   QWORD PTR [rax+0x30]
    0x2c0c7e3: mov    r9,rax
    0x2c0c7e6: jmp    2c0c7fb
    0x2c0c7e8: lea    r13,[rip+0x3638c4]        # 2f700b3 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x303>
    0x2c0c7ef: test   rbp,rbp
    0x2c0c7f2: jne    2c0c7d9
    0x2c0c7f4: lea    r9,[rip+0x3638cc]        # 2f700c7 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x317>
    0x2c0c7fb: lea    rsi,[rip+0x22304d]        # 2e2f84f <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1bf>
    0x2c0c802: lea    rdi,[rsp+0x8]
    0x2c0c807: xor    eax,eax
    0x2c0c809: mov    edx,DWORD PTR [rsp+0x14]
    0x2c0c80d: mov    rcx,r15
    0x2c0c810: mov    r8,r13
    0x2c0c813: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c0c818: test   r14,r14
    0x2c0c81b: je     2c0c83b
    0x2c0c81d: lea    rsi,[rip+0x1f7929]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x2c0c824: lea    rdi,[rsp+0x8]
    0x2c0c829: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c0c82e: lea    rdi,[rsp+0x8]
    0x2c0c833: mov    rsi,r14
    0x2c0c836: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c0c83b: mov    rax,QWORD PTR [rbx]
    0x2c0c83e: mov    rbp,QWORD PTR [rax+0x10]
    0x2c0c842: lea    rdi,[rsp+0x8]
    0x2c0c847: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c84c: mov    rcx,rax
    0x2c0c84f: xor    eax,eax
    0x2c0c851: mov    rdi,rbx
    0x2c0c854: mov    rsi,rcx
    0x2c0c857: call   rbp
    0x2c0c859: lea    rdi,[rsp+0x8]
    0x2c0c85e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c863: add    rsp,0x18
    0x2c0c867: pop    rbx
    0x2c0c868: pop    r12
    0x2c0c86a: pop    r13
    0x2c0c86c: pop    r14
    0x2c0c86e: pop    r15
    0x2c0c870: pop    rbp
    0x2c0c871: ret
    0x2c0c872: mov    rbx,rax
    0x2c0c875: lea    rdi,[rsp+0x8]
    0x2c0c87a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c87f: mov    rdi,rbx
    0x2c0c882: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c0c740);
}

} // namespace xp2::GameCore::Trade
