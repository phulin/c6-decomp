#include "xp2/GameCore/Map/Improvement/Yields.hpp"

namespace xp2::GameCore::Map::Improvement {

// XP2 pending 0x2a3e910
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const {
    /* XP2 assembly
    0x2a3e910: push   rbp
    0x2a3e911: push   r15
    0x2a3e913: push   r14
    0x2a3e915: push   r13
    0x2a3e917: push   r12
    0x2a3e919: push   rbx
    0x2a3e91a: push   rax
    0x2a3e91b: mov    r14,r9
    0x2a3e91e: mov    ebx,r8d
    0x2a3e921: mov    ebp,ecx
    0x2a3e923: mov    r15d,edx
    0x2a3e926: mov    r12d,esi
    0x2a3e929: mov    r13,rdi
    0x2a3e92c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a3e931: mov    rcx,QWORD PTR [rax]
    0x2a3e934: mov    rdi,rax
    0x2a3e937: mov    esi,ebp
    0x2a3e939: mov    edx,ebx
    0x2a3e93b: call   QWORD PTR [rcx+0x68]
    0x2a3e93e: test   rax,rax
    0x2a3e941: je     2a3e965
    0x2a3e943: mov    rdi,r13
    0x2a3e946: mov    esi,r12d
    0x2a3e949: mov    edx,r15d
    0x2a3e94c: mov    rcx,rax
    0x2a3e94f: mov    r8,r14
    0x2a3e952: add    rsp,0x8
    0x2a3e956: pop    rbx
    0x2a3e957: pop    r12
    0x2a3e959: pop    r13
    0x2a3e95b: pop    r14
    0x2a3e95d: pop    r15
    0x2a3e95f: pop    rbp
    0x2a3e960: jmp    1f9b480 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::DistrictTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*) const@plt>
    0x2a3e965: xor    eax,eax
    0x2a3e967: add    rsp,0x8
    0x2a3e96b: pop    rbx
    0x2a3e96c: pop    r12
    0x2a3e96e: pop    r13
    0x2a3e970: pop    r14
    0x2a3e972: pop    r15
    0x2a3e974: pop    rbp
    0x2a3e975: ret
    */
    xp2::unimplemented(0x2a3e910);
}

// XP2 pending 0x2a3ed30
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const {
    /* XP2 assembly
    0x2a3ed30: push   rbp
    0x2a3ed31: push   r15
    0x2a3ed33: push   r14
    0x2a3ed35: push   r12
    0x2a3ed37: push   rbx
    0x2a3ed38: mov    ebp,r8d
    0x2a3ed3b: mov    ebx,ecx
    0x2a3ed3d: mov    r14d,edx
    0x2a3ed40: mov    r15d,esi
    0x2a3ed43: mov    r12,rdi
    0x2a3ed46: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a3ed4b: mov    rcx,QWORD PTR [rax]
    0x2a3ed4e: mov    rdi,rax
    0x2a3ed51: mov    esi,ebx
    0x2a3ed53: mov    edx,ebp
    0x2a3ed55: call   QWORD PTR [rcx+0x68]
    0x2a3ed58: test   rax,rax
    0x2a3ed5b: je     2a3ed79
    0x2a3ed5d: xor    r8d,r8d
    0x2a3ed60: mov    rdi,r12
    0x2a3ed63: mov    esi,r15d
    0x2a3ed66: mov    edx,r14d
    0x2a3ed69: mov    rcx,rax
    0x2a3ed6c: pop    rbx
    0x2a3ed6d: pop    r12
    0x2a3ed6f: pop    r14
    0x2a3ed71: pop    r15
    0x2a3ed73: pop    rbp
    0x2a3ed74: jmp    1e4c6a0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, std::__1::list<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >*) const@plt>
    0x2a3ed79: xor    eax,eax
    0x2a3ed7b: pop    rbx
    0x2a3ed7c: pop    r12
    0x2a3ed7e: pop    r14
    0x2a3ed80: pop    r15
    0x2a3ed82: pop    rbp
    0x2a3ed83: ret
    */
    xp2::unimplemented(0x2a3ed30);
}

// XP2 pending 0x2a3edf0
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const {
    /* XP2 assembly
    0x2a3edf0: push   rbp
    0x2a3edf1: push   r15
    0x2a3edf3: push   r14
    0x2a3edf5: push   rbx
    0x2a3edf6: push   rax
    0x2a3edf7: mov    rbp,rcx
    0x2a3edfa: mov    r14d,edx
    0x2a3edfd: mov    r15d,esi
    0x2a3ee00: mov    rbx,rdi
    0x2a3ee03: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a3ee08: mov    rcx,QWORD PTR [rax]
    0x2a3ee0b: mov    rdi,rax
    0x2a3ee0e: mov    rsi,rbp
    0x2a3ee11: call   QWORD PTR [rcx+0x78]
    0x2a3ee14: test   rax,rax
    0x2a3ee17: je     2a3ee37
    0x2a3ee19: xor    r8d,r8d
    0x2a3ee1c: mov    rdi,rbx
    0x2a3ee1f: mov    esi,r15d
    0x2a3ee22: mov    edx,r14d
    0x2a3ee25: mov    rcx,rax
    0x2a3ee28: add    rsp,0x8
    0x2a3ee2c: pop    rbx
    0x2a3ee2d: pop    r14
    0x2a3ee2f: pop    r15
    0x2a3ee31: pop    rbp
    0x2a3ee32: jmp    1e4c6a0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, std::__1::list<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >*) const@plt>
    0x2a3ee37: xor    eax,eax
    0x2a3ee39: add    rsp,0x8
    0x2a3ee3d: pop    rbx
    0x2a3ee3e: pop    r14
    0x2a3ee40: pop    r15
    0x2a3ee42: pop    rbp
    0x2a3ee43: ret
    */
    xp2::unimplemented(0x2a3edf0);
}

// XP2 pending 0x2a40190
GameCore::AdjacencyBonusTypes Yields::GetAdjacencyBonusType(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes eDirection, int & iSubType) const {
    /* XP2 assembly
    0x2a40190: push   rbp
    0x2a40191: push   r15
    0x2a40193: push   r14
    0x2a40195: push   r13
    0x2a40197: push   r12
    0x2a40199: push   rbx
    0x2a4019a: sub    rsp,0x78
    0x2a4019e: mov    DWORD PTR [rsp+0x14],r9d
    0x2a401a3: mov    r13,r8
    0x2a401a6: mov    ebp,ecx
    0x2a401a8: mov    r12d,edx
    0x2a401ab: mov    ebx,esi
    0x2a401ad: mov    edi,ebx
    0x2a401af: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a401b4: mov    r14,rax
    0x2a401b7: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2a401bc: mov    QWORD PTR [rsp+0x18],rax
    0x2a401c1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a401c6: mov    QWORD PTR [rsp+0x48],rax
    0x2a401cb: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a401d0: mov    rdi,rax
    0x2a401d3: mov    esi,ebp
    0x2a401d5: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a401da: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2a401e2: test   rax,rax
    0x2a401e5: je     2a4092f
    0x2a401eb: mov    DWORD PTR [rsp+0x38],r12d
    0x2a401f0: mov    DWORD PTR [rsp+0x34],ebp
    0x2a401f4: mov    QWORD PTR [rsp+0x40],r14
    0x2a401f9: mov    DWORD PTR [rsp+0x10],ebx
    0x2a401fd: mov    rdi,rax
    0x2a40200: call   1ee0230 <GameCore::Definition::District::GetAdjacencyYieldChanges() const@plt>
    0x2a40205: mov    rbp,rax
    0x2a40208: mov    rdi,rbp
    0x2a4020b: call   1f20cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::begin() const@plt>
    0x2a40210: mov    r12,rax
    0x2a40213: mov    rdi,rbp
    0x2a40216: call   1e67400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::end() const@plt>
    0x2a4021b: mov    QWORD PTR [rsp+0x20],rax
    0x2a40220: cmp    r12,rax
    0x2a40223: je     2a405af
    0x2a40229: mov    ecx,DWORD PTR [rsp+0x14]
    0x2a4022d: cmp    ecx,0x2
    0x2a40230: mov    eax,0xfffffffd
    0x2a40235: mov    edx,0x3
    0x2a4023a: cmovg  edx,eax
    0x2a4023d: add    edx,ecx
    0x2a4023f: mov    DWORD PTR [rsp+0x3c],edx
    0x2a40243: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a40250: mov    rdi,QWORD PTR [r12]
    0x2a40254: call   1f566e0 <GameCore::Definition::District_Adjacency::GetYieldChangeReference() const@plt>
    0x2a40259: mov    r14,rax
    0x2a4025c: test   r14,r14
    0x2a4025f: je     2a405a0
    0x2a40265: mov    esi,DWORD PTR [rsp+0x10]
    0x2a40269: mov    rdx,r14
    0x2a4026c: call   1f90500 <GameCore::Map::Improvement::Yields::IsBonusValid(GameCore::PlayerTypes, GameCore::Definition::Adjacency_YieldChange const*) const@plt>
    0x2a40271: test   al,al
    0x2a40273: je     2a405a0
    0x2a40279: mov    rdi,QWORD PTR [rsp+0x48]
    0x2a4027e: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2a40283: mov    rbp,rax
    0x2a40286: mov    rdi,r13
    0x2a40289: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2a4028e: mov    rdi,rbp
    0x2a40291: mov    esi,DWORD PTR [rsp+0x10]
    0x2a40295: mov    edx,eax
    0x2a40297: call   1ea1080 <GameCore::Map::Player::Visibility::Manager::GetRevealedResourceType(GameCore::PlayerTypes, int) const@plt>
    0x2a4029c: mov    ebp,eax
    0x2a4029e: mov    rdi,r14
    0x2a402a1: call   1edd350 <GameCore::Definition::Adjacency_YieldChange::IsAdjacentSeaResource() const@plt>
    0x2a402a6: test   al,al
    0x2a402a8: je     2a402ef
    0x2a402aa: mov    rdi,r13
    0x2a402ad: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2a402b2: cmp    ebp,0xffffffff
    0x2a402b5: je     2a402ef
    0x2a402b7: test   al,al
    0x2a402b9: je     2a402ef
    0x2a402bb: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a402c0: mov    esi,ebp
    0x2a402c2: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2a402c7: mov    rdi,rax
    0x2a402ca: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x2a402cf: mov    r15d,eax
    0x2a402d2: lea    rdi,[rip+0x3f8676]        # 2e3894f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2d2f>
    0x2a402d9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2a402de: cmp    r15d,eax
    0x2a402e1: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2a402e9: jne    2a408eb
    0x2a402ef: mov    rdi,r14
    0x2a402f2: call   1e38950 <GameCore::Definition::Adjacency_YieldChange::IsAdjacentResource() const@plt>
    0x2a402f7: cmp    ebp,0xffffffff
    0x2a402fa: je     2a4032a
    0x2a402fc: test   al,al
    0x2a402fe: je     2a4032a
    0x2a40300: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40305: mov    esi,ebp
    0x2a40307: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2a4030c: mov    rdi,rax
    0x2a4030f: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x2a40314: mov    ebx,eax
    0x2a40316: lea    rdi,[rip+0x3f8632]        # 2e3894f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2d2f>
    0x2a4031d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2a40322: cmp    ebx,eax
    0x2a40324: jne    2a408b1
    0x2a4032a: cmp    ebp,0xffffffff
    0x2a4032d: je     2a40361
    0x2a4032f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40334: mov    esi,ebp
    0x2a40336: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2a4033b: mov    rdi,rax
    0x2a4033e: call   1e0b9d0 <GameCore::Definition::Resource::GetResourceClassType() const@plt>
    0x2a40343: mov    rbx,rax
    0x2a40346: mov    rdi,r14
    0x2a40349: call   1e59c40 <GameCore::Definition::Adjacency_YieldChange::GetAdjacentResourceClass() const@plt>
    0x2a4034e: mov    rdi,rbx
    0x2a40351: mov    rsi,rax
    0x2a40354: call   1fb52f0 <strcmp@plt>
    0x2a40359: test   eax,eax
    0x2a4035b: je     2a40824
    0x2a40361: mov    rdi,r14
    0x2a40364: call   1edc810 <GameCore::Definition::Adjacency_YieldChange::IsOtherDistrictAdjacent() const@plt>
    0x2a40369: test   al,al
    0x2a4036b: je     2a40420
    0x2a40371: mov    rax,QWORD PTR [r13+0x0]
    0x2a40375: mov    rdi,r13
    0x2a40378: call   QWORD PTR [rax+0x38]
    0x2a4037b: mov    rdi,rax
    0x2a4037e: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x2a40383: cmp    eax,DWORD PTR [rsp+0x10]
    0x2a40387: jne    2a40420
    0x2a4038d: mov    rax,QWORD PTR [r13+0x0]
    0x2a40391: mov    rdi,r13
    0x2a40394: call   QWORD PTR [rax+0x38]
    0x2a40397: mov    rdi,rax
    0x2a4039a: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2a4039f: mov    ebp,eax
    0x2a403a1: cmp    ebp,0xffffffff
    0x2a403a4: je     2a40420
    0x2a403a6: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a403ab: mov    rdi,rax
    0x2a403ae: mov    esi,ebp
    0x2a403b0: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a403b5: mov    rdi,rax
    0x2a403b8: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x2a403bd: test   al,al
    0x2a403bf: jne    2a40420
    0x2a403c1: mov    rax,QWORD PTR [r13+0x0]
    0x2a403c5: mov    rdi,r13
    0x2a403c8: call   QWORD PTR [rax+0x38]
    0x2a403cb: lea    rbx,[rsp+0x50]
    0x2a403d0: mov    rdi,rbx
    0x2a403d3: mov    rsi,rax
    0x2a403d6: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x2a403db: mov    rdi,rbx
    0x2a403de: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a403e3: mov    ebx,eax
    0x2a403e5: mov    rdi,QWORD PTR [rsp+0x40]
    0x2a403ea: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2a403ef: mov    rdi,rax
    0x2a403f2: mov    esi,ebx
    0x2a403f4: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2a403f9: mov    rbx,rax
    0x2a403fc: mov    rdi,rbx
    0x2a403ff: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2a40404: test   al,al
    0x2a40406: je     2a40420
    0x2a40408: mov    rdi,rbx
    0x2a4040b: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2a40410: test   al,al
    0x2a40412: je     2a408ff
    0x2a40418: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a40420: mov    rdi,r14
    0x2a40423: call   1e27da0 <GameCore::Definition::Adjacency_YieldChange::IsAdjacentNaturalWonder() const@plt>
    0x2a40428: test   al,al
    0x2a4042a: je     2a4043c
    0x2a4042c: mov    rdi,r13
    0x2a4042f: call   1fb91e0 <GameCore::Map::Plot::Instance::IsNaturalWonder() const@plt>
    0x2a40434: test   al,al
    0x2a40436: jne    2a408bb
    0x2a4043c: mov    rdi,r14
    0x2a4043f: call   1e0bf20 <GameCore::Definition::Adjacency_YieldChange::GetFeatureReference() const@plt>
    0x2a40444: test   rax,rax
    0x2a40447: je     2a4046b
    0x2a40449: mov    rdi,r14
    0x2a4044c: call   1e0bf20 <GameCore::Definition::Adjacency_YieldChange::GetFeatureReference() const@plt>
    0x2a40451: mov    rdi,rax
    0x2a40454: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x2a40459: mov    ebx,eax
    0x2a4045b: mov    rdi,r13
    0x2a4045e: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2a40463: cmp    ebx,eax
    0x2a40465: je     2a40831
    0x2a4046b: mov    rdi,r14
    0x2a4046e: call   1f27730 <GameCore::Definition::Adjacency_YieldChange::GetImprovementReference() const@plt>
    0x2a40473: test   rax,rax
    0x2a40476: je     2a404a6
    0x2a40478: mov    rdi,r14
    0x2a4047b: call   1f27730 <GameCore::Definition::Adjacency_YieldChange::GetImprovementReference() const@plt>
    0x2a40480: mov    rdi,rax
    0x2a40483: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2a40488: mov    ebx,eax
    0x2a4048a: mov    rdi,r13
    0x2a4048d: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2a40492: cmp    ebx,eax
    0x2a40494: jne    2a404a6
    0x2a40496: mov    rdi,r13
    0x2a40499: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x2a4049e: test   al,al
    0x2a404a0: je     2a408c5
    0x2a404a6: mov    rdi,r14
    0x2a404a9: call   1f008b0 <GameCore::Definition::Adjacency_YieldChange::GetTerrainReference() const@plt>
    0x2a404ae: test   rax,rax
    0x2a404b1: je     2a404d5
    0x2a404b3: mov    rdi,r14
    0x2a404b6: call   1f008b0 <GameCore::Definition::Adjacency_YieldChange::GetTerrainReference() const@plt>
    0x2a404bb: mov    rdi,rax
    0x2a404be: call   1f02b10 <GameCore::Definition::Terrain::GetCollectionIndex() const@plt>
    0x2a404c3: mov    ebx,eax
    0x2a404c5: mov    rdi,r13
    0x2a404c8: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2a404cd: cmp    ebx,eax
    0x2a404cf: je     2a40850
    0x2a404d5: mov    rdi,r14
    0x2a404d8: call   1f363e0 <GameCore::Definition::Adjacency_YieldChange::GetDistrictReference() const@plt>
    0x2a404dd: test   rax,rax
    0x2a404e0: je     2a4050e
    0x2a404e2: mov    rdi,r14
    0x2a404e5: call   1f363e0 <GameCore::Definition::Adjacency_YieldChange::GetDistrictReference() const@plt>
    0x2a404ea: mov    rdi,rax
    0x2a404ed: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x2a404f2: mov    ebx,eax
    0x2a404f4: mov    rax,QWORD PTR [r13+0x0]
    0x2a404f8: mov    rdi,r13
    0x2a404fb: call   QWORD PTR [rax+0x38]
    0x2a404fe: mov    rdi,rax
    0x2a40501: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2a40506: cmp    ebx,eax
    0x2a40508: je     2a4086f
    0x2a4050e: mov    rdi,r14
    0x2a40511: call   1e0f570 <GameCore::Definition::Adjacency_YieldChange::IsAdjacentRiver() const@plt>
    0x2a40516: test   al,al
    0x2a40518: je     2a405a0
    0x2a4051e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a40523: mov    rbx,rax
    0x2a40526: mov    rdi,r13
    0x2a40529: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2a4052e: mov    ebp,eax
    0x2a40530: mov    rdi,r13
    0x2a40533: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2a40538: mov    rdi,rbx
    0x2a4053b: mov    esi,ebp
    0x2a4053d: mov    edx,eax
    0x2a4053f: mov    ecx,DWORD PTR [rsp+0x3c]
    0x2a40543: call   1f65220 <GameCore::Map::IInstance::GetAdjacentPlot(int, int, GameCore::DirectionTypes) const@plt>
    0x2a40548: mov    rbp,rax
    0x2a4054b: test   rbp,rbp
    0x2a4054e: je     2a405a0
    0x2a40550: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a40555: mov    rbx,rax
    0x2a40558: lea    r14,[rsp+0x50]
    0x2a4055d: mov    rdi,r14
    0x2a40560: mov    rsi,rbp
    0x2a40563: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a40568: lea    r15,[rsp+0x28]
    0x2a4056d: mov    rdi,r15
    0x2a40570: mov    rsi,r13
    0x2a40573: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a40578: mov    rdi,rbx
    0x2a4057b: mov    rsi,r14
    0x2a4057e: mov    rdx,r15
    0x2a40581: call   1ebaae0 <GameCore::Map::IInstance::GetDirectionToPlot(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2a40586: mov    rdi,rbp
    0x2a40589: mov    esi,eax
    0x2a4058b: call   1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    0x2a40590: test   al,al
    0x2a40592: jne    2a408e1
    0x2a40598: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a405a0: add    r12,0x8
    0x2a405a4: cmp    QWORD PTR [rsp+0x20],r12
    0x2a405a9: jne    2a40250
    0x2a405af: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2a405b4: mov    rdi,rax
    0x2a405b7: mov    ebx,DWORD PTR [rsp+0x10]
    0x2a405bb: mov    esi,ebx
    0x2a405bd: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2a405c2: test   al,al
    0x2a405c4: je     2a4092f
    0x2a405ca: mov    edi,ebx
    0x2a405cc: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a405d1: mov    rdi,rax
    0x2a405d4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a405d9: mov    rdi,rax
    0x2a405dc: mov    esi,DWORD PTR [rsp+0x38]
    0x2a405e0: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a405e5: test   rax,rax
    0x2a405e8: je     2a4092f
    0x2a405ee: lea    rbx,[rsp+0x50]
    0x2a405f3: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2a405fb: mov    ecx,0xffffffff
    0x2a40600: mov    rdi,rbx
    0x2a40603: mov    rsi,rax
    0x2a40606: mov    edx,DWORD PTR [rsp+0x34]
    0x2a4060a: call   1e2ba50 <GameCore::City::Instance::GetDynamicAdjacencyBonuses(GameCore::DistrictTypes, GameCore::YieldTypes) const@plt>
    0x2a4060f: mov    rdi,rbx
    0x2a40612: call   1ebf400 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::begin()@plt>
    0x2a40617: mov    r14,rax
    0x2a4061a: mov    rdi,rbx
    0x2a4061d: call   1ec0fe0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::end()@plt>
    0x2a40622: mov    QWORD PTR [rsp+0x20],rax
    0x2a40627: cmp    r14,rax
    0x2a4062a: je     2a40925
    0x2a40630: mov    ecx,DWORD PTR [rsp+0x14]
    0x2a40634: cmp    ecx,0x2
    0x2a40637: mov    eax,0xfffffffd
    0x2a4063c: mov    r15d,0x3
    0x2a40642: cmovg  r15d,eax
    0x2a40646: add    r15d,ecx
    0x2a40649: cmp    DWORD PTR [r14+0x8],0xffffffff
    0x2a4064e: jne    2a40680
    0x2a40650: cmp    DWORD PTR [r14+0xc],0xffffffff
    0x2a40655: jne    2a40680
    0x2a40657: cmp    BYTE PTR [r14+0x11],0x0
    0x2a4065c: jne    2a40680
    0x2a4065e: cmp    DWORD PTR [r14+0x14],0x0
    0x2a40663: jns    2a40680
    0x2a40665: cmp    BYTE PTR [r14+0x10],0x0
    0x2a4066a: jne    2a40680
    0x2a4066c: mov    rdi,r13
    0x2a4066f: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2a40674: cmp    eax,DWORD PTR [r14+0x4]
    0x2a40678: je     2a40942
    0x2a4067e: xchg   ax,ax
    0x2a40680: cmp    DWORD PTR [r14+0x4],0xffffffff
    0x2a40685: jne    2a406f0
    0x2a40687: cmp    DWORD PTR [r14+0xc],0xffffffff
    0x2a4068c: jne    2a406b5
    0x2a4068e: cmp    BYTE PTR [r14+0x11],0x0
    0x2a40693: jne    2a406b5
    0x2a40695: cmp    DWORD PTR [r14+0x14],0x0
    0x2a4069a: jns    2a406b5
    0x2a4069c: cmp    BYTE PTR [r14+0x10],0x0
    0x2a406a1: jne    2a406b5
    0x2a406a3: mov    rdi,r13
    0x2a406a6: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2a406ab: cmp    eax,DWORD PTR [r14+0x8]
    0x2a406af: je     2a40956
    0x2a406b5: cmp    DWORD PTR [r14+0x4],0xffffffff
    0x2a406ba: jne    2a406f0
    0x2a406bc: cmp    DWORD PTR [r14+0x8],0xffffffff
    0x2a406c1: jne    2a406f0
    0x2a406c3: cmp    BYTE PTR [r14+0x11],0x0
    0x2a406c8: jne    2a406f0
    0x2a406ca: cmp    DWORD PTR [r14+0x14],0x0
    0x2a406cf: jns    2a406f0
    0x2a406d1: cmp    BYTE PTR [r14+0x10],0x0
    0x2a406d6: jne    2a406f0
    0x2a406d8: mov    rdi,r13
    0x2a406db: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2a406e0: cmp    eax,DWORD PTR [r14+0xc]
    0x2a406e4: je     2a4096a
    0x2a406ea: nop    WORD PTR [rax+rax*1+0x0]
    0x2a406f0: cmp    BYTE PTR [r14+0x10],0x0
    0x2a406f5: je     2a4076f
    0x2a406f7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a406fc: mov    rbp,rax
    0x2a406ff: mov    rdi,r13
    0x2a40702: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2a40707: mov    ebx,eax
    0x2a40709: mov    rdi,r13
    0x2a4070c: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2a40711: mov    rdi,rbp
    0x2a40714: mov    esi,ebx
    0x2a40716: mov    edx,eax
    0x2a40718: mov    ecx,r15d
    0x2a4071b: call   1f65220 <GameCore::Map::IInstance::GetAdjacentPlot(int, int, GameCore::DirectionTypes) const@plt>
    0x2a40720: mov    rbp,rax
    0x2a40723: test   rbp,rbp
    0x2a40726: je     2a4076f
    0x2a40728: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a4072d: mov    rbx,rax
    0x2a40730: lea    rdi,[rsp+0x28]
    0x2a40735: mov    rsi,rbp
    0x2a40738: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a4073d: lea    r12,[rsp+0x70]
    0x2a40742: mov    rdi,r12
    0x2a40745: mov    rsi,r13
    0x2a40748: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a4074d: mov    rdi,rbx
    0x2a40750: lea    rsi,[rsp+0x28]
    0x2a40755: mov    rdx,r12
    0x2a40758: call   1ebaae0 <GameCore::Map::IInstance::GetDirectionToPlot(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2a4075d: mov    rdi,rbp
    0x2a40760: mov    esi,eax
    0x2a40762: call   1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    0x2a40767: test   al,al
    0x2a40769: jne    2a408f5
    0x2a4076f: mov    rax,QWORD PTR [r13+0x0]
    0x2a40773: mov    rdi,r13
    0x2a40776: call   QWORD PTR [rax+0x38]
    0x2a40779: mov    rdi,rax
    0x2a4077c: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2a40781: mov    ebx,eax
    0x2a40783: mov    rax,QWORD PTR [r13+0x0]
    0x2a40787: mov    rdi,r13
    0x2a4078a: call   QWORD PTR [rax+0x38]
    0x2a4078d: mov    rdi,rax
    0x2a40790: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x2a40795: cmp    eax,DWORD PTR [rsp+0x10]
    0x2a40799: lea    rbp,[rsp+0x28]
    0x2a4079e: jne    2a40810
    0x2a407a0: cmp    ebx,0xffffffff
    0x2a407a3: je     2a40810
    0x2a407a5: movzx  eax,BYTE PTR [r14+0x11]
    0x2a407aa: test   al,al
    0x2a407ac: je     2a40810
    0x2a407ae: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a407b3: mov    rdi,rax
    0x2a407b6: mov    esi,ebx
    0x2a407b8: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a407bd: mov    rdi,rax
    0x2a407c0: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x2a407c5: test   al,al
    0x2a407c7: jne    2a40810
    0x2a407c9: mov    rax,QWORD PTR [r13+0x0]
    0x2a407cd: mov    rdi,r13
    0x2a407d0: call   QWORD PTR [rax+0x38]
    0x2a407d3: mov    rdi,rbp
    0x2a407d6: mov    rsi,rax
    0x2a407d9: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x2a407de: mov    rdi,rbp
    0x2a407e1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a407e6: mov    ebp,eax
    0x2a407e8: mov    rdi,QWORD PTR [rsp+0x40]
    0x2a407ed: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2a407f2: mov    rdi,rax
    0x2a407f5: mov    esi,ebp
    0x2a407f7: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2a407fc: mov    rdi,rax
    0x2a407ff: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2a40804: test   al,al
    0x2a40806: jne    2a40913
    0x2a4080c: nop    DWORD PTR [rax+0x0]
    0x2a40810: add    r14,0x30
    0x2a40814: cmp    QWORD PTR [rsp+0x20],r14
    0x2a40819: jne    2a40649
    0x2a4081f: jmp    2a40925
    0x2a40824: mov    DWORD PTR [rsp+0xc],0x5
    0x2a4082c: jmp    2a4092f
    0x2a40831: mov    rdi,r13
    0x2a40834: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2a40839: mov    rcx,QWORD PTR [rsp+0xb0]
    0x2a40841: mov    DWORD PTR [rcx],eax
    0x2a40843: mov    DWORD PTR [rsp+0xc],0x1
    0x2a4084b: jmp    2a4092f
    0x2a40850: mov    rdi,r13
    0x2a40853: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2a40858: mov    rcx,QWORD PTR [rsp+0xb0]
    0x2a40860: mov    DWORD PTR [rcx],eax
    0x2a40862: mov    DWORD PTR [rsp+0xc],0x8
    0x2a4086a: jmp    2a4092f
    0x2a4086f: mov    rax,QWORD PTR [r13+0x0]
    0x2a40873: mov    rdi,r13
    0x2a40876: call   QWORD PTR [rax+0x38]
    0x2a40879: mov    rdi,rax
    0x2a4087c: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2a40881: mov    rcx,QWORD PTR [rsp+0xb0]
    0x2a40889: mov    rbx,rcx
    0x2a4088c: mov    DWORD PTR [rbx],eax
    0x2a4088e: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a40893: mov    esi,DWORD PTR [rbx]
    0x2a40895: mov    rdi,rax
    0x2a40898: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a4089d: mov    rdi,rax
    0x2a408a0: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x2a408a5: movzx  eax,al
    0x2a408a8: lea    eax,[rax+rax*8]
    0x2a408ab: mov    DWORD PTR [rsp+0xc],eax
    0x2a408af: jmp    2a4092f
    0x2a408b1: mov    DWORD PTR [rsp+0xc],0x4
    0x2a408b9: jmp    2a4092f
    0x2a408bb: mov    DWORD PTR [rsp+0xc],0x3
    0x2a408c3: jmp    2a4092f
    0x2a408c5: mov    rdi,r13
    0x2a408c8: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2a408cd: mov    rcx,QWORD PTR [rsp+0xb0]
    0x2a408d5: mov    DWORD PTR [rcx],eax
    0x2a408d7: mov    DWORD PTR [rsp+0xc],0x2
    0x2a408df: jmp    2a4092f
    0x2a408e1: mov    DWORD PTR [rsp+0xc],0x6
    0x2a408e9: jmp    2a4092f
    0x2a408eb: mov    DWORD PTR [rsp+0xc],0x7
    0x2a408f3: jmp    2a4092f
    0x2a408f5: mov    DWORD PTR [rsp+0xc],0x6
    0x2a408fd: jmp    2a40925
    0x2a408ff: mov    rax,QWORD PTR [rsp+0xb0]
    0x2a40907: mov    DWORD PTR [rax],ebp
    0x2a40909: mov    DWORD PTR [rsp+0xc],0x0
    0x2a40911: jmp    2a4092f
    0x2a40913: mov    DWORD PTR [rsp+0xc],0x0
    0x2a4091b: mov    rax,QWORD PTR [rsp+0xb0]
    0x2a40923: mov    DWORD PTR [rax],ebx
    0x2a40925: lea    rdi,[rsp+0x50]
    0x2a4092a: call   1eeabd0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::~vector()@plt>
    0x2a4092f: mov    eax,DWORD PTR [rsp+0xc]
    0x2a40933: add    rsp,0x78
    0x2a40937: pop    rbx
    0x2a40938: pop    r12
    0x2a4093a: pop    r13
    0x2a4093c: pop    r14
    0x2a4093e: pop    r15
    0x2a40940: pop    rbp
    0x2a40941: ret
    0x2a40942: mov    rdi,r13
    0x2a40945: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2a4094a: mov    ebx,eax
    0x2a4094c: mov    DWORD PTR [rsp+0xc],0x8
    0x2a40954: jmp    2a4091b
    0x2a40956: mov    rdi,r13
    0x2a40959: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2a4095e: mov    ebx,eax
    0x2a40960: mov    DWORD PTR [rsp+0xc],0x1
    0x2a40968: jmp    2a4091b
    0x2a4096a: mov    rdi,r13
    0x2a4096d: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2a40972: mov    ebx,eax
    0x2a40974: mov    DWORD PTR [rsp+0xc],0x2
    0x2a4097c: jmp    2a4091b
    0x2a4097e: jmp    2a4098a
    0x2a40980: jmp    2a4098a
    0x2a40982: jmp    2a4098a
    0x2a40984: jmp    2a4098a
    0x2a40986: jmp    2a4098a
    0x2a40988: jmp    2a4098a
    0x2a4098a: mov    rbx,rax
    0x2a4098d: lea    rdi,[rsp+0x50]
    0x2a40992: call   1eeabd0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::~vector()@plt>
    0x2a40997: mov    rdi,rbx
    0x2a4099a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a40190);
}

// XP2 pending 0x2a409a0
String::Basic Yields::GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2a409a0: push   rbp
    0x2a409a1: push   r15
    0x2a409a3: push   r14
    0x2a409a5: push   r13
    0x2a409a7: push   r12
    0x2a409a9: push   rbx
    0x2a409aa: sub    rsp,0xd8
    0x2a409b1: mov    QWORD PTR [rsp+0x18],r9
    0x2a409b6: mov    ebx,r8d
    0x2a409b9: mov    ebp,ecx
    0x2a409bb: mov    DWORD PTR [rsp+0x14],edx
    0x2a409bf: mov    QWORD PTR [rsp+0x30],rsi
    0x2a409c4: mov    r15,rdi
    0x2a409c7: lea    rdi,[rsp+0x8]
    0x2a409cc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a409d1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a409d6: mov    rdi,rax
    0x2a409d9: mov    esi,ebx
    0x2a409db: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a409e0: test   rax,rax
    0x2a409e3: je     2a40fa7
    0x2a409e9: mov    DWORD PTR [rsp+0x24],ebp
    0x2a409ed: mov    DWORD PTR [rsp+0x20],ebx
    0x2a409f1: mov    QWORD PTR [rsp+0x28],r15
    0x2a409f6: mov    rdi,rax
    0x2a409f9: call   1ee0230 <GameCore::Definition::District::GetAdjacencyYieldChanges() const@plt>
    0x2a409fe: mov    rbp,rax
    0x2a40a01: mov    rdi,rbp
    0x2a40a04: call   1f20cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::begin() const@plt>
    0x2a40a09: mov    r15,rax
    0x2a40a0c: mov    rdi,rbp
    0x2a40a0f: call   1e67400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::end() const@plt>
    0x2a40a14: mov    r12,rax
    0x2a40a17: mov    bl,0x1
    0x2a40a19: cmp    r15,r12
    0x2a40a1c: je     2a40ad4
    0x2a40a22: lea    r13,[rsp+0x58]
    0x2a40a27: nop    WORD PTR [rax+rax*1+0x0]
    0x2a40a30: mov    rdi,QWORD PTR [r15]
    0x2a40a33: call   1f566e0 <GameCore::Definition::District_Adjacency::GetYieldChangeReference() const@plt>
    0x2a40a38: mov    rbp,rax
    0x2a40a3b: test   rbp,rbp
    0x2a40a3e: je     2a40ac7
    0x2a40a44: mov    QWORD PTR [rsp],0x0
    0x2a40a4c: xor    r9d,r9d
    0x2a40a4f: mov    rdi,QWORD PTR [rsp+0x30]
    0x2a40a54: mov    esi,DWORD PTR [rsp+0x14]
    0x2a40a58: mov    rdx,rbp
    0x2a40a5b: mov    ecx,DWORD PTR [rsp+0x110]
    0x2a40a62: mov    r8,QWORD PTR [rsp+0x18]
    0x2a40a67: call   1f70a70 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::Definition::Adjacency_YieldChange const*, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*, std::__1::vector<int, std::__1::allocator<int> >*) const@plt>
    0x2a40a6c: mov    r14d,eax
    0x2a40a6f: test   r14d,r14d
    0x2a40a72: je     2a40ac7
    0x2a40a74: test   bl,0x1
    0x2a40a77: jne    2a40a8a
    0x2a40a79: lea    rdi,[rsp+0x8]
    0x2a40a7e: lea    rsi,[rip+0x4c7367]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40a85: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40a8a: mov    rdi,rbp
    0x2a40a8d: call   1f2ce50 <GameCore::Definition::Adjacency_YieldChange::GetDescription() const@plt>
    0x2a40a92: mov    rdi,r13
    0x2a40a95: mov    rsi,rax
    0x2a40a98: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40a9d: mov    rdi,r13
    0x2a40aa0: mov    esi,r14d
    0x2a40aa3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40aa8: mov    rdi,r13
    0x2a40aab: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40ab0: lea    rdi,[rsp+0x8]
    0x2a40ab5: mov    rsi,rax
    0x2a40ab8: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40abd: mov    rdi,r13
    0x2a40ac0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40ac5: xor    ebx,ebx
    0x2a40ac7: add    r15,0x8
    0x2a40acb: cmp    r12,r15
    0x2a40ace: jne    2a40a30
    0x2a40ad4: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2a40ad9: mov    r15,QWORD PTR [rsp+0x28]
    0x2a40ade: mov    rdi,rax
    0x2a40ae1: mov    esi,DWORD PTR [rsp+0x14]
    0x2a40ae5: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2a40aea: test   al,al
    0x2a40aec: mov    ebp,DWORD PTR [rsp+0x24]
    0x2a40af0: je     2a40f98
    0x2a40af6: mov    edi,DWORD PTR [rsp+0x14]
    0x2a40afa: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a40aff: mov    rdi,rax
    0x2a40b02: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a40b07: mov    rdi,rax
    0x2a40b0a: mov    esi,ebp
    0x2a40b0c: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a40b11: test   rax,rax
    0x2a40b14: je     2a40f98
    0x2a40b1a: lea    rdi,[rsp+0x38]
    0x2a40b1f: mov    rsi,rax
    0x2a40b22: mov    edx,DWORD PTR [rsp+0x20]
    0x2a40b26: mov    ecx,DWORD PTR [rsp+0x110]
    0x2a40b2d: call   1e2ba50 <GameCore::City::Instance::GetDynamicAdjacencyBonuses(GameCore::DistrictTypes, GameCore::YieldTypes) const@plt>
    0x2a40b32: lea    r14,[rsp+0x38]
    0x2a40b37: mov    rdi,r14
    0x2a40b3a: call   1ebf400 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::begin()@plt>
    0x2a40b3f: mov    rbp,rax
    0x2a40b42: mov    rdi,r14
    0x2a40b45: call   1ec0fe0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::end()@plt>
    0x2a40b4a: mov    r12,rax
    0x2a40b4d: cmp    rbp,r12
    0x2a40b50: je     2a40f8e
    0x2a40b56: sub    r12,rbp
    0x2a40b59: add    rbp,0x28
    0x2a40b5d: nop    DWORD PTR [rax]
    0x2a40b60: cmp    DWORD PTR [rbp-0x20],0xffffffff
    0x2a40b64: jne    2a40b90
    0x2a40b66: cmp    DWORD PTR [rbp-0x1c],0xffffffff
    0x2a40b6a: jne    2a40b90
    0x2a40b6c: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40b70: jne    2a40b90
    0x2a40b72: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40b76: jns    2a40b90
    0x2a40b78: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40b7c: je     2a40c7f
    0x2a40b82: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a40b90: xor    r13d,r13d
    0x2a40b93: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40b97: jne    2a40da0
    0x2a40b9d: cmp    DWORD PTR [rbp-0x1c],0xffffffff
    0x2a40ba1: jne    2a40bb9
    0x2a40ba3: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40ba7: jne    2a40bb9
    0x2a40ba9: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40bad: jns    2a40bb9
    0x2a40baf: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40bb3: je     2a40d0f
    0x2a40bb9: mov    r14d,r13d
    0x2a40bbc: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40bc0: jne    2a40d9d
    0x2a40bc6: cmp    DWORD PTR [rbp-0x20],0xffffffff
    0x2a40bca: jne    2a40d9d
    0x2a40bd0: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40bd4: jne    2a40d9d
    0x2a40bda: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40bde: jns    2a40d9d
    0x2a40be4: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40be8: jne    2a40d9d
    0x2a40bee: mov    esi,DWORD PTR [rbp-0x1c]
    0x2a40bf1: mov    edx,DWORD PTR [rbp-0x8]
    0x2a40bf4: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a40bf9: call   1eb9070 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, int, GameCore::Map::Plot::Instance const*) const@plt>
    0x2a40bfe: mov    r13d,eax
    0x2a40c01: add    r13d,r14d
    0x2a40c04: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40c07: cmp    ecx,0x2
    0x2a40c0a: jl     2a40c15
    0x2a40c0c: mov    eax,r13d
    0x2a40c0f: cdq
    0x2a40c10: idiv   ecx
    0x2a40c12: mov    r13d,eax
    0x2a40c15: test   r13d,r13d
    0x2a40c18: jle    2a40da0
    0x2a40c1e: test   bl,0x1
    0x2a40c21: jne    2a40c34
    0x2a40c23: lea    rdi,[rsp+0x8]
    0x2a40c28: lea    rsi,[rip+0x4c71bd]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40c2f: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40c34: mov    rdi,rbp
    0x2a40c37: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40c3c: lea    rbx,[rsp+0x58]
    0x2a40c41: mov    rdi,rbx
    0x2a40c44: mov    rsi,rax
    0x2a40c47: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40c4c: mov    rdi,rbx
    0x2a40c4f: mov    esi,r13d
    0x2a40c52: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40c57: lea    rdi,[rsp+0x58]
    0x2a40c5c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40c61: lea    rdi,[rsp+0x8]
    0x2a40c66: mov    rsi,rax
    0x2a40c69: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40c6e: lea    rdi,[rsp+0x58]
    0x2a40c73: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40c78: xor    ebx,ebx
    0x2a40c7a: jmp    2a40da0
    0x2a40c7f: mov    esi,DWORD PTR [rbp-0x24]
    0x2a40c82: mov    edx,DWORD PTR [rbp-0x8]
    0x2a40c85: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a40c8a: call   1e37da0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::TerrainTypes, int, GameCore::Map::Plot::Instance const*) const@plt>
    0x2a40c8f: mov    r13d,eax
    0x2a40c92: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40c95: cmp    ecx,0x2
    0x2a40c98: jl     2a40ca3
    0x2a40c9a: mov    eax,r13d
    0x2a40c9d: cdq
    0x2a40c9e: idiv   ecx
    0x2a40ca0: mov    r13d,eax
    0x2a40ca3: test   r13d,r13d
    0x2a40ca6: jle    2a40d00
    0x2a40ca8: test   bl,0x1
    0x2a40cab: jne    2a40cbe
    0x2a40cad: lea    rdi,[rsp+0x8]
    0x2a40cb2: lea    rsi,[rip+0x4c7133]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40cb9: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40cbe: mov    rdi,rbp
    0x2a40cc1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40cc6: lea    r14,[rsp+0x58]
    0x2a40ccb: mov    rdi,r14
    0x2a40cce: mov    rsi,rax
    0x2a40cd1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40cd6: mov    rdi,r14
    0x2a40cd9: mov    esi,r13d
    0x2a40cdc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40ce1: mov    rdi,r14
    0x2a40ce4: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40ce9: lea    rdi,[rsp+0x8]
    0x2a40cee: mov    rsi,rax
    0x2a40cf1: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40cf6: mov    rdi,r14
    0x2a40cf9: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40cfe: xor    ebx,ebx
    0x2a40d00: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40d04: jne    2a40da0
    0x2a40d0a: jmp    2a40b9d
    0x2a40d0f: mov    esi,DWORD PTR [rbp-0x20]
    0x2a40d12: mov    edx,DWORD PTR [rbp-0x8]
    0x2a40d15: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a40d1a: call   1e48ec0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::FeatureTypes, int, GameCore::Map::Plot::Instance const*) const@plt>
    0x2a40d1f: mov    r14d,eax
    0x2a40d22: add    r14d,r13d
    0x2a40d25: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40d28: cmp    ecx,0x2
    0x2a40d2b: jl     2a40d36
    0x2a40d2d: mov    eax,r14d
    0x2a40d30: cdq
    0x2a40d31: idiv   ecx
    0x2a40d33: mov    r14d,eax
    0x2a40d36: test   r14d,r14d
    0x2a40d39: jle    2a40d93
    0x2a40d3b: test   bl,0x1
    0x2a40d3e: jne    2a40d51
    0x2a40d40: lea    rdi,[rsp+0x8]
    0x2a40d45: lea    rsi,[rip+0x4c70a0]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40d4c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40d51: mov    rdi,rbp
    0x2a40d54: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40d59: lea    r13,[rsp+0x58]
    0x2a40d5e: mov    rdi,r13
    0x2a40d61: mov    rsi,rax
    0x2a40d64: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40d69: mov    rdi,r13
    0x2a40d6c: mov    esi,r14d
    0x2a40d6f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40d74: mov    rdi,r13
    0x2a40d77: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40d7c: lea    rdi,[rsp+0x8]
    0x2a40d81: mov    rsi,rax
    0x2a40d84: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40d89: mov    rdi,r13
    0x2a40d8c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40d91: xor    ebx,ebx
    0x2a40d93: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40d97: je     2a40bc6
    0x2a40d9d: mov    r13d,r14d
    0x2a40da0: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40da5: mov    rax,QWORD PTR [rdi]
    0x2a40da8: call   QWORD PTR [rax+0x38]
    0x2a40dab: mov    rdi,rax
    0x2a40dae: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x2a40db3: cmp    eax,DWORD PTR [rsp+0x14]
    0x2a40db7: jne    2a40e55
    0x2a40dbd: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40dc1: je     2a40ef3
    0x2a40dc7: mov    esi,DWORD PTR [rbp-0x8]
    0x2a40dca: xor    ecx,ecx
    0x2a40dcc: mov    rdx,QWORD PTR [rsp+0x18]
    0x2a40dd1: call   1f77820 <GameCore::Map::Improvement::Yields::GetYieldFromAdjacentDistrict(int, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*) const@plt>
    0x2a40dd6: mov    r14d,eax
    0x2a40dd9: add    r14d,r13d
    0x2a40ddc: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40ddf: cmp    ecx,0x2
    0x2a40de2: jl     2a40ded
    0x2a40de4: mov    eax,r14d
    0x2a40de7: cdq
    0x2a40de8: idiv   ecx
    0x2a40dea: mov    r14d,eax
    0x2a40ded: test   r14d,r14d
    0x2a40df0: jle    2a40e58
    0x2a40df2: test   bl,0x1
    0x2a40df5: jne    2a40e08
    0x2a40df7: lea    rdi,[rsp+0x8]
    0x2a40dfc: lea    rsi,[rip+0x4c6fe9]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40e03: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40e08: mov    rdi,rbp
    0x2a40e0b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40e10: lea    rbx,[rsp+0x58]
    0x2a40e15: mov    rdi,rbx
    0x2a40e18: mov    rsi,rax
    0x2a40e1b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40e20: mov    rdi,rbx
    0x2a40e23: mov    esi,r14d
    0x2a40e26: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40e2b: mov    rdi,rbx
    0x2a40e2e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40e33: lea    rdi,[rsp+0x8]
    0x2a40e38: mov    rsi,rax
    0x2a40e3b: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40e40: mov    rdi,rbx
    0x2a40e43: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40e48: xor    ebx,ebx
    0x2a40e4a: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40e4e: jns    2a40e62
    0x2a40e50: jmp    2a40f00
    0x2a40e55: mov    r14d,r13d
    0x2a40e58: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40e5c: js     2a40f00
    0x2a40e62: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40e67: mov    rax,QWORD PTR [rdi]
    0x2a40e6a: call   QWORD PTR [rax+0x30]
    0x2a40e6d: cmp    eax,DWORD PTR [rbp-0x14]
    0x2a40e70: jl     2a40f00
    0x2a40e76: add    r14d,DWORD PTR [rbp-0x8]
    0x2a40e7a: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40e7d: cmp    ecx,0x2
    0x2a40e80: jl     2a40e8b
    0x2a40e82: mov    eax,r14d
    0x2a40e85: cdq
    0x2a40e86: idiv   ecx
    0x2a40e88: mov    r14d,eax
    0x2a40e8b: test   r14d,r14d
    0x2a40e8e: jle    2a40f00
    0x2a40e90: test   bl,0x1
    0x2a40e93: jne    2a40ea6
    0x2a40e95: lea    rdi,[rsp+0x8]
    0x2a40e9a: lea    rsi,[rip+0x4c6f4b]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40ea1: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40ea6: mov    rdi,rbp
    0x2a40ea9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40eae: lea    rbx,[rsp+0x58]
    0x2a40eb3: mov    rdi,rbx
    0x2a40eb6: mov    rsi,rax
    0x2a40eb9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40ebe: mov    rdi,rbx
    0x2a40ec1: mov    esi,r14d
    0x2a40ec4: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40ec9: mov    rdi,rbx
    0x2a40ecc: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40ed1: lea    rdi,[rsp+0x8]
    0x2a40ed6: mov    rsi,rax
    0x2a40ed9: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40ede: mov    rdi,rbx
    0x2a40ee1: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40ee6: xor    ebx,ebx
    0x2a40ee8: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40eec: jne    2a40f06
    0x2a40eee: jmp    2a40f80
    0x2a40ef3: mov    r14d,r13d
    0x2a40ef6: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40efa: jns    2a40e62
    0x2a40f00: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40f04: je     2a40f80
    0x2a40f06: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40f0b: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x2a40f10: test   al,al
    0x2a40f12: je     2a40f80
    0x2a40f14: add    r14d,DWORD PTR [rbp-0x8]
    0x2a40f18: jle    2a40f80
    0x2a40f1a: test   bl,0x1
    0x2a40f1d: jne    2a40f30
    0x2a40f1f: lea    rdi,[rsp+0x8]
    0x2a40f24: lea    rsi,[rip+0x4c6ec1]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40f2b: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40f30: mov    rdi,rbp
    0x2a40f33: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40f38: lea    rbx,[rsp+0x58]
    0x2a40f3d: mov    rdi,rbx
    0x2a40f40: mov    rsi,rax
    0x2a40f43: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40f48: mov    rdi,rbx
    0x2a40f4b: mov    esi,r14d
    0x2a40f4e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40f53: mov    rdi,rbx
    0x2a40f56: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40f5b: lea    rdi,[rsp+0x8]
    0x2a40f60: mov    rsi,rax
    0x2a40f63: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40f68: mov    rdi,rbx
    0x2a40f6b: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40f70: xor    ebx,ebx
    0x2a40f72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a40f80: add    rbp,0x30
    0x2a40f84: add    r12,0xffffffffffffffd0
    0x2a40f88: jne    2a40b60
    0x2a40f8e: lea    rdi,[rsp+0x38]
    0x2a40f93: call   1eeabd0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::~vector()@plt>
    0x2a40f98: lea    rsi,[rsp+0x8]
    0x2a40f9d: mov    rdi,r15
    0x2a40fa0: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a40fa5: jmp    2a40fb1
    0x2a40fa7: xor    esi,esi
    0x2a40fa9: mov    rdi,r15
    0x2a40fac: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2a40fb1: lea    rdi,[rsp+0x8]
    0x2a40fb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a40fbb: mov    rax,r15
    0x2a40fbe: add    rsp,0xd8
    0x2a40fc5: pop    rbx
    0x2a40fc6: pop    r12
    0x2a40fc8: pop    r13
    0x2a40fca: pop    r14
    0x2a40fcc: pop    r15
    0x2a40fce: pop    rbp
    0x2a40fcf: ret
    0x2a40fd0: jmp    2a41010
    0x2a40fd2: jmp    2a41010
    0x2a40fd4: jmp    2a41010
    0x2a40fd6: jmp    2a41010
    0x2a40fd8: jmp    2a41010
    0x2a40fda: jmp    2a40fff
    0x2a40fdc: jmp    2a40ff0
    0x2a40fde: jmp    2a40fff
    0x2a40fe0: jmp    2a40fff
    0x2a40fe2: jmp    2a40ff0
    0x2a40fe4: jmp    2a40ff0
    0x2a40fe6: jmp    2a40fff
    0x2a40fe8: jmp    2a40fff
    0x2a40fea: jmp    2a40fff
    0x2a40fec: jmp    2a40ff0
    0x2a40fee: jmp    2a40ff0
    0x2a40ff0: mov    rbx,rax
    0x2a40ff3: lea    rdi,[rsp+0x58]
    0x2a40ff8: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40ffd: jmp    2a41002
    0x2a40fff: mov    rbx,rax
    0x2a41002: lea    rdi,[rsp+0x38]
    0x2a41007: call   1eeabd0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::~vector()@plt>
    0x2a4100c: jmp    2a41022
    0x2a4100e: jmp    2a41010
    0x2a41010: mov    rbx,rax
    0x2a41013: jmp    2a41022
    0x2a41015: mov    rbx,rax
    0x2a41018: lea    rdi,[rsp+0x58]
    0x2a4101d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a41022: lea    rdi,[rsp+0x8]
    0x2a41027: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a4102c: mov    rdi,rbx
    0x2a4102f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a409a0);
}

// XP2 pending 0x2a412e0
Yields::YieldContributions::YieldContributions() {
    /* XP2 assembly
    0x2a412e0: xorps  xmm0,xmm0
    0x2a412e3: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a412e7: mov    QWORD PTR [rdi+0x18],0x0
    0x2a412ef: ret
    */
    xp2::unimplemented(0x2a412e0);
}

// XP2 pending 0x2a412f0
Yields::YieldContributions::~YieldContributions() {
    /* XP2 assembly
    0x2a412f0: add    rdi,0x8
    0x2a412f4: jmp    1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2a412f0);
}

// XP2 pending 0x2a41530
Yields::YieldContributions::YieldContributions(Yields::YieldContributions &&) {
    /* XP2 assembly
    0x2a41530: mov    eax,DWORD PTR [rsi]
    0x2a41532: mov    DWORD PTR [rdi],eax
    0x2a41534: xorps  xmm0,xmm0
    0x2a41537: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a4153b: mov    QWORD PTR [rdi+0x18],0x0
    0x2a41543: mov    rax,QWORD PTR [rsi+0x8]
    0x2a41547: mov    QWORD PTR [rdi+0x8],rax
    0x2a4154b: mov    rax,QWORD PTR [rsi+0x10]
    0x2a4154f: mov    QWORD PTR [rdi+0x10],rax
    0x2a41553: mov    rax,QWORD PTR [rsi+0x18]
    0x2a41557: mov    QWORD PTR [rdi+0x18],rax
    0x2a4155b: movups XMMWORD PTR [rsi+0x8],xmm0
    0x2a4155f: mov    QWORD PTR [rsi+0x18],0x0
    0x2a41567: ret
    */
    xp2::unimplemented(0x2a41530);
}

} // namespace xp2::GameCore::Map::Improvement
