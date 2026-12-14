#include "xp2/GameCore/Map/Terrain/Manager.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::Map::Terrain {

// XP2 pending 0x2ccea80
void Manager::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    /* XP2 assembly
    0x2ccea80: push   r15
    0x2ccea82: push   r14
    0x2ccea84: push   rbx
    0x2ccea85: sub    rsp,0x10
    0x2ccea89: mov    r14,rsi
    0x2ccea8c: call   1e50610 <GameCore::Map::Terrain::Manager::EditCoastalLowlands()@plt>
    0x2ccea91: mov    rbx,rax
    0x2ccea94: lea    r15,[rsp+0x8]
    0x2ccea99: mov    rdi,r15
    0x2ccea9c: mov    rsi,r14
    0x2ccea9f: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cceaa4: mov    rdi,rbx
    0x2cceaa7: mov    rsi,r15
    0x2cceaaa: call   1f704c0 <GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::Player::CityID)@plt>
    0x2cceaaf: add    rsp,0x10
    0x2cceab3: pop    rbx
    0x2cceab4: pop    r14
    0x2cceab6: pop    r15
    0x2cceab8: ret
    */
    xp2::unimplemented(0x2ccea80);
}

// XP2 pending 0x2deda40
const GameCore::Map::Terrain::Manager & Manager::Get(const GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2deda40: push   rax
    0x2deda41: add    rdi,0x8
    0x2deda45: mov    rax,QWORD PTR [rip+0xd1da8c]        # 3b0b4d8 <GameCore::Map::Terrain::Manager::ms_uiComponentIndex-0xf51bc>
    0x2deda4c: mov    esi,DWORD PTR [rax]
    0x2deda4e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2deda53: pop    rcx
    0x2deda54: ret
    */
    xp2::unimplemented(0x2deda40);
}

// XP2 pending 0x2deda60
const GameCore::Map::Terrain::Manager & Manager::Get(const GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2deda60: push   rax
    0x2deda61: add    rdi,0x8
    0x2deda65: mov    rax,QWORD PTR [rip+0xd1da6c]        # 3b0b4d8 <GameCore::Map::Terrain::Manager::ms_uiComponentIndex-0xf51bc>
    0x2deda6c: mov    esi,DWORD PTR [rax]
    0x2deda6e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2deda73: pop    rcx
    0x2deda74: ret
    */
    xp2::unimplemented(0x2deda60);
}

// XP2 pending 0x2dedaa0
GameCore::Map::Terrain::Manager & Manager::Edit(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2dedaa0: push   rax
    0x2dedaa1: add    rdi,0x8
    0x2dedaa5: mov    rax,QWORD PTR [rip+0xd1da2c]        # 3b0b4d8 <GameCore::Map::Terrain::Manager::ms_uiComponentIndex-0xf51bc>
    0x2dedaac: mov    esi,DWORD PTR [rax]
    0x2dedaae: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2dedab3: pop    rcx
    0x2dedab4: ret
    */
    xp2::unimplemented(0x2dedaa0);
}

// XP2 pending 0x2dedac0
GameCore::Map::Terrain::Manager & Manager::Edit(GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2dedac0: push   rax
    0x2dedac1: add    rdi,0x8
    0x2dedac5: mov    rax,QWORD PTR [rip+0xd1da0c]        # 3b0b4d8 <GameCore::Map::Terrain::Manager::ms_uiComponentIndex-0xf51bc>
    0x2dedacc: mov    esi,DWORD PTR [rax]
    0x2dedace: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2dedad3: pop    rcx
    0x2dedad4: ret
    */
    xp2::unimplemented(0x2dedac0);
}

// XP2 pending 0x2dedae0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2dedae0: push   r15
    0x2dedae2: push   r14
    0x2dedae4: push   r12
    0x2dedae6: push   rbx
    0x2dedae7: sub    rsp,0x38
    0x2dedaeb: mov    rbx,rsi
    0x2dedaee: mov    r14,rdi
    0x2dedaf1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2dedaf6: mov    r15,rax
    0x2dedaf9: mov    r12,rsp
    0x2dedafc: mov    rdi,r12
    0x2dedaff: mov    rsi,rbx
    0x2dedb02: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x2dedb07: mov    rdi,r15
    0x2dedb0a: mov    rsi,r14
    0x2dedb0d: mov    rdx,r12
    0x2dedb10: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2dedb15: mov    rcx,QWORD PTR [rip+0xd1d9bc]        # 3b0b4d8 <GameCore::Map::Terrain::Manager::ms_uiComponentIndex-0xf51bc>
    0x2dedb1c: mov    DWORD PTR [rcx],eax
    0x2dedb1e: mov    rdi,rsp
    0x2dedb21: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2dedb26: add    rsp,0x38
    0x2dedb2a: pop    rbx
    0x2dedb2b: pop    r12
    0x2dedb2d: pop    r14
    0x2dedb2f: pop    r15
    0x2dedb31: ret
    0x2dedb32: mov    rbx,rax
    0x2dedb35: mov    rdi,rsp
    0x2dedb38: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2dedb3d: mov    rdi,rbx
    0x2dedb40: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dedae0);
}

// XP2 pending 0x2dedb50
GameCore::Map::Terrain::Manager * Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2dedb50: push   rbp
    0x2dedb51: push   r14
    0x2dedb53: push   rbx
    0x2dedb54: mov    rbp,rdi
    0x2dedb57: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dedb5c: mov    r14d,eax
    0x2dedb5f: lea    rdx,[rip+0x1af72d]        # 2f9d293 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x63>
    0x2dedb66: mov    edi,0x1f8
    0x2dedb6b: mov    ecx,0x118
    0x2dedb70: mov    r8d,0x33
    0x2dedb76: xor    r9d,r9d
    0x2dedb79: mov    esi,r14d
    0x2dedb7c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dedb81: mov    rbx,rax
    0x2dedb84: mov    rdi,rbx
    0x2dedb87: mov    rsi,rbp
    0x2dedb8a: call   1e8cfa0 <GameCore::Map::Terrain::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x2dedb8f: mov    rax,rbx
    0x2dedb92: pop    rbx
    0x2dedb93: pop    r14
    0x2dedb95: pop    rbp
    0x2dedb96: ret
    0x2dedb97: mov    rbp,rax
    0x2dedb9a: lea    rdx,[rip+0x1af6f2]        # 2f9d293 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x63>
    0x2dedba1: mov    ecx,0x118
    0x2dedba6: mov    r8d,0x33
    0x2dedbac: xor    r9d,r9d
    0x2dedbaf: mov    rdi,rbx
    0x2dedbb2: mov    esi,r14d
    0x2dedbb5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dedbba: mov    rdi,rbp
    0x2dedbbd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dedb50);
}

// XP2 pending 0x2df0190
bool Manager::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2df0190: push   rbp
    0x2df0191: push   r15
    0x2df0193: push   r14
    0x2df0195: push   r12
    0x2df0197: push   rbx
    0x2df0198: sub    rsp,0x10
    0x2df019c: mov    r14,rsi
    0x2df019f: mov    rbx,rdi
    0x2df01a2: lea    rsi,[rsp+0xc]
    0x2df01a7: mov    rdi,r14
    0x2df01aa: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2df01af: lea    r15,[rbx+0xb0]
    0x2df01b6: mov    rdi,r15
    0x2df01b9: call   1f3af60 <GameCore::Map::Terrain::CoastalLowlandDataHandler::EditList()@plt>
    0x2df01be: mov    r12,rax
    0x2df01c1: mov    ebp,DWORD PTR [rsp+0xc]
    0x2df01c5: mov    DWORD PTR [rsp+0x8],0x2
    0x2df01cd: mov    rdi,r15
    0x2df01d0: call   1f3af60 <GameCore::Map::Terrain::CoastalLowlandDataHandler::EditList()@plt>
    0x2df01d5: lea    rcx,[rsp+0x8]
    0x2df01da: mov    rdi,r14
    0x2df01dd: mov    rsi,r12
    0x2df01e0: mov    edx,ebp
    0x2df01e2: mov    r8,rax
    0x2df01e5: call   1e38ba0 <Serialization::IStream& Serialization::ReadVersioned<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>&>(Serialization::IStream&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>&, int, int&&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>&)@plt>
    0x2df01ea: lea    rsi,[rbx+0x108]
    0x2df01f1: mov    edx,DWORD PTR [rsp+0xc]
    0x2df01f5: mov    DWORD PTR [rsp+0x8],0x5
    0x2df01fd: lea    rcx,[rsp+0x8]
    0x2df0202: mov    rdi,r14
    0x2df0205: mov    r8,rsi
    0x2df0208: call   1e4c8f0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df020d: lea    rsi,[rbx+0x138]
    0x2df0214: mov    edx,DWORD PTR [rsp+0xc]
    0x2df0218: mov    DWORD PTR [rsp+0x8],0x5
    0x2df0220: lea    rcx,[rsp+0x8]
    0x2df0225: mov    rdi,r14
    0x2df0228: mov    r8,rsi
    0x2df022b: call   1f78e30 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df0230: lea    rsi,[rbx+0x168]
    0x2df0237: mov    edx,DWORD PTR [rsp+0xc]
    0x2df023b: mov    DWORD PTR [rsp+0x8],0x6
    0x2df0243: lea    rcx,[rsp+0x8]
    0x2df0248: mov    rdi,r14
    0x2df024b: mov    r8,rsi
    0x2df024e: call   1f77cb0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df0253: lea    rsi,[rbx+0x198]
    0x2df025a: mov    edx,DWORD PTR [rsp+0xc]
    0x2df025e: mov    DWORD PTR [rsp+0x8],0x6
    0x2df0266: lea    rcx,[rsp+0x8]
    0x2df026b: mov    rdi,r14
    0x2df026e: mov    r8,rsi
    0x2df0271: call   1f77cb0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df0276: add    rbx,0x1c8
    0x2df027d: mov    edx,DWORD PTR [rsp+0xc]
    0x2df0281: mov    DWORD PTR [rsp+0x8],0x6
    0x2df0289: lea    rcx,[rsp+0x8]
    0x2df028e: mov    rdi,r14
    0x2df0291: mov    rsi,rbx
    0x2df0294: mov    r8,rbx
    0x2df0297: call   1f77cb0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df029c: mov    al,0x1
    0x2df029e: add    rsp,0x10
    0x2df02a2: pop    rbx
    0x2df02a3: pop    r12
    0x2df02a5: pop    r14
    0x2df02a7: pop    r15
    0x2df02a9: pop    rbp
    0x2df02aa: ret
    */
    xp2::unimplemented(0x2df0190);
}

// XP2 pending 0x2df02b0
bool Manager::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2df02b0: push   r14
    0x2df02b2: push   rbx
    0x2df02b3: push   rax
    0x2df02b4: mov    rbx,rsi
    0x2df02b7: mov    r14,rdi
    0x2df02ba: lea    rsi,[rip+0x1ace8f]        # 2f9d150 <GameCore::Map::Terrain::Manager_CurrentVersion>
    0x2df02c1: mov    rdi,rbx
    0x2df02c4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2df02c9: lea    rdi,[r14+0xb0]
    0x2df02d0: call   1e0ffa0 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetList() const@plt>
    0x2df02d5: mov    rdi,rbx
    0x2df02d8: mov    rsi,rax
    0x2df02db: call   1e9aa60 <Serialization::OStream& Serialization::operator<< <GameCore::Map::Terrain::CoastalLowland>(Serialization::OStream&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator> const&)@plt>
    0x2df02e0: lea    rsi,[r14+0x108]
    0x2df02e7: mov    rdi,rbx
    0x2df02ea: call   1f85310 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df02ef: lea    rsi,[r14+0x138]
    0x2df02f6: mov    rdi,rbx
    0x2df02f9: call   1e75810 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df02fe: lea    rsi,[r14+0x168]
    0x2df0305: mov    rdi,rbx
    0x2df0308: call   1fb06a0 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df030d: lea    rsi,[r14+0x198]
    0x2df0314: mov    rdi,rbx
    0x2df0317: call   1fb06a0 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df031c: lea    rsi,[r14+0x1c8]
    0x2df0323: mov    rdi,rbx
    0x2df0326: call   1fb06a0 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df032b: mov    al,0x1
    0x2df032d: add    rsp,0x8
    0x2df0331: pop    rbx
    0x2df0332: pop    r14
    0x2df0334: ret
    */
    xp2::unimplemented(0x2df02b0);
}

// XP2 pending 0x2df1450
bool Manager::FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const {
    /* XP2 assembly
    0x2df1450: push   rbp
    0x2df1451: push   rbx
    0x2df1452: push   rax
    0x2df1453: mov    rbx,rdx
    0x2df1456: mov    ebp,esi
    0x2df1458: test   rbx,rbx
    0x2df145b: je     2df1483
    0x2df145d: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2df1462: mov    rdi,rax
    0x2df1465: mov    esi,ebp
    0x2df1467: call   1eb3c00 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetCoastalLowLand(int) const@plt>
    0x2df146c: test   rax,rax
    0x2df146f: je     2df1483
    0x2df1471: movups xmm0,XMMWORD PTR [rax]
    0x2df1474: movups xmm1,XMMWORD PTR [rax+0x10]
    0x2df1478: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2df147c: movups XMMWORD PTR [rbx],xmm0
    0x2df147f: mov    al,0x1
    0x2df1481: jmp    2df1485
    0x2df1483: xor    eax,eax
    0x2df1485: add    rsp,0x8
    0x2df1489: pop    rbx
    0x2df148a: pop    rbp
    0x2df148b: ret
    */
    xp2::unimplemented(0x2df1450);
}

// XP2 pending 0x2df3290
// XP2 pending 0x2df3300
Manager::~Manager() {
    /* XP2 assembly
    0x2df3290: push   rbx
    0x2df3291: mov    rbx,rdi
    0x2df3294: mov    rax,QWORD PTR [rip+0xd2ec65]        # 3b21f00 <vtable for GameCore::Map::Terrain::Manager+0x1c8c0>
    0x2df329b: add    rax,0x10
    0x2df329f: mov    QWORD PTR [rbx],rax
    0x2df32a2: lea    rdi,[rbx+0x1c8]
    0x2df32a9: call   1ef2870 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32ae: lea    rdi,[rbx+0x198]
    0x2df32b5: call   1ef2870 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32ba: lea    rdi,[rbx+0x168]
    0x2df32c1: call   1ef2870 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32c6: lea    rdi,[rbx+0x138]
    0x2df32cd: call   1f88090 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32d2: lea    rdi,[rbx+0x108]
    0x2df32d9: call   1eb4a60 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32de: lea    rdi,[rbx+0xb0]
    0x2df32e5: call   1ecc910 <GameCore::Map::Terrain::CoastalLowlandDataModel::~CoastalLowlandDataModel()@plt>
    0x2df32ea: lea    rdi,[rbx+0x18]
    0x2df32ee: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2df32f3: mov    rdi,rbx
    0x2df32f6: pop    rbx
    0x2df32f7: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2df3300: push   rbx
    0x2df3301: mov    rbx,rdi
    0x2df3304: call   1eeaa20 <GameCore::Map::Terrain::Manager::~Manager()@plt>
    0x2df3309: mov    rdi,rbx
    0x2df330c: pop    rbx
    0x2df330d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2df3290);
}

} // namespace xp2::GameCore::Map::Terrain
