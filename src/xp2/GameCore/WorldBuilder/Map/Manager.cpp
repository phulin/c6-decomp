#include "xp2/GameCore/WorldBuilder/Map/Manager.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5ed20
void Manager::OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType) {
    /* XP2 assembly
    0x2d5ed20: push   rbp
    0x2d5ed21: push   r14
    0x2d5ed23: push   rbx
    0x2d5ed24: sub    rsp,0x10
    0x2d5ed28: mov    r14d,esi
    0x2d5ed2b: mov    ebp,edi
    0x2d5ed2d: lea    rbx,[rsp+0x8]
    0x2d5ed32: mov    rdi,rbx
    0x2d5ed35: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d5ed3a: mov    rdi,rbx
    0x2d5ed3d: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d5ed42: mov    rcx,QWORD PTR [rax]
    0x2d5ed45: mov    rdi,rax
    0x2d5ed48: mov    esi,ebp
    0x2d5ed4a: call   QWORD PTR [rcx+0x20]
    0x2d5ed4d: lea    rdi,[rsp+0x8]
    0x2d5ed52: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d5ed57: mov    rcx,QWORD PTR [rax]
    0x2d5ed5a: mov    rdi,rax
    0x2d5ed5d: mov    esi,r14d
    0x2d5ed60: call   QWORD PTR [rcx+0x20]
    0x2d5ed63: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d5ed68: mov    rbx,rax
    0x2d5ed6b: mov    rax,QWORD PTR [rbx]
    0x2d5ed6e: mov    rbp,QWORD PTR [rax+0x90]
    0x2d5ed75: lea    rdi,[rsp+0x8]
    0x2d5ed7a: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d5ed7f: lea    rdx,[rip+0x22b643]        # 2f8a3c9 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x119>
    0x2d5ed86: mov    esi,0x2
    0x2d5ed8b: mov    rdi,rbx
    0x2d5ed8e: mov    rcx,rax
    0x2d5ed91: call   rbp
    0x2d5ed93: lea    rdi,[rsp+0x8]
    0x2d5ed98: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d5ed9d: add    rsp,0x10
    0x2d5eda1: pop    rbx
    0x2d5eda2: pop    r14
    0x2d5eda4: pop    rbp
    0x2d5eda5: ret
    0x2d5eda6: mov    rbx,rax
    0x2d5eda9: lea    rdi,[rsp+0x8]
    0x2d5edae: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d5edb3: mov    rdi,rbx
    0x2d5edb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5ed20);
}

// XP2 pending 0x2d5fee0
Manager::Manager() {
    /* XP2 assembly
    0x2d5fee0: push   r14
    0x2d5fee2: push   rbx
    0x2d5fee3: push   rax
    0x2d5fee4: mov    rbx,rdi
    0x2d5fee7: call   1f2d1a0 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::unordered_map()@plt>
    0x2d5feec: lea    rdi,[rbx+0x48]
    0x2d5fef0: call   1ecdc30 <GameCore::WorldBuilder::ChangedObjects::ChangedObjects()@plt>
    0x2d5fef5: add    rsp,0x8
    0x2d5fef9: pop    rbx
    0x2d5fefa: pop    r14
    0x2d5fefc: ret
    0x2d5fefd: mov    r14,rax
    0x2d5ff00: mov    rdi,rbx
    0x2d5ff03: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d5ff08: mov    rdi,r14
    0x2d5ff0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5fee0);
}

// XP2 pending 0x2d5ff10
Manager::~Manager() {
    /* XP2 assembly
    0x2d5ff10: push   rbx
    0x2d5ff11: mov    rbx,rdi
    0x2d5ff14: lea    rdi,[rbx+0x48]
    0x2d5ff18: call   1e92200 <GameCore::WorldBuilder::ChangedObjects::~ChangedObjects()@plt>
    0x2d5ff1d: mov    rdi,rbx
    0x2d5ff20: pop    rbx
    0x2d5ff21: jmp    1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    */
    xp2::unimplemented(0x2d5ff10);
}

// XP2 pending 0x2d5ff30
void Manager::Initialize() {
    /* XP2 assembly
    0x2d5ff30: push   rbp
    0x2d5ff31: push   r14
    0x2d5ff33: push   rbx
    0x2d5ff34: mov    rbx,rdi
    0x2d5ff37: call   1f49e60 <GameCore::WorldBuilder::Map::Manager::ClearValueHandlers()@plt>
    0x2d5ff3c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5ff41: mov    r14d,eax
    0x2d5ff44: lea    rdx,[rip+0x22a42e]        # 2f8a379 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xc9>
    0x2d5ff4b: mov    edi,0x10
    0x2d5ff50: mov    ecx,0x399
    0x2d5ff55: mov    r8d,0x33
    0x2d5ff5b: xor    r9d,r9d
    0x2d5ff5e: mov    esi,r14d
    0x2d5ff61: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5ff66: mov    rbp,rax
    0x2d5ff69: lea    rsi,[rbx+0x48]
    0x2d5ff6d: mov    rdi,rbp
    0x2d5ff70: call   1e5b020 <GameCore::WorldBuilder::Map::PlotFeatureHandler::PlotFeatureHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5ff75: mov    esi,0x2f95b305
    0x2d5ff7a: mov    rdi,rbx
    0x2d5ff7d: mov    rdx,rbp
    0x2d5ff80: pop    rbx
    0x2d5ff81: pop    r14
    0x2d5ff83: pop    rbp
    0x2d5ff84: jmp    1f22a90 <GameCore::WorldBuilder::Map::Manager::RegisterValueHandler(unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d5ff89: mov    rbx,rax
    0x2d5ff8c: lea    rdx,[rip+0x22a3e6]        # 2f8a379 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xc9>
    0x2d5ff93: mov    ecx,0x399
    0x2d5ff98: mov    r8d,0x33
    0x2d5ff9e: xor    r9d,r9d
    0x2d5ffa1: mov    rdi,rbp
    0x2d5ffa4: mov    esi,r14d
    0x2d5ffa7: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5ffac: mov    rdi,rbx
    0x2d5ffaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5ff30);
}

// XP2 pending 0x2d5ffc0
void Manager::ClearValueHandlers() {
    /* XP2 assembly
    0x2d5ffc0: push   r14
    0x2d5ffc2: push   rbx
    0x2d5ffc3: push   rax
    0x2d5ffc4: mov    r14,rdi
    0x2d5ffc7: call   1f785f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::begin()@plt>
    0x2d5ffcc: mov    rbx,rax
    0x2d5ffcf: jmp    2d5ffe4
    0x2d5ffd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5ffe0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d5ffe4: mov    rdi,r14
    0x2d5ffe7: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d5ffec: cmp    rax,rbx
    0x2d5ffef: je     2d60002
    0x2d5fff1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d5fff5: test   rdi,rdi
    0x2d5fff8: je     2d5ffe0
    0x2d5fffa: mov    rax,QWORD PTR [rdi]
    0x2d5fffd: call   QWORD PTR [rax+0x28]
    0x2d60000: jmp    2d5ffe0
    0x2d60002: mov    rdi,r14
    0x2d60005: add    rsp,0x8
    0x2d60009: pop    rbx
    0x2d6000a: pop    r14
    0x2d6000c: jmp    1ed1710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::clear()@plt>
    */
    xp2::unimplemented(0x2d5ffc0);
}

// XP2 pending 0x2d60020
void Manager::RegisterValueHandler(unsigned int uiType, GameCore::WorldBuilder::Map::PlotValueHandler * pkHandler) {
    /* XP2 assembly
    0x2d60020: push   r15
    0x2d60022: push   r14
    0x2d60024: push   rbx
    0x2d60025: sub    rsp,0x10
    0x2d60029: mov    r14,rdx
    0x2d6002c: mov    r15,rdi
    0x2d6002f: mov    DWORD PTR [rsp+0xc],esi
    0x2d60033: lea    rsi,[rsp+0xc]
    0x2d60038: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d6003d: mov    rbx,rax
    0x2d60040: mov    rdi,r15
    0x2d60043: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d60048: cmp    rbx,rax
    0x2d6004b: je     2d60067
    0x2d6004d: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d60051: test   rdi,rdi
    0x2d60054: je     2d6005c
    0x2d60056: mov    rax,QWORD PTR [rdi]
    0x2d60059: call   QWORD PTR [rax+0x28]
    0x2d6005c: test   r14,r14
    0x2d6005f: je     2d6007e
    0x2d60061: mov    QWORD PTR [rbx+0x18],r14
    0x2d60065: jmp    2d6006c
    0x2d60067: test   r14,r14
    0x2d6006a: je     2d60089
    0x2d6006c: lea    rsi,[rsp+0xc]
    0x2d60071: mov    rdi,r15
    0x2d60074: call   1f89740 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::operator[](unsigned int const&)@plt>
    0x2d60079: mov    QWORD PTR [rax],r14
    0x2d6007c: jmp    2d60089
    0x2d6007e: mov    rdi,r15
    0x2d60081: mov    rsi,rbx
    0x2d60084: call   1e99130 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::erase(std::__1::__list_const_iterator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*>, void*>)@plt>
    0x2d60089: add    rsp,0x10
    0x2d6008d: pop    rbx
    0x2d6008e: pop    r14
    0x2d60090: pop    r15
    0x2d60092: ret
    */
    xp2::unimplemented(0x2d60020);
}

// XP2 pending 0x2d600a0
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2d600a0: jmp    1f49e60 <GameCore::WorldBuilder::Map::Manager::ClearValueHandlers()@plt>
    */
    xp2::unimplemented(0x2d600a0);
}

// XP2 pending 0x2d600b0
bool Manager::SetTerrain(GameCore::TerrainTypes eTerrainType, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d600b0: push   rbp
    0x2d600b1: push   r15
    0x2d600b3: push   r14
    0x2d600b5: push   r12
    0x2d600b7: push   rbx
    0x2d600b8: sub    rsp,0x20
    0x2d600bc: mov    r15,rdx
    0x2d600bf: mov    r14,rdi
    0x2d600c2: mov    DWORD PTR [rsp+0x14],esi
    0x2d600c6: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d600cb: mov    rcx,QWORD PTR [rax]
    0x2d600ce: mov    rdi,rax
    0x2d600d1: mov    rsi,r15
    0x2d600d4: call   QWORD PTR [rcx+0x70]
    0x2d600d7: mov    QWORD PTR [rsp+0x8],rax
    0x2d600dc: test   rax,rax
    0x2d600df: je     2d6016e
    0x2d600e5: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2d600ea: mov    esi,DWORD PTR [rsp+0x14]
    0x2d600ee: mov    rdi,rax
    0x2d600f1: call   1fb16d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::Find(unsigned int) const@plt>
    0x2d600f6: mov    r12,rax
    0x2d600f9: test   r12,r12
    0x2d600fc: je     2d6016e
    0x2d600fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d60103: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2d60108: mov    ebx,eax
    0x2d6010a: mov    DWORD PTR [rsp+0x4],ebx
    0x2d6010e: mov    rdi,r12
    0x2d60111: call   1f998a0 <GameCore::Definition::Terrain::IsImpassable() const@plt>
    0x2d60116: test   al,al
    0x2d60118: jne    2d60126
    0x2d6011a: mov    rdi,r12
    0x2d6011d: call   1e31c40 <GameCore::Definition::Terrain::IsWater() const@plt>
    0x2d60122: test   al,al
    0x2d60124: je     2d60136
    0x2d60126: mov    rdi,r12
    0x2d60129: call   1f8d0e0 <GameCore::Definition::Terrain::IsMountain() const@plt>
    0x2d6012e: test   al,al
    0x2d60130: je     2d60175
    0x2d60132: mov    ebx,DWORD PTR [rsp+0x4]
    0x2d60136: cmp    ebx,0xffffffff
    0x2d60139: jne    2d6017d
    0x2d6013b: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60140: mov    rdi,rax
    0x2d60143: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d60148: mov    rbx,rax
    0x2d6014b: mov    rsi,QWORD PTR [rsp+0x8]
    0x2d60150: lea    rbp,[rsp+0x18]
    0x2d60155: mov    rdi,rbp
    0x2d60158: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d6015d: mov    rdi,rbx
    0x2d60160: mov    rsi,rbp
    0x2d60163: call   1f73b50 <GameCore::Map::Terrain::Builder::GetClosestContinentType(GameCore::PlotCoord) const@plt>
    0x2d60168: mov    DWORD PTR [rsp+0x4],eax
    0x2d6016c: jmp    2d6017d
    0x2d6016e: xor    eax,eax
    0x2d60170: jmp    2d6030c
    0x2d60175: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2d6017d: mov    rdi,r12
    0x2d60180: call   1e31c40 <GameCore::Definition::Terrain::IsWater() const@plt>
    0x2d60185: cmp    DWORD PTR [rsp+0x4],0xffffffff
    0x2d6018a: jne    2d60198
    0x2d6018c: test   al,al
    0x2d6018e: jne    2d60198
    0x2d60190: mov    DWORD PTR [rsp+0x4],0x0
    0x2d60198: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6019d: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d601a2: mov    ebp,eax
    0x2d601a4: mov    rdi,r12
    0x2d601a7: call   1e31c40 <GameCore::Definition::Terrain::IsWater() const@plt>
    0x2d601ac: mov    ebx,eax
    0x2d601ae: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d601b3: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2d601b8: xor    bl,0x1
    0x2d601bb: test   bpl,bpl
    0x2d601be: jne    2d60264
    0x2d601c4: cmp    eax,0xffffffff
    0x2d601c7: je     2d60264
    0x2d601cd: test   bl,bl
    0x2d601cf: jne    2d60264
    0x2d601d5: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d601da: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x2d601df: test   al,al
    0x2d601e1: je     2d60275
    0x2d601e7: xor    esi,esi
    0x2d601e9: mov    ecx,0x5
    0x2d601ee: xor    r8d,r8d
    0x2d601f1: mov    rdi,r14
    0x2d601f4: mov    rdx,r15
    0x2d601f7: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d601fc: xor    esi,esi
    0x2d601fe: mov    ecx,0x4
    0x2d60203: xor    r8d,r8d
    0x2d60206: mov    rdi,r14
    0x2d60209: mov    rdx,r15
    0x2d6020c: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60211: xor    esi,esi
    0x2d60213: mov    ecx,0x3
    0x2d60218: xor    r8d,r8d
    0x2d6021b: mov    rdi,r14
    0x2d6021e: mov    rdx,r15
    0x2d60221: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60226: xor    esi,esi
    0x2d60228: mov    ecx,0x2
    0x2d6022d: xor    r8d,r8d
    0x2d60230: mov    rdi,r14
    0x2d60233: mov    rdx,r15
    0x2d60236: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d6023b: xor    esi,esi
    0x2d6023d: mov    ecx,0x1
    0x2d60242: xor    r8d,r8d
    0x2d60245: mov    rdi,r14
    0x2d60248: mov    rdx,r15
    0x2d6024b: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60250: xor    esi,esi
    0x2d60252: xor    ecx,ecx
    0x2d60254: xor    r8d,r8d
    0x2d60257: mov    rdi,r14
    0x2d6025a: mov    rdx,r15
    0x2d6025d: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60262: jmp    2d60275
    0x2d60264: cmp    eax,0xffffffff
    0x2d60267: setne  al
    0x2d6026a: and    al,bl
    0x2d6026c: and    bpl,al
    0x2d6026f: cmp    bpl,0x1
    0x2d60273: jne    2d602f0
    0x2d60275: xor    esi,esi
    0x2d60277: mov    ecx,0x5
    0x2d6027c: xor    r8d,r8d
    0x2d6027f: mov    rdi,r14
    0x2d60282: mov    rdx,r15
    0x2d60285: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d6028a: xor    esi,esi
    0x2d6028c: mov    ecx,0x4
    0x2d60291: xor    r8d,r8d
    0x2d60294: mov    rdi,r14
    0x2d60297: mov    rdx,r15
    0x2d6029a: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d6029f: xor    esi,esi
    0x2d602a1: mov    ecx,0x3
    0x2d602a6: xor    r8d,r8d
    0x2d602a9: mov    rdi,r14
    0x2d602ac: mov    rdx,r15
    0x2d602af: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602b4: xor    esi,esi
    0x2d602b6: mov    ecx,0x2
    0x2d602bb: xor    r8d,r8d
    0x2d602be: mov    rdi,r14
    0x2d602c1: mov    rdx,r15
    0x2d602c4: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602c9: xor    esi,esi
    0x2d602cb: mov    ecx,0x1
    0x2d602d0: xor    r8d,r8d
    0x2d602d3: mov    rdi,r14
    0x2d602d6: mov    rdx,r15
    0x2d602d9: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602de: xor    esi,esi
    0x2d602e0: xor    ecx,ecx
    0x2d602e2: xor    r8d,r8d
    0x2d602e5: mov    rdi,r14
    0x2d602e8: mov    rdx,r15
    0x2d602eb: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602f0: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d602f5: lea    rsi,[rsp+0x14]
    0x2d602fa: lea    rdx,[rsp+0x4]
    0x2d602ff: lea    rcx,[rsp+0x8]
    0x2d60304: mov    rdi,rax
    0x2d60307: call   1f37560 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes&, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&>(GameCore::TerrainTypes&, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d6030c: add    rsp,0x20
    0x2d60310: pop    rbx
    0x2d60311: pop    r12
    0x2d60313: pop    r14
    0x2d60315: pop    r15
    0x2d60317: pop    rbp
    0x2d60318: ret
    */
    xp2::unimplemented(0x2d600b0);
}

// XP2 pending 0x2d60320
GameCore::WorldBuilder::Command::IResultCode Manager::EditRiver(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation) {
    /* XP2 assembly
    0x2d60320: push   rbp
    0x2d60321: push   r15
    0x2d60323: push   r14
    0x2d60325: push   r13
    0x2d60327: push   r12
    0x2d60329: push   rbx
    0x2d6032a: sub    rsp,0x18
    0x2d6032e: mov    r14d,r8d
    0x2d60331: mov    ebp,ecx
    0x2d60333: mov    r13,rdx
    0x2d60336: mov    r15,rdi
    0x2d60339: mov    BYTE PTR [rsp+0x3],sil
    0x2d6033e: mov    DWORD PTR [rsp+0x4],ebp
    0x2d60342: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60347: mov    rbx,rax
    0x2d6034a: lea    rdi,[rsp+0x8]
    0x2d6034f: mov    rsi,rbx
    0x2d60352: mov    rdx,r13
    0x2d60355: mov    ecx,ebp
    0x2d60357: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d6035c: mov    rdi,rbx
    0x2d6035f: mov    rsi,r13
    0x2d60362: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60367: mov    r12d,0x2742d90b
    0x2d6036d: test   al,al
    0x2d6036f: je     2d6048a
    0x2d60375: lea    rsi,[rsp+0x8]
    0x2d6037a: mov    rdi,rbx
    0x2d6037d: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60382: test   al,al
    0x2d60384: je     2d6048a
    0x2d6038a: cmp    BYTE PTR [rsp+0x3],0x0
    0x2d6038f: mov    esi,DWORD PTR [rsp+0x4]
    0x2d60393: je     2d603a1
    0x2d60395: xor    edx,edx
    0x2d60397: mov    rdi,r13
    0x2d6039a: call   1f20700 <GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >*)@plt>
    0x2d6039f: jmp    2d603a9
    0x2d603a1: mov    rdi,r13
    0x2d603a4: call   1faab10 <GameCore::WorldBuilder::Map::CommandEditRiver::CanRemoveRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes)@plt>
    0x2d603a9: mov    r12d,eax
    0x2d603ac: test   r12d,r12d
    0x2d603af: jne    2d6048a
    0x2d603b5: mov    rax,QWORD PTR [rbx]
    0x2d603b8: mov    rdi,rbx
    0x2d603bb: mov    rsi,r13
    0x2d603be: call   QWORD PTR [rax+0x70]
    0x2d603c1: mov    QWORD PTR [rsp+0x10],rax
    0x2d603c6: mov    ecx,DWORD PTR [rsp+0x4]
    0x2d603ca: cmp    rcx,0x5
    0x2d603ce: ja     2d60420
    0x2d603d0: lea    rdx,[rip+0x2297fd]        # 2f89bd4 <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0xc4>
    0x2d603d7: movsxd rcx,DWORD PTR [rdx+rcx*4]
    0x2d603db: add    rcx,rdx
    0x2d603de: jmp    rcx
    0x2d603e0: movzx  esi,BYTE PTR [rsp+0x3]
    0x2d603e5: movzx  r8d,r14b
    0x2d603e9: lea    rdx,[rsp+0x8]
    0x2d603ee: mov    ecx,0x3
    0x2d603f3: jmp    2d6047f
    0x2d603f8: mov    rdi,rax
    0x2d603fb: call   1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    0x2d60400: jmp    2d60414
    0x2d60402: mov    rdi,rax
    0x2d60405: call   1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    0x2d6040a: jmp    2d60414
    0x2d6040c: mov    rdi,rax
    0x2d6040f: call   1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    0x2d60414: movzx  eax,al
    0x2d60417: movzx  ecx,BYTE PTR [rsp+0x3]
    0x2d6041c: cmp    eax,ecx
    0x2d6041e: jne    2d6042b
    0x2d60420: mov    r12d,0x2742d90b
    0x2d60426: test   r14b,r14b
    0x2d60429: je     2d6048a
    0x2d6042b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60430: lea    rsi,[rsp+0x3]
    0x2d60435: lea    rdx,[rsp+0x4]
    0x2d6043a: lea    rcx,[rsp+0x10]
    0x2d6043f: mov    rdi,rax
    0x2d60442: call   1f21390 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditRiver, bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&>(bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60447: xor    ecx,ecx
    0x2d60449: test   al,al
    0x2d6044b: mov    r12d,0x2742d90b
    0x2d60451: cmovne r12d,ecx
    0x2d60455: jmp    2d6048a
    0x2d60457: movzx  esi,BYTE PTR [rsp+0x3]
    0x2d6045c: movzx  r8d,r14b
    0x2d60460: lea    rdx,[rsp+0x8]
    0x2d60465: mov    ecx,0x1
    0x2d6046a: jmp    2d6047f
    0x2d6046c: movzx  esi,BYTE PTR [rsp+0x3]
    0x2d60471: movzx  r8d,r14b
    0x2d60475: lea    rdx,[rsp+0x8]
    0x2d6047a: mov    ecx,0x2
    0x2d6047f: mov    rdi,r15
    0x2d60482: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60487: mov    r12d,eax
    0x2d6048a: mov    eax,r12d
    0x2d6048d: add    rsp,0x18
    0x2d60491: pop    rbx
    0x2d60492: pop    r12
    0x2d60494: pop    r13
    0x2d60496: pop    r14
    0x2d60498: pop    r15
    0x2d6049a: pop    rbp
    0x2d6049b: ret
    */
    xp2::unimplemented(0x2d60320);
}

// XP2 pending 0x2d604a0
bool Manager::EditCliff(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation) {
    /* XP2 assembly
    0x2d604a0: push   rbp
    0x2d604a1: push   r15
    0x2d604a3: push   r14
    0x2d604a5: push   r12
    0x2d604a7: push   rbx
    0x2d604a8: sub    rsp,0x20
    0x2d604ac: mov    r14d,r8d
    0x2d604af: mov    ebp,ecx
    0x2d604b1: mov    r12,rdx
    0x2d604b4: mov    r15,rdi
    0x2d604b7: mov    BYTE PTR [rsp+0x7],sil
    0x2d604bc: mov    DWORD PTR [rsp+0x14],ebp
    0x2d604c0: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d604c5: mov    rbx,rax
    0x2d604c8: lea    rdi,[rsp+0x8]
    0x2d604cd: mov    rsi,rbx
    0x2d604d0: mov    rdx,r12
    0x2d604d3: mov    ecx,ebp
    0x2d604d5: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d604da: mov    rdi,rbx
    0x2d604dd: mov    rsi,r12
    0x2d604e0: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d604e5: test   al,al
    0x2d604e7: je     2d605ac
    0x2d604ed: lea    rsi,[rsp+0x8]
    0x2d604f2: mov    rdi,rbx
    0x2d604f5: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d604fa: test   al,al
    0x2d604fc: je     2d605ac
    0x2d60502: cmp    BYTE PTR [rsp+0x7],0x0
    0x2d60507: je     2d6053c
    0x2d60509: mov    rax,QWORD PTR [rbx]
    0x2d6050c: mov    rdi,rbx
    0x2d6050f: mov    rsi,r12
    0x2d60512: call   QWORD PTR [rax+0x78]
    0x2d60515: mov    rdi,rax
    0x2d60518: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d6051d: mov    ebp,eax
    0x2d6051f: mov    rax,QWORD PTR [rbx]
    0x2d60522: lea    rsi,[rsp+0x8]
    0x2d60527: mov    rdi,rbx
    0x2d6052a: call   QWORD PTR [rax+0x78]
    0x2d6052d: mov    rdi,rax
    0x2d60530: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d60535: xor    al,bpl
    0x2d60538: cmp    al,0x1
    0x2d6053a: jne    2d605ac
    0x2d6053c: mov    rax,QWORD PTR [rbx]
    0x2d6053f: mov    rdi,rbx
    0x2d60542: mov    rsi,r12
    0x2d60545: call   QWORD PTR [rax+0x70]
    0x2d60548: mov    QWORD PTR [rsp+0x18],rax
    0x2d6054d: mov    ecx,DWORD PTR [rsp+0x14]
    0x2d60551: cmp    rcx,0x5
    0x2d60555: ja     2d605a7
    0x2d60557: lea    rdx,[rip+0x22968e]        # 2f89bec <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0xdc>
    0x2d6055e: movsxd rcx,DWORD PTR [rdx+rcx*4]
    0x2d60562: add    rcx,rdx
    0x2d60565: jmp    rcx
    0x2d60567: movzx  esi,BYTE PTR [rsp+0x7]
    0x2d6056c: movzx  r8d,r14b
    0x2d60570: lea    rdx,[rsp+0x8]
    0x2d60575: mov    ecx,0x3
    0x2d6057a: jmp    2d60601
    0x2d6057f: mov    rdi,rax
    0x2d60582: call   1fb8eb0 <GameCore::Map::Plot::Instance::IsWOfCliff() const@plt>
    0x2d60587: jmp    2d6059b
    0x2d60589: mov    rdi,rax
    0x2d6058c: call   1fb8d20 <GameCore::Map::Plot::Instance::IsNWOfCliff() const@plt>
    0x2d60591: jmp    2d6059b
    0x2d60593: mov    rdi,rax
    0x2d60596: call   1fb8d28 <GameCore::Map::Plot::Instance::IsNEOfCliff() const@plt>
    0x2d6059b: movzx  eax,al
    0x2d6059e: movzx  ecx,BYTE PTR [rsp+0x7]
    0x2d605a3: cmp    eax,ecx
    0x2d605a5: jne    2d605bb
    0x2d605a7: test   r14b,r14b
    0x2d605aa: jne    2d605bb
    0x2d605ac: xor    eax,eax
    0x2d605ae: add    rsp,0x20
    0x2d605b2: pop    rbx
    0x2d605b3: pop    r12
    0x2d605b5: pop    r14
    0x2d605b7: pop    r15
    0x2d605b9: pop    rbp
    0x2d605ba: ret
    0x2d605bb: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d605c0: lea    rsi,[rsp+0x7]
    0x2d605c5: lea    rdx,[rsp+0x14]
    0x2d605ca: lea    rcx,[rsp+0x18]
    0x2d605cf: mov    rdi,rax
    0x2d605d2: call   1f208a0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditCliff, bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&>(bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d605d7: jmp    2d60609
    0x2d605d9: movzx  esi,BYTE PTR [rsp+0x7]
    0x2d605de: movzx  r8d,r14b
    0x2d605e2: lea    rdx,[rsp+0x8]
    0x2d605e7: mov    ecx,0x1
    0x2d605ec: jmp    2d60601
    0x2d605ee: movzx  esi,BYTE PTR [rsp+0x7]
    0x2d605f3: movzx  r8d,r14b
    0x2d605f7: lea    rdx,[rsp+0x8]
    0x2d605fc: mov    ecx,0x2
    0x2d60601: mov    rdi,r15
    0x2d60604: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60609: jmp    2d605ae
    */
    xp2::unimplemented(0x2d604a0);
}

// XP2 pending 0x2d60610
bool Manager::SetContinent(GameCore::ContinentTypes eContinentType, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60610: push   rbp
    0x2d60611: push   rbx
    0x2d60612: sub    rsp,0x18
    0x2d60616: mov    rbx,rdx
    0x2d60619: mov    DWORD PTR [rsp+0x4],esi
    0x2d6061d: cmp    esi,0xffffffff
    0x2d60620: je     2d606ab
    0x2d60626: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2d6062b: mov    esi,DWORD PTR [rsp+0x4]
    0x2d6062f: mov    rdi,rax
    0x2d60632: call   1f836a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::Find(unsigned int) const@plt>
    0x2d60637: test   rax,rax
    0x2d6063a: je     2d606ab
    0x2d6063c: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60641: mov    rcx,QWORD PTR [rax]
    0x2d60644: mov    rdi,rax
    0x2d60647: mov    rsi,rbx
    0x2d6064a: call   QWORD PTR [rcx+0x70]
    0x2d6064d: mov    rbx,rax
    0x2d60650: mov    QWORD PTR [rsp+0x8],rbx
    0x2d60655: mov    rdi,rbx
    0x2d60658: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d6065d: test   al,al
    0x2d6065f: je     2d60672
    0x2d60661: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d60666: mov    rdi,rbx
    0x2d60669: call   1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x2d6066e: test   al,al
    0x2d60670: je     2d6067b
    0x2d60672: xor    ebp,ebp
    0x2d60674: test   rbx,rbx
    0x2d60677: jne    2d60693
    0x2d60679: jmp    2d606ab
    0x2d6067b: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d60680: mov    rdi,rbx
    0x2d60683: call   1fb91e0 <GameCore::Map::Plot::Instance::IsNaturalWonder() const@plt>
    0x2d60688: mov    ebp,eax
    0x2d6068a: xor    bpl,0x1
    0x2d6068e: test   rbx,rbx
    0x2d60691: je     2d606ab
    0x2d60693: mov    rdi,rbx
    0x2d60696: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2d6069b: cmp    eax,DWORD PTR [rsp+0x4]
    0x2d6069f: sete   al
    0x2d606a2: or     bpl,al
    0x2d606a5: cmp    bpl,0x1
    0x2d606a9: jne    2d606b4
    0x2d606ab: xor    eax,eax
    0x2d606ad: add    rsp,0x18
    0x2d606b1: pop    rbx
    0x2d606b2: pop    rbp
    0x2d606b3: ret
    0x2d606b4: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d606b9: mov    rbx,rax
    0x2d606bc: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d606c1: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2d606c6: mov    DWORD PTR [rsp+0x14],eax
    0x2d606ca: lea    rsi,[rsp+0x14]
    0x2d606cf: lea    rdx,[rsp+0x4]
    0x2d606d4: lea    rcx,[rsp+0x8]
    0x2d606d9: mov    rdi,rbx
    0x2d606dc: call   1f5eb00 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&>(GameCore::TerrainTypes&&, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d606e1: jmp    2d606ad
    */
    xp2::unimplemented(0x2d60610);
}

// XP2 pending 0x2d606f0
bool Manager::SetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eFeatureDirection, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d606f0: push   rbx
    0x2d606f1: sub    rsp,0x10
    0x2d606f5: mov    rbx,rcx
    0x2d606f8: mov    DWORD PTR [rsp+0x4],esi
    0x2d606fc: mov    DWORD PTR [rsp],edx
    0x2d606ff: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60704: mov    rcx,QWORD PTR [rax]
    0x2d60707: mov    rdi,rax
    0x2d6070a: mov    rsi,rbx
    0x2d6070d: call   QWORD PTR [rcx+0x70]
    0x2d60710: mov    QWORD PTR [rsp+0x8],rax
    0x2d60715: test   rax,rax
    0x2d60718: je     2d60736
    0x2d6071a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6071f: lea    rsi,[rsp+0x4]
    0x2d60724: mov    rdx,rsp
    0x2d60727: lea    rcx,[rsp+0x8]
    0x2d6072c: mov    rdi,rax
    0x2d6072f: call   1f7ddf0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&>(GameCore::FeatureTypes&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60734: jmp    2d60738
    0x2d60736: xor    eax,eax
    0x2d60738: add    rsp,0x10
    0x2d6073c: pop    rbx
    0x2d6073d: ret
    */
    xp2::unimplemented(0x2d606f0);
}

// XP2 pending 0x2d60740
bool Manager::SetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60740: push   rbx
    0x2d60741: sub    rsp,0x10
    0x2d60745: mov    rbx,rcx
    0x2d60748: mov    DWORD PTR [rsp+0x4],esi
    0x2d6074c: mov    DWORD PTR [rsp],edx
    0x2d6074f: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60754: mov    rcx,QWORD PTR [rax]
    0x2d60757: mov    rdi,rax
    0x2d6075a: mov    rsi,rbx
    0x2d6075d: call   QWORD PTR [rcx+0x70]
    0x2d60760: mov    QWORD PTR [rsp+0x8],rax
    0x2d60765: test   rax,rax
    0x2d60768: je     2d6081d
    0x2d6076e: cmp    DWORD PTR [rsp+0x4],0xffffffff
    0x2d60773: je     2d607d7
    0x2d60775: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d6077a: mov    esi,DWORD PTR [rsp+0x4]
    0x2d6077e: mov    rdi,rax
    0x2d60781: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2d60786: mov    rbx,rax
    0x2d60789: test   rbx,rbx
    0x2d6078c: je     2d6081d
    0x2d60792: mov    rdi,rbx
    0x2d60795: call   1f11860 <GameCore::Definition::Improvement::IsBarbarianCamp() const@plt>
    0x2d6079a: test   al,al
    0x2d6079c: je     2d607cb
    0x2d6079e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d607a3: mov    rdi,rax
    0x2d607a6: call   1f05ea0 <GameCore::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x2d607ab: mov    rbx,rax
    0x2d607ae: mov    rdi,rbx
    0x2d607b1: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2d607b6: test   eax,eax
    0x2d607b8: je     2d6081d
    0x2d607ba: xor    esi,esi
    0x2d607bc: mov    rdi,rbx
    0x2d607bf: call   1fa5730 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::at(unsigned int) const@plt>
    0x2d607c4: mov    eax,DWORD PTR [rax]
    0x2d607c6: mov    DWORD PTR [rsp],eax
    0x2d607c9: jmp    2d607de
    0x2d607cb: mov    rdi,rbx
    0x2d607ce: call   1f55110 <GameCore::Definition::Improvement::IsGoody() const@plt>
    0x2d607d3: test   al,al
    0x2d607d5: je     2d607fa
    0x2d607d7: mov    DWORD PTR [rsp],0xffffffff
    0x2d607de: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d607e3: lea    rsi,[rsp+0x4]
    0x2d607e8: mov    rdx,rsp
    0x2d607eb: lea    rcx,[rsp+0x8]
    0x2d607f0: mov    rdi,rax
    0x2d607f3: call   1f70780 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes&, GameCore::PlayerTypes&, GameCore::Map::Plot::Instance*&>(GameCore::ImprovementTypes&, GameCore::PlayerTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d607f8: jmp    2d6081f
    0x2d607fa: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d607ff: mov    esi,DWORD PTR [rsp]
    0x2d60802: mov    rdi,rax
    0x2d60805: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6080a: test   al,al
    0x2d6080c: je     2d6081d
    0x2d6080e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d60813: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d60818: cmp    eax,DWORD PTR [rsp]
    0x2d6081b: je     2d607de
    0x2d6081d: xor    eax,eax
    0x2d6081f: add    rsp,0x10
    0x2d60823: pop    rbx
    0x2d60824: ret
    */
    xp2::unimplemented(0x2d60740);
}

// XP2 pending 0x2d60830
bool Manager::SetResource(GameCore::ResourceTypes eResourceType, int iAmount, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60830: push   rbx
    0x2d60831: sub    rsp,0x10
    0x2d60835: mov    rbx,rcx
    0x2d60838: mov    DWORD PTR [rsp+0x4],esi
    0x2d6083c: mov    DWORD PTR [rsp],edx
    0x2d6083f: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60844: mov    rcx,QWORD PTR [rax]
    0x2d60847: mov    rdi,rax
    0x2d6084a: mov    rsi,rbx
    0x2d6084d: call   QWORD PTR [rcx+0x70]
    0x2d60850: mov    QWORD PTR [rsp+0x8],rax
    0x2d60855: test   rax,rax
    0x2d60858: je     2d60876
    0x2d6085a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6085f: lea    rsi,[rsp+0x4]
    0x2d60864: mov    rdx,rsp
    0x2d60867: lea    rcx,[rsp+0x8]
    0x2d6086c: mov    rdi,rax
    0x2d6086f: call   1e6c6a0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes&, int&, GameCore::Map::Plot::Instance*&>(GameCore::ResourceTypes&, int&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60874: jmp    2d60878
    0x2d60876: xor    eax,eax
    0x2d60878: add    rsp,0x10
    0x2d6087c: pop    rbx
    0x2d6087d: ret
    */
    xp2::unimplemented(0x2d60830);
}

// XP2 pending 0x2d60880
bool Manager::SetRoute(GameCore::RouteTypes eRouteType, bool bPillaged, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60880: push   rbx
    0x2d60881: sub    rsp,0x10
    0x2d60885: mov    rbx,rcx
    0x2d60888: mov    DWORD PTR [rsp+0x4],esi
    0x2d6088c: cmp    esi,0xffffffff
    0x2d6088f: setne  al
    0x2d60892: and    al,dl
    0x2d60894: mov    BYTE PTR [rsp+0x3],al
    0x2d60898: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d6089d: mov    rcx,QWORD PTR [rax]
    0x2d608a0: mov    rdi,rax
    0x2d608a3: mov    rsi,rbx
    0x2d608a6: call   QWORD PTR [rcx+0x70]
    0x2d608a9: mov    QWORD PTR [rsp+0x8],rax
    0x2d608ae: test   rax,rax
    0x2d608b1: je     2d608cd
    0x2d608b3: mov    rdi,rax
    0x2d608b6: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x2d608bb: test   al,al
    0x2d608bd: jne    2d608cd
    0x2d608bf: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d608c4: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d608c9: test   al,al
    0x2d608cb: je     2d608d5
    0x2d608cd: xor    eax,eax
    0x2d608cf: add    rsp,0x10
    0x2d608d3: pop    rbx
    0x2d608d4: ret
    0x2d608d5: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d608da: call   1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x2d608df: cmp    eax,DWORD PTR [rsp+0x4]
    0x2d608e3: jne    2d608fb
    0x2d608e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d608ea: call   1fb88a8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const@plt>
    0x2d608ef: movzx  eax,al
    0x2d608f2: movzx  ecx,BYTE PTR [rsp+0x3]
    0x2d608f7: cmp    eax,ecx
    0x2d608f9: je     2d608cd
    0x2d608fb: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60900: lea    rsi,[rsp+0x4]
    0x2d60905: lea    rdx,[rsp+0x3]
    0x2d6090a: lea    rcx,[rsp+0x8]
    0x2d6090f: mov    rdi,rax
    0x2d60912: call   1f84010 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes&, bool&, GameCore::Map::Plot::Instance*&>(GameCore::RouteTypes&, bool&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60917: jmp    2d608cf
    */
    xp2::unimplemented(0x2d60880);
}

// XP2 pending 0x2d60920
bool Manager::DoesPlotBorderRiver(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60920: push   rbp
    0x2d60921: push   r15
    0x2d60923: push   r14
    0x2d60925: push   r12
    0x2d60927: push   rbx
    0x2d60928: sub    rsp,0x10
    0x2d6092c: mov    r14,rsi
    0x2d6092f: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60934: mov    r12,rax
    0x2d60937: mov    rdi,r12
    0x2d6093a: mov    rsi,r14
    0x2d6093d: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60942: test   al,al
    0x2d60944: je     2d60a45
    0x2d6094a: mov    rax,QWORD PTR [r12]
    0x2d6094e: mov    rdi,r12
    0x2d60951: mov    rsi,r14
    0x2d60954: call   QWORD PTR [rax+0x70]
    0x2d60957: mov    rbp,rax
    0x2d6095a: mov    rdi,rbp
    0x2d6095d: call   1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    0x2d60962: mov    r15d,eax
    0x2d60965: mov    rdi,rbp
    0x2d60968: call   1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    0x2d6096d: mov    ebx,eax
    0x2d6096f: or     bl,r15b
    0x2d60972: mov    rdi,rbp
    0x2d60975: call   1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    0x2d6097a: mov    ebp,eax
    0x2d6097c: or     bpl,bl
    0x2d6097f: mov    rbx,rsp
    0x2d60982: xor    ecx,ecx
    0x2d60984: mov    rdi,rbx
    0x2d60987: mov    rsi,r12
    0x2d6098a: mov    rdx,r14
    0x2d6098d: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d60992: mov    rdi,r12
    0x2d60995: mov    rsi,rbx
    0x2d60998: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d6099d: test   al,al
    0x2d6099f: je     2d609b9
    0x2d609a1: mov    rax,QWORD PTR [r12]
    0x2d609a5: mov    rsi,rsp
    0x2d609a8: mov    rdi,r12
    0x2d609ab: call   QWORD PTR [rax+0x70]
    0x2d609ae: mov    rdi,rax
    0x2d609b1: call   1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    0x2d609b6: or     bpl,al
    0x2d609b9: lea    rdi,[rsp+0x8]
    0x2d609be: mov    ecx,0x4
    0x2d609c3: mov    rsi,r12
    0x2d609c6: mov    rdx,r14
    0x2d609c9: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d609ce: mov    rax,QWORD PTR [rsp+0x8]
    0x2d609d3: mov    QWORD PTR [rsp],rax
    0x2d609d7: mov    rsi,rsp
    0x2d609da: mov    rdi,r12
    0x2d609dd: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d609e2: test   al,al
    0x2d609e4: je     2d609fe
    0x2d609e6: mov    rax,QWORD PTR [r12]
    0x2d609ea: mov    rsi,rsp
    0x2d609ed: mov    rdi,r12
    0x2d609f0: call   QWORD PTR [rax+0x70]
    0x2d609f3: mov    rdi,rax
    0x2d609f6: call   1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    0x2d609fb: or     bpl,al
    0x2d609fe: lea    rdi,[rsp+0x8]
    0x2d60a03: mov    ecx,0x5
    0x2d60a08: mov    rsi,r12
    0x2d60a0b: mov    rdx,r14
    0x2d60a0e: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d60a13: mov    rax,QWORD PTR [rsp+0x8]
    0x2d60a18: mov    QWORD PTR [rsp],rax
    0x2d60a1c: mov    rsi,rsp
    0x2d60a1f: mov    rdi,r12
    0x2d60a22: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60a27: test   al,al
    0x2d60a29: je     2d60a47
    0x2d60a2b: mov    rax,QWORD PTR [r12]
    0x2d60a2f: mov    rsi,rsp
    0x2d60a32: mov    rdi,r12
    0x2d60a35: call   QWORD PTR [rax+0x70]
    0x2d60a38: mov    rdi,rax
    0x2d60a3b: call   1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    0x2d60a40: or     bpl,al
    0x2d60a43: jmp    2d60a47
    0x2d60a45: xor    ebp,ebp
    0x2d60a47: mov    eax,ebp
    0x2d60a49: add    rsp,0x10
    0x2d60a4d: pop    rbx
    0x2d60a4e: pop    r12
    0x2d60a50: pop    r14
    0x2d60a52: pop    r15
    0x2d60a54: pop    rbp
    0x2d60a55: ret
    */
    xp2::unimplemented(0x2d60920);
}

// XP2 pending 0x2d60a60
bool Manager::SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60a60: push   r14
    0x2d60a62: push   rbx
    0x2d60a63: push   rax
    0x2d60a64: mov    BYTE PTR [rsp+0x3],sil
    0x2d60a69: mov    r14,rcx
    0x2d60a6c: mov    DWORD PTR [rsp+0x4],edx
    0x2d60a70: cmp    edx,0x3f
    0x2d60a73: ja     2d60ab8
    0x2d60a75: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d60a7a: mov    rdi,rax
    0x2d60a7d: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2d60a82: mov    esi,DWORD PTR [rsp+0x4]
    0x2d60a86: mov    rdi,rax
    0x2d60a89: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d60a8e: mov    rbx,rax
    0x2d60a91: mov    rdi,rbx
    0x2d60a94: mov    rsi,r14
    0x2d60a97: call   1f5ed90 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(GameCore::PlotCoord const&) const@plt>
    0x2d60a9c: test   ax,ax
    0x2d60a9f: jg     2d60ab8
    0x2d60aa1: mov    rdi,rbx
    0x2d60aa4: mov    rsi,r14
    0x2d60aa7: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2d60aac: movzx  eax,al
    0x2d60aaf: movzx  ecx,BYTE PTR [rsp+0x3]
    0x2d60ab4: cmp    eax,ecx
    0x2d60ab6: jne    2d60ac2
    0x2d60ab8: xor    eax,eax
    0x2d60aba: add    rsp,0x8
    0x2d60abe: pop    rbx
    0x2d60abf: pop    r14
    0x2d60ac1: ret
    0x2d60ac2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60ac7: lea    rsi,[rsp+0x3]
    0x2d60acc: lea    rdx,[rsp+0x4]
    0x2d60ad1: mov    rdi,rax
    0x2d60ad4: mov    rcx,r14
    0x2d60ad7: call   1f5e060 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord const&>(bool&, GameCore::PlayerTypes&, GameCore::PlotCoord const&)@plt>
    0x2d60adc: jmp    2d60aba
    */
    xp2::unimplemented(0x2d60a60);
}

// XP2 pending 0x2d60ae0
bool Manager::SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::WorldBuilder::Map::PlotIndicies & kPlots) {
    /* XP2 assembly
    0x2d60ae0: push   rbp
    0x2d60ae1: push   r15
    0x2d60ae3: push   r14
    0x2d60ae5: push   r13
    0x2d60ae7: push   r12
    0x2d60ae9: push   rbx
    0x2d60aea: sub    rsp,0x18
    0x2d60aee: mov    BYTE PTR [rsp+0xb],sil
    0x2d60af3: mov    rbp,rcx
    0x2d60af6: mov    DWORD PTR [rsp+0xc],edx
    0x2d60afa: cmp    edx,0x3f
    0x2d60afd: ja     2d60bd3
    0x2d60b03: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d60b08: mov    rbx,rax
    0x2d60b0b: mov    rdi,rbx
    0x2d60b0e: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2d60b13: mov    esi,DWORD PTR [rsp+0xc]
    0x2d60b17: mov    rdi,rax
    0x2d60b1a: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d60b1f: mov    r14,rax
    0x2d60b22: mov    r13,QWORD PTR [rbp+0x0]
    0x2d60b26: mov    r15,QWORD PTR [rbp+0x8]
    0x2d60b2a: cmp    r13,r15
    0x2d60b2d: je     2d60bd3
    0x2d60b33: xor    r12d,r12d
    0x2d60b36: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d60b40: mov    ebp,DWORD PTR [r13+0x0]
    0x2d60b44: mov    rdi,rbx
    0x2d60b47: mov    esi,ebp
    0x2d60b49: call   1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    0x2d60b4e: test   al,al
    0x2d60b50: je     2d60bc0
    0x2d60b52: mov    rdi,r14
    0x2d60b55: mov    esi,ebp
    0x2d60b57: call   1ec1d60 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x2d60b5c: test   ax,ax
    0x2d60b5f: jg     2d60bc0
    0x2d60b61: mov    rdi,r14
    0x2d60b64: mov    esi,ebp
    0x2d60b66: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2d60b6b: movzx  eax,al
    0x2d60b6e: movzx  ecx,BYTE PTR [rsp+0xb]
    0x2d60b73: cmp    eax,ecx
    0x2d60b75: je     2d60bc0
    0x2d60b77: test   r12b,0x1
    0x2d60b7b: jne    2d60b8a
    0x2d60b7d: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60b82: mov    rdi,rax
    0x2d60b85: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d60b8a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60b8f: mov    r12,rax
    0x2d60b92: lea    rax,[rsp+0x10]
    0x2d60b97: mov    rdi,rax
    0x2d60b9a: mov    rsi,rbx
    0x2d60b9d: mov    edx,ebp
    0x2d60b9f: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d60ba4: mov    rdi,r12
    0x2d60ba7: lea    rsi,[rsp+0xb]
    0x2d60bac: lea    rdx,[rsp+0xc]
    0x2d60bb1: lea    rcx,[rsp+0x10]
    0x2d60bb6: call   1e42960 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord>(bool&, GameCore::PlayerTypes&, GameCore::PlotCoord&&)@plt>
    0x2d60bbb: mov    r12b,0x1
    0x2d60bbe: xchg   ax,ax
    0x2d60bc0: add    r13,0x4
    0x2d60bc4: cmp    r15,r13
    0x2d60bc7: jne    2d60b40
    0x2d60bcd: test   r12b,0x1
    0x2d60bd1: jne    2d60be4
    0x2d60bd3: xor    eax,eax
    0x2d60bd5: add    rsp,0x18
    0x2d60bd9: pop    rbx
    0x2d60bda: pop    r12
    0x2d60bdc: pop    r13
    0x2d60bde: pop    r14
    0x2d60be0: pop    r15
    0x2d60be2: pop    rbp
    0x2d60be3: ret
    0x2d60be4: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60be9: mov    rdi,rax
    0x2d60bec: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d60bf1: mov    al,0x1
    0x2d60bf3: jmp    2d60bd5
    */
    xp2::unimplemented(0x2d60ae0);
}

// XP2 pending 0x2d60c00
bool Manager::SetAllRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d60c00: push   rbp
    0x2d60c01: push   r15
    0x2d60c03: push   r14
    0x2d60c05: push   r13
    0x2d60c07: push   r12
    0x2d60c09: push   rbx
    0x2d60c0a: sub    rsp,0x18
    0x2d60c0e: mov    BYTE PTR [rsp+0xb],sil
    0x2d60c13: mov    DWORD PTR [rsp+0xc],edx
    0x2d60c17: cmp    edx,0x3f
    0x2d60c1a: ja     2d60cde
    0x2d60c20: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d60c25: mov    r14,rax
    0x2d60c28: mov    rdi,r14
    0x2d60c2b: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2d60c30: mov    esi,DWORD PTR [rsp+0xc]
    0x2d60c34: mov    rdi,rax
    0x2d60c37: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d60c3c: mov    rbx,rax
    0x2d60c3f: mov    rdi,r14
    0x2d60c42: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d60c47: mov    r15d,eax
    0x2d60c4a: xor    ebp,ebp
    0x2d60c4c: test   r15d,r15d
    0x2d60c4f: jle    2d60cf2
    0x2d60c55: lea    r12,[rsp+0x10]
    0x2d60c5a: xor    r13d,r13d
    0x2d60c5d: nop    DWORD PTR [rax]
    0x2d60c60: mov    rdi,rbx
    0x2d60c63: mov    esi,ebp
    0x2d60c65: call   1ec1d60 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x2d60c6a: test   ax,ax
    0x2d60c6d: jg     2d60cd0
    0x2d60c6f: mov    rdi,rbx
    0x2d60c72: mov    esi,ebp
    0x2d60c74: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2d60c79: movzx  eax,al
    0x2d60c7c: movzx  ecx,BYTE PTR [rsp+0xb]
    0x2d60c81: cmp    eax,ecx
    0x2d60c83: je     2d60cd0
    0x2d60c85: test   r13b,0x1
    0x2d60c89: jne    2d60c98
    0x2d60c8b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60c90: mov    rdi,rax
    0x2d60c93: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d60c98: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60c9d: mov    r13,rax
    0x2d60ca0: mov    rdi,r12
    0x2d60ca3: mov    rsi,r14
    0x2d60ca6: mov    edx,ebp
    0x2d60ca8: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d60cad: mov    rdi,r13
    0x2d60cb0: lea    rsi,[rsp+0xb]
    0x2d60cb5: lea    rdx,[rsp+0xc]
    0x2d60cba: mov    rcx,r12
    0x2d60cbd: call   1e42960 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord>(bool&, GameCore::PlayerTypes&, GameCore::PlotCoord&&)@plt>
    0x2d60cc2: mov    r13b,0x1
    0x2d60cc5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d60cd0: add    ebp,0x1
    0x2d60cd3: cmp    r15d,ebp
    0x2d60cd6: jne    2d60c60
    0x2d60cd8: test   r13b,0x1
    0x2d60cdc: jne    2d60ce2
    0x2d60cde: xor    ebp,ebp
    0x2d60ce0: jmp    2d60cf2
    0x2d60ce2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60ce7: mov    rdi,rax
    0x2d60cea: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d60cef: mov    bpl,0x1
    0x2d60cf2: mov    eax,ebp
    0x2d60cf4: add    rsp,0x18
    0x2d60cf8: pop    rbx
    0x2d60cf9: pop    r12
    0x2d60cfb: pop    r13
    0x2d60cfd: pop    r14
    0x2d60cff: pop    r15
    0x2d60d01: pop    rbp
    0x2d60d02: ret
    */
    xp2::unimplemented(0x2d60c00);
}

// XP2 pending 0x2d60d10
GameCore::WorldBuilder::Map::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x2d60d10: push   rax
    0x2d60d11: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d60d16: mov    rdi,rax
    0x2d60d19: call   1f1a810 <GameCore::WorldBuilder::Manager::GetMapManager()@plt>
    0x2d60d1e: pop    rcx
    0x2d60d1f: ret
    */
    xp2::unimplemented(0x2d60d10);
}

// XP2 pending 0x2d60d20
void Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName, xp2::Type<"Data::TypedVariant"> && kValue) {
    /* XP2 assembly
    0x2d60d20: push   rbp
    0x2d60d21: push   r15
    0x2d60d23: push   r14
    0x2d60d25: push   r13
    0x2d60d27: push   r12
    0x2d60d29: push   rbx
    0x2d60d2a: sub    rsp,0x28
    0x2d60d2e: mov    r13,r8
    0x2d60d31: mov    rbx,rcx
    0x2d60d34: mov    r14d,edx
    0x2d60d37: mov    r15d,esi
    0x2d60d3a: mov    r12,rdi
    0x2d60d3d: mov    rbp,rsp
    0x2d60d40: mov    rdi,rbp
    0x2d60d43: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d60d48: mov    rdi,rbp
    0x2d60d4b: mov    rsi,rbx
    0x2d60d4e: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d60d53: mov    rdi,rsp
    0x2d60d56: mov    rsi,r13
    0x2d60d59: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d60d5e: mov    rcx,rsp
    0x2d60d61: mov    rdi,r12
    0x2d60d64: mov    esi,r15d
    0x2d60d67: mov    edx,r14d
    0x2d60d6a: call   1fb6480 <GameCore::WorldBuilder::Map::Manager::SetPlotValue(int, GameCore::Map::Properties::Types, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d60d6f: mov    rdi,rsp
    0x2d60d72: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d60d77: add    rsp,0x28
    0x2d60d7b: pop    rbx
    0x2d60d7c: pop    r12
    0x2d60d7e: pop    r13
    0x2d60d80: pop    r14
    0x2d60d82: pop    r15
    0x2d60d84: pop    rbp
    0x2d60d85: ret
    0x2d60d86: mov    rbx,rax
    0x2d60d89: mov    rdi,rsp
    0x2d60d8c: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d60d91: mov    rdi,rbx
    0x2d60d94: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d60d20);
}

// XP2 pending 0x2d60da0
void Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d60da0: push   rbp
    0x2d60da1: push   r14
    0x2d60da3: push   rbx
    0x2d60da4: sub    rsp,0x10
    0x2d60da8: mov    r14,rcx
    0x2d60dab: mov    ebp,edx
    0x2d60dad: mov    eax,esi
    0x2d60daf: mov    rbx,rdi
    0x2d60db2: lea    rdi,[rsp+0x8]
    0x2d60db7: mov    esi,0xffffffff
    0x2d60dbc: mov    ecx,0x4e
    0x2d60dc1: mov    edx,eax
    0x2d60dc3: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2d60dc8: mov    rdi,rbx
    0x2d60dcb: mov    esi,ebp
    0x2d60dcd: call   1e496b0 <GameCore::WorldBuilder::Map::Manager::FindValueHandler(unsigned int)@plt>
    0x2d60dd2: test   rax,rax
    0x2d60dd5: je     2d60dea
    0x2d60dd7: mov    rbx,QWORD PTR [rax]
    0x2d60dda: lea    rsi,[rsp+0x8]
    0x2d60ddf: mov    rdi,rax
    0x2d60de2: mov    edx,ebp
    0x2d60de4: mov    rcx,r14
    0x2d60de7: call   QWORD PTR [rbx+0x38]
    0x2d60dea: add    rsp,0x10
    0x2d60dee: pop    rbx
    0x2d60def: pop    r14
    0x2d60df1: pop    rbp
    0x2d60df2: ret
    */
    xp2::unimplemented(0x2d60da0);
}

// XP2 pending 0x2d60e00
GameCore::WorldBuilder::Map::PlotValueHandler * Manager::FindValueHandler(unsigned int uiType) {
    /* XP2 assembly
    0x2d60e00: push   r14
    0x2d60e02: push   rbx
    0x2d60e03: push   rax
    0x2d60e04: mov    rbx,rdi
    0x2d60e07: mov    DWORD PTR [rsp+0x4],esi
    0x2d60e0b: lea    rsi,[rsp+0x4]
    0x2d60e10: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d60e15: mov    r14,rax
    0x2d60e18: mov    rdi,rbx
    0x2d60e1b: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d60e20: cmp    r14,rax
    0x2d60e23: je     2d60e2b
    0x2d60e25: mov    rax,QWORD PTR [r14+0x18]
    0x2d60e29: jmp    2d60e2d
    0x2d60e2b: xor    eax,eax
    0x2d60e2d: add    rsp,0x8
    0x2d60e31: pop    rbx
    0x2d60e32: pop    r14
    0x2d60e34: ret
    */
    xp2::unimplemented(0x2d60e00);
}

// XP2 pending 0x2d60e40
const GameCore::WorldBuilder::ValueEntry & Manager::GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType) {
    /* XP2 assembly
    0x2d60e40: push   rbp
    0x2d60e41: push   r15
    0x2d60e43: push   r14
    0x2d60e45: push   rbx
    0x2d60e46: push   rax
    0x2d60e47: mov    ebp,edx
    0x2d60e49: mov    r14d,esi
    0x2d60e4c: mov    esi,ebp
    0x2d60e4e: call   1e496b0 <GameCore::WorldBuilder::Map::Manager::FindValueHandler(unsigned int)@plt>
    0x2d60e53: mov    rbx,rax
    0x2d60e56: test   rbx,rbx
    0x2d60e59: je     2d60e85
    0x2d60e5b: mov    r15,rsp
    0x2d60e5e: mov    esi,0xffffffff
    0x2d60e63: mov    ecx,0x4e
    0x2d60e68: mov    rdi,r15
    0x2d60e6b: mov    edx,r14d
    0x2d60e6e: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2d60e73: mov    rax,QWORD PTR [rbx]
    0x2d60e76: xor    ecx,ecx
    0x2d60e78: mov    rdi,rbx
    0x2d60e7b: mov    rsi,r15
    0x2d60e7e: mov    edx,ebp
    0x2d60e80: call   QWORD PTR [rax+0x40]
    0x2d60e83: jmp    2d60e8c
    0x2d60e85: lea    rax,[rip+0xea6db4]        # 3c07c40 <GameCore::WorldBuilder::Map::ms_kEmptyValueEntry>
    0x2d60e8c: add    rsp,0x8
    0x2d60e90: pop    rbx
    0x2d60e91: pop    r14
    0x2d60e93: pop    r15
    0x2d60e95: pop    rbp
    0x2d60e96: ret
    */
    xp2::unimplemented(0x2d60e40);
}

// XP2 pending 0x2d60ea0
const GameCore::WorldBuilder::ValueEntry & Manager::GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName) {
    /* XP2 assembly
    0x2d60ea0: push   rbp
    0x2d60ea1: push   r15
    0x2d60ea3: push   r14
    0x2d60ea5: push   r12
    0x2d60ea7: push   rbx
    0x2d60ea8: sub    rsp,0x10
    0x2d60eac: mov    r14,rcx
    0x2d60eaf: mov    ebp,edx
    0x2d60eb1: mov    r15d,esi
    0x2d60eb4: mov    esi,ebp
    0x2d60eb6: call   1e496b0 <GameCore::WorldBuilder::Map::Manager::FindValueHandler(unsigned int)@plt>
    0x2d60ebb: mov    rbx,rax
    0x2d60ebe: test   rbx,rbx
    0x2d60ec1: je     2d60ef0
    0x2d60ec3: lea    r12,[rsp+0x8]
    0x2d60ec8: mov    esi,0xffffffff
    0x2d60ecd: mov    ecx,0x4e
    0x2d60ed2: mov    rdi,r12
    0x2d60ed5: mov    edx,r15d
    0x2d60ed8: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2d60edd: mov    rax,QWORD PTR [rbx]
    0x2d60ee0: mov    rdi,rbx
    0x2d60ee3: mov    rsi,r12
    0x2d60ee6: mov    edx,ebp
    0x2d60ee8: mov    rcx,r14
    0x2d60eeb: call   QWORD PTR [rax+0x40]
    0x2d60eee: jmp    2d60ef7
    0x2d60ef0: lea    rax,[rip+0xea6d49]        # 3c07c40 <GameCore::WorldBuilder::Map::ms_kEmptyValueEntry>
    0x2d60ef7: add    rsp,0x10
    0x2d60efb: pop    rbx
    0x2d60efc: pop    r12
    0x2d60efe: pop    r14
    0x2d60f00: pop    r15
    0x2d60f02: pop    rbp
    0x2d60f03: ret
    */
    xp2::unimplemented(0x2d60ea0);
}

// XP2 pending 0x2d66f60
const GameCore::WorldBuilder::ChangedObjects & Manager::GetChangedObjects() const {
    /* XP2 assembly
    0x2d66f60: lea    rax,[rdi+0x48]
    0x2d66f64: ret
    */
    xp2::unimplemented(0x2d66f60);
}

} // namespace xp2::GameCore::WorldBuilder::Map
