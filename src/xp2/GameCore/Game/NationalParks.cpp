#include "xp2/GameCore/Game/NationalParks.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2a04bf0
void NationalParks::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2a04bf0: push   r15
    0x2a04bf2: push   r14
    0x2a04bf4: push   r12
    0x2a04bf6: push   rbx
    0x2a04bf7: sub    rsp,0x38
    0x2a04bfb: mov    rbx,rsi
    0x2a04bfe: mov    r14,rdi
    0x2a04c01: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2a04c06: mov    r15,rax
    0x2a04c09: mov    r12,rsp
    0x2a04c0c: mov    rdi,r12
    0x2a04c0f: mov    rsi,rbx
    0x2a04c12: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2a04c17: mov    rdi,r15
    0x2a04c1a: mov    rsi,r14
    0x2a04c1d: mov    rdx,r12
    0x2a04c20: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2a04c25: mov    rcx,QWORD PTR [rip+0x11109b4]        # 3b155e0 <GameCore::Game::NationalParks::ms_uiComponentIndex-0xeae80>
    0x2a04c2c: mov    DWORD PTR [rcx],eax
    0x2a04c2e: mov    rdi,rsp
    0x2a04c31: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2a04c36: mov    rdi,r14
    0x2a04c39: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2a04c3e: mov    rcx,QWORD PTR [rip+0x110ac43]        # 3b0f888 <GameCore::Game::NationalParks::ms_uiComponentID-0xf6220>
    0x2a04c45: mov    DWORD PTR [rcx],eax
    0x2a04c47: add    rsp,0x38
    0x2a04c4b: pop    rbx
    0x2a04c4c: pop    r12
    0x2a04c4e: pop    r14
    0x2a04c50: pop    r15
    0x2a04c52: ret
    0x2a04c53: mov    rbx,rax
    0x2a04c56: mov    rdi,rsp
    0x2a04c59: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2a04c5e: mov    rdi,rbx
    0x2a04c61: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a04bf0);
}

// XP2 pending 0x2a04de0
// XP2 pending 0x2a04e10
NationalParks::~NationalParks() {
    /* XP2 assembly
    0x2a04de0: push   rbx
    0x2a04de1: mov    rbx,rdi
    0x2a04de4: mov    rax,QWORD PTR [rip+0x110de35]        # 3b12c20 <vtable for GameCore::Game::NationalParks+0x3f920>
    0x2a04deb: add    rax,0x10
    0x2a04def: mov    QWORD PTR [rbx],rax
    0x2a04df2: lea    rdi,[rbx+0xb0]
    0x2a04df9: call   1e0a320 <FAutoVariable<eastl::vector<GameCore::Game::ParkData, eastl::allocator>, GameCore::Game::NationalParks>::~FAutoVariable()@plt>
    0x2a04dfe: lea    rdi,[rbx+0x18]
    0x2a04e02: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a04e07: mov    rdi,rbx
    0x2a04e0a: pop    rbx
    0x2a04e0b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2a04e10: push   rbx
    0x2a04e11: mov    rbx,rdi
    0x2a04e14: call   1e0c1d0 <GameCore::Game::NationalParks::~NationalParks()@plt>
    0x2a04e19: mov    rdi,rbx
    0x2a04e1c: pop    rbx
    0x2a04e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a04de0);
}

// XP2 pending 0x2a06ff0
bool NationalParks::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a06ff0: push   r15
    0x2a06ff2: push   r14
    0x2a06ff4: push   rbx
    0x2a06ff5: mov    r14,rdi
    0x2a06ff8: test   esi,esi
    0x2a06ffa: jne    2a07034
    0x2a06ffc: lea    r15,[r14+0xc0]
    0x2a07003: mov    rdi,r15
    0x2a07006: call   1f9dd60 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::begin() const@plt>
    0x2a0700b: mov    rbx,rax
    0x2a0700e: mov    rdi,r15
    0x2a07011: call   1e1c700 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::end() const@plt>
    0x2a07016: mov    r15,rax
    0x2a07019: cmp    rbx,r15
    0x2a0701c: je     2a07034
    0x2a0701e: xchg   ax,ax
    0x2a07020: mov    rdi,r14
    0x2a07023: mov    rsi,rbx
    0x2a07026: call   1f75330 <GameCore::Game::NationalParks::RestoreVisualState(GameCore::Game::ParkData const*)@plt>
    0x2a0702b: add    rbx,0x30
    0x2a0702f: cmp    r15,rbx
    0x2a07032: jne    2a07020
    0x2a07034: mov    al,0x1
    0x2a07036: pop    rbx
    0x2a07037: pop    r14
    0x2a07039: pop    r15
    0x2a0703b: ret
    */
    xp2::unimplemented(0x2a06ff0);
}

// XP2 pending 0x2a07040
bool NationalParks::RestoreVisibility() {
    /* XP2 assembly
    0x2a07040: push   r14
    0x2a07042: push   rbx
    0x2a07043: push   rax
    0x2a07044: mov    r14,rdi
    0x2a07047: add    r14,0xc0
    0x2a0704e: mov    rdi,r14
    0x2a07051: call   1f9dd60 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::begin() const@plt>
    0x2a07056: mov    rbx,rax
    0x2a07059: mov    rdi,r14
    0x2a0705c: call   1e1c700 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::end() const@plt>
    0x2a07061: mov    r14,rax
    0x2a07064: cmp    rbx,r14
    0x2a07067: je     2a07081
    0x2a07069: nop    DWORD PTR [rax+0x0]
    0x2a07070: mov    rsi,rbx
    0x2a07073: call   1f14180 <GameCore::Game::NationalParks::RestoreVisibility(GameCore::Game::ParkData const*)@plt>
    0x2a07078: add    rbx,0x30
    0x2a0707c: cmp    r14,rbx
    0x2a0707f: jne    2a07070
    0x2a07081: mov    al,0x1
    0x2a07083: add    rsp,0x8
    0x2a07087: pop    rbx
    0x2a07088: pop    r14
    0x2a0708a: ret
    */
    xp2::unimplemented(0x2a07040);
}

// XP2 pending 0x2a07090
int NationalParks::GetTourismFromParkAt(int plotIndex) const {
    /* XP2 assembly
    0x2a07090: push   r15
    0x2a07092: push   r14
    0x2a07094: push   r13
    0x2a07096: push   r12
    0x2a07098: push   rbx
    0x2a07099: sub    rsp,0x20
    0x2a0709d: mov    ebx,esi
    0x2a0709f: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2a070a4: mov    r12,rax
    0x2a070a7: mov    rax,QWORD PTR [r12]
    0x2a070ab: mov    rdi,r12
    0x2a070ae: mov    esi,ebx
    0x2a070b0: call   QWORD PTR [rax+0x48]
    0x2a070b3: mov    r15,rax
    0x2a070b6: mov    rax,QWORD PTR [r15]
    0x2a070b9: mov    rdi,r15
    0x2a070bc: call   QWORD PTR [rax+0x30]
    0x2a070bf: mov    r14d,eax
    0x2a070c2: lea    rbx,[rsp+0x8]
    0x2a070c7: mov    rdi,rbx
    0x2a070ca: mov    rsi,r15
    0x2a070cd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a070d2: mov    edx,0x5
    0x2a070d7: mov    rdi,r12
    0x2a070da: mov    rsi,rbx
    0x2a070dd: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2a070e2: mov    rbx,rax
    0x2a070e5: test   rbx,rbx
    0x2a070e8: je     2a070f6
    0x2a070ea: mov    rax,QWORD PTR [rbx]
    0x2a070ed: mov    rdi,rbx
    0x2a070f0: call   QWORD PTR [rax+0x30]
    0x2a070f3: add    r14d,eax
    0x2a070f6: lea    r13,[rsp+0x8]
    0x2a070fb: mov    rdi,r13
    0x2a070fe: mov    rsi,r15
    0x2a07101: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a07106: xor    edx,edx
    0x2a07108: mov    rdi,r12
    0x2a0710b: mov    rsi,r13
    0x2a0710e: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2a07113: test   rax,rax
    0x2a07116: je     2a07124
    0x2a07118: mov    rcx,QWORD PTR [rax]
    0x2a0711b: mov    rdi,rax
    0x2a0711e: call   QWORD PTR [rcx+0x30]
    0x2a07121: add    r14d,eax
    0x2a07124: test   rbx,rbx
    0x2a07127: je     2a07157
    0x2a07129: lea    r13,[rsp+0x8]
    0x2a0712e: mov    rdi,r13
    0x2a07131: mov    rsi,rbx
    0x2a07134: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a07139: xor    edx,edx
    0x2a0713b: mov    rdi,r12
    0x2a0713e: mov    rsi,r13
    0x2a07141: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2a07146: test   rax,rax
    0x2a07149: je     2a07157
    0x2a0714b: mov    rcx,QWORD PTR [rax]
    0x2a0714e: mov    rdi,rax
    0x2a07151: call   QWORD PTR [rcx+0x30]
    0x2a07154: add    r14d,eax
    0x2a07157: mov    rdi,r15
    0x2a0715a: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2a0715f: cmp    eax,0xffffffff
    0x2a07162: je     2a0723a
    0x2a07168: mov    rdi,r15
    0x2a0716b: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2a07170: mov    edi,eax
    0x2a07172: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a07177: mov    rax,QWORD PTR [r15]
    0x2a0717a: mov    rdi,r15
    0x2a0717d: call   QWORD PTR [rax+0x38]
    0x2a07180: lea    rbx,[rsp+0x8]
    0x2a07185: mov    rdi,rbx
    0x2a07188: mov    rsi,rax
    0x2a0718b: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a07190: mov    rdi,rbx
    0x2a07193: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2a07198: mov    rbx,rax
    0x2a0719b: test   rbx,rbx
    0x2a0719e: je     2a071e2
    0x2a071a0: mov    rdi,rbx
    0x2a071a3: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a071a8: mov    rdi,rax
    0x2a071ab: call   1ecc420 <GameCore::City::Culture::GetNationalParkTourismModifier() const@plt>
    0x2a071b0: test   eax,eax
    0x2a071b2: jle    2a071e2
    0x2a071b4: mov    rdi,rbx
    0x2a071b7: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a071bc: mov    rdi,rax
    0x2a071bf: call   1ecc420 <GameCore::City::Culture::GetNationalParkTourismModifier() const@plt>
    0x2a071c4: add    eax,0x64
    0x2a071c7: imul   eax,r14d
    0x2a071cb: cdqe
    0x2a071cd: imul   r14,rax,0x51eb851f
    0x2a071d4: mov    rax,r14
    0x2a071d7: shr    rax,0x3f
    0x2a071db: sar    r14,0x25
    0x2a071df: add    r14d,eax
    0x2a071e2: mov    rdi,r15
    0x2a071e5: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2a071ea: mov    edi,eax
    0x2a071ec: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a071f1: mov    rdi,rax
    0x2a071f4: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a071f9: mov    rbx,rax
    0x2a071fc: lea    r15,[rsp+0x18]
    0x2a07201: mov    rdi,r15
    0x2a07204: mov    esi,r14d
    0x2a07207: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a0720c: lea    r14,[rsp+0x10]
    0x2a07211: mov    rdi,r14
    0x2a07214: mov    rsi,rbx
    0x2a07217: call   1eff7d0 <GameCore::Player::Culture::GetTourismNationalParksModifier() const@plt>
    0x2a0721c: lea    rbx,[rsp+0x8]
    0x2a07221: mov    rdi,rbx
    0x2a07224: mov    rsi,r15
    0x2a07227: mov    rdx,r14
    0x2a0722a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2a0722f: mov    rdi,rbx
    0x2a07232: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a07237: mov    r14d,eax
    0x2a0723a: mov    eax,r14d
    0x2a0723d: add    rsp,0x20
    0x2a07241: pop    rbx
    0x2a07242: pop    r12
    0x2a07244: pop    r13
    0x2a07246: pop    r14
    0x2a07248: pop    r15
    0x2a0724a: ret
    */
    xp2::unimplemented(0x2a07090);
}

// XP2 pending 0x2a07260
void NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, xp2::Type<"Types::Vector<GameCore::City::Instance *, Types::LinearAlloc::Default<1, 0> >"> & cities) const {
    /* XP2 assembly
    0x2a07260: push   rbp
    0x2a07261: push   r15
    0x2a07263: push   r14
    0x2a07265: push   r13
    0x2a07267: push   r12
    0x2a07269: push   rbx
    0x2a0726a: sub    rsp,0x58
    0x2a0726e: mov    r14,r8
    0x2a07271: mov    r12,rcx
    0x2a07274: mov    QWORD PTR [rsp+0x28],rdx
    0x2a07279: mov    ebx,esi
    0x2a0727b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a07280: mov    QWORD PTR [rsp+0x20],rax
    0x2a07285: mov    edi,ebx
    0x2a07287: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a0728c: mov    rbx,rax
    0x2a0728f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a07294: mov    rdi,rax
    0x2a07297: call   1e966a0 <GameCore::Game::GlobalParameters::NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES() const@plt>
    0x2a0729c: mov    ebp,eax
    0x2a0729e: mov    rdi,r14
    0x2a072a1: call   1f661b0 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2a072a6: mov    DWORD PTR [rsp+0x14],ebp
    0x2a072aa: movsxd rsi,ebp
    0x2a072ad: mov    QWORD PTR [rsp+0x18],r14
    0x2a072b2: mov    rdi,r14
    0x2a072b5: call   1efa3a0 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2a072ba: lea    rdi,[rsp+0x38]
    0x2a072bf: call   1efdb80 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::vector()@plt>
    0x2a072c4: mov    rdi,rbx
    0x2a072c7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a072cc: mov    rdi,rax
    0x2a072cf: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2a072d4: mov    QWORD PTR [rsp+0x8],rax
    0x2a072d9: lea    r14,[rsp+0x8]
    0x2a072de: lea    r15,[rsp+0x30]
    0x2a072e3: lea    rbp,[rsp+0x38]
    0x2a072e8: jmp    2a072f8
    0x2a072ea: nop    WORD PTR [rax+rax*1+0x0]
    0x2a072f0: mov    rdi,r14
    0x2a072f3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2a072f8: mov    rdi,rbx
    0x2a072fb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a07300: mov    rdi,rax
    0x2a07303: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a07308: mov    QWORD PTR [rsp+0x30],rax
    0x2a0730d: mov    rdi,r14
    0x2a07310: mov    rsi,r15
    0x2a07313: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a07318: test   al,al
    0x2a0731a: je     2a0735c
    0x2a0731c: mov    rdi,r14
    0x2a0731f: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a07324: mov    rdi,rax
    0x2a07327: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2a0732c: mov    r13d,eax
    0x2a0732f: mov    rdi,r12
    0x2a07332: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2a07337: cmp    r13d,eax
    0x2a0733a: je     2a072f0
    0x2a0733c: mov    rdi,r14
    0x2a0733f: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a07344: mov    rdi,r15
    0x2a07347: mov    rsi,rax
    0x2a0734a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2a0734f: mov    rdi,rbp
    0x2a07352: mov    rsi,r15
    0x2a07355: call   1e31f20 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::push_back(GameCore::Player::ComponentID&&)@plt>
    0x2a0735a: jmp    2a072f0
    0x2a0735c: lea    rbx,[rsp+0x38]
    0x2a07361: mov    rdi,rbx
    0x2a07364: call   1f5f910 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin()@plt>
    0x2a07369: mov    rbp,rax
    0x2a0736c: mov    rdi,rbx
    0x2a0736f: call   1e60a00 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end()@plt>
    0x2a07374: mov    rdi,rbp
    0x2a07377: mov    rsi,rax
    0x2a0737a: mov    rdx,QWORD PTR [rsp+0x20]
    0x2a0737f: mov    rcx,QWORD PTR [rsp+0x28]
    0x2a07384: call   2a07430 <void eastl::sort<GameCore::Player::ComponentID*, GameCore::Game::NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const*, Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2>(GameCore::Player::ComponentID*, GameCore::Player::ComponentID*, GameCore::Game::NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const*, Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2)>
    0x2a07389: lea    rbp,[rsp+0x38]
    0x2a0738e: mov    rdi,rbp
    0x2a07391: call   1f5f910 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin()@plt>
    0x2a07396: mov    rbx,rax
    0x2a07399: mov    rdi,rbp
    0x2a0739c: call   1e60a00 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end()@plt>
    0x2a073a1: mov    r15,rax
    0x2a073a4: cmp    rbx,r15
    0x2a073a7: mov    r12,QWORD PTR [rsp+0x18]
    0x2a073ac: je     2a073ef
    0x2a073ae: xor    ebp,ebp
    0x2a073b0: lea    r14,[rsp+0x8]
    0x2a073b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a073c0: mov    rdi,rbx
    0x2a073c3: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2a073c8: mov    QWORD PTR [rsp+0x8],rax
    0x2a073cd: test   rax,rax
    0x2a073d0: je     2a073e6
    0x2a073d2: mov    rdi,r12
    0x2a073d5: mov    rsi,r14
    0x2a073d8: call   1e45c80 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::City::Instance* const&)@plt>
    0x2a073dd: add    ebp,0x1
    0x2a073e0: cmp    ebp,DWORD PTR [rsp+0x14]
    0x2a073e4: jge    2a073ef
    0x2a073e6: add    rbx,0x8
    0x2a073ea: cmp    r15,rbx
    0x2a073ed: jne    2a073c0
    0x2a073ef: lea    rdi,[rsp+0x38]
    0x2a073f4: call   1fb9608 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::~vector()@plt>
    0x2a073f9: add    rsp,0x58
    0x2a073fd: pop    rbx
    0x2a073fe: pop    r12
    0x2a07400: pop    r13
    0x2a07402: pop    r14
    0x2a07404: pop    r15
    0x2a07406: pop    rbp
    0x2a07407: ret
    0x2a07408: jmp    2a07410
    0x2a0740a: jmp    2a07410
    0x2a0740c: jmp    2a07410
    0x2a0740e: jmp    2a07410
    0x2a07410: mov    rbx,rax
    0x2a07413: lea    rdi,[rsp+0x38]
    0x2a07418: call   1fb9608 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::~vector()@plt>
    0x2a0741d: mov    rdi,rbx
    0x2a07420: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a07260);
}

} // namespace xp2::GameCore::Game
