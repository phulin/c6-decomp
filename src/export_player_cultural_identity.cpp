
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerCulturalIdentity
// XP2 pending 0x2c8d800
GameCore::Exports::PlayerCulturalIdentity::PlayerCulturalIdentity(const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x2c8d800: push   r14
    0x2c8d802: push   rbx
    0x2c8d803: push   rax
    0x2c8d804: mov    r14,rsi
    0x2c8d807: mov    rbx,rdi
    0x2c8d80a: call   1e6e130 <GameCore::Interfaces::IPlayerCulturalIdentity1::IPlayerCulturalIdentity1()@plt>
    0x2c8d80f: mov    rax,QWORD PTR [rip+0xe92502]        # 3b1fd18 <vtable for GameCore::Exports::PlayerCulturalIdentity+0x30f08>
    0x2c8d816: add    rax,0x10
    0x2c8d81a: mov    QWORD PTR [rbx],rax
    0x2c8d81d: mov    DWORD PTR [rbx+0x8],0x1
    0x2c8d824: mov    QWORD PTR [rbx+0x10],r14
    0x2c8d828: add    rsp,0x8
    0x2c8d82c: pop    rbx
    0x2c8d82d: pop    r14
    0x2c8d82f: ret
    */
    throw "TODO: reconstruct 0x2c8d800";
}
// XP2 pending 0x2c8d830
void * GameCore::Exports::PlayerCulturalIdentity::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8d830: push   r15
    0x2c8d832: push   r14
    0x2c8d834: push   rbx
    0x2c8d835: mov    r15,rdx
    0x2c8d838: mov    rbx,rsi
    0x2c8d83b: mov    r14,rdi
    0x2c8d83e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8d843: mov    rcx,rdx
    0x2c8d846: mov    rdi,rbx
    0x2c8d849: mov    rsi,r15
    0x2c8d84c: mov    rdx,rax
    0x2c8d84f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8d854: test   al,al
    0x2c8d856: jne    2c8d872
    0x2c8d858: call   1e097f0 <GameCore::Interfaces::IPlayerCulturalIdentity1::GetInterfaceId()@plt>
    0x2c8d85d: mov    rcx,rdx
    0x2c8d860: mov    rdi,rbx
    0x2c8d863: mov    rsi,r15
    0x2c8d866: mov    rdx,rax
    0x2c8d869: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8d86e: test   al,al
    0x2c8d870: je     2c8d87c
    0x2c8d872: mov    rdi,r14
    0x2c8d875: call   1f514f0 <GameCore::Exports::PlayerCulturalIdentity::IncrementReference()@plt>
    0x2c8d87a: jmp    2c8d87f
    0x2c8d87c: xor    r14d,r14d
    0x2c8d87f: mov    rax,r14
    0x2c8d882: pop    rbx
    0x2c8d883: pop    r14
    0x2c8d885: pop    r15
    0x2c8d887: ret
    */
    throw "TODO: reconstruct 0x2c8d830";
}
// XP2 pending 0x2c8d8a0
int GameCore::Exports::PlayerCulturalIdentity::GetMinIdentityPerTurn() const {
    /* XP2 assembly
    0x2c8d8a0: push   rbp
    0x2c8d8a1: push   r15
    0x2c8d8a3: push   r14
    0x2c8d8a5: push   r13
    0x2c8d8a7: push   r12
    0x2c8d8a9: push   rbx
    0x2c8d8aa: sub    rsp,0x28
    0x2c8d8ae: mov    rbx,rdi
    0x2c8d8b1: mov    rdi,rsp
    0x2c8d8b4: xor    esi,esi
    0x2c8d8b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8d8bb: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8d8bf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8d8c4: mov    r14d,eax
    0x2c8d8c7: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8d8cb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8d8d0: mov    rbx,rax
    0x2c8d8d3: mov    rdi,rbx
    0x2c8d8d6: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8d8db: mov    QWORD PTR [rsp+0x10],rax
    0x2c8d8e0: mov    rdi,rbx
    0x2c8d8e3: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8d8e8: mov    QWORD PTR [rsp+0x8],rax
    0x2c8d8ed: lea    rdi,[rsp+0x10]
    0x2c8d8f2: lea    rsi,[rsp+0x8]
    0x2c8d8f7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8d8fc: test   al,al
    0x2c8d8fe: je     2c8d987
    0x2c8d904: lea    rbx,[rsp+0x10]
    0x2c8d909: lea    r12,[rsp+0x20]
    0x2c8d90e: lea    r15,[rsp+0x18]
    0x2c8d913: mov    rbp,rsp
    0x2c8d916: lea    r13,[rsp+0x8]
    0x2c8d91b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c8d920: mov    rdi,rbx
    0x2c8d923: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8d928: mov    rdi,rax
    0x2c8d92b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8d930: mov    rdi,r12
    0x2c8d933: mov    rsi,rax
    0x2c8d936: mov    edx,r14d
    0x2c8d939: call   1f007e0 <GameCore::City::CulturalIdentity::CalculateIdentityPerTurn(GameCore::PlayerTypes) const@plt>
    0x2c8d93e: xor    esi,esi
    0x2c8d940: mov    rdi,r15
    0x2c8d943: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8d948: mov    rdi,rbp
    0x2c8d94b: mov    rsi,r15
    0x2c8d94e: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2c8d953: mov    rsi,r12
    0x2c8d956: test   al,al
    0x2c8d958: jne    2c8d968
    0x2c8d95a: mov    rdi,rbp
    0x2c8d95d: mov    rsi,r12
    0x2c8d960: call   1e50790 <FixedPointT<8u> const& Platform::Min<FixedPointT<8u> >(FixedPointT<8u> const&, FixedPointT<8u> const&)@plt>
    0x2c8d965: mov    rsi,rax
    0x2c8d968: mov    rdi,rbp
    0x2c8d96b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c8d970: mov    rdi,rbx
    0x2c8d973: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8d978: mov    rdi,rbx
    0x2c8d97b: mov    rsi,r13
    0x2c8d97e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8d983: test   al,al
    0x2c8d985: jne    2c8d920
    0x2c8d987: mov    rdi,rsp
    0x2c8d98a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c8d98f: add    rsp,0x28
    0x2c8d993: pop    rbx
    0x2c8d994: pop    r12
    0x2c8d996: pop    r13
    0x2c8d998: pop    r14
    0x2c8d99a: pop    r15
    0x2c8d99c: pop    rbp
    0x2c8d99d: ret
    */
    throw "TODO: reconstruct 0x2c8d8a0";
}
// XP2 pending 0x2c8d9a0
int GameCore::Exports::PlayerCulturalIdentity::GetMaxIdentityPerTurn() const {
    /* XP2 assembly
    0x2c8d9a0: push   rbp
    0x2c8d9a1: push   r15
    0x2c8d9a3: push   r14
    0x2c8d9a5: push   r13
    0x2c8d9a7: push   r12
    0x2c8d9a9: push   rbx
    0x2c8d9aa: sub    rsp,0x28
    0x2c8d9ae: mov    rbx,rdi
    0x2c8d9b1: mov    rdi,rsp
    0x2c8d9b4: xor    esi,esi
    0x2c8d9b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8d9bb: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8d9bf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8d9c4: mov    r14d,eax
    0x2c8d9c7: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8d9cb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8d9d0: mov    rbx,rax
    0x2c8d9d3: mov    rdi,rbx
    0x2c8d9d6: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8d9db: mov    QWORD PTR [rsp+0x10],rax
    0x2c8d9e0: mov    rdi,rbx
    0x2c8d9e3: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8d9e8: mov    QWORD PTR [rsp+0x8],rax
    0x2c8d9ed: lea    rdi,[rsp+0x10]
    0x2c8d9f2: lea    rsi,[rsp+0x8]
    0x2c8d9f7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8d9fc: test   al,al
    0x2c8d9fe: je     2c8da87
    0x2c8da04: lea    rbx,[rsp+0x10]
    0x2c8da09: lea    r12,[rsp+0x20]
    0x2c8da0e: lea    r15,[rsp+0x18]
    0x2c8da13: mov    rbp,rsp
    0x2c8da16: lea    r13,[rsp+0x8]
    0x2c8da1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c8da20: mov    rdi,rbx
    0x2c8da23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8da28: mov    rdi,rax
    0x2c8da2b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8da30: mov    rdi,r12
    0x2c8da33: mov    rsi,rax
    0x2c8da36: mov    edx,r14d
    0x2c8da39: call   1f007e0 <GameCore::City::CulturalIdentity::CalculateIdentityPerTurn(GameCore::PlayerTypes) const@plt>
    0x2c8da3e: xor    esi,esi
    0x2c8da40: mov    rdi,r15
    0x2c8da43: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8da48: mov    rdi,rbp
    0x2c8da4b: mov    rsi,r15
    0x2c8da4e: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2c8da53: mov    rsi,r12
    0x2c8da56: test   al,al
    0x2c8da58: jne    2c8da68
    0x2c8da5a: mov    rdi,rbp
    0x2c8da5d: mov    rsi,r12
    0x2c8da60: call   1e3bf10 <FixedPointT<8u> const& Platform::Max<FixedPointT<8u> >(FixedPointT<8u> const&, FixedPointT<8u> const&)@plt>
    0x2c8da65: mov    rsi,rax
    0x2c8da68: mov    rdi,rbp
    0x2c8da6b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c8da70: mov    rdi,rbx
    0x2c8da73: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8da78: mov    rdi,rbx
    0x2c8da7b: mov    rsi,r13
    0x2c8da7e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8da83: test   al,al
    0x2c8da85: jne    2c8da20
    0x2c8da87: mov    rdi,rsp
    0x2c8da8a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c8da8f: add    rsp,0x28
    0x2c8da93: pop    rbx
    0x2c8da94: pop    r12
    0x2c8da96: pop    r13
    0x2c8da98: pop    r14
    0x2c8da9a: pop    r15
    0x2c8da9c: pop    rbp
    0x2c8da9d: ret
    */
    throw "TODO: reconstruct 0x2c8d9a0";
}
// XP2 pending 0x2c8daa0
float GameCore::Exports::PlayerCulturalIdentity::GetAverageIdentityPerTurn() const {
    /* XP2 assembly
    0x2c8daa0: push   rbp
    0x2c8daa1: push   r15
    0x2c8daa3: push   r14
    0x2c8daa5: push   r13
    0x2c8daa7: push   r12
    0x2c8daa9: push   rbx
    0x2c8daaa: sub    rsp,0x28
    0x2c8daae: mov    rbp,rdi
    0x2c8dab1: lea    rdi,[rsp+0x8]
    0x2c8dab6: xor    ebx,ebx
    0x2c8dab8: xor    esi,esi
    0x2c8daba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8dabf: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8dac3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8dac8: mov    r14d,eax
    0x2c8dacb: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8dacf: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8dad4: mov    rbp,rax
    0x2c8dad7: mov    rdi,rbp
    0x2c8dada: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8dadf: mov    QWORD PTR [rsp+0x18],rax
    0x2c8dae4: mov    rdi,rbp
    0x2c8dae7: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8daec: mov    QWORD PTR [rsp+0x10],rax
    0x2c8daf1: lea    rdi,[rsp+0x18]
    0x2c8daf6: lea    rsi,[rsp+0x10]
    0x2c8dafb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8db00: test   al,al
    0x2c8db02: je     2c8db91
    0x2c8db08: lea    rbp,[rsp+0x18]
    0x2c8db0d: lea    r15,[rsp+0x20]
    0x2c8db12: lea    r12,[rsp+0x8]
    0x2c8db17: lea    r13,[rsp+0x10]
    0x2c8db1c: nop    DWORD PTR [rax+0x0]
    0x2c8db20: mov    rdi,rbp
    0x2c8db23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8db28: mov    rdi,rax
    0x2c8db2b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8db30: mov    rdi,r15
    0x2c8db33: mov    rsi,rax
    0x2c8db36: mov    edx,r14d
    0x2c8db39: call   1f007e0 <GameCore::City::CulturalIdentity::CalculateIdentityPerTurn(GameCore::PlayerTypes) const@plt>
    0x2c8db3e: mov    rdi,r12
    0x2c8db41: mov    rsi,r15
    0x2c8db44: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2c8db49: add    ebx,0x1
    0x2c8db4c: mov    rdi,rbp
    0x2c8db4f: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8db54: mov    rdi,rbp
    0x2c8db57: mov    rsi,r13
    0x2c8db5a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8db5f: test   al,al
    0x2c8db61: jne    2c8db20
    0x2c8db63: lea    rbp,[rsp+0x10]
    0x2c8db68: mov    rdi,rbp
    0x2c8db6b: mov    esi,ebx
    0x2c8db6d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8db72: lea    rbx,[rsp+0x18]
    0x2c8db77: lea    rsi,[rsp+0x8]
    0x2c8db7c: mov    rdi,rbx
    0x2c8db7f: mov    rdx,rbp
    0x2c8db82: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2c8db87: mov    rdi,rbx
    0x2c8db8a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c8db8f: jmp    2c8db94
    0x2c8db91: xorps  xmm0,xmm0
    0x2c8db94: add    rsp,0x28
    0x2c8db98: pop    rbx
    0x2c8db99: pop    r12
    0x2c8db9b: pop    r13
    0x2c8db9d: pop    r14
    0x2c8db9f: pop    r15
    0x2c8dba1: pop    rbp
    0x2c8dba2: ret
    */
    throw "TODO: reconstruct 0x2c8daa0";
}
// XP2 pending 0x2c8dbb0
int GameCore::Exports::PlayerCulturalIdentity::GetMinLoyalty() const {
    /* XP2 assembly
    0x2c8dbb0: push   r15
    0x2c8dbb2: push   r14
    0x2c8dbb4: push   r13
    0x2c8dbb6: push   r12
    0x2c8dbb8: push   rbx
    0x2c8dbb9: sub    rsp,0x30
    0x2c8dbbd: mov    rbx,rdi
    0x2c8dbc0: lea    rdi,[rsp+0x8]
    0x2c8dbc5: xor    esi,esi
    0x2c8dbc7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8dbcc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dbd0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8dbd5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dbd9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8dbde: mov    rbx,rax
    0x2c8dbe1: mov    rdi,rbx
    0x2c8dbe4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8dbe9: mov    QWORD PTR [rsp+0x18],rax
    0x2c8dbee: mov    rdi,rbx
    0x2c8dbf1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8dbf6: mov    QWORD PTR [rsp+0x10],rax
    0x2c8dbfb: lea    rdi,[rsp+0x18]
    0x2c8dc00: lea    rsi,[rsp+0x10]
    0x2c8dc05: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8dc0a: test   al,al
    0x2c8dc0c: je     2c8dc94
    0x2c8dc12: lea    rbx,[rsp+0x18]
    0x2c8dc17: lea    r14,[rsp+0x28]
    0x2c8dc1c: lea    r15,[rsp+0x20]
    0x2c8dc21: lea    r12,[rsp+0x8]
    0x2c8dc26: lea    r13,[rsp+0x10]
    0x2c8dc2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c8dc30: mov    rdi,rbx
    0x2c8dc33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8dc38: mov    rdi,rax
    0x2c8dc3b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8dc40: mov    rdi,r14
    0x2c8dc43: mov    rsi,rax
    0x2c8dc46: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x2c8dc4b: xor    esi,esi
    0x2c8dc4d: mov    rdi,r15
    0x2c8dc50: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8dc55: mov    rdi,r12
    0x2c8dc58: mov    rsi,r15
    0x2c8dc5b: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2c8dc60: mov    rsi,r14
    0x2c8dc63: test   al,al
    0x2c8dc65: jne    2c8dc75
    0x2c8dc67: mov    rdi,r12
    0x2c8dc6a: mov    rsi,r14
    0x2c8dc6d: call   1e50790 <FixedPointT<8u> const& Platform::Min<FixedPointT<8u> >(FixedPointT<8u> const&, FixedPointT<8u> const&)@plt>
    0x2c8dc72: mov    rsi,rax
    0x2c8dc75: mov    rdi,r12
    0x2c8dc78: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c8dc7d: mov    rdi,rbx
    0x2c8dc80: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8dc85: mov    rdi,rbx
    0x2c8dc88: mov    rsi,r13
    0x2c8dc8b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8dc90: test   al,al
    0x2c8dc92: jne    2c8dc30
    0x2c8dc94: lea    rdi,[rsp+0x8]
    0x2c8dc99: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c8dc9e: add    rsp,0x30
    0x2c8dca2: pop    rbx
    0x2c8dca3: pop    r12
    0x2c8dca5: pop    r13
    0x2c8dca7: pop    r14
    0x2c8dca9: pop    r15
    0x2c8dcab: ret
    */
    throw "TODO: reconstruct 0x2c8dbb0";
}
// XP2 pending 0x2c8dcb0
int GameCore::Exports::PlayerCulturalIdentity::GetMaxLoyalty() const {
    /* XP2 assembly
    0x2c8dcb0: push   r15
    0x2c8dcb2: push   r14
    0x2c8dcb4: push   r13
    0x2c8dcb6: push   r12
    0x2c8dcb8: push   rbx
    0x2c8dcb9: sub    rsp,0x30
    0x2c8dcbd: mov    rbx,rdi
    0x2c8dcc0: lea    rdi,[rsp+0x8]
    0x2c8dcc5: xor    esi,esi
    0x2c8dcc7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8dccc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dcd0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8dcd5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dcd9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8dcde: mov    rbx,rax
    0x2c8dce1: mov    rdi,rbx
    0x2c8dce4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8dce9: mov    QWORD PTR [rsp+0x18],rax
    0x2c8dcee: mov    rdi,rbx
    0x2c8dcf1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8dcf6: mov    QWORD PTR [rsp+0x10],rax
    0x2c8dcfb: lea    rdi,[rsp+0x18]
    0x2c8dd00: lea    rsi,[rsp+0x10]
    0x2c8dd05: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8dd0a: test   al,al
    0x2c8dd0c: je     2c8dd94
    0x2c8dd12: lea    rbx,[rsp+0x18]
    0x2c8dd17: lea    r14,[rsp+0x28]
    0x2c8dd1c: lea    r15,[rsp+0x20]
    0x2c8dd21: lea    r12,[rsp+0x8]
    0x2c8dd26: lea    r13,[rsp+0x10]
    0x2c8dd2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c8dd30: mov    rdi,rbx
    0x2c8dd33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8dd38: mov    rdi,rax
    0x2c8dd3b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8dd40: mov    rdi,r14
    0x2c8dd43: mov    rsi,rax
    0x2c8dd46: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x2c8dd4b: xor    esi,esi
    0x2c8dd4d: mov    rdi,r15
    0x2c8dd50: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8dd55: mov    rdi,r12
    0x2c8dd58: mov    rsi,r15
    0x2c8dd5b: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2c8dd60: mov    rsi,r14
    0x2c8dd63: test   al,al
    0x2c8dd65: jne    2c8dd75
    0x2c8dd67: mov    rdi,r12
    0x2c8dd6a: mov    rsi,r14
    0x2c8dd6d: call   1e3bf10 <FixedPointT<8u> const& Platform::Max<FixedPointT<8u> >(FixedPointT<8u> const&, FixedPointT<8u> const&)@plt>
    0x2c8dd72: mov    rsi,rax
    0x2c8dd75: mov    rdi,r12
    0x2c8dd78: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c8dd7d: mov    rdi,rbx
    0x2c8dd80: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8dd85: mov    rdi,rbx
    0x2c8dd88: mov    rsi,r13
    0x2c8dd8b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8dd90: test   al,al
    0x2c8dd92: jne    2c8dd30
    0x2c8dd94: lea    rdi,[rsp+0x8]
    0x2c8dd99: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c8dd9e: add    rsp,0x30
    0x2c8dda2: pop    rbx
    0x2c8dda3: pop    r12
    0x2c8dda5: pop    r13
    0x2c8dda7: pop    r14
    0x2c8dda9: pop    r15
    0x2c8ddab: ret
    */
    throw "TODO: reconstruct 0x2c8dcb0";
}
// XP2 pending 0x2c8ddb0
float GameCore::Exports::PlayerCulturalIdentity::GetAverageLoyalty() const {
    /* XP2 assembly
    0x2c8ddb0: push   r15
    0x2c8ddb2: push   r14
    0x2c8ddb4: push   r13
    0x2c8ddb6: push   r12
    0x2c8ddb8: push   rbx
    0x2c8ddb9: sub    rsp,0x20
    0x2c8ddbd: mov    r14,rdi
    0x2c8ddc0: mov    rdi,rsp
    0x2c8ddc3: xor    ebx,ebx
    0x2c8ddc5: xor    esi,esi
    0x2c8ddc7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8ddcc: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8ddd0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8ddd5: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8ddd9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8ddde: mov    r14,rax
    0x2c8dde1: mov    rdi,r14
    0x2c8dde4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8dde9: mov    QWORD PTR [rsp+0x10],rax
    0x2c8ddee: mov    rdi,r14
    0x2c8ddf1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8ddf6: mov    QWORD PTR [rsp+0x8],rax
    0x2c8ddfb: lea    rdi,[rsp+0x10]
    0x2c8de00: lea    rsi,[rsp+0x8]
    0x2c8de05: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8de0a: test   al,al
    0x2c8de0c: je     2c8de8c
    0x2c8de0e: lea    r14,[rsp+0x10]
    0x2c8de13: lea    r15,[rsp+0x18]
    0x2c8de18: mov    r12,rsp
    0x2c8de1b: lea    r13,[rsp+0x8]
    0x2c8de20: mov    rdi,r14
    0x2c8de23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8de28: mov    rdi,rax
    0x2c8de2b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8de30: mov    rdi,r15
    0x2c8de33: mov    rsi,rax
    0x2c8de36: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x2c8de3b: mov    rdi,r12
    0x2c8de3e: mov    rsi,r15
    0x2c8de41: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2c8de46: add    ebx,0x1
    0x2c8de49: mov    rdi,r14
    0x2c8de4c: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8de51: mov    rdi,r14
    0x2c8de54: mov    rsi,r13
    0x2c8de57: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8de5c: test   al,al
    0x2c8de5e: jne    2c8de20
    0x2c8de60: lea    r14,[rsp+0x8]
    0x2c8de65: mov    rdi,r14
    0x2c8de68: mov    esi,ebx
    0x2c8de6a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8de6f: lea    rbx,[rsp+0x10]
    0x2c8de74: mov    rsi,rsp
    0x2c8de77: mov    rdi,rbx
    0x2c8de7a: mov    rdx,r14
    0x2c8de7d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2c8de82: mov    rdi,rbx
    0x2c8de85: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c8de8a: jmp    2c8de8f
    0x2c8de8c: xorps  xmm0,xmm0
    0x2c8de8f: add    rsp,0x20
    0x2c8de93: pop    rbx
    0x2c8de94: pop    r12
    0x2c8de96: pop    r13
    0x2c8de98: pop    r14
    0x2c8de9a: pop    r15
    0x2c8de9c: ret
    */
    throw "TODO: reconstruct 0x2c8ddb0";
}
// XP2 pending 0x2c8dea0
int GameCore::Exports::PlayerCulturalIdentity::GetMinLoyaltyPerTurn() const {
    /* XP2 assembly
    0x2c8dea0: push   r15
    0x2c8dea2: push   r14
    0x2c8dea4: push   r13
    0x2c8dea6: push   r12
    0x2c8dea8: push   rbx
    0x2c8dea9: sub    rsp,0x30
    0x2c8dead: mov    rbx,rdi
    0x2c8deb0: lea    rdi,[rsp+0x8]
    0x2c8deb5: xor    esi,esi
    0x2c8deb7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8debc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dec0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8dec5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dec9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8dece: mov    rbx,rax
    0x2c8ded1: mov    rdi,rbx
    0x2c8ded4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8ded9: mov    QWORD PTR [rsp+0x18],rax
    0x2c8dede: mov    rdi,rbx
    0x2c8dee1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8dee6: mov    QWORD PTR [rsp+0x10],rax
    0x2c8deeb: lea    rdi,[rsp+0x18]
    0x2c8def0: lea    rsi,[rsp+0x10]
    0x2c8def5: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8defa: test   al,al
    0x2c8defc: je     2c8df84
    0x2c8df02: lea    rbx,[rsp+0x18]
    0x2c8df07: lea    r14,[rsp+0x28]
    0x2c8df0c: lea    r15,[rsp+0x20]
    0x2c8df11: lea    r12,[rsp+0x8]
    0x2c8df16: lea    r13,[rsp+0x10]
    0x2c8df1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c8df20: mov    rdi,rbx
    0x2c8df23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8df28: mov    rdi,rax
    0x2c8df2b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8df30: mov    rdi,r14
    0x2c8df33: mov    rsi,rax
    0x2c8df36: call   1f21e30 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurn() const@plt>
    0x2c8df3b: xor    esi,esi
    0x2c8df3d: mov    rdi,r15
    0x2c8df40: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8df45: mov    rdi,r12
    0x2c8df48: mov    rsi,r15
    0x2c8df4b: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2c8df50: mov    rsi,r14
    0x2c8df53: test   al,al
    0x2c8df55: jne    2c8df65
    0x2c8df57: mov    rdi,r12
    0x2c8df5a: mov    rsi,r14
    0x2c8df5d: call   1e50790 <FixedPointT<8u> const& Platform::Min<FixedPointT<8u> >(FixedPointT<8u> const&, FixedPointT<8u> const&)@plt>
    0x2c8df62: mov    rsi,rax
    0x2c8df65: mov    rdi,r12
    0x2c8df68: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c8df6d: mov    rdi,rbx
    0x2c8df70: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8df75: mov    rdi,rbx
    0x2c8df78: mov    rsi,r13
    0x2c8df7b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8df80: test   al,al
    0x2c8df82: jne    2c8df20
    0x2c8df84: lea    rdi,[rsp+0x8]
    0x2c8df89: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c8df8e: add    rsp,0x30
    0x2c8df92: pop    rbx
    0x2c8df93: pop    r12
    0x2c8df95: pop    r13
    0x2c8df97: pop    r14
    0x2c8df99: pop    r15
    0x2c8df9b: ret
    */
    throw "TODO: reconstruct 0x2c8dea0";
}
// XP2 pending 0x2c8dfa0
int GameCore::Exports::PlayerCulturalIdentity::GetMaxLoyaltyPerTurn() const {
    /* XP2 assembly
    0x2c8dfa0: push   r15
    0x2c8dfa2: push   r14
    0x2c8dfa4: push   r13
    0x2c8dfa6: push   r12
    0x2c8dfa8: push   rbx
    0x2c8dfa9: sub    rsp,0x30
    0x2c8dfad: mov    rbx,rdi
    0x2c8dfb0: lea    rdi,[rsp+0x8]
    0x2c8dfb5: xor    esi,esi
    0x2c8dfb7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8dfbc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dfc0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8dfc5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8dfc9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8dfce: mov    rbx,rax
    0x2c8dfd1: mov    rdi,rbx
    0x2c8dfd4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8dfd9: mov    QWORD PTR [rsp+0x18],rax
    0x2c8dfde: mov    rdi,rbx
    0x2c8dfe1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8dfe6: mov    QWORD PTR [rsp+0x10],rax
    0x2c8dfeb: lea    rdi,[rsp+0x18]
    0x2c8dff0: lea    rsi,[rsp+0x10]
    0x2c8dff5: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8dffa: test   al,al
    0x2c8dffc: je     2c8e084
    0x2c8e002: lea    rbx,[rsp+0x18]
    0x2c8e007: lea    r14,[rsp+0x28]
    0x2c8e00c: lea    r15,[rsp+0x20]
    0x2c8e011: lea    r12,[rsp+0x8]
    0x2c8e016: lea    r13,[rsp+0x10]
    0x2c8e01b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c8e020: mov    rdi,rbx
    0x2c8e023: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8e028: mov    rdi,rax
    0x2c8e02b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8e030: mov    rdi,r14
    0x2c8e033: mov    rsi,rax
    0x2c8e036: call   1f21e30 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurn() const@plt>
    0x2c8e03b: xor    esi,esi
    0x2c8e03d: mov    rdi,r15
    0x2c8e040: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8e045: mov    rdi,r12
    0x2c8e048: mov    rsi,r15
    0x2c8e04b: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2c8e050: mov    rsi,r14
    0x2c8e053: test   al,al
    0x2c8e055: jne    2c8e065
    0x2c8e057: mov    rdi,r12
    0x2c8e05a: mov    rsi,r14
    0x2c8e05d: call   1e3bf10 <FixedPointT<8u> const& Platform::Max<FixedPointT<8u> >(FixedPointT<8u> const&, FixedPointT<8u> const&)@plt>
    0x2c8e062: mov    rsi,rax
    0x2c8e065: mov    rdi,r12
    0x2c8e068: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c8e06d: mov    rdi,rbx
    0x2c8e070: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8e075: mov    rdi,rbx
    0x2c8e078: mov    rsi,r13
    0x2c8e07b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8e080: test   al,al
    0x2c8e082: jne    2c8e020
    0x2c8e084: lea    rdi,[rsp+0x8]
    0x2c8e089: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c8e08e: add    rsp,0x30
    0x2c8e092: pop    rbx
    0x2c8e093: pop    r12
    0x2c8e095: pop    r13
    0x2c8e097: pop    r14
    0x2c8e099: pop    r15
    0x2c8e09b: ret
    */
    throw "TODO: reconstruct 0x2c8dfa0";
}
// XP2 pending 0x2c8e0a0
float GameCore::Exports::PlayerCulturalIdentity::GetAverageLoyaltyPerTurn() const {
    /* XP2 assembly
    0x2c8e0a0: push   r15
    0x2c8e0a2: push   r14
    0x2c8e0a4: push   r13
    0x2c8e0a6: push   r12
    0x2c8e0a8: push   rbx
    0x2c8e0a9: sub    rsp,0x20
    0x2c8e0ad: mov    r14,rdi
    0x2c8e0b0: mov    rdi,rsp
    0x2c8e0b3: xor    ebx,ebx
    0x2c8e0b5: xor    esi,esi
    0x2c8e0b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8e0bc: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8e0c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8e0c5: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8e0c9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8e0ce: mov    r14,rax
    0x2c8e0d1: mov    rdi,r14
    0x2c8e0d4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2c8e0d9: mov    QWORD PTR [rsp+0x10],rax
    0x2c8e0de: mov    rdi,r14
    0x2c8e0e1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2c8e0e6: mov    QWORD PTR [rsp+0x8],rax
    0x2c8e0eb: lea    rdi,[rsp+0x10]
    0x2c8e0f0: lea    rsi,[rsp+0x8]
    0x2c8e0f5: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8e0fa: test   al,al
    0x2c8e0fc: je     2c8e17c
    0x2c8e0fe: lea    r14,[rsp+0x10]
    0x2c8e103: lea    r15,[rsp+0x18]
    0x2c8e108: mov    r12,rsp
    0x2c8e10b: lea    r13,[rsp+0x8]
    0x2c8e110: mov    rdi,r14
    0x2c8e113: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8e118: mov    rdi,rax
    0x2c8e11b: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2c8e120: mov    rdi,r15
    0x2c8e123: mov    rsi,rax
    0x2c8e126: call   1f21e30 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurn() const@plt>
    0x2c8e12b: mov    rdi,r12
    0x2c8e12e: mov    rsi,r15
    0x2c8e131: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2c8e136: add    ebx,0x1
    0x2c8e139: mov    rdi,r14
    0x2c8e13c: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8e141: mov    rdi,r14
    0x2c8e144: mov    rsi,r13
    0x2c8e147: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8e14c: test   al,al
    0x2c8e14e: jne    2c8e110
    0x2c8e150: lea    r14,[rsp+0x8]
    0x2c8e155: mov    rdi,r14
    0x2c8e158: mov    esi,ebx
    0x2c8e15a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8e15f: lea    rbx,[rsp+0x10]
    0x2c8e164: mov    rsi,rsp
    0x2c8e167: mov    rdi,rbx
    0x2c8e16a: mov    rdx,r14
    0x2c8e16d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2c8e172: mov    rdi,rbx
    0x2c8e175: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c8e17a: jmp    2c8e17f
    0x2c8e17c: xorps  xmm0,xmm0
    0x2c8e17f: add    rsp,0x20
    0x2c8e183: pop    rbx
    0x2c8e184: pop    r12
    0x2c8e186: pop    r13
    0x2c8e188: pop    r14
    0x2c8e18a: pop    r15
    0x2c8e18c: ret
    */
    throw "TODO: reconstruct 0x2c8e0a0";
}
// XP2 pending 0x2c8d890
void GameCore::Exports::PlayerCulturalIdentity::Destroy() {
    /* XP2 assembly
    0x2c8d890: jmp    1e6d9f0 <GameCore::Exports::PlayerCulturalIdentity::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8d890";
}
// XP2 pending 0x2c8e1b0
unsigned int GameCore::Exports::PlayerCulturalIdentity::IncrementReference() {
    /* XP2 assembly
    0x2c8e1b0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c8e1b3: add    eax,0x1
    0x2c8e1b6: mov    DWORD PTR [rdi+0x8],eax
    0x2c8e1b9: ret
    */
    throw "TODO: reconstruct 0x2c8e1b0";
}
// XP2 pending 0x2c8e1c0
unsigned int GameCore::Exports::PlayerCulturalIdentity::DecrementReference() {
    /* XP2 assembly
    0x2c8e1c0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c8e1c3: cmp    eax,0x1
    0x2c8e1c6: jne    2c8e1d5
    0x2c8e1c8: push   rax
    0x2c8e1c9: call   1e411b0 <GameCore::Exports::PlayerCulturalIdentity::operator delete(void*)@plt>
    0x2c8e1ce: xor    eax,eax
    0x2c8e1d0: add    rsp,0x8
    0x2c8e1d4: ret
    0x2c8e1d5: add    eax,0xffffffff
    0x2c8e1d8: mov    DWORD PTR [rdi+0x8],eax
    0x2c8e1db: ret
    */
    throw "TODO: reconstruct 0x2c8e1c0";
}
// XP2 pending 0x2c8d7e0
void GameCore::Exports::PlayerCulturalIdentity::operator delete(void * p) {
    /* XP2 assembly
    0x2c8d7e0: push   rax
    0x2c8d7e1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8d7e6: pop    rax
    0x2c8d7e7: ret
    0x2c8d7e8: mov    rdi,rax
    0x2c8d7eb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8d7e0";
}
// XP2 pending 0x2c8d7f0
void * GameCore::Exports::PlayerCulturalIdentity::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8d7f0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8d7f0";
}
#endif // XP2 scaffold
