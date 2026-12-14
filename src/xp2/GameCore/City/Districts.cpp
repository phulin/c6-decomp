#include "xp2/GameCore/City/Districts.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2429840
unsigned int Districts::size() const {
    /* XP2 assembly
    0x2429840: add    rdi,0x8
    0x2429844: jmp    1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2429840);
}

// XP2 pending 0x2884c70
Districts::Districts() {
    /* XP2 assembly
    0x2884c70: push   r14
    0x2884c72: push   rbx
    0x2884c73: push   rax
    0x2884c74: mov    rbx,rdi
    0x2884c77: xor    esi,esi
    0x2884c79: call   1ed0e80 <GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr(GameCore::City::Instance*)@plt>
    0x2884c7e: lea    rdi,[rbx+0x8]
    0x2884c82: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2884c87: add    rsp,0x8
    0x2884c8b: pop    rbx
    0x2884c8c: pop    r14
    0x2884c8e: ret
    0x2884c8f: mov    r14,rax
    0x2884c92: mov    rdi,rbx
    0x2884c95: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884c9a: mov    rdi,r14
    0x2884c9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2884c70);
}

// XP2 pending 0x2884cb0
Districts::~Districts() {
    /* XP2 assembly
    0x2884cb0: push   r14
    0x2884cb2: push   rbx
    0x2884cb3: push   rax
    0x2884cb4: mov    rbx,rdi
    0x2884cb7: call   1fa37e0 <GameCore::City::Districts::DestroyAll()@plt>
    0x2884cbc: lea    rdi,[rbx+0x8]
    0x2884cc0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2884cc5: mov    rdi,rbx
    0x2884cc8: add    rsp,0x8
    0x2884ccc: pop    rbx
    0x2884ccd: pop    r14
    0x2884ccf: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884cd4: mov    r14,rax
    0x2884cd7: lea    rdi,[rbx+0x8]
    0x2884cdb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2884ce0: mov    rdi,rbx
    0x2884ce3: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884ce8: mov    rdi,r14
    0x2884ceb: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2884cb0);
}

// XP2 pending 0x2885490
xp2::Type<"AutoVariableString"> Districts::toString() const {
    /* XP2 assembly
    0x2885490: push   r14
    0x2885492: push   rbx
    0x2885493: push   rax
    0x2885494: mov    rbx,rsi
    0x2885497: mov    r14,rdi
    0x288549a: lea    rsi,[rip+0x69d06b]        # 2f2250c <typeinfo name for GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2+0x3c>
    0x28854a1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x28854a6: add    rbx,0x8
    0x28854aa: mov    rdi,r14
    0x28854ad: mov    rsi,rbx
    0x28854b0: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28854b5: mov    rax,r14
    0x28854b8: add    rsp,0x8
    0x28854bc: pop    rbx
    0x28854bd: pop    r14
    0x28854bf: ret
    0x28854c0: mov    rbx,rax
    0x28854c3: mov    rdi,r14
    0x28854c6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28854cb: mov    rdi,rbx
    0x28854ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2885490);
}

// XP2 pending 0x28864a0
const GameCore::District::Instance * Districts::GetNext(xp2::Type<"GameCore::City::Districts::MatchNextFunction"> kFunc, unsigned int uiWantIndex) const {
    /* XP2 assembly
    0x28864a0: push   rbp
    0x28864a1: push   r15
    0x28864a3: push   r14
    0x28864a5: push   r13
    0x28864a7: push   r12
    0x28864a9: push   rbx
    0x28864aa: push   rax
    0x28864ab: mov    DWORD PTR [rsp+0x4],edx
    0x28864af: mov    r15,rsi
    0x28864b2: mov    r13,rdi
    0x28864b5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28864ba: mov    rbx,rax
    0x28864bd: mov    rdi,r13
    0x28864c0: call   1f70e10 <GameCore::City::Districts::GetCity() const@plt>
    0x28864c5: mov    rdi,rax
    0x28864c8: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x28864cd: mov    rdi,rbx
    0x28864d0: mov    esi,eax
    0x28864d2: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28864d7: mov    rdi,rax
    0x28864da: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x28864df: mov    r12,rax
    0x28864e2: add    r13,0x8
    0x28864e6: mov    rdi,r13
    0x28864e9: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x28864ee: mov    rbx,rax
    0x28864f1: mov    rdi,r13
    0x28864f4: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28864f9: cmp    rbx,rax
    0x28864fc: je     2886558
    0x28864fe: xor    r14d,r14d
    0x2886501: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2886510: mov    esi,DWORD PTR [rbx]
    0x2886512: mov    rdi,r12
    0x2886515: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x288651a: mov    rbp,rax
    0x288651d: test   rbp,rbp
    0x2886520: je     2886547
    0x2886522: mov    rdi,r15
    0x2886525: mov    rsi,rbp
    0x2886528: call   1eec090 <std::__1::function<bool (GameCore::District::Instance const*)>::operator()(GameCore::District::Instance const*) const@plt>
    0x288652d: test   al,al
    0x288652f: je     2886547
    0x2886531: xor    eax,eax
    0x2886533: mov    edx,DWORD PTR [rsp+0x4]
    0x2886537: cmp    r14d,edx
    0x288653a: setne  cl
    0x288653d: cmp    r14d,edx
    0x2886540: je     288655a
    0x2886542: mov    al,cl
    0x2886544: add    r14d,eax
    0x2886547: add    rbx,0x4
    0x288654b: mov    rdi,r13
    0x288654e: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2886553: cmp    rbx,rax
    0x2886556: jne    2886510
    0x2886558: xor    ebp,ebp
    0x288655a: mov    rax,rbp
    0x288655d: add    rsp,0x8
    0x2886561: pop    rbx
    0x2886562: pop    r12
    0x2886564: pop    r13
    0x2886566: pop    r14
    0x2886568: pop    r15
    0x288656a: pop    rbp
    0x288656b: ret
    */
    xp2::unimplemented(0x28864a0);
}

// XP2 pending 0x2886660
const GameCore::District::Instance * Districts::GetNext(GameCore::DistrictTypes eDistrictType, unsigned int uiWantIndex) const {
    /* XP2 assembly
    0x2886660: push   rbp
    0x2886661: push   r15
    0x2886663: push   r14
    0x2886665: push   r13
    0x2886667: push   r12
    0x2886669: push   rbx
    0x288666a: push   rax
    0x288666b: mov    DWORD PTR [rsp+0x4],edx
    0x288666f: mov    r15d,esi
    0x2886672: mov    r13,rdi
    0x2886675: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x288667a: mov    rbx,rax
    0x288667d: mov    rdi,r13
    0x2886680: call   1f70e10 <GameCore::City::Districts::GetCity() const@plt>
    0x2886685: mov    rdi,rax
    0x2886688: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x288668d: mov    rdi,rbx
    0x2886690: mov    esi,eax
    0x2886692: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2886697: mov    rdi,rax
    0x288669a: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x288669f: mov    r12,rax
    0x28866a2: add    r13,0x8
    0x28866a6: mov    rdi,r13
    0x28866a9: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x28866ae: mov    rbp,rax
    0x28866b1: mov    rdi,r13
    0x28866b4: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28866b9: cmp    rbp,rax
    0x28866bc: je     2886717
    0x28866be: xor    r14d,r14d
    0x28866c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28866d0: mov    esi,DWORD PTR [rbp+0x0]
    0x28866d3: mov    rdi,r12
    0x28866d6: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x28866db: mov    rbx,rax
    0x28866de: test   rbx,rbx
    0x28866e1: je     2886706
    0x28866e3: mov    rdi,rbx
    0x28866e6: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x28866eb: cmp    eax,r15d
    0x28866ee: jne    2886706
    0x28866f0: xor    eax,eax
    0x28866f2: mov    edx,DWORD PTR [rsp+0x4]
    0x28866f6: cmp    r14d,edx
    0x28866f9: setne  cl
    0x28866fc: cmp    r14d,edx
    0x28866ff: je     2886719
    0x2886701: mov    al,cl
    0x2886703: add    r14d,eax
    0x2886706: add    rbp,0x4
    0x288670a: mov    rdi,r13
    0x288670d: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2886712: cmp    rbp,rax
    0x2886715: jne    28866d0
    0x2886717: xor    ebx,ebx
    0x2886719: mov    rax,rbx
    0x288671c: add    rsp,0x8
    0x2886720: pop    rbx
    0x2886721: pop    r12
    0x2886723: pop    r13
    0x2886725: pop    r14
    0x2886727: pop    r15
    0x2886729: pop    rbp
    0x288672a: ret
    */
    xp2::unimplemented(0x2886660);
}

// XP2 pending 0x28868f0
GameCore::District::Instance * Districts::EditNext(GameCore::DistrictTypes eDistrictType, unsigned int uiWantIndex) {
    /* XP2 assembly
    0x28868f0: push   rbp
    0x28868f1: push   r15
    0x28868f3: push   r14
    0x28868f5: push   r13
    0x28868f7: push   r12
    0x28868f9: push   rbx
    0x28868fa: push   rax
    0x28868fb: mov    DWORD PTR [rsp+0x4],edx
    0x28868ff: mov    r15d,esi
    0x2886902: mov    r13,rdi
    0x2886905: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x288690a: mov    rbx,rax
    0x288690d: mov    rdi,r13
    0x2886910: call   1f70e10 <GameCore::City::Districts::GetCity() const@plt>
    0x2886915: mov    rdi,rax
    0x2886918: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x288691d: mov    rdi,rbx
    0x2886920: mov    esi,eax
    0x2886922: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2886927: mov    rdi,rax
    0x288692a: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x288692f: mov    r12,rax
    0x2886932: add    r13,0x8
    0x2886936: mov    rdi,r13
    0x2886939: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x288693e: mov    rbp,rax
    0x2886941: mov    rdi,r13
    0x2886944: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2886949: cmp    rbp,rax
    0x288694c: je     28869a7
    0x288694e: xor    r14d,r14d
    0x2886951: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2886960: mov    esi,DWORD PTR [rbp+0x0]
    0x2886963: mov    rdi,r12
    0x2886966: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x288696b: mov    rbx,rax
    0x288696e: test   rbx,rbx
    0x2886971: je     2886996
    0x2886973: mov    rdi,rbx
    0x2886976: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x288697b: cmp    eax,r15d
    0x288697e: jne    2886996
    0x2886980: xor    eax,eax
    0x2886982: mov    edx,DWORD PTR [rsp+0x4]
    0x2886986: cmp    r14d,edx
    0x2886989: setne  cl
    0x288698c: cmp    r14d,edx
    0x288698f: je     28869a9
    0x2886991: mov    al,cl
    0x2886993: add    r14d,eax
    0x2886996: add    rbp,0x4
    0x288699a: mov    rdi,r13
    0x288699d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x28869a2: cmp    rbp,rax
    0x28869a5: jne    2886960
    0x28869a7: xor    ebx,ebx
    0x28869a9: mov    rax,rbx
    0x28869ac: add    rsp,0x8
    0x28869b0: pop    rbx
    0x28869b1: pop    r12
    0x28869b3: pop    r13
    0x28869b5: pop    r14
    0x28869b7: pop    r15
    0x28869b9: pop    rbp
    0x28869ba: ret
    */
    xp2::unimplemented(0x28868f0);
}

// XP2 pending 0x28869f0
xp2::Type<"GameCore::City::Districts::MatchNextFunction"> Districts::GetMatchContaminated() const {
    /* XP2 assembly
    0x28869f0: push   rbx
    0x28869f1: mov    rbx,rdi
    0x28869f4: call   2886a00 <std::__1::function<bool (GameCore::District::Instance const*)>::function<GameCore::City::Districts::GetMatchContaminated() const::$_1, void>(GameCore::City::Districts::GetMatchContaminated() const::$_1)>
    0x28869f9: mov    rax,rbx
    0x28869fc: pop    rbx
    0x28869fd: ret
    */
    xp2::unimplemented(0x28869f0);
}

// XP2 pending 0x2886a20
xp2::Type<"GameCore::City::Districts::MatchNextFunction"> Districts::GetMatchOccupiedByEnemy() const {
    /* XP2 assembly
    0x2886a20: push   rbx
    0x2886a21: mov    rbx,rdi
    0x2886a24: call   2886a30 <std::__1::function<bool (GameCore::District::Instance const*)>::function<GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2, void>(GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2)>
    0x2886a29: mov    rax,rbx
    0x2886a2c: pop    rbx
    0x2886a2d: ret
    */
    xp2::unimplemented(0x2886a20);
}

// XP2 pending 0x28b0180
GameCore::City::Districts & Districts::operator=(GameCore::City::Districts && other) {
    /* XP2 assembly
    0x28b0180: push   r14
    0x28b0182: push   rbx
    0x28b0183: push   rax
    0x28b0184: mov    r14,rsi
    0x28b0187: mov    rbx,rdi
    0x28b018a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b018f: lea    rdi,[rbx+0x8]
    0x28b0193: lea    rsi,[r14+0x8]
    0x28b0197: call   1e97d60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x28b019c: mov    eax,DWORD PTR [r14+0x20]
    0x28b01a0: mov    DWORD PTR [rbx+0x20],eax
    0x28b01a3: mov    rax,rbx
    0x28b01a6: add    rsp,0x8
    0x28b01aa: pop    rbx
    0x28b01ab: pop    r14
    0x28b01ad: ret
    */
    xp2::unimplemented(0x28b0180);
}

} // namespace xp2::GameCore::City
