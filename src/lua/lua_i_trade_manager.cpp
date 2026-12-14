
#if 0 // XP2 scaffold
// GameCore::Lua::ITradeManager
// XP2 pending 0x2cdf800
void GameCore::Lua::ITradeManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdf800: push   rbp
    0x2cdf801: push   rbx
    0x2cdf802: push   rax
    0x2cdf803: mov    ebp,esi
    0x2cdf805: mov    rbx,rdi
    0x2cdf808: mov    rsi,QWORD PTR [rip+0xe36241]        # 3b15a50 <GameCore::Lua::ITradeManager::lCanStartRoute(lua_State*)+0xe35ed0>
    0x2cdf80f: lea    rcx,[rip+0x233987]        # 2f1319d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xad>
    0x2cdf816: xor    edx,edx
    0x2cdf818: xor    r8d,r8d
    0x2cdf81b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf820: lea    rdx,[rip+0x233977]        # 2f1319e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xae>
    0x2cdf827: mov    rdi,rbx
    0x2cdf82a: mov    esi,ebp
    0x2cdf82c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf831: mov    rsi,QWORD PTR [rip+0xe308c0]        # 3b100f8 <GameCore::Lua::ITradeManager::lCanStartRouteWithResource(lua_State*)+0xe304d8>
    0x2cdf838: lea    rcx,[rip+0x23396d]        # 2f131ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xbc>
    0x2cdf83f: xor    edx,edx
    0x2cdf841: xor    r8d,r8d
    0x2cdf844: mov    rdi,rbx
    0x2cdf847: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf84c: lea    rdx,[rip+0x23395a]        # 2f131ad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xbd>
    0x2cdf853: mov    rdi,rbx
    0x2cdf856: mov    esi,ebp
    0x2cdf858: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf85d: mov    rsi,QWORD PTR [rip+0xe3aa74]        # 3b1a2d8 <GameCore::Lua::ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State*)+0xe3a608>
    0x2cdf864: lea    rcx,[rip+0x23396c]        # 2f131d7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xe7>
    0x2cdf86b: xor    edx,edx
    0x2cdf86d: xor    r8d,r8d
    0x2cdf870: mov    rdi,rbx
    0x2cdf873: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf878: lea    rdx,[rip+0x233959]        # 2f131d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xe8>
    0x2cdf87f: mov    rdi,rbx
    0x2cdf882: mov    esi,ebp
    0x2cdf884: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf889: mov    rsi,QWORD PTR [rip+0xe39ab0]        # 3b19340 <GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State*)+0xe395a0>
    0x2cdf890: lea    rcx,[rip+0x233968]        # 2f131ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x10f>
    0x2cdf897: xor    edx,edx
    0x2cdf899: xor    r8d,r8d
    0x2cdf89c: mov    rdi,rbx
    0x2cdf89f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf8a4: lea    rdx,[rip+0x233955]        # 2f13200 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x110>
    0x2cdf8ab: mov    rdi,rbx
    0x2cdf8ae: mov    esi,ebp
    0x2cdf8b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf8b5: mov    rsi,QWORD PTR [rip+0xe2c10c]        # 3b0b9c8 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State*)+0xe2bb18>
    0x2cdf8bc: lea    rcx,[rip+0x233965]        # 2f13228 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x138>
    0x2cdf8c3: xor    edx,edx
    0x2cdf8c5: xor    r8d,r8d
    0x2cdf8c8: mov    rdi,rbx
    0x2cdf8cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf8d0: lea    rdx,[rip+0x233952]        # 2f13229 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x139>
    0x2cdf8d7: mov    rdi,rbx
    0x2cdf8da: mov    esi,ebp
    0x2cdf8dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf8e1: mov    rsi,QWORD PTR [rip+0xe39fa0]        # 3b19888 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State*)+0xe39908>
    0x2cdf8e8: lea    rcx,[rip+0x233966]        # 2f13255 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x165>
    0x2cdf8ef: xor    edx,edx
    0x2cdf8f1: xor    r8d,r8d
    0x2cdf8f4: mov    rdi,rbx
    0x2cdf8f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf8fc: lea    rdx,[rip+0x233953]        # 2f13256 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x166>
    0x2cdf903: mov    rdi,rbx
    0x2cdf906: mov    esi,ebp
    0x2cdf908: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf90d: mov    rsi,QWORD PTR [rip+0xe330e4]        # 3b129f8 <GameCore::Lua::ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State*)+0xe32968>
    0x2cdf914: lea    rcx,[rip+0x233968]        # 2f13283 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x193>
    0x2cdf91b: xor    edx,edx
    0x2cdf91d: xor    r8d,r8d
    0x2cdf920: mov    rdi,rbx
    0x2cdf923: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf928: lea    rdx,[rip+0x233955]        # 2f13284 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x194>
    0x2cdf92f: mov    rdi,rbx
    0x2cdf932: mov    esi,ebp
    0x2cdf934: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf939: mov    rsi,QWORD PTR [rip+0xe3c2a8]        # 3b1bbe8 <GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State*)+0xe3ba78>
    0x2cdf940: lea    rcx,[rip+0x233967]        # 2f132ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1be>
    0x2cdf947: xor    edx,edx
    0x2cdf949: xor    r8d,r8d
    0x2cdf94c: mov    rdi,rbx
    0x2cdf94f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf954: lea    rdx,[rip+0x233954]        # 2f132af <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1bf>
    0x2cdf95b: mov    rdi,rbx
    0x2cdf95e: mov    esi,ebp
    0x2cdf960: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf965: mov    rsi,QWORD PTR [rip+0xe3c1cc]        # 3b1bb38 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State*)+0xe3b898>
    0x2cdf96c: lea    rcx,[rip+0x233967]        # 2f132da <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1ea>
    0x2cdf973: xor    edx,edx
    0x2cdf975: xor    r8d,r8d
    0x2cdf978: mov    rdi,rbx
    0x2cdf97b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf980: lea    rdx,[rip+0x233954]        # 2f132db <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1eb>
    0x2cdf987: mov    rdi,rbx
    0x2cdf98a: mov    esi,ebp
    0x2cdf98c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf991: mov    rsi,QWORD PTR [rip+0xe3edd0]        # 3b1e768 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State*)+0xe3e3e8>
    0x2cdf998: lea    rcx,[rip+0x23396b]        # 2f1330a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x21a>
    0x2cdf99f: xor    edx,edx
    0x2cdf9a1: xor    r8d,r8d
    0x2cdf9a4: mov    rdi,rbx
    0x2cdf9a7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf9ac: lea    rdx,[rip+0x233958]        # 2f1330b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x21b>
    0x2cdf9b3: mov    rdi,rbx
    0x2cdf9b6: mov    esi,ebp
    0x2cdf9b8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf9bd: mov    rsi,QWORD PTR [rip+0xe3d54c]        # 3b1cf10 <GameCore::Lua::ITradeManager::lCalculateOriginYieldFromPath(lua_State*)+0xe3ca60>
    0x2cdf9c4: lea    rcx,[rip+0x233970]        # 2f1333b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x24b>
    0x2cdf9cb: xor    edx,edx
    0x2cdf9cd: xor    r8d,r8d
    0x2cdf9d0: mov    rdi,rbx
    0x2cdf9d3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf9d8: lea    rdx,[rip+0x23395d]        # 2f1333c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x24c>
    0x2cdf9df: mov    rdi,rbx
    0x2cdf9e2: mov    esi,ebp
    0x2cdf9e4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf9e9: mov    rsi,QWORD PTR [rip+0xe30220]        # 3b0fc10 <GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromPath(lua_State*)+0xe2f690>
    0x2cdf9f0: lea    rcx,[rip+0x233962]        # 2f13359 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x269>
    0x2cdf9f7: xor    edx,edx
    0x2cdf9f9: xor    r8d,r8d
    0x2cdf9fc: mov    rdi,rbx
    0x2cdf9ff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfa04: lea    rdx,[rip+0x23394f]        # 2f1335a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x26a>
    0x2cdfa0b: mov    rdi,rbx
    0x2cdfa0e: mov    esi,ebp
    0x2cdfa10: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfa15: mov    rsi,QWORD PTR [rip+0xe2ac94]        # 3b0a6b0 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromPath(lua_State*)+0xe2a020>
    0x2cdfa1c: lea    rcx,[rip+0x233955]        # 2f13378 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x288>
    0x2cdfa23: xor    edx,edx
    0x2cdfa25: xor    r8d,r8d
    0x2cdfa28: mov    rdi,rbx
    0x2cdfa2b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfa30: lea    rdx,[rip+0x233942]        # 2f13379 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x289>
    0x2cdfa37: mov    rdi,rbx
    0x2cdfa3a: mov    esi,ebp
    0x2cdfa3c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfa41: mov    rsi,QWORD PTR [rip+0xe2ade0]        # 3b0a828 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromPath(lua_State*)+0xe2a0c8>
    0x2cdfa48: lea    rcx,[rip+0x23394c]        # 2f1339b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2ab>
    0x2cdfa4f: xor    edx,edx
    0x2cdfa51: xor    r8d,r8d
    0x2cdfa54: mov    rdi,rbx
    0x2cdfa57: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfa5c: lea    rdx,[rip+0x233939]        # 2f1339c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2ac>
    0x2cdfa63: mov    rdi,rbx
    0x2cdfa66: mov    esi,ebp
    0x2cdfa68: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfa6d: mov    rsi,QWORD PTR [rip+0xe26774]        # 3b061e8 <GameCore::Lua::ITradeManager::lCalculateOriginYieldFromModifiers(lua_State*)+0xe25978>
    0x2cdfa74: lea    rcx,[rip+0x233944]        # 2f133bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2cf>
    0x2cdfa7b: xor    edx,edx
    0x2cdfa7d: xor    r8d,r8d
    0x2cdfa80: mov    rdi,rbx
    0x2cdfa83: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfa88: lea    rdx,[rip+0x233931]        # 2f133c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2d0>
    0x2cdfa8f: mov    rdi,rbx
    0x2cdfa92: mov    esi,ebp
    0x2cdfa94: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfa99: mov    rsi,QWORD PTR [rip+0xe3c888]        # 3b1c328 <GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State*)+0xe3b9c8>
    0x2cdfaa0: lea    rcx,[rip+0x23393b]        # 2f133e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2f2>
    0x2cdfaa7: xor    edx,edx
    0x2cdfaa9: xor    r8d,r8d
    0x2cdfaac: mov    rdi,rbx
    0x2cdfaaf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfab4: lea    rdx,[rip+0x233928]        # 2f133e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2f3>
    0x2cdfabb: mov    rdi,rbx
    0x2cdfabe: mov    esi,ebp
    0x2cdfac0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfac5: mov    rsi,QWORD PTR [rip+0xe39054]        # 3b18b20 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State*)+0xe38080>
    0x2cdfacc: lea    rcx,[rip+0x233933]        # 2f13406 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x316>
    0x2cdfad3: xor    edx,edx
    0x2cdfad5: xor    r8d,r8d
    0x2cdfad8: mov    rdi,rbx
    0x2cdfadb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfae0: lea    rdx,[rip+0x233920]        # 2f13407 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x317>
    0x2cdfae7: mov    rdi,rbx
    0x2cdfaea: mov    esi,ebp
    0x2cdfaec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfaf1: mov    rsi,QWORD PTR [rip+0xe292b8]        # 3b08db0 <GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State*)+0xe28220>
    0x2cdfaf8: lea    rcx,[rip+0x23392f]        # 2f1342e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x33e>
    0x2cdfaff: xor    edx,edx
    0x2cdfb01: xor    r8d,r8d
    0x2cdfb04: mov    rdi,rbx
    0x2cdfb07: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfb0c: lea    rdx,[rip+0x23391c]        # 2f1342f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x33f>
    0x2cdfb13: mov    rdi,rbx
    0x2cdfb16: mov    esi,ebp
    0x2cdfb18: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfb1d: mov    rsi,QWORD PTR [rip+0xe2af24]        # 3b0aa48 <GameCore::Lua::ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State*)+0xe29d78>
    0x2cdfb24: lea    rcx,[rip+0x233999]        # 2f134c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3d4>
    0x2cdfb2b: xor    edx,edx
    0x2cdfb2d: xor    r8d,r8d
    0x2cdfb30: mov    rdi,rbx
    0x2cdfb33: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfb38: lea    rdx,[rip+0x233986]        # 2f134c5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3d5>
    0x2cdfb3f: mov    rdi,rbx
    0x2cdfb42: mov    esi,ebp
    0x2cdfb44: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdfb49: mov    rsi,QWORD PTR [rip+0xe37440]        # 3b16f90 <GameCore::Lua::ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State*)+0xe36210>
    0x2cdfb50: lea    rcx,[rip+0x23398f]        # 2f134e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3f6>
    0x2cdfb57: xor    edx,edx
    0x2cdfb59: xor    r8d,r8d
    0x2cdfb5c: mov    rdi,rbx
    0x2cdfb5f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdfb64: lea    rdx,[rip+0x23397c]        # 2f134e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3f7>
    0x2cdfb6b: mov    rdi,rbx
    0x2cdfb6e: mov    esi,ebp
    0x2cdfb70: add    rsp,0x8
    0x2cdfb74: pop    rbx
    0x2cdfb75: pop    rbp
    0x2cdfb76: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdf800";
}
// XP2 pending 0x2ce0e30
void GameCore::Lua::ITradeManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce0e30: jmp    1f26630 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce0e30";
}
// XP2 pending 0x2cb55a0
const char * GameCore::Lua::ITradeManager::GetTypeName() {
    /* XP2 assembly
    0x2cb55a0: lea    rax,[rip+0x257d23]        # 2f0d2ca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x47a>
    0x2cb55a7: ret
    */
    throw "TODO: reconstruct 0x2cb55a0";
}
// XP2 pending 0x2cdfb80
int32 GameCore::Lua::ITradeManager::lCanStartRoute(lua_State * L) {
    /* XP2 assembly
    0x2cdfb80: push   r15
    0x2cdfb82: push   r14
    0x2cdfb84: push   r12
    0x2cdfb86: push   rbx
    0x2cdfb87: sub    rsp,0x28
    0x2cdfb8b: mov    r12,rdi
    0x2cdfb8e: mov    esi,0x1
    0x2cdfb93: mov    edx,0x1
    0x2cdfb98: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdfb9d: mov    r14,rax
    0x2cdfba0: lea    r15,[rsp+0x10]
    0x2cdfba5: mov    rdi,r15
    0x2cdfba8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfbad: lea    rbx,[rsp+0x8]
    0x2cdfbb2: mov    rdi,rbx
    0x2cdfbb5: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfbba: mov    rdi,r12
    0x2cdfbbd: mov    rsi,r15
    0x2cdfbc0: mov    rdx,rbx
    0x2cdfbc3: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2cdfbc8: xor    esi,esi
    0x2cdfbca: test   al,al
    0x2cdfbcc: je     2cdfc05
    0x2cdfbce: lea    r15,[rsp+0x20]
    0x2cdfbd3: lea    rsi,[rsp+0x10]
    0x2cdfbd8: mov    rdi,r15
    0x2cdfbdb: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfbe0: lea    rbx,[rsp+0x18]
    0x2cdfbe5: lea    rsi,[rsp+0x8]
    0x2cdfbea: mov    rdi,rbx
    0x2cdfbed: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfbf2: xor    ecx,ecx
    0x2cdfbf4: mov    rdi,r14
    0x2cdfbf7: mov    rsi,r15
    0x2cdfbfa: mov    rdx,rbx
    0x2cdfbfd: call   1e6bd70 <GameCore::Trade::Manager::CanStartRoute(GameCore::Player::CityID, GameCore::Player::CityID, bool)@plt>
    0x2cdfc02: movzx  esi,al
    0x2cdfc05: mov    rdi,r12
    0x2cdfc08: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdfc0d: mov    eax,0x1
    0x2cdfc12: add    rsp,0x28
    0x2cdfc16: pop    rbx
    0x2cdfc17: pop    r12
    0x2cdfc19: pop    r14
    0x2cdfc1b: pop    r15
    0x2cdfc1d: ret
    */
    throw "TODO: reconstruct 0x2cdfb80";
}
// XP2 pending 0x2cdfc20
int32 GameCore::Lua::ITradeManager::lCanStartRouteWithResource(lua_State * L) {
    /* XP2 assembly
    0x2cdfc20: push   rbp
    0x2cdfc21: push   r15
    0x2cdfc23: push   r14
    0x2cdfc25: push   r12
    0x2cdfc27: push   rbx
    0x2cdfc28: sub    rsp,0x20
    0x2cdfc2c: mov    rbx,rdi
    0x2cdfc2f: mov    esi,0x1
    0x2cdfc34: mov    edx,0x1
    0x2cdfc39: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdfc3e: mov    r14,rax
    0x2cdfc41: lea    r15,[rsp+0x8]
    0x2cdfc46: mov    rdi,r15
    0x2cdfc49: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfc4e: mov    r12,rsp
    0x2cdfc51: mov    rdi,r12
    0x2cdfc54: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfc59: mov    rdi,rbx
    0x2cdfc5c: mov    rsi,r15
    0x2cdfc5f: mov    rdx,r12
    0x2cdfc62: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2cdfc67: xor    esi,esi
    0x2cdfc69: test   al,al
    0x2cdfc6b: je     2cdfcb1
    0x2cdfc6d: mov    esi,0x6
    0x2cdfc72: mov    rdi,rbx
    0x2cdfc75: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdfc7a: mov    ebp,eax
    0x2cdfc7c: lea    r15,[rsp+0x18]
    0x2cdfc81: lea    rsi,[rsp+0x8]
    0x2cdfc86: mov    rdi,r15
    0x2cdfc89: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfc8e: lea    r12,[rsp+0x10]
    0x2cdfc93: mov    rsi,rsp
    0x2cdfc96: mov    rdi,r12
    0x2cdfc99: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfc9e: mov    rdi,r14
    0x2cdfca1: mov    rsi,r15
    0x2cdfca4: mov    rdx,r12
    0x2cdfca7: mov    ecx,ebp
    0x2cdfca9: call   1e338c0 <GameCore::Trade::Manager::CanStartRouteWithResource(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::ResourceTypes)@plt>
    0x2cdfcae: movzx  esi,al
    0x2cdfcb1: mov    rdi,rbx
    0x2cdfcb4: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdfcb9: mov    eax,0x1
    0x2cdfcbe: add    rsp,0x20
    0x2cdfcc2: pop    rbx
    0x2cdfcc3: pop    r12
    0x2cdfcc5: pop    r14
    0x2cdfcc7: pop    r15
    0x2cdfcc9: pop    rbp
    0x2cdfcca: ret
    */
    throw "TODO: reconstruct 0x2cdfc20";
}
// XP2 pending 0x2cdfcd0
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x2cdfcd0: push   rbp
    0x2cdfcd1: push   r15
    0x2cdfcd3: push   r14
    0x2cdfcd5: push   r13
    0x2cdfcd7: push   r12
    0x2cdfcd9: push   rbx
    0x2cdfcda: sub    rsp,0x28
    0x2cdfcde: mov    r12,rdi
    0x2cdfce1: mov    esi,0x1
    0x2cdfce6: mov    edx,0x1
    0x2cdfceb: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdfcf0: mov    r14,rax
    0x2cdfcf3: lea    r15,[rsp+0x10]
    0x2cdfcf8: mov    rdi,r15
    0x2cdfcfb: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfd00: lea    rbx,[rsp+0x8]
    0x2cdfd05: mov    rdi,rbx
    0x2cdfd08: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfd0d: mov    rdi,r12
    0x2cdfd10: mov    rsi,r15
    0x2cdfd13: mov    rdx,rbx
    0x2cdfd16: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2cdfd1b: test   al,al
    0x2cdfd1d: je     2cdfd77
    0x2cdfd1f: mov    esi,0x6
    0x2cdfd24: mov    rdi,r12
    0x2cdfd27: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdfd2c: mov    ebx,eax
    0x2cdfd2e: lea    r15,[rsp+0x20]
    0x2cdfd33: lea    rsi,[rsp+0x10]
    0x2cdfd38: mov    rdi,r15
    0x2cdfd3b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfd40: lea    r13,[rsp+0x18]
    0x2cdfd45: lea    rsi,[rsp+0x8]
    0x2cdfd4a: mov    rdi,r13
    0x2cdfd4d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfd52: mov    rbp,rsp
    0x2cdfd55: mov    rdi,rbp
    0x2cdfd58: mov    rsi,r14
    0x2cdfd5b: mov    rdx,r15
    0x2cdfd5e: mov    rcx,r13
    0x2cdfd61: mov    r8d,ebx
    0x2cdfd64: call   1f0dbd0 <GameCore::Trade::Manager::CalculateOriginYieldFromPotentialRoute(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2cdfd69: mov    rdi,rbp
    0x2cdfd6c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cdfd71: cvtss2sd xmm0,xmm0
    0x2cdfd75: jmp    2cdfd7a
    0x2cdfd77: xorps  xmm0,xmm0
    0x2cdfd7a: mov    rdi,r12
    0x2cdfd7d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cdfd82: mov    eax,0x1
    0x2cdfd87: add    rsp,0x28
    0x2cdfd8b: pop    rbx
    0x2cdfd8c: pop    r12
    0x2cdfd8e: pop    r13
    0x2cdfd90: pop    r14
    0x2cdfd92: pop    r15
    0x2cdfd94: pop    rbp
    0x2cdfd95: ret
    */
    throw "TODO: reconstruct 0x2cdfcd0";
}
// XP2 pending 0x2cdfda0
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x2cdfda0: push   rbp
    0x2cdfda1: mov    rbp,rsp
    0x2cdfda4: push   r14
    0x2cdfda6: push   rbx
    0x2cdfda7: sub    rsp,0x50
    0x2cdfdab: mov    rbx,rdi
    0x2cdfdae: mov    esi,0x1
    0x2cdfdb3: mov    edx,0x1
    0x2cdfdb8: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdfdbd: mov    r14,rax
    0x2cdfdc0: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2cdfdc5: mov    rdi,rax
    0x2cdfdc8: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2cdfdcd: mov    edx,eax
    0x2cdfdcf: lea    rax,[rdx*4+0xf]
    0x2cdfdd7: movabs rcx,0x7fffffff0
    0x2cdfde1: and    rcx,rax
    0x2cdfde4: mov    rsi,rsp
    0x2cdfde7: sub    rsi,rcx
    0x2cdfdea: mov    rsp,rsi
    0x2cdfded: lea    rdi,[rbp-0x60]
    0x2cdfdf1: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2cdfdf6: lea    rdi,[rbp-0x28]
    0x2cdfdfa: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfdff: lea    rdi,[rbp-0x20]
    0x2cdfe03: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfe08: lea    rsi,[rbp-0x28]
    0x2cdfe0c: lea    rdx,[rbp-0x20]
    0x2cdfe10: mov    rdi,rbx
    0x2cdfe13: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2cdfe18: test   al,al
    0x2cdfe1a: je     2cdfe4c
    0x2cdfe1c: lea    rdi,[rbp-0x38]
    0x2cdfe20: lea    rsi,[rbp-0x28]
    0x2cdfe24: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfe29: lea    rdi,[rbp-0x30]
    0x2cdfe2d: lea    rsi,[rbp-0x20]
    0x2cdfe31: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdfe36: lea    rsi,[rbp-0x38]
    0x2cdfe3a: lea    rdx,[rbp-0x30]
    0x2cdfe3e: lea    rcx,[rbp-0x60]
    0x2cdfe42: mov    rdi,r14
    0x2cdfe45: call   1e1d560 <GameCore::Trade::Manager::CalculateOriginYieldsFromPotentialRoute(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x2cdfe4a: jmp    2cdfe73
    0x2cdfe4c: lea    rdi,[rbp-0x60]
    0x2cdfe50: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2cdfe55: mov    r14d,eax
    0x2cdfe58: lea    rdi,[rbp-0x18]
    0x2cdfe5c: xor    esi,esi
    0x2cdfe5e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cdfe63: lea    rdi,[rbp-0x60]
    0x2cdfe67: lea    rdx,[rbp-0x18]
    0x2cdfe6b: mov    esi,r14d
    0x2cdfe6e: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2cdfe73: lea    rsi,[rbp-0x60]
    0x2cdfe77: mov    rdi,rbx
    0x2cdfe7a: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2cdfe7f: lea    rdi,[rbp-0x60]
    0x2cdfe83: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2cdfe88: mov    eax,0x1
    0x2cdfe8d: lea    rsp,[rbp-0x10]
    0x2cdfe91: pop    rbx
    0x2cdfe92: pop    r14
    0x2cdfe94: pop    rbp
    0x2cdfe95: ret
    0x2cdfe96: jmp    2cdfe9c
    0x2cdfe98: jmp    2cdfe9c
    0x2cdfe9a: jmp    2cdfe9c
    0x2cdfe9c: mov    rbx,rax
    0x2cdfe9f: lea    rdi,[rbp-0x60]
    0x2cdfea3: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2cdfea8: mov    rdi,rbx
    0x2cdfeab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cdfda0";
}
// XP2 pending 0x2cdfeb0
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x2cdfeb0: push   rbp
    0x2cdfeb1: push   r15
    0x2cdfeb3: push   r14
    0x2cdfeb5: push   r13
    0x2cdfeb7: push   r12
    0x2cdfeb9: push   rbx
    0x2cdfeba: sub    rsp,0x28
    0x2cdfebe: mov    r12,rdi
    0x2cdfec1: mov    esi,0x1
    0x2cdfec6: mov    edx,0x1
    0x2cdfecb: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdfed0: mov    r14,rax
    0x2cdfed3: lea    r15,[rsp+0x10]
    0x2cdfed8: mov    rdi,r15
    0x2cdfedb: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfee0: lea    rbx,[rsp+0x8]
    0x2cdfee5: mov    rdi,rbx
    0x2cdfee8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdfeed: mov    rdi,r12
    0x2cdfef0: mov    rsi,r15
    0x2cdfef3: mov    rdx,rbx
    0x2cdfef6: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2cdfefb: test   al,al
    0x2cdfefd: je     2cdff57
    0x2cdfeff: mov    esi,0x6
    0x2cdff04: mov    rdi,r12
    0x2cdff07: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdff0c: mov    ebx,eax
    0x2cdff0e: lea    r15,[rsp+0x20]
    0x2cdff13: lea    rsi,[rsp+0x10]
    0x2cdff18: mov    rdi,r15
    0x2cdff1b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdff20: lea    r13,[rsp+0x18]
    0x2cdff25: lea    rsi,[rsp+0x8]
    0x2cdff2a: mov    rdi,r13
    0x2cdff2d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cdff32: mov    rbp,rsp
    0x2cdff35: mov    rdi,rbp
    0x2cdff38: mov    rsi,r14
    0x2cdff3b: mov    rdx,r15
    0x2cdff3e: mov    rcx,r13
    0x2cdff41: mov    r8d,ebx
    0x2cdff44: call   1f2c120 <GameCore::Trade::Manager::CalculateDestinationYieldFromPotentialRoute(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2cdff49: mov    rdi,rbp
    0x2cdff4c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cdff51: cvtss2sd xmm0,xmm0
    0x2cdff55: jmp    2cdff5a
    0x2cdff57: xorps  xmm0,xmm0
    0x2cdff5a: mov    rdi,r12
    0x2cdff5d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cdff62: mov    eax,0x1
    0x2cdff67: add    rsp,0x28
    0x2cdff6b: pop    rbx
    0x2cdff6c: pop    r12
    0x2cdff6e: pop    r13
    0x2cdff70: pop    r14
    0x2cdff72: pop    r15
    0x2cdff74: pop    rbp
    0x2cdff75: ret
    */
    throw "TODO: reconstruct 0x2cdfeb0";
}
// XP2 pending 0x2cdff80
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x2cdff80: push   rbp
    0x2cdff81: mov    rbp,rsp
    0x2cdff84: push   r14
    0x2cdff86: push   rbx
    0x2cdff87: sub    rsp,0x50
    0x2cdff8b: mov    rbx,rdi
    0x2cdff8e: mov    esi,0x1
    0x2cdff93: mov    edx,0x1
    0x2cdff98: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdff9d: mov    r14,rax
    0x2cdffa0: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2cdffa5: mov    rdi,rax
    0x2cdffa8: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2cdffad: mov    edx,eax
    0x2cdffaf: lea    rax,[rdx*4+0xf]
    0x2cdffb7: movabs rcx,0x7fffffff0
    0x2cdffc1: and    rcx,rax
    0x2cdffc4: mov    rsi,rsp
    0x2cdffc7: sub    rsi,rcx
    0x2cdffca: mov    rsp,rsi
    0x2cdffcd: lea    rdi,[rbp-0x60]
    0x2cdffd1: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2cdffd6: lea    rdi,[rbp-0x28]
    0x2cdffda: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdffdf: lea    rdi,[rbp-0x20]
    0x2cdffe3: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2cdffe8: lea    rsi,[rbp-0x28]
    0x2cdffec: lea    rdx,[rbp-0x20]
    0x2cdfff0: mov    rdi,rbx
    0x2cdfff3: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2cdfff8: test   al,al
    0x2cdfffa: je     2ce002c
    0x2cdfffc: lea    rdi,[rbp-0x38]
    0x2ce0000: lea    rsi,[rbp-0x28]
    0x2ce0004: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0009: lea    rdi,[rbp-0x30]
    0x2ce000d: lea    rsi,[rbp-0x20]
    0x2ce0011: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0016: lea    rsi,[rbp-0x38]
    0x2ce001a: lea    rdx,[rbp-0x30]
    0x2ce001e: lea    rcx,[rbp-0x60]
    0x2ce0022: mov    rdi,r14
    0x2ce0025: call   1f10f30 <GameCore::Trade::Manager::CalculateDestinationYieldsFromPotentialRoute(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x2ce002a: jmp    2ce0053
    0x2ce002c: lea    rdi,[rbp-0x60]
    0x2ce0030: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce0035: mov    r14d,eax
    0x2ce0038: lea    rdi,[rbp-0x18]
    0x2ce003c: xor    esi,esi
    0x2ce003e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ce0043: lea    rdi,[rbp-0x60]
    0x2ce0047: lea    rdx,[rbp-0x18]
    0x2ce004b: mov    esi,r14d
    0x2ce004e: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2ce0053: lea    rsi,[rbp-0x60]
    0x2ce0057: mov    rdi,rbx
    0x2ce005a: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2ce005f: lea    rdi,[rbp-0x60]
    0x2ce0063: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0068: mov    eax,0x1
    0x2ce006d: lea    rsp,[rbp-0x10]
    0x2ce0071: pop    rbx
    0x2ce0072: pop    r14
    0x2ce0074: pop    rbp
    0x2ce0075: ret
    0x2ce0076: jmp    2ce007c
    0x2ce0078: jmp    2ce007c
    0x2ce007a: jmp    2ce007c
    0x2ce007c: mov    rbx,rax
    0x2ce007f: lea    rdi,[rbp-0x60]
    0x2ce0083: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0088: mov    rdi,rbx
    0x2ce008b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cdff80";
}
// XP2 pending 0x2ce0090
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x2ce0090: push   rbp
    0x2ce0091: push   r15
    0x2ce0093: push   r14
    0x2ce0095: push   r13
    0x2ce0097: push   r12
    0x2ce0099: push   rbx
    0x2ce009a: sub    rsp,0x28
    0x2ce009e: mov    rbx,rdi
    0x2ce00a1: mov    esi,0x1
    0x2ce00a6: mov    edx,0x1
    0x2ce00ab: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce00b0: mov    r14,rax
    0x2ce00b3: lea    r15,[rsp+0x18]
    0x2ce00b8: mov    rdi,r15
    0x2ce00bb: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce00c0: lea    r12,[rsp+0x10]
    0x2ce00c5: mov    rdi,r12
    0x2ce00c8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce00cd: mov    rdi,rbx
    0x2ce00d0: mov    rsi,r15
    0x2ce00d3: mov    rdx,r12
    0x2ce00d6: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce00db: test   al,al
    0x2ce00dd: je     2ce0147
    0x2ce00df: mov    esi,0x6
    0x2ce00e4: mov    rdi,rbx
    0x2ce00e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce00ec: mov    r15d,eax
    0x2ce00ef: mov    esi,0x7
    0x2ce00f4: mov    rdi,rbx
    0x2ce00f7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce00fc: mov    ebp,eax
    0x2ce00fe: mov    rdi,rsp
    0x2ce0101: lea    rsi,[rsp+0x18]
    0x2ce0106: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce010b: lea    r13,[rsp+0x20]
    0x2ce0110: lea    rsi,[rsp+0x10]
    0x2ce0115: mov    rdi,r13
    0x2ce0118: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce011d: lea    r12,[rsp+0x8]
    0x2ce0122: mov    rdi,r12
    0x2ce0125: mov    rsi,r14
    0x2ce0128: mov    rdx,rsp
    0x2ce012b: mov    rcx,r13
    0x2ce012e: mov    r8d,r15d
    0x2ce0131: mov    r9d,ebp
    0x2ce0134: call   1e0cf40 <GameCore::Trade::Manager::CalculateOriginYieldFromAttachingResource(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes) const@plt>
    0x2ce0139: mov    rdi,r12
    0x2ce013c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0141: cvtss2sd xmm0,xmm0
    0x2ce0145: jmp    2ce014a
    0x2ce0147: xorps  xmm0,xmm0
    0x2ce014a: mov    rdi,rbx
    0x2ce014d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0152: mov    eax,0x1
    0x2ce0157: add    rsp,0x28
    0x2ce015b: pop    rbx
    0x2ce015c: pop    r12
    0x2ce015e: pop    r13
    0x2ce0160: pop    r14
    0x2ce0162: pop    r15
    0x2ce0164: pop    rbp
    0x2ce0165: ret
    */
    throw "TODO: reconstruct 0x2ce0090";
}
// XP2 pending 0x2ce0170
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x2ce0170: push   rbp
    0x2ce0171: mov    rbp,rsp
    0x2ce0174: push   r15
    0x2ce0176: push   r14
    0x2ce0178: push   rbx
    0x2ce0179: sub    rsp,0x58
    0x2ce017d: mov    rbx,rdi
    0x2ce0180: mov    esi,0x1
    0x2ce0185: mov    edx,0x1
    0x2ce018a: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce018f: mov    r14,rax
    0x2ce0192: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2ce0197: mov    rdi,rax
    0x2ce019a: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2ce019f: mov    edx,eax
    0x2ce01a1: lea    rax,[rdx*4+0xf]
    0x2ce01a9: movabs rcx,0x7fffffff0
    0x2ce01b3: and    rcx,rax
    0x2ce01b6: mov    rsi,rsp
    0x2ce01b9: sub    rsi,rcx
    0x2ce01bc: mov    rsp,rsi
    0x2ce01bf: lea    rdi,[rbp-0x68]
    0x2ce01c3: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2ce01c8: lea    rdi,[rbp-0x30]
    0x2ce01cc: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce01d1: lea    rdi,[rbp-0x28]
    0x2ce01d5: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce01da: lea    rsi,[rbp-0x30]
    0x2ce01de: lea    rdx,[rbp-0x28]
    0x2ce01e2: mov    rdi,rbx
    0x2ce01e5: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce01ea: test   al,al
    0x2ce01ec: je     2ce0231
    0x2ce01ee: mov    esi,0x6
    0x2ce01f3: mov    rdi,rbx
    0x2ce01f6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce01fb: mov    r15d,eax
    0x2ce01fe: lea    rdi,[rbp-0x40]
    0x2ce0202: lea    rsi,[rbp-0x30]
    0x2ce0206: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce020b: lea    rdi,[rbp-0x38]
    0x2ce020f: lea    rsi,[rbp-0x28]
    0x2ce0213: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0218: lea    rsi,[rbp-0x40]
    0x2ce021c: lea    rdx,[rbp-0x38]
    0x2ce0220: lea    rcx,[rbp-0x68]
    0x2ce0224: mov    rdi,r14
    0x2ce0227: mov    r8d,r15d
    0x2ce022a: call   1f44cd0 <GameCore::Trade::Manager::CalculateOriginYieldsFromAttachingResource(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const@plt>
    0x2ce022f: jmp    2ce0258
    0x2ce0231: lea    rdi,[rbp-0x68]
    0x2ce0235: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce023a: mov    r14d,eax
    0x2ce023d: lea    rdi,[rbp-0x20]
    0x2ce0241: xor    esi,esi
    0x2ce0243: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ce0248: lea    rdi,[rbp-0x68]
    0x2ce024c: lea    rdx,[rbp-0x20]
    0x2ce0250: mov    esi,r14d
    0x2ce0253: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2ce0258: lea    rsi,[rbp-0x68]
    0x2ce025c: mov    rdi,rbx
    0x2ce025f: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2ce0264: lea    rdi,[rbp-0x68]
    0x2ce0268: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce026d: mov    eax,0x1
    0x2ce0272: lea    rsp,[rbp-0x18]
    0x2ce0276: pop    rbx
    0x2ce0277: pop    r14
    0x2ce0279: pop    r15
    0x2ce027b: pop    rbp
    0x2ce027c: ret
    0x2ce027d: jmp    2ce0285
    0x2ce027f: jmp    2ce0285
    0x2ce0281: jmp    2ce0285
    0x2ce0283: jmp    2ce0285
    0x2ce0285: mov    rbx,rax
    0x2ce0288: lea    rdi,[rbp-0x68]
    0x2ce028c: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0291: mov    rdi,rbx
    0x2ce0294: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce0170";
}
// XP2 pending 0x2ce02a0
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x2ce02a0: push   rbp
    0x2ce02a1: push   r15
    0x2ce02a3: push   r14
    0x2ce02a5: push   r13
    0x2ce02a7: push   r12
    0x2ce02a9: push   rbx
    0x2ce02aa: sub    rsp,0x28
    0x2ce02ae: mov    rbx,rdi
    0x2ce02b1: mov    esi,0x1
    0x2ce02b6: mov    edx,0x1
    0x2ce02bb: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce02c0: mov    r14,rax
    0x2ce02c3: lea    r15,[rsp+0x18]
    0x2ce02c8: mov    rdi,r15
    0x2ce02cb: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce02d0: lea    r12,[rsp+0x10]
    0x2ce02d5: mov    rdi,r12
    0x2ce02d8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce02dd: mov    rdi,rbx
    0x2ce02e0: mov    rsi,r15
    0x2ce02e3: mov    rdx,r12
    0x2ce02e6: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce02eb: test   al,al
    0x2ce02ed: je     2ce0357
    0x2ce02ef: mov    esi,0x6
    0x2ce02f4: mov    rdi,rbx
    0x2ce02f7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce02fc: mov    r15d,eax
    0x2ce02ff: mov    esi,0x7
    0x2ce0304: mov    rdi,rbx
    0x2ce0307: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce030c: mov    ebp,eax
    0x2ce030e: mov    rdi,rsp
    0x2ce0311: lea    rsi,[rsp+0x18]
    0x2ce0316: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce031b: lea    r13,[rsp+0x20]
    0x2ce0320: lea    rsi,[rsp+0x10]
    0x2ce0325: mov    rdi,r13
    0x2ce0328: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce032d: lea    r12,[rsp+0x8]
    0x2ce0332: mov    rdi,r12
    0x2ce0335: mov    rsi,r14
    0x2ce0338: mov    rdx,rsp
    0x2ce033b: mov    rcx,r13
    0x2ce033e: mov    r8d,r15d
    0x2ce0341: mov    r9d,ebp
    0x2ce0344: call   1e0c8c0 <GameCore::Trade::Manager::CalculateDestinationYieldFromAttachingResource(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes) const@plt>
    0x2ce0349: mov    rdi,r12
    0x2ce034c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0351: cvtss2sd xmm0,xmm0
    0x2ce0355: jmp    2ce035a
    0x2ce0357: xorps  xmm0,xmm0
    0x2ce035a: mov    rdi,rbx
    0x2ce035d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0362: mov    eax,0x1
    0x2ce0367: add    rsp,0x28
    0x2ce036b: pop    rbx
    0x2ce036c: pop    r12
    0x2ce036e: pop    r13
    0x2ce0370: pop    r14
    0x2ce0372: pop    r15
    0x2ce0374: pop    rbp
    0x2ce0375: ret
    */
    throw "TODO: reconstruct 0x2ce02a0";
}
// XP2 pending 0x2ce0380
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x2ce0380: push   rbp
    0x2ce0381: mov    rbp,rsp
    0x2ce0384: push   r15
    0x2ce0386: push   r14
    0x2ce0388: push   rbx
    0x2ce0389: sub    rsp,0x58
    0x2ce038d: mov    rbx,rdi
    0x2ce0390: mov    esi,0x1
    0x2ce0395: mov    edx,0x1
    0x2ce039a: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce039f: mov    r14,rax
    0x2ce03a2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2ce03a7: mov    rdi,rax
    0x2ce03aa: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2ce03af: mov    edx,eax
    0x2ce03b1: lea    rax,[rdx*4+0xf]
    0x2ce03b9: movabs rcx,0x7fffffff0
    0x2ce03c3: and    rcx,rax
    0x2ce03c6: mov    rsi,rsp
    0x2ce03c9: sub    rsi,rcx
    0x2ce03cc: mov    rsp,rsi
    0x2ce03cf: lea    rdi,[rbp-0x68]
    0x2ce03d3: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2ce03d8: lea    rdi,[rbp-0x30]
    0x2ce03dc: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce03e1: lea    rdi,[rbp-0x28]
    0x2ce03e5: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce03ea: lea    rsi,[rbp-0x30]
    0x2ce03ee: lea    rdx,[rbp-0x28]
    0x2ce03f2: mov    rdi,rbx
    0x2ce03f5: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce03fa: test   al,al
    0x2ce03fc: je     2ce0441
    0x2ce03fe: mov    esi,0x6
    0x2ce0403: mov    rdi,rbx
    0x2ce0406: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce040b: mov    r15d,eax
    0x2ce040e: lea    rdi,[rbp-0x40]
    0x2ce0412: lea    rsi,[rbp-0x30]
    0x2ce0416: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce041b: lea    rdi,[rbp-0x38]
    0x2ce041f: lea    rsi,[rbp-0x28]
    0x2ce0423: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0428: lea    rsi,[rbp-0x40]
    0x2ce042c: lea    rdx,[rbp-0x38]
    0x2ce0430: lea    rcx,[rbp-0x68]
    0x2ce0434: mov    rdi,r14
    0x2ce0437: mov    r8d,r15d
    0x2ce043a: call   1f56290 <GameCore::Trade::Manager::CalculateDestinationYieldsFromAttachingResource(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const@plt>
    0x2ce043f: jmp    2ce0468
    0x2ce0441: lea    rdi,[rbp-0x68]
    0x2ce0445: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce044a: mov    r14d,eax
    0x2ce044d: lea    rdi,[rbp-0x20]
    0x2ce0451: xor    esi,esi
    0x2ce0453: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ce0458: lea    rdi,[rbp-0x68]
    0x2ce045c: lea    rdx,[rbp-0x20]
    0x2ce0460: mov    esi,r14d
    0x2ce0463: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2ce0468: lea    rsi,[rbp-0x68]
    0x2ce046c: mov    rdi,rbx
    0x2ce046f: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2ce0474: lea    rdi,[rbp-0x68]
    0x2ce0478: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce047d: mov    eax,0x1
    0x2ce0482: lea    rsp,[rbp-0x18]
    0x2ce0486: pop    rbx
    0x2ce0487: pop    r14
    0x2ce0489: pop    r15
    0x2ce048b: pop    rbp
    0x2ce048c: ret
    0x2ce048d: jmp    2ce0495
    0x2ce048f: jmp    2ce0495
    0x2ce0491: jmp    2ce0495
    0x2ce0493: jmp    2ce0495
    0x2ce0495: mov    rbx,rax
    0x2ce0498: lea    rdi,[rbp-0x68]
    0x2ce049c: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce04a1: mov    rdi,rbx
    0x2ce04a4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce0380";
}
// XP2 pending 0x2ce04b0
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldFromPath(lua_State * L) {
    /* XP2 assembly
    0x2ce04b0: push   rbp
    0x2ce04b1: push   r15
    0x2ce04b3: push   r14
    0x2ce04b5: push   r13
    0x2ce04b7: push   r12
    0x2ce04b9: push   rbx
    0x2ce04ba: sub    rsp,0x28
    0x2ce04be: mov    r12,rdi
    0x2ce04c1: mov    esi,0x1
    0x2ce04c6: mov    edx,0x1
    0x2ce04cb: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce04d0: mov    r14,rax
    0x2ce04d3: lea    r15,[rsp+0x10]
    0x2ce04d8: mov    rdi,r15
    0x2ce04db: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce04e0: lea    rbx,[rsp+0x8]
    0x2ce04e5: mov    rdi,rbx
    0x2ce04e8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce04ed: mov    rdi,r12
    0x2ce04f0: mov    rsi,r15
    0x2ce04f3: mov    rdx,rbx
    0x2ce04f6: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce04fb: test   al,al
    0x2ce04fd: je     2ce0557
    0x2ce04ff: mov    esi,0x6
    0x2ce0504: mov    rdi,r12
    0x2ce0507: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce050c: mov    ebx,eax
    0x2ce050e: lea    r15,[rsp+0x20]
    0x2ce0513: lea    rsi,[rsp+0x10]
    0x2ce0518: mov    rdi,r15
    0x2ce051b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0520: lea    r13,[rsp+0x18]
    0x2ce0525: lea    rsi,[rsp+0x8]
    0x2ce052a: mov    rdi,r13
    0x2ce052d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0532: mov    rbp,rsp
    0x2ce0535: mov    rdi,rbp
    0x2ce0538: mov    rsi,r14
    0x2ce053b: mov    rdx,r15
    0x2ce053e: mov    rcx,r13
    0x2ce0541: mov    r8d,ebx
    0x2ce0544: call   1e05a70 <GameCore::Trade::Manager::CalculateOriginYieldFromPath(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2ce0549: mov    rdi,rbp
    0x2ce054c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0551: cvtss2sd xmm0,xmm0
    0x2ce0555: jmp    2ce055a
    0x2ce0557: xorps  xmm0,xmm0
    0x2ce055a: mov    rdi,r12
    0x2ce055d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0562: mov    eax,0x1
    0x2ce0567: add    rsp,0x28
    0x2ce056b: pop    rbx
    0x2ce056c: pop    r12
    0x2ce056e: pop    r13
    0x2ce0570: pop    r14
    0x2ce0572: pop    r15
    0x2ce0574: pop    rbp
    0x2ce0575: ret
    */
    throw "TODO: reconstruct 0x2ce04b0";
}
// XP2 pending 0x2ce0580
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromPath(lua_State * L) {
    /* XP2 assembly
    0x2ce0580: push   rbp
    0x2ce0581: mov    rbp,rsp
    0x2ce0584: push   r14
    0x2ce0586: push   rbx
    0x2ce0587: sub    rsp,0x50
    0x2ce058b: mov    rbx,rdi
    0x2ce058e: mov    esi,0x1
    0x2ce0593: mov    edx,0x1
    0x2ce0598: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce059d: mov    r14,rax
    0x2ce05a0: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2ce05a5: mov    rdi,rax
    0x2ce05a8: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2ce05ad: mov    edx,eax
    0x2ce05af: lea    rax,[rdx*4+0xf]
    0x2ce05b7: movabs rcx,0x7fffffff0
    0x2ce05c1: and    rcx,rax
    0x2ce05c4: mov    rsi,rsp
    0x2ce05c7: sub    rsi,rcx
    0x2ce05ca: mov    rsp,rsi
    0x2ce05cd: lea    rdi,[rbp-0x60]
    0x2ce05d1: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2ce05d6: lea    rdi,[rbp-0x28]
    0x2ce05da: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce05df: lea    rdi,[rbp-0x20]
    0x2ce05e3: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce05e8: lea    rsi,[rbp-0x28]
    0x2ce05ec: lea    rdx,[rbp-0x20]
    0x2ce05f0: mov    rdi,rbx
    0x2ce05f3: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce05f8: test   al,al
    0x2ce05fa: je     2ce062c
    0x2ce05fc: lea    rdi,[rbp-0x38]
    0x2ce0600: lea    rsi,[rbp-0x28]
    0x2ce0604: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0609: lea    rdi,[rbp-0x30]
    0x2ce060d: lea    rsi,[rbp-0x20]
    0x2ce0611: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0616: lea    rsi,[rbp-0x38]
    0x2ce061a: lea    rdx,[rbp-0x30]
    0x2ce061e: lea    rcx,[rbp-0x60]
    0x2ce0622: mov    rdi,r14
    0x2ce0625: call   1eb58d0 <GameCore::Trade::Manager::CalculateOriginYieldsFromPath(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x2ce062a: jmp    2ce0653
    0x2ce062c: lea    rdi,[rbp-0x60]
    0x2ce0630: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce0635: mov    r14d,eax
    0x2ce0638: lea    rdi,[rbp-0x18]
    0x2ce063c: xor    esi,esi
    0x2ce063e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ce0643: lea    rdi,[rbp-0x60]
    0x2ce0647: lea    rdx,[rbp-0x18]
    0x2ce064b: mov    esi,r14d
    0x2ce064e: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2ce0653: lea    rsi,[rbp-0x60]
    0x2ce0657: mov    rdi,rbx
    0x2ce065a: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2ce065f: lea    rdi,[rbp-0x60]
    0x2ce0663: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0668: mov    eax,0x1
    0x2ce066d: lea    rsp,[rbp-0x10]
    0x2ce0671: pop    rbx
    0x2ce0672: pop    r14
    0x2ce0674: pop    rbp
    0x2ce0675: ret
    0x2ce0676: jmp    2ce067c
    0x2ce0678: jmp    2ce067c
    0x2ce067a: jmp    2ce067c
    0x2ce067c: mov    rbx,rax
    0x2ce067f: lea    rdi,[rbp-0x60]
    0x2ce0683: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0688: mov    rdi,rbx
    0x2ce068b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce0580";
}
// XP2 pending 0x2ce0690
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromPath(lua_State * L) {
    /* XP2 assembly
    0x2ce0690: push   rbp
    0x2ce0691: push   r15
    0x2ce0693: push   r14
    0x2ce0695: push   r13
    0x2ce0697: push   r12
    0x2ce0699: push   rbx
    0x2ce069a: sub    rsp,0x28
    0x2ce069e: mov    r12,rdi
    0x2ce06a1: mov    esi,0x1
    0x2ce06a6: mov    edx,0x1
    0x2ce06ab: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce06b0: mov    r14,rax
    0x2ce06b3: lea    r15,[rsp+0x10]
    0x2ce06b8: mov    rdi,r15
    0x2ce06bb: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce06c0: lea    rbx,[rsp+0x8]
    0x2ce06c5: mov    rdi,rbx
    0x2ce06c8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce06cd: mov    rdi,r12
    0x2ce06d0: mov    rsi,r15
    0x2ce06d3: mov    rdx,rbx
    0x2ce06d6: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce06db: test   al,al
    0x2ce06dd: je     2ce0737
    0x2ce06df: mov    esi,0x6
    0x2ce06e4: mov    rdi,r12
    0x2ce06e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce06ec: mov    ebx,eax
    0x2ce06ee: lea    r15,[rsp+0x20]
    0x2ce06f3: lea    rsi,[rsp+0x10]
    0x2ce06f8: mov    rdi,r15
    0x2ce06fb: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0700: lea    r13,[rsp+0x18]
    0x2ce0705: lea    rsi,[rsp+0x8]
    0x2ce070a: mov    rdi,r13
    0x2ce070d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0712: mov    rbp,rsp
    0x2ce0715: mov    rdi,rbp
    0x2ce0718: mov    rsi,r14
    0x2ce071b: mov    rdx,r15
    0x2ce071e: mov    rcx,r13
    0x2ce0721: mov    r8d,ebx
    0x2ce0724: call   1f55730 <GameCore::Trade::Manager::CalculateDestinationYieldFromPath(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2ce0729: mov    rdi,rbp
    0x2ce072c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0731: cvtss2sd xmm0,xmm0
    0x2ce0735: jmp    2ce073a
    0x2ce0737: xorps  xmm0,xmm0
    0x2ce073a: mov    rdi,r12
    0x2ce073d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0742: mov    eax,0x1
    0x2ce0747: add    rsp,0x28
    0x2ce074b: pop    rbx
    0x2ce074c: pop    r12
    0x2ce074e: pop    r13
    0x2ce0750: pop    r14
    0x2ce0752: pop    r15
    0x2ce0754: pop    rbp
    0x2ce0755: ret
    */
    throw "TODO: reconstruct 0x2ce0690";
}
// XP2 pending 0x2ce0760
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromPath(lua_State * L) {
    /* XP2 assembly
    0x2ce0760: push   rbp
    0x2ce0761: mov    rbp,rsp
    0x2ce0764: push   r14
    0x2ce0766: push   rbx
    0x2ce0767: sub    rsp,0x50
    0x2ce076b: mov    rbx,rdi
    0x2ce076e: mov    esi,0x1
    0x2ce0773: mov    edx,0x1
    0x2ce0778: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce077d: mov    r14,rax
    0x2ce0780: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2ce0785: mov    rdi,rax
    0x2ce0788: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2ce078d: mov    edx,eax
    0x2ce078f: lea    rax,[rdx*4+0xf]
    0x2ce0797: movabs rcx,0x7fffffff0
    0x2ce07a1: and    rcx,rax
    0x2ce07a4: mov    rsi,rsp
    0x2ce07a7: sub    rsi,rcx
    0x2ce07aa: mov    rsp,rsi
    0x2ce07ad: lea    rdi,[rbp-0x60]
    0x2ce07b1: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2ce07b6: lea    rdi,[rbp-0x28]
    0x2ce07ba: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce07bf: lea    rdi,[rbp-0x20]
    0x2ce07c3: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce07c8: lea    rsi,[rbp-0x28]
    0x2ce07cc: lea    rdx,[rbp-0x20]
    0x2ce07d0: mov    rdi,rbx
    0x2ce07d3: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce07d8: test   al,al
    0x2ce07da: je     2ce080c
    0x2ce07dc: lea    rdi,[rbp-0x38]
    0x2ce07e0: lea    rsi,[rbp-0x28]
    0x2ce07e4: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce07e9: lea    rdi,[rbp-0x30]
    0x2ce07ed: lea    rsi,[rbp-0x20]
    0x2ce07f1: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce07f6: lea    rsi,[rbp-0x38]
    0x2ce07fa: lea    rdx,[rbp-0x30]
    0x2ce07fe: lea    rcx,[rbp-0x60]
    0x2ce0802: mov    rdi,r14
    0x2ce0805: call   1f75eb0 <GameCore::Trade::Manager::CalculateDestinationYieldsFromPath(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x2ce080a: jmp    2ce0833
    0x2ce080c: lea    rdi,[rbp-0x60]
    0x2ce0810: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce0815: mov    r14d,eax
    0x2ce0818: lea    rdi,[rbp-0x18]
    0x2ce081c: xor    esi,esi
    0x2ce081e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ce0823: lea    rdi,[rbp-0x60]
    0x2ce0827: lea    rdx,[rbp-0x18]
    0x2ce082b: mov    esi,r14d
    0x2ce082e: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2ce0833: lea    rsi,[rbp-0x60]
    0x2ce0837: mov    rdi,rbx
    0x2ce083a: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2ce083f: lea    rdi,[rbp-0x60]
    0x2ce0843: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0848: mov    eax,0x1
    0x2ce084d: lea    rsp,[rbp-0x10]
    0x2ce0851: pop    rbx
    0x2ce0852: pop    r14
    0x2ce0854: pop    rbp
    0x2ce0855: ret
    0x2ce0856: jmp    2ce085c
    0x2ce0858: jmp    2ce085c
    0x2ce085a: jmp    2ce085c
    0x2ce085c: mov    rbx,rax
    0x2ce085f: lea    rdi,[rbp-0x60]
    0x2ce0863: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0868: mov    rdi,rbx
    0x2ce086b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce0760";
}
// XP2 pending 0x2ce0870
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x2ce0870: push   rbp
    0x2ce0871: push   r15
    0x2ce0873: push   r14
    0x2ce0875: push   r13
    0x2ce0877: push   r12
    0x2ce0879: push   rbx
    0x2ce087a: sub    rsp,0x38
    0x2ce087e: mov    r12,rdi
    0x2ce0881: mov    esi,0x1
    0x2ce0886: mov    edx,0x1
    0x2ce088b: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce0890: mov    r14,rax
    0x2ce0893: lea    r15,[rsp+0x28]
    0x2ce0898: mov    rdi,r15
    0x2ce089b: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce08a0: lea    rbx,[rsp+0x20]
    0x2ce08a5: mov    rdi,rbx
    0x2ce08a8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce08ad: mov    rdi,r12
    0x2ce08b0: mov    rsi,r15
    0x2ce08b3: mov    rdx,rbx
    0x2ce08b6: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce08bb: test   al,al
    0x2ce08bd: je     2ce0932
    0x2ce08bf: mov    esi,0x6
    0x2ce08c4: mov    rdi,r12
    0x2ce08c7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce08cc: mov    r13d,eax
    0x2ce08cf: mov    esi,0x7
    0x2ce08d4: mov    rdi,r12
    0x2ce08d7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce08dc: mov    ebp,eax
    0x2ce08de: lea    rdi,[rsp+0x10]
    0x2ce08e3: lea    rsi,[rsp+0x28]
    0x2ce08e8: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce08ed: lea    rbx,[rsp+0x30]
    0x2ce08f2: lea    rsi,[rsp+0x20]
    0x2ce08f7: mov    rdi,rbx
    0x2ce08fa: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce08ff: mov    DWORD PTR [rsp],0x1
    0x2ce0906: lea    r15,[rsp+0x18]
    0x2ce090b: mov    rdi,r15
    0x2ce090e: mov    rsi,r14
    0x2ce0911: lea    rdx,[rsp+0x10]
    0x2ce0916: mov    rcx,rbx
    0x2ce0919: mov    r8d,r13d
    0x2ce091c: mov    r9d,ebp
    0x2ce091f: call   1f7a920 <GameCore::Trade::Manager::CalculateOriginYieldFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes, bool)@plt>
    0x2ce0924: mov    rdi,r15
    0x2ce0927: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce092c: cvtss2sd xmm0,xmm0
    0x2ce0930: jmp    2ce0935
    0x2ce0932: xorps  xmm0,xmm0
    0x2ce0935: mov    rdi,r12
    0x2ce0938: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce093d: mov    eax,0x1
    0x2ce0942: add    rsp,0x38
    0x2ce0946: pop    rbx
    0x2ce0947: pop    r12
    0x2ce0949: pop    r13
    0x2ce094b: pop    r14
    0x2ce094d: pop    r15
    0x2ce094f: pop    rbp
    0x2ce0950: ret
    */
    throw "TODO: reconstruct 0x2ce0870";
}
// XP2 pending 0x2ce0960
int32 GameCore::Lua::ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x2ce0960: push   rbp
    0x2ce0961: mov    rbp,rsp
    0x2ce0964: push   r15
    0x2ce0966: push   r14
    0x2ce0968: push   rbx
    0x2ce0969: sub    rsp,0x58
    0x2ce096d: mov    rbx,rdi
    0x2ce0970: mov    esi,0x1
    0x2ce0975: mov    edx,0x1
    0x2ce097a: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce097f: mov    r14,rax
    0x2ce0982: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2ce0987: mov    rdi,rax
    0x2ce098a: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2ce098f: mov    edx,eax
    0x2ce0991: lea    rax,[rdx*4+0xf]
    0x2ce0999: movabs rcx,0x7fffffff0
    0x2ce09a3: and    rcx,rax
    0x2ce09a6: mov    rsi,rsp
    0x2ce09a9: sub    rsi,rcx
    0x2ce09ac: mov    rsp,rsi
    0x2ce09af: lea    rdi,[rbp-0x68]
    0x2ce09b3: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2ce09b8: lea    rdi,[rbp-0x30]
    0x2ce09bc: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce09c1: lea    rdi,[rbp-0x28]
    0x2ce09c5: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce09ca: lea    rsi,[rbp-0x30]
    0x2ce09ce: lea    rdx,[rbp-0x28]
    0x2ce09d2: mov    rdi,rbx
    0x2ce09d5: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce09da: test   al,al
    0x2ce09dc: je     2ce0a31
    0x2ce09de: mov    esi,0x6
    0x2ce09e3: mov    rdi,rbx
    0x2ce09e6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce09eb: mov    r15d,eax
    0x2ce09ee: lea    rdi,[rbp-0x40]
    0x2ce09f2: lea    rsi,[rbp-0x30]
    0x2ce09f6: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce09fb: lea    rdi,[rbp-0x38]
    0x2ce09ff: lea    rsi,[rbp-0x28]
    0x2ce0a03: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0a08: sub    rsp,0x8
    0x2ce0a0c: lea    rsi,[rbp-0x40]
    0x2ce0a10: lea    rdx,[rbp-0x38]
    0x2ce0a14: lea    rcx,[rbp-0x68]
    0x2ce0a18: mov    r9d,0x1
    0x2ce0a1e: mov    rdi,r14
    0x2ce0a21: mov    r8d,r15d
    0x2ce0a24: push   0xffffffffffffffff
    0x2ce0a26: call   1f813d0 <GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)@plt>
    0x2ce0a2b: add    rsp,0x10
    0x2ce0a2f: jmp    2ce0a58
    0x2ce0a31: lea    rdi,[rbp-0x68]
    0x2ce0a35: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce0a3a: mov    r14d,eax
    0x2ce0a3d: lea    rdi,[rbp-0x20]
    0x2ce0a41: xor    esi,esi
    0x2ce0a43: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ce0a48: lea    rdi,[rbp-0x68]
    0x2ce0a4c: lea    rdx,[rbp-0x20]
    0x2ce0a50: mov    esi,r14d
    0x2ce0a53: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2ce0a58: lea    rsi,[rbp-0x68]
    0x2ce0a5c: mov    rdi,rbx
    0x2ce0a5f: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2ce0a64: lea    rdi,[rbp-0x68]
    0x2ce0a68: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0a6d: mov    eax,0x1
    0x2ce0a72: lea    rsp,[rbp-0x18]
    0x2ce0a76: pop    rbx
    0x2ce0a77: pop    r14
    0x2ce0a79: pop    r15
    0x2ce0a7b: pop    rbp
    0x2ce0a7c: ret
    0x2ce0a7d: jmp    2ce0a85
    0x2ce0a7f: jmp    2ce0a85
    0x2ce0a81: jmp    2ce0a85
    0x2ce0a83: jmp    2ce0a85
    0x2ce0a85: mov    rbx,rax
    0x2ce0a88: lea    rdi,[rbp-0x68]
    0x2ce0a8c: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0a91: mov    rdi,rbx
    0x2ce0a94: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce0960";
}
// XP2 pending 0x2ce0aa0
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x2ce0aa0: push   rbp
    0x2ce0aa1: push   r15
    0x2ce0aa3: push   r14
    0x2ce0aa5: push   r13
    0x2ce0aa7: push   r12
    0x2ce0aa9: push   rbx
    0x2ce0aaa: sub    rsp,0x38
    0x2ce0aae: mov    r12,rdi
    0x2ce0ab1: mov    esi,0x1
    0x2ce0ab6: mov    edx,0x1
    0x2ce0abb: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce0ac0: mov    r14,rax
    0x2ce0ac3: lea    r15,[rsp+0x28]
    0x2ce0ac8: mov    rdi,r15
    0x2ce0acb: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce0ad0: lea    rbx,[rsp+0x20]
    0x2ce0ad5: mov    rdi,rbx
    0x2ce0ad8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce0add: mov    rdi,r12
    0x2ce0ae0: mov    rsi,r15
    0x2ce0ae3: mov    rdx,rbx
    0x2ce0ae6: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce0aeb: test   al,al
    0x2ce0aed: je     2ce0b62
    0x2ce0aef: mov    esi,0x6
    0x2ce0af4: mov    rdi,r12
    0x2ce0af7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0afc: mov    r13d,eax
    0x2ce0aff: mov    esi,0x7
    0x2ce0b04: mov    rdi,r12
    0x2ce0b07: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0b0c: mov    ebp,eax
    0x2ce0b0e: lea    rdi,[rsp+0x10]
    0x2ce0b13: lea    rsi,[rsp+0x28]
    0x2ce0b18: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0b1d: lea    rbx,[rsp+0x30]
    0x2ce0b22: lea    rsi,[rsp+0x20]
    0x2ce0b27: mov    rdi,rbx
    0x2ce0b2a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0b2f: mov    DWORD PTR [rsp],0x1
    0x2ce0b36: lea    r15,[rsp+0x18]
    0x2ce0b3b: mov    rdi,r15
    0x2ce0b3e: mov    rsi,r14
    0x2ce0b41: lea    rdx,[rsp+0x10]
    0x2ce0b46: mov    rcx,rbx
    0x2ce0b49: mov    r8d,r13d
    0x2ce0b4c: mov    r9d,ebp
    0x2ce0b4f: call   1ee0ba0 <GameCore::Trade::Manager::CalculateDestinationYieldFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes, bool)@plt>
    0x2ce0b54: mov    rdi,r15
    0x2ce0b57: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0b5c: cvtss2sd xmm0,xmm0
    0x2ce0b60: jmp    2ce0b65
    0x2ce0b62: xorps  xmm0,xmm0
    0x2ce0b65: mov    rdi,r12
    0x2ce0b68: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0b6d: mov    eax,0x1
    0x2ce0b72: add    rsp,0x38
    0x2ce0b76: pop    rbx
    0x2ce0b77: pop    r12
    0x2ce0b79: pop    r13
    0x2ce0b7b: pop    r14
    0x2ce0b7d: pop    r15
    0x2ce0b7f: pop    rbp
    0x2ce0b80: ret
    */
    throw "TODO: reconstruct 0x2ce0aa0";
}
// XP2 pending 0x2ce0b90
int32 GameCore::Lua::ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x2ce0b90: push   rbp
    0x2ce0b91: mov    rbp,rsp
    0x2ce0b94: push   r15
    0x2ce0b96: push   r14
    0x2ce0b98: push   rbx
    0x2ce0b99: sub    rsp,0x58
    0x2ce0b9d: mov    rbx,rdi
    0x2ce0ba0: mov    esi,0x1
    0x2ce0ba5: mov    edx,0x1
    0x2ce0baa: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce0baf: mov    r14,rax
    0x2ce0bb2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2ce0bb7: mov    rdi,rax
    0x2ce0bba: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2ce0bbf: mov    edx,eax
    0x2ce0bc1: lea    rax,[rdx*4+0xf]
    0x2ce0bc9: movabs rcx,0x7fffffff0
    0x2ce0bd3: and    rcx,rax
    0x2ce0bd6: mov    rsi,rsp
    0x2ce0bd9: sub    rsi,rcx
    0x2ce0bdc: mov    rsp,rsi
    0x2ce0bdf: lea    rdi,[rbp-0x68]
    0x2ce0be3: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x2ce0be8: lea    rdi,[rbp-0x30]
    0x2ce0bec: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce0bf1: lea    rdi,[rbp-0x28]
    0x2ce0bf5: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce0bfa: lea    rsi,[rbp-0x30]
    0x2ce0bfe: lea    rdx,[rbp-0x28]
    0x2ce0c02: mov    rdi,rbx
    0x2ce0c05: call   2ce0e40 <GameCore::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x2ce0c0a: test   al,al
    0x2ce0c0c: je     2ce0c61
    0x2ce0c0e: mov    esi,0x6
    0x2ce0c13: mov    rdi,rbx
    0x2ce0c16: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0c1b: mov    r15d,eax
    0x2ce0c1e: lea    rdi,[rbp-0x40]
    0x2ce0c22: lea    rsi,[rbp-0x30]
    0x2ce0c26: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0c2b: lea    rdi,[rbp-0x38]
    0x2ce0c2f: lea    rsi,[rbp-0x28]
    0x2ce0c33: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0c38: sub    rsp,0x8
    0x2ce0c3c: lea    rsi,[rbp-0x40]
    0x2ce0c40: lea    rdx,[rbp-0x38]
    0x2ce0c44: lea    rcx,[rbp-0x68]
    0x2ce0c48: mov    r9d,0x1
    0x2ce0c4e: mov    rdi,r14
    0x2ce0c51: mov    r8d,r15d
    0x2ce0c54: push   0xffffffffffffffff
    0x2ce0c56: call   1f8a550 <GameCore::Trade::Manager::CalculateDestinationYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)@plt>
    0x2ce0c5b: add    rsp,0x10
    0x2ce0c5f: jmp    2ce0c88
    0x2ce0c61: lea    rdi,[rbp-0x68]
    0x2ce0c65: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce0c6a: mov    r14d,eax
    0x2ce0c6d: lea    rdi,[rbp-0x20]
    0x2ce0c71: xor    esi,esi
    0x2ce0c73: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ce0c78: lea    rdi,[rbp-0x68]
    0x2ce0c7c: lea    rdx,[rbp-0x20]
    0x2ce0c80: mov    esi,r14d
    0x2ce0c83: call   1f23c00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2ce0c88: lea    rsi,[rbp-0x68]
    0x2ce0c8c: mov    rdi,rbx
    0x2ce0c8f: call   2ce0ec0 <GameCore::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x2ce0c94: lea    rdi,[rbp-0x68]
    0x2ce0c98: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0c9d: mov    eax,0x1
    0x2ce0ca2: lea    rsp,[rbp-0x18]
    0x2ce0ca6: pop    rbx
    0x2ce0ca7: pop    r14
    0x2ce0ca9: pop    r15
    0x2ce0cab: pop    rbp
    0x2ce0cac: ret
    0x2ce0cad: jmp    2ce0cb5
    0x2ce0caf: jmp    2ce0cb5
    0x2ce0cb1: jmp    2ce0cb5
    0x2ce0cb3: jmp    2ce0cb5
    0x2ce0cb5: mov    rbx,rax
    0x2ce0cb8: lea    rdi,[rbp-0x68]
    0x2ce0cbc: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2ce0cc1: mov    rdi,rbx
    0x2ce0cc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce0b90";
}
// XP2 pending 0x2ce0cd0
int32 GameCore::Lua::ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State * L) {
    /* XP2 assembly
    0x2ce0cd0: push   rbp
    0x2ce0cd1: push   r15
    0x2ce0cd3: push   r14
    0x2ce0cd5: push   r12
    0x2ce0cd7: push   rbx
    0x2ce0cd8: sub    rsp,0x20
    0x2ce0cdc: mov    rbx,rdi
    0x2ce0cdf: mov    esi,0x1
    0x2ce0ce4: mov    edx,0x1
    0x2ce0ce9: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce0cee: mov    r14,rax
    0x2ce0cf1: mov    esi,0x2
    0x2ce0cf6: mov    rdi,rbx
    0x2ce0cf9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0cfe: mov    ebp,eax
    0x2ce0d00: mov    esi,0x3
    0x2ce0d05: mov    rdi,rbx
    0x2ce0d08: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0d0d: lea    r15,[rsp+0x18]
    0x2ce0d12: mov    rdi,r15
    0x2ce0d15: mov    esi,ebp
    0x2ce0d17: mov    edx,eax
    0x2ce0d19: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce0d1e: mov    esi,0x4
    0x2ce0d23: mov    rdi,rbx
    0x2ce0d26: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0d2b: mov    ebp,eax
    0x2ce0d2d: lea    r12,[rsp+0x10]
    0x2ce0d32: mov    rdi,r12
    0x2ce0d35: mov    rsi,r15
    0x2ce0d38: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0d3d: lea    r15,[rsp+0x8]
    0x2ce0d42: mov    rdi,r15
    0x2ce0d45: mov    rsi,r14
    0x2ce0d48: mov    rdx,r12
    0x2ce0d4b: mov    ecx,ebp
    0x2ce0d4d: call   1f5c820 <GameCore::Trade::Manager::CalculateYieldFromOutgoingRoutes(GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2ce0d52: mov    rdi,r15
    0x2ce0d55: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0d5a: cvtss2sd xmm0,xmm0
    0x2ce0d5e: mov    rdi,rbx
    0x2ce0d61: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0d66: mov    eax,0x1
    0x2ce0d6b: add    rsp,0x20
    0x2ce0d6f: pop    rbx
    0x2ce0d70: pop    r12
    0x2ce0d72: pop    r14
    0x2ce0d74: pop    r15
    0x2ce0d76: pop    rbp
    0x2ce0d77: ret
    */
    throw "TODO: reconstruct 0x2ce0cd0";
}
// XP2 pending 0x2ce0d80
int32 GameCore::Lua::ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State * L) {
    /* XP2 assembly
    0x2ce0d80: push   rbp
    0x2ce0d81: push   r15
    0x2ce0d83: push   r14
    0x2ce0d85: push   r12
    0x2ce0d87: push   rbx
    0x2ce0d88: sub    rsp,0x20
    0x2ce0d8c: mov    rbx,rdi
    0x2ce0d8f: mov    esi,0x1
    0x2ce0d94: mov    edx,0x1
    0x2ce0d99: call   1ead950 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce0d9e: mov    r14,rax
    0x2ce0da1: mov    esi,0x2
    0x2ce0da6: mov    rdi,rbx
    0x2ce0da9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0dae: mov    ebp,eax
    0x2ce0db0: mov    esi,0x3
    0x2ce0db5: mov    rdi,rbx
    0x2ce0db8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0dbd: lea    r15,[rsp+0x18]
    0x2ce0dc2: mov    rdi,r15
    0x2ce0dc5: mov    esi,ebp
    0x2ce0dc7: mov    edx,eax
    0x2ce0dc9: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce0dce: mov    esi,0x4
    0x2ce0dd3: mov    rdi,rbx
    0x2ce0dd6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0ddb: mov    ebp,eax
    0x2ce0ddd: lea    r12,[rsp+0x10]
    0x2ce0de2: mov    rdi,r12
    0x2ce0de5: mov    rsi,r15
    0x2ce0de8: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2ce0ded: lea    r15,[rsp+0x8]
    0x2ce0df2: mov    rdi,r15
    0x2ce0df5: mov    rsi,r14
    0x2ce0df8: mov    rdx,r12
    0x2ce0dfb: mov    ecx,ebp
    0x2ce0dfd: call   1eafe90 <GameCore::Trade::Manager::CalculateYieldFromIncomingRoutes(GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2ce0e02: mov    rdi,r15
    0x2ce0e05: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0e0a: cvtss2sd xmm0,xmm0
    0x2ce0e0e: mov    rdi,rbx
    0x2ce0e11: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0e16: mov    eax,0x1
    0x2ce0e1b: add    rsp,0x20
    0x2ce0e1f: pop    rbx
    0x2ce0e20: pop    r12
    0x2ce0e22: pop    r14
    0x2ce0e24: pop    r15
    0x2ce0e26: pop    rbp
    0x2ce0e27: ret
    */
    throw "TODO: reconstruct 0x2ce0d80";
}
#endif // XP2 scaffold
