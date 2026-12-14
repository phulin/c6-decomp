#include "xp2/GameCore/Map/CityPlots.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a41830
CityPlots::CityPlots(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2a41830: push   r14
    0x2a41832: push   rbx
    0x2a41833: push   rax
    0x2a41834: mov    r14,rsi
    0x2a41837: mov    rbx,rdi
    0x2a4183a: mov    BYTE PTR [rbx],0x0
    0x2a4183d: lea    rdi,[rbx+0x8]
    0x2a41841: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2a41846: mov    QWORD PTR [rbx+0x10],r14
    0x2a4184a: lea    rdi,[rip+0x11c459f]        # 3c05df0 <GameCore::Map::ms_kCityAttributeCache>
    0x2a41851: mov    esi,0x100
    0x2a41856: add    rsp,0x8
    0x2a4185a: pop    rbx
    0x2a4185b: pop    r14
    0x2a4185d: jmp    1e46ab0 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::Reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2a41830);
}

// XP2 pending 0x2a41870
CityPlots::~CityPlots() {
    /* XP2 assembly
    0x2a41870: push   rax
    0x2a41871: lea    rdi,[rip+0x11c4578]        # 3c05df0 <GameCore::Map::ms_kCityAttributeCache>
    0x2a41878: call   1f9bd30 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::destroy()@plt>
    0x2a4187d: pop    rax
    0x2a4187e: ret
    0x2a4187f: mov    rdi,rax
    0x2a41882: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2a41870);
}

// XP2 pending 0x2a41ce0
void CityPlots::SetWorkingCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID) {
    /* XP2 assembly
    0x2a41ce0: push   rbx
    0x2a41ce1: mov    rbx,rdx
    0x2a41ce4: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a41ce8: mov    rcx,QWORD PTR [rdi]
    0x2a41ceb: mov    eax,DWORD PTR [rsi]
    0x2a41ced: mov    edx,DWORD PTR [rsi+0x4]
    0x2a41cf0: mov    esi,eax
    0x2a41cf2: call   QWORD PTR [rcx+0x60]
    0x2a41cf5: test   rax,rax
    0x2a41cf8: je     2a41d0f
    0x2a41cfa: mov    rcx,QWORD PTR [rax]
    0x2a41cfd: mov    rdi,rax
    0x2a41d00: call   QWORD PTR [rcx+0x40]
    0x2a41d03: mov    rdi,rax
    0x2a41d06: mov    rsi,rbx
    0x2a41d09: pop    rbx
    0x2a41d0a: jmp    1f5a6f0 <GameCore::Map::Plot::CityAttributes::SetWorkingCity(GameCore::Player::ComponentID const&)@plt>
    0x2a41d0f: pop    rbx
    0x2a41d10: ret
    */
    xp2::unimplemented(0x2a41ce0);
}

// XP2 pending 0x2a41da0
GameCore::City::Instance * CityPlots::EditWorkingCity(GameCore::PlotCoord kLocation) {
    /* XP2 assembly
    0x2a41da0: push   r14
    0x2a41da2: push   rbx
    0x2a41da3: push   rax
    0x2a41da4: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a41da8: mov    rcx,QWORD PTR [rdi]
    0x2a41dab: mov    eax,DWORD PTR [rsi]
    0x2a41dad: mov    edx,DWORD PTR [rsi+0x4]
    0x2a41db0: mov    esi,eax
    0x2a41db2: call   QWORD PTR [rcx+0x68]
    0x2a41db5: test   rax,rax
    0x2a41db8: je     2a41e0e
    0x2a41dba: mov    rcx,QWORD PTR [rax]
    0x2a41dbd: mov    rdi,rax
    0x2a41dc0: call   QWORD PTR [rcx+0x38]
    0x2a41dc3: mov    rbx,rsp
    0x2a41dc6: mov    rdi,rbx
    0x2a41dc9: mov    rsi,rax
    0x2a41dcc: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2a41dd1: mov    rdi,rbx
    0x2a41dd4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2a41dd9: test   al,al
    0x2a41ddb: je     2a41e0e
    0x2a41ddd: mov    r14,rsp
    0x2a41de0: mov    rdi,r14
    0x2a41de3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2a41de8: mov    edi,eax
    0x2a41dea: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a41def: mov    rdi,rax
    0x2a41df2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a41df7: mov    rbx,rax
    0x2a41dfa: mov    rdi,r14
    0x2a41dfd: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a41e02: mov    rdi,rbx
    0x2a41e05: mov    esi,eax
    0x2a41e07: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a41e0c: jmp    2a41e10
    0x2a41e0e: xor    eax,eax
    0x2a41e10: add    rsp,0x8
    0x2a41e14: pop    rbx
    0x2a41e15: pop    r14
    0x2a41e17: ret
    */
    xp2::unimplemented(0x2a41da0);
}

// XP2 pending 0x2a41e20
GameCore::Player::CityID CityPlots::GetWorkingCityID(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2a41e20: push   r14
    0x2a41e22: push   rbx
    0x2a41e23: push   rax
    0x2a41e24: mov    rbx,rsi
    0x2a41e27: mov    r14,rdi
    0x2a41e2a: mov    rdi,QWORD PTR [rbx+0x10]
    0x2a41e2e: mov    rax,QWORD PTR [rdi]
    0x2a41e31: mov    esi,DWORD PTR [rdx]
    0x2a41e33: mov    edx,DWORD PTR [rdx+0x4]
    0x2a41e36: call   QWORD PTR [rax+0x68]
    0x2a41e39: test   rax,rax
    0x2a41e3c: je     2a41e54
    0x2a41e3e: mov    rcx,QWORD PTR [rax]
    0x2a41e41: mov    rdi,rax
    0x2a41e44: call   QWORD PTR [rcx+0x38]
    0x2a41e47: mov    rdi,r14
    0x2a41e4a: mov    rsi,rax
    0x2a41e4d: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2a41e52: jmp    2a41e63
    0x2a41e54: add    rbx,0x8
    0x2a41e58: mov    rdi,r14
    0x2a41e5b: mov    rsi,rbx
    0x2a41e5e: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2a41e63: mov    rax,r14
    0x2a41e66: add    rsp,0x8
    0x2a41e6a: pop    rbx
    0x2a41e6b: pop    r14
    0x2a41e6d: ret
    */
    xp2::unimplemented(0x2a41e20);
}

// XP2 pending 0x2a41f70
void CityPlots::SetPurchasedByCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID) {
    /* XP2 assembly
    0x2a41f70: push   rbp
    0x2a41f71: push   r15
    0x2a41f73: push   r14
    0x2a41f75: push   rbx
    0x2a41f76: push   rax
    0x2a41f77: mov    rbx,rdx
    0x2a41f7a: mov    r14,rdi
    0x2a41f7d: mov    r15,rsp
    0x2a41f80: mov    rdi,r15
    0x2a41f83: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2a41f88: mov    rdi,rbx
    0x2a41f8b: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2a41f90: mov    ebp,eax
    0x2a41f92: mov    rdi,rbx
    0x2a41f95: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a41f9a: mov    rdi,r14
    0x2a41f9d: mov    rsi,r15
    0x2a41fa0: mov    edx,ebp
    0x2a41fa2: mov    ecx,eax
    0x2a41fa4: call   1e8aa20 <GameCore::Map::CityPlots::SetPurchasedByCity(GameCore::PlotCoord, GameCore::PlayerTypes, int)@plt>
    0x2a41fa9: add    rsp,0x8
    0x2a41fad: pop    rbx
    0x2a41fae: pop    r14
    0x2a41fb0: pop    r15
    0x2a41fb2: pop    rbp
    0x2a41fb3: ret
    */
    xp2::unimplemented(0x2a41f70);
}

// XP2 pending 0x2a42040
GameCore::City::Instance * CityPlots::EditPurchasedByCity(GameCore::PlotCoord kLocation) {
    /* XP2 assembly
    0x2a42040: push   r14
    0x2a42042: push   rbx
    0x2a42043: push   rax
    0x2a42044: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a42048: mov    rcx,QWORD PTR [rdi]
    0x2a4204b: mov    eax,DWORD PTR [rsi]
    0x2a4204d: mov    edx,DWORD PTR [rsi+0x4]
    0x2a42050: mov    esi,eax
    0x2a42052: call   QWORD PTR [rcx+0x68]
    0x2a42055: test   rax,rax
    0x2a42058: je     2a420ae
    0x2a4205a: mov    rcx,QWORD PTR [rax]
    0x2a4205d: mov    rdi,rax
    0x2a42060: call   QWORD PTR [rcx+0x38]
    0x2a42063: mov    rbx,rsp
    0x2a42066: mov    rdi,rbx
    0x2a42069: mov    rsi,rax
    0x2a4206c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a42071: mov    rdi,rbx
    0x2a42074: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2a42079: test   al,al
    0x2a4207b: je     2a420ae
    0x2a4207d: mov    r14,rsp
    0x2a42080: mov    rdi,r14
    0x2a42083: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2a42088: mov    edi,eax
    0x2a4208a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a4208f: mov    rdi,rax
    0x2a42092: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a42097: mov    rbx,rax
    0x2a4209a: mov    rdi,r14
    0x2a4209d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a420a2: mov    rdi,rbx
    0x2a420a5: mov    esi,eax
    0x2a420a7: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a420ac: jmp    2a420b0
    0x2a420ae: xor    eax,eax
    0x2a420b0: add    rsp,0x8
    0x2a420b4: pop    rbx
    0x2a420b5: pop    r14
    0x2a420b7: ret
    */
    xp2::unimplemented(0x2a42040);
}

// XP2 pending 0x2a42370
void CityPlots::Clear(int iX, int iY) {
    /* XP2 assembly
    0x2a42370: push   rax
    0x2a42371: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a42375: mov    rax,QWORD PTR [rdi]
    0x2a42378: mov    edx,esi
    0x2a4237a: call   QWORD PTR [rax+0x60]
    0x2a4237d: test   rax,rax
    0x2a42380: je     2a42395
    0x2a42382: mov    esi,0xffffffff
    0x2a42387: mov    edx,0xffffffff
    0x2a4238c: mov    rdi,rax
    0x2a4238f: pop    rax
    0x2a42390: jmp    1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2a42395: pop    rax
    0x2a42396: ret
    */
    xp2::unimplemented(0x2a42370);
}

// XP2 pending 0x2a423a0
void CityPlots::Clear(const GameCore::Map::CityPlotArray & kPlots) {
    /* XP2 assembly
    0x2a423a0: push   r15
    0x2a423a2: push   r14
    0x2a423a4: push   rbx
    0x2a423a5: mov    r15,rsi
    0x2a423a8: mov    r14,rdi
    0x2a423ab: mov    rdi,r15
    0x2a423ae: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x2a423b3: mov    rbx,rax
    0x2a423b6: jmp    2a423c4
    0x2a423b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a423c0: add    rbx,0x4
    0x2a423c4: mov    rdi,r15
    0x2a423c7: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2a423cc: cmp    rbx,rax
    0x2a423cf: je     2a423f6
    0x2a423d1: mov    rdi,QWORD PTR [r14+0x10]
    0x2a423d5: mov    rax,QWORD PTR [rdi]
    0x2a423d8: mov    esi,DWORD PTR [rbx]
    0x2a423da: call   QWORD PTR [rax+0x40]
    0x2a423dd: test   rax,rax
    0x2a423e0: je     2a423c0
    0x2a423e2: mov    esi,0xffffffff
    0x2a423e7: mov    edx,0xffffffff
    0x2a423ec: mov    rdi,rax
    0x2a423ef: call   1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2a423f4: jmp    2a423c0
    0x2a423f6: pop    rbx
    0x2a423f7: pop    r14
    0x2a423f9: pop    r15
    0x2a423fb: ret
    */
    xp2::unimplemented(0x2a423a0);
}

} // namespace xp2::GameCore::Map
