
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameNationalParks
// XP2 pending 0x2795f30
GameCore::Cache::Lua::IGameNationalParks::IGameNationalParks() {
    /* XP2 assembly
    0x2795f30: mov    rax,QWORD PTR [rip+0x1371d31]        # 3b07c68 <vtable for GameCore::Cache::Lua::IGameNationalParks+0x51138>
    0x2795f37: add    rax,0x10
    0x2795f3b: mov    QWORD PTR [rdi],rax
    0x2795f3e: ret
    */
    throw "TODO: reconstruct 0x2795f30";
}
// XP2 pending 0x2795470
void GameCore::Cache::Lua::IGameNationalParks::Register(lua_State * L) {
    /* XP2 assembly
    0x2795470: push   r14
    0x2795472: push   rbx
    0x2795473: push   rax
    0x2795474: mov    r14,QWORD PTR [rip+0x1373cf5]        # 3b09170 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::ms_pkInitializer-0xf99d0>
    0x279547b: cmp    QWORD PTR [r14],0x0
    0x279547f: je     2795489
    0x2795481: add    rsp,0x8
    0x2795485: pop    rbx
    0x2795486: pop    r14
    0x2795488: ret
    0x2795489: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279548e: lea    rdx,[rip+0x779df3]        # 2f0f288 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0xc8>
    0x2795495: mov    edi,0x8
    0x279549a: mov    ecx,0x1c
    0x279549f: mov    r8d,0x33
    0x27954a5: xor    r9d,r9d
    0x27954a8: mov    esi,eax
    0x27954aa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27954af: mov    rbx,rax
    0x27954b2: mov    QWORD PTR [rbx],0x0
    0x27954b9: mov    rdi,rbx
    0x27954bc: call   1f32340 <GameCore::Cache::Lua::IGameNationalParks::IGameNationalParks()@plt>
    0x27954c1: mov    rdi,QWORD PTR [r14]
    0x27954c4: mov    QWORD PTR [r14],rbx
    0x27954c7: test   rdi,rdi
    0x27954ca: je     2795481
    0x27954cc: add    rsp,0x8
    0x27954d0: pop    rbx
    0x27954d1: pop    r14
    0x27954d3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2795470";
}
// XP2 pending 0x27954f0
void GameCore::Cache::Lua::IGameNationalParks::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27954f0: push   rbp
    0x27954f1: push   rbx
    0x27954f2: push   rax
    0x27954f3: mov    ebp,edx
    0x27954f5: mov    rbx,rsi
    0x27954f8: mov    rsi,QWORD PTR [rip+0x138bcc9]        # 3b211c8 <GameCore::Cache::Lua::IGameNationalParks::lIsNationalPark(lua_State*)+0x138bb88>
    0x27954ff: lea    rcx,[rip+0x779de1]        # 2f0f2e7 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x127>
    0x2795506: xor    edx,edx
    0x2795508: xor    r8d,r8d
    0x279550b: mov    rdi,rbx
    0x279550e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2795513: lea    rdx,[rip+0x779dce]        # 2f0f2e8 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x128>
    0x279551a: mov    rdi,rbx
    0x279551d: mov    esi,ebp
    0x279551f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2795524: mov    rsi,QWORD PTR [rip+0x137e9dd]        # 3b13f08 <GameCore::Cache::Lua::IGameNationalParks::lGetNationalParkName(lua_State*)+0x137e838>
    0x279552b: lea    rcx,[rip+0x779dc5]        # 2f0f2f7 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x137>
    0x2795532: xor    edx,edx
    0x2795534: xor    r8d,r8d
    0x2795537: mov    rdi,rbx
    0x279553a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279553f: lea    rdx,[rip+0x779db2]        # 2f0f2f8 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x138>
    0x2795546: mov    rdi,rbx
    0x2795549: mov    esi,ebp
    0x279554b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2795550: mov    rsi,QWORD PTR [rip+0x137e3f1]        # 3b13948 <GameCore::Cache::Lua::IGameNationalParks::lGetCount(lua_State*)+0x137e1a8>
    0x2795557: lea    rcx,[rip+0x775d15]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x279555e: xor    edx,edx
    0x2795560: xor    r8d,r8d
    0x2795563: mov    rdi,rbx
    0x2795566: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279556b: lea    rdx,[rip+0x775d02]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x2795572: mov    rdi,rbx
    0x2795575: mov    esi,ebp
    0x2795577: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279557c: mov    rsi,QWORD PTR [rip+0x1375f4d]        # 3b0b4d0 <GameCore::Cache::Lua::IGameNationalParks::lGetAtIndex(lua_State*)+0x1375d00>
    0x2795583: lea    rcx,[rip+0x779d82]        # 2f0f30c <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x14c>
    0x279558a: xor    edx,edx
    0x279558c: xor    r8d,r8d
    0x279558f: mov    rdi,rbx
    0x2795592: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2795597: lea    rdx,[rip+0x779d6f]        # 2f0f30d <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x14d>
    0x279559e: mov    rdi,rbx
    0x27955a1: mov    esi,ebp
    0x27955a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27955a8: mov    rsi,QWORD PTR [rip+0x13801a9]        # 3b15758 <GameCore::Cache::Lua::IGameNationalParks::lGetAtLocation(lua_State*)+0x137ff28>
    0x27955af: lea    rcx,[rip+0x779d62]        # 2f0f318 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x158>
    0x27955b6: xor    edx,edx
    0x27955b8: xor    r8d,r8d
    0x27955bb: mov    rdi,rbx
    0x27955be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27955c3: lea    rdx,[rip+0x779d4f]        # 2f0f319 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x159>
    0x27955ca: mov    rdi,rbx
    0x27955cd: mov    esi,ebp
    0x27955cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27955d4: mov    rsi,QWORD PTR [rip+0x13834f5]        # 3b18ad0 <GameCore::Cache::Lua::IGameNationalParks::lGetPossibleParkTiles(lua_State*)+0x1383210>
    0x27955db: lea    rcx,[rip+0x779d45]        # 2f0f327 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x167>
    0x27955e2: xor    edx,edx
    0x27955e4: xor    r8d,r8d
    0x27955e7: mov    rdi,rbx
    0x27955ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27955ef: lea    rdx,[rip+0x779d32]        # 2f0f328 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x168>
    0x27955f6: mov    rdi,rbx
    0x27955f9: mov    esi,ebp
    0x27955fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2795600: mov    rsi,QWORD PTR [rip+0x13848f1]        # 3b19ef8 <GameCore::Cache::Lua::IGameNationalParks::lEnumerateNationalParks(lua_State*)+0x1384418>
    0x2795607: lea    rcx,[rip+0x779d2f]        # 2f0f33d <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x17d>
    0x279560e: xor    edx,edx
    0x2795610: xor    r8d,r8d
    0x2795613: mov    rdi,rbx
    0x2795616: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279561b: lea    rdx,[rip+0x779d1c]        # 2f0f33e <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x17e>
    0x2795622: mov    rdi,rbx
    0x2795625: mov    esi,ebp
    0x2795627: add    rsp,0x8
    0x279562b: pop    rbx
    0x279562c: pop    rbp
    0x279562d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27954f0";
}
// XP2 pending 0x27954e0
void GameCore::Cache::Lua::IGameNationalParks::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27954e0: jmp    1ec2c90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27954e0";
}
// XP2 pending 0x278b240
const char * GameCore::Cache::Lua::IGameNationalParks::GetTypeName() {
    /* XP2 assembly
    0x278b240: lea    rax,[rip+0x7820ff]        # 2f0d346 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4f6>
    0x278b247: ret
    */
    throw "TODO: reconstruct 0x278b240";
}
// XP2 pending 0x2795640
int32 GameCore::Cache::Lua::IGameNationalParks::lIsNationalPark(lua_State * L) {
    /* XP2 assembly
    0x2795640: push   r15
    0x2795642: push   r14
    0x2795644: push   r12
    0x2795646: push   rbx
    0x2795647: sub    rsp,0x18
    0x279564b: mov    r15,rdi
    0x279564e: mov    esi,0x1
    0x2795653: mov    edx,0x1
    0x2795658: call   1e528e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State*, int, bool)@plt>
    0x279565d: mov    r14,rax
    0x2795660: lea    r12,[rsp+0x8]
    0x2795665: mov    rdi,r12
    0x2795668: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x279566d: xor    ebx,ebx
    0x279566f: mov    edx,0x2
    0x2795674: xor    ecx,ecx
    0x2795676: xor    r8d,r8d
    0x2795679: mov    rdi,r15
    0x279567c: mov    rsi,r12
    0x279567f: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2795684: test   al,al
    0x2795686: je     27956a8
    0x2795688: lea    rbx,[rsp+0x10]
    0x279568d: lea    rsi,[rsp+0x8]
    0x2795692: mov    rdi,rbx
    0x2795695: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279569a: mov    rdi,r14
    0x279569d: mov    rsi,rbx
    0x27956a0: call   1e03fa0 <GameCore::Cache::Game::NationalParks::IsNationalPark(GameCore::PlotCoord) const@plt>
    0x27956a5: movzx  ebx,al
    0x27956a8: mov    rdi,r15
    0x27956ab: mov    esi,ebx
    0x27956ad: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27956b2: mov    eax,0x1
    0x27956b7: add    rsp,0x18
    0x27956bb: pop    rbx
    0x27956bc: pop    r12
    0x27956be: pop    r14
    0x27956c0: pop    r15
    0x27956c2: ret
    */
    throw "TODO: reconstruct 0x2795640";
}
// XP2 pending 0x27956d0
int32 GameCore::Cache::Lua::IGameNationalParks::lGetNationalParkName(lua_State * L) {
    /* XP2 assembly
    0x27956d0: push   r15
    0x27956d2: push   r14
    0x27956d4: push   r12
    0x27956d6: push   rbx
    0x27956d7: sub    rsp,0x98
    0x27956de: mov    rbx,rdi
    0x27956e1: mov    esi,0x1
    0x27956e6: mov    edx,0x1
    0x27956eb: call   1e528e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State*, int, bool)@plt>
    0x27956f0: mov    r14,rax
    0x27956f3: lea    r15,[rsp+0x8]
    0x27956f8: mov    rdi,r15
    0x27956fb: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2795700: mov    edx,0x2
    0x2795705: xor    ecx,ecx
    0x2795707: xor    r8d,r8d
    0x279570a: mov    rdi,rbx
    0x279570d: mov    rsi,r15
    0x2795710: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2795715: test   al,al
    0x2795717: je     279575d
    0x2795719: lea    r15,[rsp+0x10]
    0x279571e: lea    rsi,[rsp+0x8]
    0x2795723: mov    rdi,r15
    0x2795726: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279572b: lea    r12,[rsp+0x18]
    0x2795730: mov    rdi,r12
    0x2795733: mov    rsi,r14
    0x2795736: mov    rdx,r15
    0x2795739: call   1e87220 <GameCore::Cache::Game::NationalParks::GetNationalParkName(GameCore::PlotCoord) const@plt>
    0x279573e: mov    rdi,r12
    0x2795741: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2795746: mov    rdi,rbx
    0x2795749: mov    rsi,rax
    0x279574c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2795751: lea    rdi,[rsp+0x18]
    0x2795756: call   1e2f960 <Localization::String::~String()@plt>
    0x279575b: jmp    279576c
    0x279575d: lea    rsi,[rip+0x6675ee]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2795764: mov    rdi,rbx
    0x2795767: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279576c: mov    eax,0x1
    0x2795771: add    rsp,0x98
    0x2795778: pop    rbx
    0x2795779: pop    r12
    0x279577b: pop    r14
    0x279577d: pop    r15
    0x279577f: ret
    0x2795780: mov    rbx,rax
    0x2795783: lea    rdi,[rsp+0x18]
    0x2795788: call   1e2f960 <Localization::String::~String()@plt>
    0x279578d: mov    rdi,rbx
    0x2795790: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27956d0";
}
// XP2 pending 0x27957a0
int32 GameCore::Cache::Lua::IGameNationalParks::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x27957a0: push   rbx
    0x27957a1: mov    rbx,rdi
    0x27957a4: mov    esi,0x1
    0x27957a9: mov    edx,0x1
    0x27957ae: call   1e528e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State*, int, bool)@plt>
    0x27957b3: mov    rdi,rax
    0x27957b6: call   1f82e20 <GameCore::Cache::Game::NationalParks::GetCount() const@plt>
    0x27957bb: mov    rdi,rbx
    0x27957be: mov    esi,eax
    0x27957c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27957c5: mov    eax,0x1
    0x27957ca: pop    rbx
    0x27957cb: ret
    */
    throw "TODO: reconstruct 0x27957a0";
}
// XP2 pending 0x27957d0
int32 GameCore::Cache::Lua::IGameNationalParks::lGetAtIndex(lua_State * L) {
    /* XP2 assembly
    0x27957d0: push   rbp
    0x27957d1: push   r14
    0x27957d3: push   rbx
    0x27957d4: mov    rbx,rdi
    0x27957d7: mov    r14d,0x1
    0x27957dd: mov    esi,0x1
    0x27957e2: mov    edx,0x1
    0x27957e7: call   1e528e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State*, int, bool)@plt>
    0x27957ec: mov    rbp,rax
    0x27957ef: mov    esi,0x2
    0x27957f4: mov    rdi,rbx
    0x27957f7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27957fc: mov    rdi,rbp
    0x27957ff: mov    esi,eax
    0x2795801: call   1ec3220 <GameCore::Cache::Game::NationalParks::GetAtIndex(unsigned int) const@plt>
    0x2795806: test   rax,rax
    0x2795809: je     2795818
    0x279580b: mov    rdi,rbx
    0x279580e: mov    rsi,rax
    0x2795811: call   2795db0 <GameCore::Cache::Lua::PushPark(lua_State*, GameCore::GameNationalParks::Reflection::ParkData1 const*)>
    0x2795816: jmp    279581b
    0x2795818: xor    r14d,r14d
    0x279581b: mov    eax,r14d
    0x279581e: pop    rbx
    0x279581f: pop    r14
    0x2795821: pop    rbp
    0x2795822: ret
    */
    throw "TODO: reconstruct 0x27957d0";
}
// XP2 pending 0x2795830
int32 GameCore::Cache::Lua::IGameNationalParks::lGetAtLocation(lua_State * L) {
    /* XP2 assembly
    0x2795830: push   r15
    0x2795832: push   r14
    0x2795834: push   r12
    0x2795836: push   rbx
    0x2795837: sub    rsp,0x18
    0x279583b: mov    rbx,rdi
    0x279583e: mov    esi,0x1
    0x2795843: mov    edx,0x1
    0x2795848: call   1e528e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State*, int, bool)@plt>
    0x279584d: mov    r15,rax
    0x2795850: lea    r12,[rsp+0x8]
    0x2795855: mov    rdi,r12
    0x2795858: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x279585d: xor    r14d,r14d
    0x2795860: mov    edx,0x2
    0x2795865: xor    ecx,ecx
    0x2795867: xor    r8d,r8d
    0x279586a: mov    rdi,rbx
    0x279586d: mov    rsi,r12
    0x2795870: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2795875: test   al,al
    0x2795877: je     27958ac
    0x2795879: lea    r12,[rsp+0x10]
    0x279587e: lea    rsi,[rsp+0x8]
    0x2795883: mov    rdi,r12
    0x2795886: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279588b: mov    rdi,r15
    0x279588e: mov    rsi,r12
    0x2795891: call   1f4e1e0 <GameCore::Cache::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2795896: test   rax,rax
    0x2795899: je     27958ac
    0x279589b: mov    rdi,rbx
    0x279589e: mov    rsi,rax
    0x27958a1: call   2795db0 <GameCore::Cache::Lua::PushPark(lua_State*, GameCore::GameNationalParks::Reflection::ParkData1 const*)>
    0x27958a6: mov    r14d,0x1
    0x27958ac: mov    eax,r14d
    0x27958af: add    rsp,0x18
    0x27958b3: pop    rbx
    0x27958b4: pop    r12
    0x27958b6: pop    r14
    0x27958b8: pop    r15
    0x27958ba: ret
    */
    throw "TODO: reconstruct 0x2795830";
}
// XP2 pending 0x27958c0
int32 GameCore::Cache::Lua::IGameNationalParks::lGetPossibleParkTiles(lua_State * L) {
    /* XP2 assembly
    0x27958c0: push   rbp
    0x27958c1: push   r15
    0x27958c3: push   r14
    0x27958c5: push   r13
    0x27958c7: push   r12
    0x27958c9: push   rbx
    0x27958ca: sub    rsp,0x38
    0x27958ce: mov    rbp,rdi
    0x27958d1: mov    esi,0x1
    0x27958d6: mov    edx,0x1
    0x27958db: call   1e528e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State*, int, bool)@plt>
    0x27958e0: mov    rbx,rax
    0x27958e3: mov    esi,0x2
    0x27958e8: mov    rdi,rbp
    0x27958eb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27958f0: lea    r14,[rsp+0x18]
    0x27958f5: mov    rdi,r14
    0x27958f8: mov    rsi,rbx
    0x27958fb: mov    edx,eax
    0x27958fd: call   1e79870 <GameCore::Cache::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const@plt>
    0x2795902: mov    rdi,r14
    0x2795905: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x279590a: lea    esi,[rax*4+0x0]
    0x2795911: xor    edx,edx
    0x2795913: mov    QWORD PTR [rsp],rbp
    0x2795917: mov    rdi,rbp
    0x279591a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279591f: lea    rbp,[rsp+0x18]
    0x2795924: mov    rdi,rbp
    0x2795927: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x279592c: mov    r13,rax
    0x279592f: mov    rdi,rbp
    0x2795932: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2795937: mov    rbp,rax
    0x279593a: cmp    r13,rbp
    0x279593d: je     2795a9d
    0x2795943: mov    r14d,0x1
    0x2795949: mov    QWORD PTR [rsp+0x8],rbp
    0x279594e: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2795953: mov    rcx,QWORD PTR [rax]
    0x2795956: mov    esi,DWORD PTR [r13+0x0]
    0x279595a: mov    rdi,rax
    0x279595d: call   QWORD PTR [rcx+0x48]
    0x2795960: mov    r15,rax
    0x2795963: test   r15,r15
    0x2795966: je     2795a90
    0x279596c: mov    esi,DWORD PTR [r13+0x0]
    0x2795970: mov    rdi,QWORD PTR [rsp]
    0x2795974: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2795979: mov    esi,0xfffffffe
    0x279597e: mov    rdi,QWORD PTR [rsp]
    0x2795982: mov    edx,r14d
    0x2795985: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279598a: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x279598f: mov    rbp,rax
    0x2795992: lea    rbx,[rsp+0x10]
    0x2795997: mov    rdi,rbx
    0x279599a: mov    rsi,r15
    0x279599d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x27959a2: mov    edx,0x5
    0x27959a7: mov    rdi,rbp
    0x27959aa: mov    rsi,rbx
    0x27959ad: call   1ef7e80 <GameCore::Cache::Map::Instance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x27959b2: mov    r12,rax
    0x27959b5: lea    ebx,[r14+0x1]
    0x27959b9: test   r12,r12
    0x27959bc: je     27959e8
    0x27959be: mov    rdi,r12
    0x27959c1: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27959c6: mov    rdi,QWORD PTR [rsp]
    0x27959ca: mov    esi,eax
    0x27959cc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27959d1: mov    esi,0xfffffffe
    0x27959d6: mov    rdi,QWORD PTR [rsp]
    0x27959da: mov    edx,ebx
    0x27959dc: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27959e1: add    r14d,0x2
    0x27959e5: mov    ebx,r14d
    0x27959e8: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27959ed: mov    rbp,rax
    0x27959f0: lea    r14,[rsp+0x10]
    0x27959f5: mov    rdi,r14
    0x27959f8: mov    rsi,r15
    0x27959fb: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2795a00: xor    edx,edx
    0x2795a02: mov    rdi,rbp
    0x2795a05: mov    rsi,r14
    0x2795a08: call   1ef7e80 <GameCore::Cache::Map::Instance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2795a0d: test   rax,rax
    0x2795a10: je     2795a38
    0x2795a12: mov    rdi,rax
    0x2795a15: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2795a1a: mov    rdi,QWORD PTR [rsp]
    0x2795a1e: mov    esi,eax
    0x2795a20: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2795a25: mov    esi,0xfffffffe
    0x2795a2a: mov    rdi,QWORD PTR [rsp]
    0x2795a2e: mov    edx,ebx
    0x2795a30: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2795a35: add    ebx,0x1
    0x2795a38: test   r12,r12
    0x2795a3b: je     2795a88
    0x2795a3d: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2795a42: mov    rbp,rax
    0x2795a45: mov    rdi,r14
    0x2795a48: mov    rsi,r12
    0x2795a4b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2795a50: xor    edx,edx
    0x2795a52: mov    rdi,rbp
    0x2795a55: mov    rsi,r14
    0x2795a58: call   1ef7e80 <GameCore::Cache::Map::Instance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2795a5d: test   rax,rax
    0x2795a60: je     2795a88
    0x2795a62: mov    rdi,rax
    0x2795a65: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2795a6a: mov    rdi,QWORD PTR [rsp]
    0x2795a6e: mov    esi,eax
    0x2795a70: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2795a75: mov    esi,0xfffffffe
    0x2795a7a: mov    rdi,QWORD PTR [rsp]
    0x2795a7e: mov    edx,ebx
    0x2795a80: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2795a85: add    ebx,0x1
    0x2795a88: mov    r14d,ebx
    0x2795a8b: mov    rbp,QWORD PTR [rsp+0x8]
    0x2795a90: add    r13,0x4
    0x2795a94: cmp    rbp,r13
    0x2795a97: jne    279594e
    0x2795a9d: lea    rdi,[rsp+0x18]
    0x2795aa2: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2795aa7: mov    eax,0x1
    0x2795aac: add    rsp,0x38
    0x2795ab0: pop    rbx
    0x2795ab1: pop    r12
    0x2795ab3: pop    r13
    0x2795ab5: pop    r14
    0x2795ab7: pop    r15
    0x2795ab9: pop    rbp
    0x2795aba: ret
    0x2795abb: jmp    2795ac9
    0x2795abd: jmp    2795ac9
    0x2795abf: jmp    2795ac9
    0x2795ac1: jmp    2795ac9
    0x2795ac3: jmp    2795ac9
    0x2795ac5: jmp    2795ac9
    0x2795ac7: jmp    2795ac9
    0x2795ac9: mov    rbx,rax
    0x2795acc: lea    rdi,[rsp+0x18]
    0x2795ad1: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2795ad6: mov    rdi,rbx
    0x2795ad9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27958c0";
}
// XP2 pending 0x2795ae0
int32 GameCore::Cache::Lua::IGameNationalParks::lEnumerateNationalParks(lua_State * L) {
    /* XP2 assembly
    0x2795ae0: push   rbp
    0x2795ae1: push   r15
    0x2795ae3: push   r14
    0x2795ae5: push   r13
    0x2795ae7: push   r12
    0x2795ae9: push   rbx
    0x2795aea: sub    rsp,0xb8
    0x2795af1: mov    r15,rdi
    0x2795af4: mov    ebx,0x1
    0x2795af9: mov    esi,0x1
    0x2795afe: mov    edx,0x1
    0x2795b03: call   1e528e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State*, int, bool)@plt>
    0x2795b08: mov    r12,rax
    0x2795b0b: mov    rdi,r12
    0x2795b0e: call   1f82e20 <GameCore::Cache::Game::NationalParks::GetCount() const@plt>
    0x2795b13: mov    r13d,eax
    0x2795b16: lea    rdi,[rsp+0x38]
    0x2795b1b: xor    ebp,ebp
    0x2795b1d: xor    ecx,ecx
    0x2795b1f: mov    rsi,r15
    0x2795b22: mov    edx,r13d
    0x2795b25: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2795b2a: test   r13d,r13d
    0x2795b2d: je     2795cf6
    0x2795b33: mov    QWORD PTR [rsp+0x20],r15
    0x2795b38: mov    QWORD PTR [rsp+0x48],r12
    0x2795b3d: mov    DWORD PTR [rsp+0x8],r13d
    0x2795b42: mov    rdi,r12
    0x2795b45: mov    esi,ebp
    0x2795b47: call   1ec3220 <GameCore::Cache::Game::NationalParks::GetAtIndex(unsigned int) const@plt>
    0x2795b4c: mov    r14,rax
    0x2795b4f: test   r14,r14
    0x2795b52: je     2795cea
    0x2795b58: mov    DWORD PTR [rsp+0xc],ebx
    0x2795b5c: lea    rbx,[r14+0x8]
    0x2795b60: mov    rdi,rbx
    0x2795b63: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2795b68: xor    ecx,ecx
    0x2795b6a: lea    rdi,[rsp+0x28]
    0x2795b6f: mov    rsi,r15
    0x2795b72: mov    edx,eax
    0x2795b74: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2795b79: mov    rdi,rbx
    0x2795b7c: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x2795b81: mov    r15,rax
    0x2795b84: mov    rdi,rbx
    0x2795b87: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2795b8c: mov    r12,rax
    0x2795b8f: cmp    r15,r12
    0x2795b92: lea    rbx,[rsp+0x28]
    0x2795b97: je     2795bbb
    0x2795b99: mov    r13d,0x1
    0x2795b9f: nop
    0x2795ba0: mov    edx,DWORD PTR [r15]
    0x2795ba3: mov    rdi,rbx
    0x2795ba6: mov    esi,r13d
    0x2795ba9: call   1ec6e00 <void Lua::Table::SetField<unsigned int>(int, unsigned int)@plt>
    0x2795bae: add    r13d,0x1
    0x2795bb2: add    r15,0x4
    0x2795bb6: cmp    r12,r15
    0x2795bb9: jne    2795ba0
    0x2795bbb: xor    edx,edx
    0x2795bbd: mov    ecx,0x4
    0x2795bc2: lea    rdi,[rsp+0x10]
    0x2795bc7: mov    rbx,QWORD PTR [rsp+0x20]
    0x2795bcc: mov    rsi,rbx
    0x2795bcf: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2795bd4: mov    DWORD PTR [rsp+0x4],ebp
    0x2795bd8: lea    rdi,[r14+0x30]
    0x2795bdc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2795be1: mov    rbx,rax
    0x2795be4: mov    r15,QWORD PTR [rsp+0x48]
    0x2795be9: mov    r13d,DWORD PTR [rsp+0x8]
    0x2795bee: lea    rdi,[rsp+0x70]
    0x2795bf3: lea    rsi,[rsp+0x10]
    0x2795bf8: lea    rdx,[rip+0x7d02b0]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2795bff: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2795c04: lea    r12,[rsp+0x70]
    0x2795c09: mov    rdi,r12
    0x2795c0c: mov    rsi,rbx
    0x2795c0f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2795c14: mov    rdi,r12
    0x2795c17: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2795c1c: mov    ebx,DWORD PTR [r14]
    0x2795c1f: lea    rbp,[rsp+0xa0]
    0x2795c27: mov    rdi,rbp
    0x2795c2a: lea    rsi,[rsp+0x10]
    0x2795c2f: lea    rdx,[rip+0x7bd220]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2795c36: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2795c3b: mov    r12,r15
    0x2795c3e: mov    rdi,rbp
    0x2795c41: mov    esi,ebx
    0x2795c43: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2795c48: mov    rdi,rbp
    0x2795c4b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2795c50: lea    rdi,[rsp+0x60]
    0x2795c55: lea    rsi,[rsp+0x28]
    0x2795c5a: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2795c5f: lea    rbp,[rsp+0x88]
    0x2795c67: mov    rdi,rbp
    0x2795c6a: lea    rsi,[rsp+0x10]
    0x2795c6f: lea    rdx,[rip+0x7f54cd]        # 2f8b143 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Map::CommandSetRevealed>+0x5d3>
    0x2795c76: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2795c7b: mov    rdi,rbp
    0x2795c7e: lea    rbx,[rsp+0x60]
    0x2795c83: mov    rsi,rbx
    0x2795c86: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2795c8b: mov    rdi,rbp
    0x2795c8e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2795c93: mov    rdi,rbx
    0x2795c96: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795c9b: lea    rdi,[rsp+0x50]
    0x2795ca0: lea    rsi,[rsp+0x10]
    0x2795ca5: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2795caa: lea    rdi,[rsp+0x38]
    0x2795caf: mov    ebx,DWORD PTR [rsp+0xc]
    0x2795cb3: mov    esi,ebx
    0x2795cb5: lea    rbp,[rsp+0x50]
    0x2795cba: mov    rdx,rbp
    0x2795cbd: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2795cc2: add    ebx,0x1
    0x2795cc5: mov    rdi,rbp
    0x2795cc8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795ccd: lea    rdi,[rsp+0x10]
    0x2795cd2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795cd7: lea    rdi,[rsp+0x28]
    0x2795cdc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795ce1: mov    ebp,DWORD PTR [rsp+0x4]
    0x2795ce5: mov    r15,QWORD PTR [rsp+0x20]
    0x2795cea: add    ebp,0x1
    0x2795ced: cmp    ebp,r13d
    0x2795cf0: jb     2795b42
    0x2795cf6: lea    rdi,[rsp+0x38]
    0x2795cfb: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2795d00: lea    rdi,[rsp+0x38]
    0x2795d05: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795d0a: mov    eax,0x1
    0x2795d0f: add    rsp,0xb8
    0x2795d16: pop    rbx
    0x2795d17: pop    r12
    0x2795d19: pop    r13
    0x2795d1b: pop    r14
    0x2795d1d: pop    r15
    0x2795d1f: pop    rbp
    0x2795d20: ret
    0x2795d21: jmp    2795d73
    0x2795d23: mov    rbx,rax
    0x2795d26: lea    rdi,[rsp+0x50]
    0x2795d2b: jmp    2795d47
    0x2795d2d: mov    rbx,rax
    0x2795d30: lea    rdi,[rsp+0x88]
    0x2795d38: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2795d3d: jmp    2795d42
    0x2795d3f: mov    rbx,rax
    0x2795d42: lea    rdi,[rsp+0x60]
    0x2795d47: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795d4c: jmp    2795d7b
    0x2795d4e: mov    rbx,rax
    0x2795d51: lea    rdi,[rsp+0xa0]
    0x2795d59: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2795d5e: jmp    2795d7b
    0x2795d60: mov    rbx,rax
    0x2795d63: lea    rdi,[rsp+0x70]
    0x2795d68: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2795d6d: jmp    2795d7b
    0x2795d6f: jmp    2795d87
    0x2795d71: jmp    2795d73
    0x2795d73: mov    rbx,rax
    0x2795d76: jmp    2795d94
    0x2795d78: mov    rbx,rax
    0x2795d7b: lea    rdi,[rsp+0x10]
    0x2795d80: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795d85: jmp    2795d8a
    0x2795d87: mov    rbx,rax
    0x2795d8a: lea    rdi,[rsp+0x28]
    0x2795d8f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795d94: lea    rdi,[rsp+0x38]
    0x2795d99: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2795d9e: mov    rdi,rbx
    0x2795da1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2795ae0";
}
#endif // XP2 scaffold
