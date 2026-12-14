#include "xp2/GameCore/AI/PlotResourceClassRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f11d0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotResourceClassRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f11d0: push   rbp
    0x20f11d1: push   r14
    0x20f11d3: push   rbx
    0x20f11d4: sub    rsp,0x20
    0x20f11d8: mov    rbp,rsi
    0x20f11db: xorps  xmm0,xmm0
    0x20f11de: movaps XMMWORD PTR [rsp],xmm0
    0x20f11e2: mov    QWORD PTR [rsp+0x10],0x0
    0x20f11eb: lea    rbx,[rip+0xd235fb]        # 2e147ed <std::__1::piecewise_construct+0x58>
    0x20f11f2: mov    rdi,rbx
    0x20f11f5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f11fa: mov    r14,rsp
    0x20f11fd: mov    rdi,r14
    0x20f1200: mov    rsi,rbx
    0x20f1203: mov    rdx,rax
    0x20f1206: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f120b: mov    rdi,rbp
    0x20f120e: mov    rsi,r14
    0x20f1211: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f1216: mov    rbx,rax
    0x20f1219: mov    rdi,rsp
    0x20f121c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1221: mov    rdi,rbp
    0x20f1224: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1229: cmp    rbx,rax
    0x20f122c: je     20f1274
    0x20f122e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1233: mov    ebp,eax
    0x20f1235: lea    rdx,[rip+0xd2355a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f123c: mov    edi,0x10
    0x20f1241: mov    ecx,0x5e4
    0x20f1246: mov    r8d,0x33
    0x20f124c: xor    r9d,r9d
    0x20f124f: mov    esi,ebp
    0x20f1251: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1256: mov    r14,rax
    0x20f1259: mov    rdi,r14
    0x20f125c: call   1f0f110 <GameCore::AI::PlotResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f1261: mov    rax,rbx
    0x20f1264: add    rbx,0x28
    0x20f1268: test   BYTE PTR [rax+0x28],0x1
    0x20f126c: jne    20f1279
    0x20f126e: add    rbx,0x1
    0x20f1272: jmp    20f127d
    0x20f1274: xor    r14d,r14d
    0x20f1277: jmp    20f128c
    0x20f1279: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f127d: mov    rdi,r14
    0x20f1280: add    rdi,0x8
    0x20f1284: mov    rsi,rbx
    0x20f1287: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f128c: mov    rax,r14
    0x20f128f: add    rsp,0x20
    0x20f1293: pop    rbx
    0x20f1294: pop    r14
    0x20f1296: pop    rbp
    0x20f1297: ret
    0x20f1298: mov    rbx,rax
    0x20f129b: lea    rdx,[rip+0xd234f4]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f12a2: mov    ecx,0x5e4
    0x20f12a7: mov    r8d,0x33
    0x20f12ad: xor    r9d,r9d
    0x20f12b0: mov    rdi,r14
    0x20f12b3: mov    esi,ebp
    0x20f12b5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f12ba: mov    rdi,rbx
    0x20f12bd: call   1f76d40 <_Unwind_Resume@plt>
    0x20f12c2: mov    rbx,rax
    0x20f12c5: mov    rdi,rsp
    0x20f12c8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f12cd: mov    rdi,rbx
    0x20f12d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f11d0);
}

// XP2 pending 0x20f12e0
bool PlotResourceClassRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f12e0: push   rbp
    0x20f12e1: push   r15
    0x20f12e3: push   r14
    0x20f12e5: push   r12
    0x20f12e7: push   rbx
    0x20f12e8: sub    rsp,0x10
    0x20f12ec: mov    rbx,rdx
    0x20f12ef: mov    r15,rsi
    0x20f12f2: mov    rdi,QWORD PTR [r15+0x88]
    0x20f12f9: test   rdi,rdi
    0x20f12fc: je     20f1371
    0x20f12fe: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f1303: xor    ebp,ebp
    0x20f1305: test   rbx,rbx
    0x20f1308: je     20f1373
    0x20f130a: cmp    eax,0xffffffff
    0x20f130d: je     20f1373
    0x20f130f: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20f1314: mov    r12,rax
    0x20f1317: add    rbx,0x8
    0x20f131b: lea    rbp,[rsp+0x8]
    0x20f1320: mov    rdi,rbp
    0x20f1323: mov    rsi,rbx
    0x20f1326: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f132b: mov    rdi,rbp
    0x20f132e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f1333: mov    r14,rax
    0x20f1336: mov    rdi,QWORD PTR [r15+0x88]
    0x20f133d: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f1342: mov    rdi,r12
    0x20f1345: mov    esi,eax
    0x20f1347: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x20f134c: mov    rdi,rax
    0x20f134f: call   1e0b9d0 <GameCore::Definition::Resource::GetResourceClassType() const@plt>
    0x20f1354: mov    rdi,r14
    0x20f1357: mov    rsi,rax
    0x20f135a: call   1fb52f0 <strcmp@plt>
    0x20f135f: test   eax,eax
    0x20f1361: sete   bpl
    0x20f1365: lea    rdi,[rsp+0x8]
    0x20f136a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f136f: jmp    20f1373
    0x20f1371: xor    ebp,ebp
    0x20f1373: mov    eax,ebp
    0x20f1375: add    rsp,0x10
    0x20f1379: pop    rbx
    0x20f137a: pop    r12
    0x20f137c: pop    r14
    0x20f137e: pop    r15
    0x20f1380: pop    rbp
    0x20f1381: ret
    0x20f1382: mov    rbx,rax
    0x20f1385: lea    rdi,[rsp+0x8]
    0x20f138a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f138f: mov    rdi,rbx
    0x20f1392: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f12e0);
}

// XP2 pending 0x20f13a0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotResourceClassRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f13a0: push   rbp
    0x20f13a1: push   r14
    0x20f13a3: push   rbx
    0x20f13a4: mov    rbx,rsi
    0x20f13a7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f13ac: mov    r14d,eax
    0x20f13af: lea    rdx,[rip+0xd233e0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f13b6: mov    edi,0x10
    0x20f13bb: mov    ecx,0x5f8
    0x20f13c0: mov    r8d,0x33
    0x20f13c6: xor    r9d,r9d
    0x20f13c9: mov    esi,r14d
    0x20f13cc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f13d1: mov    rbp,rax
    0x20f13d4: mov    rdi,rbp
    0x20f13d7: call   1f0f110 <GameCore::AI::PlotResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f13dc: add    rbx,0x8
    0x20f13e0: mov    rdi,rbp
    0x20f13e3: add    rdi,0x8
    0x20f13e7: mov    rsi,rbx
    0x20f13ea: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f13ef: mov    rax,rbp
    0x20f13f2: pop    rbx
    0x20f13f3: pop    r14
    0x20f13f5: pop    rbp
    0x20f13f6: ret
    0x20f13f7: mov    rbx,rax
    0x20f13fa: lea    rdx,[rip+0xd23395]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1401: mov    ecx,0x5f8
    0x20f1406: mov    r8d,0x33
    0x20f140c: xor    r9d,r9d
    0x20f140f: mov    rdi,rbp
    0x20f1412: mov    esi,r14d
    0x20f1415: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f141a: mov    rdi,rbx
    0x20f141d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f13a0);
}

// XP2 pending 0x20f35c0
PlotResourceClassRequirement::ResourceClassData::ResourceClassData() {
    /* XP2 assembly
    0x20f35c0: push   r14
    0x20f35c2: push   rbx
    0x20f35c3: push   rax
    0x20f35c4: mov    rbx,rdi
    0x20f35c7: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f35cc: mov    rax,QWORD PTR [rip+0x1a2d79d]        # 3b20d70 <vtable for GameCore::AI::PlotResourceClassRequirement::ResourceClassData+0x10b1c8>
    0x20f35d3: add    rax,0x10
    0x20f35d7: mov    QWORD PTR [rbx],rax
    0x20f35da: lea    rdi,[rbx+0x8]
    0x20f35de: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f35e3: add    rsp,0x8
    0x20f35e7: pop    rbx
    0x20f35e8: pop    r14
    0x20f35ea: ret
    0x20f35eb: mov    r14,rax
    0x20f35ee: mov    rdi,rbx
    0x20f35f1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f35f6: mov    rdi,r14
    0x20f35f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f35c0);
}

// XP2 pending 0x20f3c70
// XP2 pending 0x20f3ca0
PlotResourceClassRequirement::ResourceClassData::~ResourceClassData() {
    /* XP2 assembly
    0x20f3c70: push   rbx
    0x20f3c71: mov    rbx,rdi
    0x20f3c74: mov    rax,QWORD PTR [rip+0x1a2d0f5]        # 3b20d70 <vtable for GameCore::AI::PlotResourceClassRequirement::ResourceClassData+0x10b1c8>
    0x20f3c7b: add    rax,0x10
    0x20f3c7f: mov    QWORD PTR [rbx],rax
    0x20f3c82: lea    rdi,[rbx+0x8]
    0x20f3c86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3c8b: mov    rdi,rbx
    0x20f3c8e: pop    rbx
    0x20f3c8f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3ca0: push   rbx
    0x20f3ca1: mov    rbx,rdi
    0x20f3ca4: call   1f9ccc0 <GameCore::AI::PlotResourceClassRequirement::ResourceClassData::~ResourceClassData()@plt>
    0x20f3ca9: mov    rdi,rbx
    0x20f3cac: pop    rbx
    0x20f3cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3c70);
}

} // namespace xp2::GameCore::AI
