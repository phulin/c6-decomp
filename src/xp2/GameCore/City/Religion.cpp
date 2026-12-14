#include "xp2/GameCore/City/Religion.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x271fac0
GameCore::ReligionTypes Religion::GetNextReligion() const {
    /* XP2 assembly
    0x271fac0: mov    eax,DWORD PTR [rdi+0xcc]
    0x271fac6: ret
    */
    xp2::unimplemented(0x271fac0);
}

// XP2 pending 0x271fad0
int Religion::GetTurnsToNextReligion() const {
    /* XP2 assembly
    0x271fad0: mov    eax,DWORD PTR [rdi+0xd0]
    0x271fad6: ret
    */
    xp2::unimplemented(0x271fad0);
}

// XP2 pending 0x28af250
GameCore::City::Religion & Religion::operator=(const GameCore::City::Religion &) {
    /* XP2 assembly
    0x28af250: push   r14
    0x28af252: push   rbx
    0x28af253: push   rax
    0x28af254: mov    r14,rsi
    0x28af257: mov    rbx,rdi
    0x28af25a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28af25f: mov    eax,DWORD PTR [r14+0x8]
    0x28af263: mov    DWORD PTR [rbx+0x8],eax
    0x28af266: lea    rdi,[rbx+0x10]
    0x28af26a: lea    rsi,[r14+0x10]
    0x28af26e: call   1fb38c0 <Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >::operator=(Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> > const&)@plt>
    0x28af273: movups xmm0,XMMWORD PTR [r14+0xc8]
    0x28af27b: movups xmm1,XMMWORD PTR [r14+0xd8]
    0x28af283: movups XMMWORD PTR [rbx+0xc8],xmm0
    0x28af28a: movups XMMWORD PTR [rbx+0xd8],xmm1
    0x28af291: mov    rax,rbx
    0x28af294: add    rsp,0x8
    0x28af298: pop    rbx
    0x28af299: pop    r14
    0x28af29b: ret
    */
    xp2::unimplemented(0x28af250);
}

// XP2 pending 0x28c2c50
Religion::~Religion() {
    /* XP2 assembly
    0x28c2c50: push   rbx
    0x28c2c51: mov    rbx,rdi
    0x28c2c54: lea    rdi,[rbx+0x10]
    0x28c2c58: call   1f87bc0 <Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >::~Vector()@plt>
    0x28c2c5d: mov    rdi,rbx
    0x28c2c60: pop    rbx
    0x28c2c61: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x28c2c50);
}

// XP2 pending 0x28c2d40
void Religion::DoFoundCity() {
    /* XP2 assembly
    0x28c2d40: ret
    */
    xp2::unimplemented(0x28c2d40);
}

// XP2 pending 0x28c3ef0
GameCore::FixedPoint Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    /* XP2 assembly
    0x28c3ef0: push   rbp
    0x28c3ef1: push   r15
    0x28c3ef3: push   r14
    0x28c3ef5: push   r13
    0x28c3ef7: push   r12
    0x28c3ef9: push   rbx
    0x28c3efa: sub    rsp,0x28
    0x28c3efe: mov    rbp,rcx
    0x28c3f01: mov    r12d,edx
    0x28c3f04: mov    r15,rsi
    0x28c3f07: mov    r14,rdi
    0x28c3f0a: mov    rdi,rbp
    0x28c3f0d: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28c3f12: mov    ebx,eax
    0x28c3f14: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28c3f19: mov    rdi,rax
    0x28c3f1c: mov    esi,ebx
    0x28c3f1e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28c3f23: mov    rbx,rax
    0x28c3f26: mov    rdi,rbp
    0x28c3f29: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x28c3f2e: mov    r13,rax
    0x28c3f31: mov    rdi,r15
    0x28c3f34: call   1f233c0 <GameCore::City::Religion::GetCity() const@plt>
    0x28c3f39: lea    rbp,[rsp+0x20]
    0x28c3f3e: mov    rdi,rbp
    0x28c3f41: mov    rsi,rax
    0x28c3f44: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28c3f49: mov    rdi,rbp
    0x28c3f4c: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x28c3f51: mov    rbp,rax
    0x28c3f54: mov    rdi,rbx
    0x28c3f57: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x28c3f5c: lea    r15,[rsp+0x18]
    0x28c3f61: mov    rdi,r15
    0x28c3f64: mov    rsi,rax
    0x28c3f67: mov    edx,r12d
    0x28c3f6a: mov    rcx,r13
    0x28c3f6d: mov    r8,rbp
    0x28c3f70: call   1e59390 <GameCore::Player::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::City::Instance const*, GameCore::City::Instance const*) const@plt>
    0x28c3f75: lea    r12,[rsp+0x10]
    0x28c3f7a: mov    esi,0x1
    0x28c3f7f: mov    rdi,r12
    0x28c3f82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28c3f87: mov    rdi,rbx
    0x28c3f8a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x28c3f8f: mov    rbx,rax
    0x28c3f92: mov    rdi,rbp
    0x28c3f95: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x28c3f9a: lea    rbp,[rsp+0x8]
    0x28c3f9f: mov    rdi,rbp
    0x28c3fa2: mov    rsi,rbx
    0x28c3fa5: mov    rdx,rax
    0x28c3fa8: call   1f642f0 <GameCore::Player::Diplomacy::GetReligiousPressureIncreaseFromAlliances(GameCore::City::Religion const&) const@plt>
    0x28c3fad: lea    rbx,[rsp+0x20]
    0x28c3fb2: mov    rdi,rbx
    0x28c3fb5: mov    rsi,r12
    0x28c3fb8: mov    rdx,rbp
    0x28c3fbb: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x28c3fc0: mov    rdi,r14
    0x28c3fc3: mov    rsi,r15
    0x28c3fc6: mov    rdx,rbx
    0x28c3fc9: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x28c3fce: mov    rax,r14
    0x28c3fd1: add    rsp,0x28
    0x28c3fd5: pop    rbx
    0x28c3fd6: pop    r12
    0x28c3fd8: pop    r13
    0x28c3fda: pop    r14
    0x28c3fdc: pop    r15
    0x28c3fde: pop    rbp
    0x28c3fdf: ret
    */
    xp2::unimplemented(0x28c3ef0);
}

// XP2 pending 0x28c3fe0
void Religion::GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const {
    /* XP2 assembly
    0x28c3fe0: push   rbp
    0x28c3fe1: push   r15
    0x28c3fe3: push   r14
    0x28c3fe5: push   r13
    0x28c3fe7: push   r12
    0x28c3fe9: push   rbx
    0x28c3fea: sub    rsp,0x58
    0x28c3fee: mov    rbx,rdi
    0x28c3ff1: mov    QWORD PTR [rsp+0x20],rsi
    0x28c3ff6: mov    rdi,rsi
    0x28c3ff9: call   1f98c90 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::clear()@plt>
    0x28c3ffe: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28c4003: mov    QWORD PTR [rsp+0x8],rbx
    0x28c4008: mov    rdi,rbx
    0x28c400b: call   1f233c0 <GameCore::City::Religion::GetCity() const@plt>
    0x28c4010: mov    rdi,rax
    0x28c4013: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x28c4018: lea    rdi,[rsp+0x50]
    0x28c401d: mov    rsi,rax
    0x28c4020: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28c4025: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28c402a: mov    rdi,rax
    0x28c402d: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x28c4032: mov    r14,rax
    0x28c4035: mov    rdi,r14
    0x28c4038: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28c403d: mov    rbp,rax
    0x28c4040: mov    rdi,r14
    0x28c4043: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28c4048: mov    QWORD PTR [rsp+0x10],rax
    0x28c404d: cmp    rbp,rax
    0x28c4050: je     28c41e4
    0x28c4056: lea    r12,[rsp+0x40]
    0x28c405b: lea    r13,[rsp+0x28]
    0x28c4060: mov    QWORD PTR [rsp+0x18],rbp
    0x28c4065: mov    r15,QWORD PTR [rbp+0x0]
    0x28c4069: mov    rdi,r15
    0x28c406c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28c4071: mov    rdi,rax
    0x28c4074: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x28c4079: mov    QWORD PTR [rsp+0x40],rax
    0x28c407e: jmp    28c4088
    0x28c4080: mov    rdi,r12
    0x28c4083: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x28c4088: mov    rdi,r15
    0x28c408b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28c4090: mov    rdi,rax
    0x28c4093: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x28c4098: mov    QWORD PTR [rsp+0x28],rax
    0x28c409d: mov    rdi,r12
    0x28c40a0: mov    rsi,r13
    0x28c40a3: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x28c40a8: test   al,al
    0x28c40aa: je     28c41d0
    0x28c40b0: mov    rdi,r12
    0x28c40b3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c40b8: mov    rdi,rax
    0x28c40bb: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x28c40c0: mov    r14,rax
    0x28c40c3: mov    rdi,QWORD PTR [rsp+0x8]
    0x28c40c8: call   1e89170 <GameCore::ParentPtr<GameCore::City::Instance>::operator->() const@plt>
    0x28c40cd: mov    rdi,rax
    0x28c40d0: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x28c40d5: mov    rdi,r14
    0x28c40d8: mov    rsi,rax
    0x28c40db: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x28c40e0: test   al,al
    0x28c40e2: je     28c4080
    0x28c40e4: mov    rdi,r12
    0x28c40e7: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c40ec: mov    rdi,rax
    0x28c40ef: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x28c40f4: mov    rdi,rax
    0x28c40f7: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x28c40fc: mov    ebp,eax
    0x28c40fe: mov    rdi,r12
    0x28c4101: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c4106: mov    rdi,r13
    0x28c4109: mov    rsi,rax
    0x28c410c: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28c4111: mov    rbx,rsp
    0x28c4114: mov    rdi,rbx
    0x28c4117: mov    rsi,QWORD PTR [rsp+0x8]
    0x28c411c: mov    edx,ebp
    0x28c411e: mov    rcx,r13
    0x28c4121: call   1e28830 <GameCore::City::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::Player::ComponentID const&) const@plt>
    0x28c4126: xor    esi,esi
    0x28c4128: mov    rdi,r13
    0x28c412b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28c4130: mov    rdi,rbx
    0x28c4133: mov    rsi,r13
    0x28c4136: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x28c413b: test   al,al
    0x28c413d: je     28c4080
    0x28c4143: mov    rdi,r13
    0x28c4146: call   1e63f50 <GameCore::City::CityReligiousPressure::CityReligiousPressure()@plt>
    0x28c414b: mov    rdi,r12
    0x28c414e: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c4153: lea    rbx,[rsp+0x48]
    0x28c4158: mov    rdi,rbx
    0x28c415b: mov    rsi,rax
    0x28c415e: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28c4163: mov    rdi,r13
    0x28c4166: mov    rsi,rbx
    0x28c4169: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x28c416e: mov    rdi,r12
    0x28c4171: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c4176: mov    rdi,rax
    0x28c4179: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x28c417e: mov    rdi,rax
    0x28c4181: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x28c4186: mov    DWORD PTR [rsp+0x30],eax
    0x28c418a: lea    rdi,[rsp+0x34]
    0x28c418f: mov    rsi,rsp
    0x28c4192: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c4197: xorps  xmm0,xmm0
    0x28c419a: mov    rdi,rbx
    0x28c419d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x28c41a2: lea    rdi,[rsp+0x38]
    0x28c41a7: mov    rsi,rbx
    0x28c41aa: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c41af: mov    rdi,QWORD PTR [rsp+0x20]
    0x28c41b4: mov    rsi,r13
    0x28c41b7: call   1eeeb20 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::push_back(GameCore::City::CityReligiousPressure const&)@plt>
    0x28c41bc: jmp    28c4080
    0x28c41c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28c41d0: mov    rbp,QWORD PTR [rsp+0x18]
    0x28c41d5: add    rbp,0x8
    0x28c41d9: cmp    rbp,QWORD PTR [rsp+0x10]
    0x28c41de: jne    28c4060
    0x28c41e4: add    rsp,0x58
    0x28c41e8: pop    rbx
    0x28c41e9: pop    r12
    0x28c41eb: pop    r13
    0x28c41ed: pop    r14
    0x28c41ef: pop    r15
    0x28c41f1: pop    rbp
    0x28c41f2: ret
    */
    xp2::unimplemented(0x28c3fe0);
}

// XP2 pending 0x28c4dc0
xp2::Type<"AutoVariableString"> Religion::toString() const {
    /* XP2 assembly
    0x28c4dc0: push   r14
    0x28c4dc2: push   rbx
    0x28c4dc3: push   rax
    0x28c4dc4: mov    r14,rsi
    0x28c4dc7: mov    rbx,rdi
    0x28c4dca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c4dcf: mov    esi,0x20
    0x28c4dd4: mov    rdi,rbx
    0x28c4dd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c4ddc: mov    edx,DWORD PTR [r14+0x8]
    0x28c4de0: lea    rsi,[rip+0x65fbc5]        # 2f249ac <Serialization::CurrentVersion+0x18>
    0x28c4de7: xor    eax,eax
    0x28c4de9: mov    rdi,rbx
    0x28c4dec: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c4df1: mov    rax,rbx
    0x28c4df4: add    rsp,0x8
    0x28c4df8: pop    rbx
    0x28c4df9: pop    r14
    0x28c4dfb: ret
    0x28c4dfc: mov    r14,rax
    0x28c4dff: mov    rdi,rbx
    0x28c4e02: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c4e07: mov    rdi,r14
    0x28c4e0a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28c4dc0);
}

} // namespace xp2::GameCore::City
