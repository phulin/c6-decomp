#include "xp2/GameEffects/Serialization/functions.hpp"

namespace xp2::GameEffects::Serialization {

// XP2 pending 0x23e9760
bool Load(xp2::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::CityObject_t">) {
    /* XP2 assembly
    0x23e9760: push   r15
    0x23e9762: push   r14
    0x23e9764: push   rbx
    0x23e9765: sub    rsp,0x40
    0x23e9769: mov    r14,rsi
    0x23e976c: mov    rbx,rdi
    0x23e976f: mov    DWORD PTR [rsp+0x2c],0x0
    0x23e9777: lea    rsi,[rsp+0x2c]
    0x23e977c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23e9781: mov    DWORD PTR [rsp+0x28],0xffffffff
    0x23e9789: mov    DWORD PTR [rsp+0x24],0x0
    0x23e9791: mov    DWORD PTR [rsp+0x20],0x0
    0x23e9799: mov    DWORD PTR [rsp+0x1c],0x0
    0x23e97a1: lea    rsi,[rsp+0x28]
    0x23e97a6: mov    rdi,rbx
    0x23e97a9: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23e97ae: lea    rsi,[rsp+0x24]
    0x23e97b3: mov    rdi,rbx
    0x23e97b6: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23e97bb: cmp    DWORD PTR [rsp+0x2c],0x2
    0x23e97c0: jb     23e97dc
    0x23e97c2: lea    rsi,[rsp+0x20]
    0x23e97c7: mov    rdi,rbx
    0x23e97ca: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x23e97cf: lea    rsi,[rsp+0x1c]
    0x23e97d4: mov    rdi,rbx
    0x23e97d7: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x23e97dc: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23e97e1: mov    esi,DWORD PTR [rsp+0x28]
    0x23e97e5: mov    rdi,rax
    0x23e97e8: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x23e97ed: mov    rbx,rax
    0x23e97f0: test   rbx,rbx
    0x23e97f3: je     23e9843
    0x23e97f5: mov    rdi,rbx
    0x23e97f8: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23e97fd: mov    esi,DWORD PTR [rsp+0x24]
    0x23e9801: mov    rdi,rax
    0x23e9804: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x23e9809: mov    r15,rax
    0x23e980c: test   r15,r15
    0x23e980f: je     23e9843
    0x23e9811: mov    edx,DWORD PTR [rsp+0x20]
    0x23e9815: cmp    edx,0x1
    0x23e9818: jne    23e9876
    0x23e981a: mov    rdi,rbx
    0x23e981d: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x23e9822: mov    rdi,rax
    0x23e9825: mov    rsi,r15
    0x23e9828: call   1f9e3c0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::City::Instance const*) const@plt>
    0x23e982d: lea    rbx,[rsp+0x30]
    0x23e9832: xor    edx,edx
    0x23e9834: xor    ecx,ecx
    0x23e9836: mov    rdi,rbx
    0x23e9839: mov    rsi,rax
    0x23e983c: call   1f76450 <GameEffects::MakeObject(GameCore::Governor::Instance const*, GameEffects::GovernorSubType, int)@plt>
    0x23e9841: jmp    23e988a
    0x23e9843: xorps  xmm0,xmm0
    0x23e9846: movaps XMMWORD PTR [rsp],xmm0
    0x23e984a: mov    rax,QWORD PTR [rsp]
    0x23e984e: mov    rcx,QWORD PTR [r14]
    0x23e9851: mov    QWORD PTR [rsp],rcx
    0x23e9855: mov    QWORD PTR [r14],rax
    0x23e9858: mov    rax,QWORD PTR [rsp+0x8]
    0x23e985d: mov    rcx,QWORD PTR [r14+0x8]
    0x23e9861: mov    QWORD PTR [rsp+0x8],rcx
    0x23e9866: mov    QWORD PTR [r14+0x8],rax
    0x23e986a: mov    rdi,rsp
    0x23e986d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23e9872: xor    eax,eax
    0x23e9874: jmp    23e98c5
    0x23e9876: mov    ecx,DWORD PTR [rsp+0x1c]
    0x23e987a: lea    rbx,[rsp+0x30]
    0x23e987f: mov    rdi,rbx
    0x23e9882: mov    rsi,r15
    0x23e9885: call   1f1a7c0 <GameEffects::MakeObject(GameCore::City::Instance const*, GameEffects::CitySubType, int)@plt>
    0x23e988a: mov    rax,QWORD PTR [rsp+0x30]
    0x23e988f: mov    rcx,QWORD PTR [rsp+0x38]
    0x23e9894: xorps  xmm0,xmm0
    0x23e9897: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23e989c: mov    rdx,QWORD PTR [r14]
    0x23e989f: mov    QWORD PTR [rsp],rdx
    0x23e98a3: mov    QWORD PTR [r14],rax
    0x23e98a6: mov    rax,QWORD PTR [r14+0x8]
    0x23e98aa: mov    QWORD PTR [rsp+0x8],rax
    0x23e98af: mov    QWORD PTR [r14+0x8],rcx
    0x23e98b3: mov    rdi,rsp
    0x23e98b6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23e98bb: mov    rdi,rbx
    0x23e98be: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23e98c3: mov    al,0x1
    0x23e98c5: add    rsp,0x40
    0x23e98c9: pop    rbx
    0x23e98ca: pop    r14
    0x23e98cc: pop    r15
    0x23e98ce: ret
    */
    xp2::unimplemented(0x23e9760);
}

// XP2 pending 0x23e98d0
bool Save(xp2::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::CityObject_t">) {
    /* XP2 assembly
    0x23e98d0: push   rbx
    0x23e98d1: sub    rsp,0x20
    0x23e98d5: mov    rbx,rdi
    0x23e98d8: mov    rax,QWORD PTR [rsi]
    0x23e98db: mov    QWORD PTR [rsp+0x8],rax
    0x23e98e0: mov    rax,QWORD PTR [rsi+0x8]
    0x23e98e4: mov    QWORD PTR [rsp+0x10],rax
    0x23e98e9: test   rax,rax
    0x23e98ec: je     23e98f7
    0x23e98ee: lock add QWORD PTR [rax+0x8],0x1
    0x23e98f7: mov    rsi,QWORD PTR [rsp+0x8]
    0x23e98fc: test   rsi,rsi
    0x23e98ff: je     23e998e
    0x23e9905: lea    rdi,[rsp+0x18]
    0x23e990a: call   1f839a0 <GameEffects::Objects::City::GetCityComponentId() const@plt>
    0x23e990f: lea    rsi,[rip+0x181635e]        # 3bffc74 <GameEffects_City_CurrentVersion>
    0x23e9916: mov    rdi,rbx
    0x23e9919: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x23e991e: lea    rdi,[rsp+0x18]
    0x23e9923: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23e9928: mov    DWORD PTR [rsp+0x4],eax
    0x23e992c: lea    rsi,[rsp+0x4]
    0x23e9931: mov    rdi,rbx
    0x23e9934: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x23e9939: lea    rdi,[rsp+0x18]
    0x23e993e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23e9943: mov    DWORD PTR [rsp+0x4],eax
    0x23e9947: lea    rsi,[rsp+0x4]
    0x23e994c: mov    rdi,rbx
    0x23e994f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x23e9954: mov    rdi,QWORD PTR [rsp+0x8]
    0x23e9959: call   1ec1cc0 <GameEffects::Objects::City::GetCitySubType() const@plt>
    0x23e995e: mov    DWORD PTR [rsp+0x4],eax
    0x23e9962: lea    rsi,[rsp+0x4]
    0x23e9967: mov    rdi,rbx
    0x23e996a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x23e996f: mov    rdi,QWORD PTR [rsp+0x8]
    0x23e9974: call   1e26020 <GameEffects::Objects::City::GetCitySubValue() const@plt>
    0x23e9979: mov    DWORD PTR [rsp+0x4],eax
    0x23e997d: lea    rsi,[rsp+0x4]
    0x23e9982: mov    rdi,rbx
    0x23e9985: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x23e998a: mov    bl,0x1
    0x23e998c: jmp    23e9990
    0x23e998e: xor    ebx,ebx
    0x23e9990: lea    rdi,[rsp+0x8]
    0x23e9995: call   1fa9cf0 <std::__1::shared_ptr<GameEffects::Objects::City>::~shared_ptr()@plt>
    0x23e999a: mov    eax,ebx
    0x23e999c: add    rsp,0x20
    0x23e99a0: pop    rbx
    0x23e99a1: ret
    0x23e99a2: jmp    23e99aa
    0x23e99a4: jmp    23e99aa
    0x23e99a6: jmp    23e99aa
    0x23e99a8: jmp    23e99aa
    0x23e99aa: mov    rbx,rax
    0x23e99ad: lea    rdi,[rsp+0x8]
    0x23e99b2: call   1fa9cf0 <std::__1::shared_ptr<GameEffects::Objects::City>::~shared_ptr()@plt>
    0x23e99b7: mov    rdi,rbx
    0x23e99ba: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23e98d0);
}

// XP2 pending 0x23ec660
bool Load(xp2::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::GovernorObject_t">) {
    /* XP2 assembly
    0x23ec660: push   r14
    0x23ec662: push   rbx
    0x23ec663: sub    rsp,0x48
    0x23ec667: mov    r14,rsi
    0x23ec66a: mov    rbx,rdi
    0x23ec66d: mov    DWORD PTR [rsp+0x2c],0x0
    0x23ec675: lea    rsi,[rsp+0x2c]
    0x23ec67a: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23ec67f: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x23ec687: mov    DWORD PTR [rsp+0x8],0x0
    0x23ec68f: mov    DWORD PTR [rsp+0x4],0x0
    0x23ec697: mov    DWORD PTR [rsp],0x0
    0x23ec69e: lea    rsi,[rsp+0xc]
    0x23ec6a3: mov    rdi,rbx
    0x23ec6a6: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23ec6ab: lea    rsi,[rsp+0x8]
    0x23ec6b0: mov    rdi,rbx
    0x23ec6b3: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23ec6b8: lea    rsi,[rsp+0x4]
    0x23ec6bd: mov    rdi,rbx
    0x23ec6c0: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x23ec6c5: mov    rsi,rsp
    0x23ec6c8: mov    rdi,rbx
    0x23ec6cb: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x23ec6d0: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23ec6d5: mov    esi,DWORD PTR [rsp+0xc]
    0x23ec6d9: mov    rdi,rax
    0x23ec6dc: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x23ec6e1: test   rax,rax
    0x23ec6e4: je     23ec756
    0x23ec6e6: mov    rdi,rax
    0x23ec6e9: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x23ec6ee: mov    esi,DWORD PTR [rsp+0x8]
    0x23ec6f2: mov    rdi,rax
    0x23ec6f5: call   1f9d290 <GameCore::Player::Governors::GetGovernor(int) const@plt>
    0x23ec6fa: test   rax,rax
    0x23ec6fd: je     23ec756
    0x23ec6ff: mov    edx,DWORD PTR [rsp+0x4]
    0x23ec703: mov    ecx,DWORD PTR [rsp]
    0x23ec706: lea    rbx,[rsp+0x30]
    0x23ec70b: mov    rdi,rbx
    0x23ec70e: mov    rsi,rax
    0x23ec711: call   1f76450 <GameEffects::MakeObject(GameCore::Governor::Instance const*, GameEffects::GovernorSubType, int)@plt>
    0x23ec716: mov    rax,QWORD PTR [rsp+0x30]
    0x23ec71b: mov    rcx,QWORD PTR [rsp+0x38]
    0x23ec720: xorps  xmm0,xmm0
    0x23ec723: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23ec728: mov    rdx,QWORD PTR [r14]
    0x23ec72b: mov    QWORD PTR [rsp+0x10],rdx
    0x23ec730: mov    QWORD PTR [r14],rax
    0x23ec733: mov    rax,QWORD PTR [r14+0x8]
    0x23ec737: mov    QWORD PTR [rsp+0x18],rax
    0x23ec73c: mov    QWORD PTR [r14+0x8],rcx
    0x23ec740: lea    rdi,[rsp+0x10]
    0x23ec745: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ec74a: mov    rdi,rbx
    0x23ec74d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ec752: mov    al,0x1
    0x23ec754: jmp    23ec78c
    0x23ec756: xorps  xmm0,xmm0
    0x23ec759: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23ec75e: mov    rax,QWORD PTR [rsp+0x10]
    0x23ec763: mov    rcx,QWORD PTR [r14]
    0x23ec766: mov    QWORD PTR [rsp+0x10],rcx
    0x23ec76b: mov    QWORD PTR [r14],rax
    0x23ec76e: mov    rax,QWORD PTR [rsp+0x18]
    0x23ec773: mov    rcx,QWORD PTR [r14+0x8]
    0x23ec777: mov    QWORD PTR [rsp+0x18],rcx
    0x23ec77c: mov    QWORD PTR [r14+0x8],rax
    0x23ec780: lea    rdi,[rsp+0x10]
    0x23ec785: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ec78a: xor    eax,eax
    0x23ec78c: add    rsp,0x48
    0x23ec790: pop    rbx
    0x23ec791: pop    r14
    0x23ec793: ret
    */
    xp2::unimplemented(0x23ec660);
}

// XP2 pending 0x23ec7a0
bool Save(xp2::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::GovernorObject_t">) {
    /* XP2 assembly
    0x23ec7a0: push   rbx
    0x23ec7a1: sub    rsp,0x20
    0x23ec7a5: mov    rbx,rdi
    0x23ec7a8: mov    rax,QWORD PTR [rsi]
    0x23ec7ab: mov    QWORD PTR [rsp+0x8],rax
    0x23ec7b0: mov    rax,QWORD PTR [rsi+0x8]
    0x23ec7b4: mov    QWORD PTR [rsp+0x10],rax
    0x23ec7b9: test   rax,rax
    0x23ec7bc: je     23ec7c7
    0x23ec7be: lock add QWORD PTR [rax+0x8],0x1
    0x23ec7c7: mov    rsi,QWORD PTR [rsp+0x8]
    0x23ec7cc: test   rsi,rsi
    0x23ec7cf: je     23ec85e
    0x23ec7d5: lea    rdi,[rsp+0x18]
    0x23ec7da: call   1efb1b0 <GameEffects::Objects::Governor::GetGovernorComponentId() const@plt>
    0x23ec7df: lea    rsi,[rip+0x18134a2]        # 3bffc88 <GameEffects_Governor_CurrentVersion>
    0x23ec7e6: mov    rdi,rbx
    0x23ec7e9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x23ec7ee: lea    rdi,[rsp+0x18]
    0x23ec7f3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23ec7f8: mov    DWORD PTR [rsp+0x4],eax
    0x23ec7fc: lea    rsi,[rsp+0x4]
    0x23ec801: mov    rdi,rbx
    0x23ec804: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x23ec809: lea    rdi,[rsp+0x18]
    0x23ec80e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23ec813: mov    DWORD PTR [rsp+0x4],eax
    0x23ec817: lea    rsi,[rsp+0x4]
    0x23ec81c: mov    rdi,rbx
    0x23ec81f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x23ec824: mov    rdi,QWORD PTR [rsp+0x8]
    0x23ec829: call   1e4cf40 <GameEffects::Objects::Governor::GetGovernorSubType() const@plt>
    0x23ec82e: mov    DWORD PTR [rsp+0x4],eax
    0x23ec832: lea    rsi,[rsp+0x4]
    0x23ec837: mov    rdi,rbx
    0x23ec83a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x23ec83f: mov    rdi,QWORD PTR [rsp+0x8]
    0x23ec844: call   1e96f60 <GameEffects::Objects::Governor::GetGovernorSubValue() const@plt>
    0x23ec849: mov    DWORD PTR [rsp+0x4],eax
    0x23ec84d: lea    rsi,[rsp+0x4]
    0x23ec852: mov    rdi,rbx
    0x23ec855: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x23ec85a: mov    bl,0x1
    0x23ec85c: jmp    23ec860
    0x23ec85e: xor    ebx,ebx
    0x23ec860: lea    rdi,[rsp+0x8]
    0x23ec865: call   1e82670 <std::__1::shared_ptr<GameEffects::Objects::Governor>::~shared_ptr()@plt>
    0x23ec86a: mov    eax,ebx
    0x23ec86c: add    rsp,0x20
    0x23ec870: pop    rbx
    0x23ec871: ret
    0x23ec872: jmp    23ec87a
    0x23ec874: jmp    23ec87a
    0x23ec876: jmp    23ec87a
    0x23ec878: jmp    23ec87a
    0x23ec87a: mov    rbx,rax
    0x23ec87d: lea    rdi,[rsp+0x8]
    0x23ec882: call   1e82670 <std::__1::shared_ptr<GameEffects::Objects::Governor>::~shared_ptr()@plt>
    0x23ec887: mov    rdi,rbx
    0x23ec88a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ec7a0);
}

} // namespace xp2::GameEffects::Serialization
