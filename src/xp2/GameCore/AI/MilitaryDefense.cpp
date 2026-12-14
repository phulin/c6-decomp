#include "xp2/GameCore/AI/MilitaryDefense.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2146480
MilitaryDefense::MilitaryDefense() {
    /* XP2 assembly
    0x2146480: push   r14
    0x2146482: push   rbx
    0x2146483: push   rax
    0x2146484: mov    rbx,rdi
    0x2146487: call   1f4b010 <Platform::Job::Job()@plt>
    0x214648c: mov    rax,QWORD PTR [rip+0x19d64b5]        # 3b1c948 <vtable for GameCore::AI::MilitaryDefense+0xfee68>
    0x2146493: add    rax,0x10
    0x2146497: mov    QWORD PTR [rbx],rax
    0x214649a: mov    QWORD PTR [rbx+0x28],0x0
    0x21464a2: movaps xmm0,XMMWORD PTR [rip+0xce4d57]        # 2e2b200 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x40>
    0x21464a9: movups XMMWORD PTR [rbx+0x30],xmm0
    0x21464ad: lea    rdi,[rbx+0x40]
    0x21464b1: call   1e96e60 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21464b6: add    rsp,0x8
    0x21464ba: pop    rbx
    0x21464bb: pop    r14
    0x21464bd: ret
    0x21464be: mov    r14,rax
    0x21464c1: mov    rdi,rbx
    0x21464c4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21464c9: mov    rdi,r14
    0x21464cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2146480);
}

// XP2 pending 0x21464e0
MilitaryDefense::MilitaryDefense(GameCore::AI::MilitaryDefense && other) {
    /* XP2 assembly
    0x21464e0: push   r15
    0x21464e2: push   r14
    0x21464e4: push   rbx
    0x21464e5: mov    r14,rsi
    0x21464e8: mov    rbx,rdi
    0x21464eb: call   1f4b010 <Platform::Job::Job()@plt>
    0x21464f0: mov    rax,QWORD PTR [rip+0x19d6451]        # 3b1c948 <vtable for GameCore::AI::MilitaryDefense+0xfee68>
    0x21464f7: add    rax,0x10
    0x21464fb: mov    QWORD PTR [rbx],rax
    0x21464fe: mov    QWORD PTR [rbx+0x28],0x0
    0x2146506: movabs rax,0xffffffff00000000
    0x2146510: mov    QWORD PTR [rbx+0x30],rax
    0x2146514: mov    DWORD PTR [rbx+0x38],0x0
    0x214651b: lea    r15,[rbx+0x40]
    0x214651f: mov    rdi,r15
    0x2146522: call   1e96e60 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2146527: mov    rdi,rbx
    0x214652a: mov    rsi,r14
    0x214652d: call   1e4ceb0 <GameCore::AI::MilitaryDefense::operator=(GameCore::AI::MilitaryDefense&&)@plt>
    0x2146532: pop    rbx
    0x2146533: pop    r14
    0x2146535: pop    r15
    0x2146537: ret
    0x2146538: mov    r14,rax
    0x214653b: mov    rdi,r15
    0x214653e: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2146543: jmp    2146548
    0x2146545: mov    r14,rax
    0x2146548: mov    rdi,rbx
    0x214654b: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2146550: mov    rdi,r14
    0x2146553: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21464e0);
}

// XP2 pending 0x2146560
GameCore::AI::MilitaryDefense & MilitaryDefense::operator=(GameCore::AI::MilitaryDefense && other) {
    /* XP2 assembly
    0x2146560: push   r15
    0x2146562: push   r14
    0x2146564: push   rbx
    0x2146565: sub    rsp,0x20
    0x2146569: mov    rbx,rsi
    0x214656c: mov    r14,rdi
    0x214656f: mov    rax,QWORD PTR [r14+0x28]
    0x2146573: mov    rcx,QWORD PTR [rbx+0x28]
    0x2146577: mov    QWORD PTR [r14+0x28],rcx
    0x214657b: mov    QWORD PTR [rbx+0x28],rax
    0x214657f: mov    eax,DWORD PTR [r14+0x30]
    0x2146583: mov    ecx,DWORD PTR [rbx+0x30]
    0x2146586: mov    DWORD PTR [r14+0x30],ecx
    0x214658a: mov    DWORD PTR [rbx+0x30],eax
    0x214658d: mov    eax,DWORD PTR [r14+0x34]
    0x2146591: mov    ecx,DWORD PTR [rbx+0x34]
    0x2146594: mov    DWORD PTR [r14+0x34],ecx
    0x2146598: mov    DWORD PTR [rbx+0x34],eax
    0x214659b: mov    eax,DWORD PTR [r14+0x38]
    0x214659f: mov    ecx,DWORD PTR [rbx+0x38]
    0x21465a2: mov    DWORD PTR [r14+0x38],ecx
    0x21465a6: mov    DWORD PTR [rbx+0x38],eax
    0x21465a9: mov    eax,DWORD PTR [r14+0x3c]
    0x21465ad: mov    ecx,DWORD PTR [rbx+0x3c]
    0x21465b0: mov    DWORD PTR [r14+0x3c],ecx
    0x21465b4: mov    DWORD PTR [rbx+0x3c],eax
    0x21465b7: lea    r15,[r14+0x40]
    0x21465bb: add    rbx,0x40
    0x21465bf: lea    rdi,[rsp+0x8]
    0x21465c4: mov    rsi,r15
    0x21465c7: call   1f07d20 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21465cc: mov    rdi,r15
    0x21465cf: mov    rsi,rbx
    0x21465d2: call   1f58070 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21465d7: lea    rsi,[rsp+0x8]
    0x21465dc: mov    rdi,rbx
    0x21465df: call   1f58070 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21465e4: lea    rdi,[rsp+0x8]
    0x21465e9: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21465ee: mov    rax,r14
    0x21465f1: add    rsp,0x20
    0x21465f5: pop    rbx
    0x21465f6: pop    r14
    0x21465f8: pop    r15
    0x21465fa: ret
    0x21465fb: mov    rbx,rax
    0x21465fe: lea    rdi,[rsp+0x8]
    0x2146603: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2146608: mov    rdi,rbx
    0x214660b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2146560);
}

// XP2 pending 0x2146610
// XP2 pending 0x2146640
MilitaryDefense::~MilitaryDefense() {
    /* XP2 assembly
    0x2146610: push   rbx
    0x2146611: mov    rbx,rdi
    0x2146614: mov    rax,QWORD PTR [rip+0x19d632d]        # 3b1c948 <vtable for GameCore::AI::MilitaryDefense+0xfee68>
    0x214661b: add    rax,0x10
    0x214661f: mov    QWORD PTR [rbx],rax
    0x2146622: lea    rdi,[rbx+0x40]
    0x2146626: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214662b: mov    rdi,rbx
    0x214662e: pop    rbx
    0x214662f: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x2146640: push   rbx
    0x2146641: mov    rbx,rdi
    0x2146644: call   1fb2490 <GameCore::AI::MilitaryDefense::~MilitaryDefense()@plt>
    0x2146649: mov    rdi,rbx
    0x214664c: pop    rbx
    0x214664d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2146610);
}

// XP2 pending 0x2146660
void MilitaryDefense::Initialize(const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2146660: push   r14
    0x2146662: push   rbx
    0x2146663: push   rax
    0x2146664: mov    r14,rsi
    0x2146667: mov    rbx,rdi
    0x214666a: mov    rdi,r14
    0x214666d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2146672: mov    edi,eax
    0x2146674: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2146679: mov    QWORD PTR [rbx+0x28],rax
    0x214667d: mov    rdi,r14
    0x2146680: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2146685: mov    DWORD PTR [rbx+0x34],eax
    0x2146688: mov    DWORD PTR [rbx+0x30],0x1
    0x214668f: mov    DWORD PTR [rbx+0x38],0x1
    0x2146696: add    rsp,0x8
    0x214669a: pop    rbx
    0x214669b: pop    r14
    0x214669d: ret
    */
    xp2::unimplemented(0x2146660);
}

// XP2 pending 0x21466a0
void MilitaryDefense::Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion) {
    /* XP2 assembly
    0x21466a0: mov    QWORD PTR [rdi+0x28],rsi
    0x21466a4: mov    DWORD PTR [rdi+0x34],edx
    0x21466a7: mov    DWORD PTR [rdi+0x30],0x2
    0x21466ae: mov    DWORD PTR [rdi+0x38],0x1
    0x21466b5: ret
    */
    xp2::unimplemented(0x21466a0);
}

// XP2 pending 0x21466c0
void MilitaryDefense::Execute(const unsigned int threadId) {
    /* XP2 assembly
    0x21466c0: push   rbp
    0x21466c1: push   r15
    0x21466c3: push   r14
    0x21466c5: push   r13
    0x21466c7: push   r12
    0x21466c9: push   rbx
    0x21466ca: push   rax
    0x21466cb: mov    r15,rdi
    0x21466ce: mov    DWORD PTR [r15+0x3c],0x0
    0x21466d6: mov    eax,DWORD PTR [r15+0x30]
    0x21466da: cmp    eax,0x2
    0x21466dd: je     21467e0
    0x21466e3: cmp    eax,0x1
    0x21466e6: jne    21468eb
    0x21466ec: mov    rdi,QWORD PTR [r15+0x28]
    0x21466f0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21466f5: mov    esi,DWORD PTR [r15+0x34]
    0x21466f9: mov    rdi,rax
    0x21466fc: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2146701: mov    r14,rax
    0x2146704: test   r14,r14
    0x2146707: je     21468eb
    0x214670d: lea    rbp,[r15+0x40]
    0x2146711: mov    rdi,rbp
    0x2146714: call   1e7e5a0 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2146719: movsxd rsi,DWORD PTR [r15+0x38]
    0x214671d: cmp    eax,esi
    0x214671f: je     2146729
    0x2146721: mov    rdi,rbp
    0x2146724: call   1ee7fe0 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2146729: mov    rdi,rbp
    0x214672c: call   1e9b510 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2146731: mov    rbx,rax
    0x2146734: mov    rdi,rbp
    0x2146737: call   1f83900 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x214673c: mov    r12,rax
    0x214673f: cmp    rbx,r12
    0x2146742: je     21468eb
    0x2146748: nop    DWORD PTR [rax+rax*1+0x0]
    0x2146750: mov    rdi,rbx
    0x2146753: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2146758: test   al,al
    0x214675a: jne    214676a
    0x214675c: mov    rdi,r14
    0x214675f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2146764: mov    rax,QWORD PTR [rax]
    0x2146767: mov    QWORD PTR [rbx],rax
    0x214676a: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x214676e: je     21467ce
    0x2146770: mov    rdi,QWORD PTR [r15+0x28]
    0x2146774: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2146779: mov    esi,DWORD PTR [rbx+0x8]
    0x214677c: mov    rdi,rax
    0x214677f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2146784: mov    rbp,rax
    0x2146787: test   rbp,rbp
    0x214678a: je     21467c0
    0x214678c: add    DWORD PTR [r15+0x3c],0x1
    0x2146791: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2146796: mov    r13,rax
    0x2146799: mov    rdi,rbp
    0x214679c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21467a1: mov    rbp,rax
    0x21467a4: mov    rdi,r14
    0x21467a7: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21467ac: mov    rdi,r13
    0x21467af: mov    rsi,rbp
    0x21467b2: mov    rdx,rax
    0x21467b5: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21467ba: jmp    21467ce
    0x21467bc: nop    DWORD PTR [rax+0x0]
    0x21467c0: mov    rdi,r14
    0x21467c3: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21467c8: mov    rax,QWORD PTR [rax]
    0x21467cb: mov    QWORD PTR [rbx],rax
    0x21467ce: add    rbx,0xc
    0x21467d2: cmp    r12,rbx
    0x21467d5: jne    2146750
    0x21467db: jmp    21468eb
    0x21467e0: lea    r14,[r15+0x40]
    0x21467e4: mov    rdi,r14
    0x21467e7: call   1e9b510 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21467ec: mov    rbx,rax
    0x21467ef: mov    rdi,r14
    0x21467f2: call   1f83900 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21467f7: mov    rbp,rax
    0x21467fa: cmp    rbx,rbp
    0x21467fd: je     2146841
    0x21467ff: nop
    0x2146800: mov    rdi,QWORD PTR [r15+0x28]
    0x2146804: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2146809: mov    esi,DWORD PTR [rbx+0x8]
    0x214680c: mov    rdi,rax
    0x214680f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2146814: test   rax,rax
    0x2146817: je     21468eb
    0x214681d: mov    rdi,rax
    0x2146820: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2146825: mov    rdi,rax
    0x2146828: mov    rsi,rbx
    0x214682b: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2146830: test   al,al
    0x2146832: jne    21468c1
    0x2146838: add    rbx,0xc
    0x214683c: cmp    rbp,rbx
    0x214683f: jne    2146800
    0x2146841: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2146846: mov    r13,rax
    0x2146849: mov    rdi,QWORD PTR [r15+0x28]
    0x214684d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2146852: mov    edi,eax
    0x2146854: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2146859: mov    r12,rax
    0x214685c: mov    rdi,r13
    0x214685f: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2146864: test   eax,eax
    0x2146866: jle    21468eb
    0x214686c: xor    ebp,ebp
    0x214686e: xchg   ax,ax
    0x2146870: mov    rax,QWORD PTR [r13+0x0]
    0x2146874: mov    rdi,r13
    0x2146877: mov    esi,ebp
    0x2146879: call   QWORD PTR [rax+0x58]
    0x214687c: mov    rbx,rax
    0x214687f: mov    rdi,rbx
    0x2146882: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2146887: test   rax,rax
    0x214688a: je     21468b0
    0x214688c: mov    rdi,rbx
    0x214688f: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2146894: mov    rdi,rax
    0x2146897: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x214689c: cmp    eax,DWORD PTR [r15+0x34]
    0x21468a0: jne    21468b0
    0x21468a2: mov    rdi,r12
    0x21468a5: mov    esi,ebp
    0x21468a7: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x21468ac: test   al,al
    0x21468ae: je     21468c8
    0x21468b0: add    ebp,0x1
    0x21468b3: mov    rdi,r13
    0x21468b6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x21468bb: cmp    ebp,eax
    0x21468bd: jl     2146870
    0x21468bf: jmp    21468eb
    0x21468c1: add    DWORD PTR [r15+0x3c],0x1
    0x21468c6: jmp    21468eb
    0x21468c8: add    DWORD PTR [r15+0x38],0x1
    0x21468cd: mov    rdi,r14
    0x21468d0: call   1e87fe0 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x21468d5: mov    rbp,rax
    0x21468d8: mov    rdi,rsp
    0x21468db: mov    rsi,rbx
    0x21468de: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21468e3: mov    rax,QWORD PTR [rsp]
    0x21468e7: mov    QWORD PTR [rbp+0x0],rax
    0x21468eb: add    rsp,0x8
    0x21468ef: pop    rbx
    0x21468f0: pop    r12
    0x21468f2: pop    r13
    0x21468f4: pop    r14
    0x21468f6: pop    r15
    0x21468f8: pop    rbp
    0x21468f9: ret
    */
    xp2::unimplemented(0x21466c0);
}

// XP2 pending 0x214f290
void MilitaryDefense::SetNeededDefenders(int num) {
    /* XP2 assembly
    0x214f290: mov    DWORD PTR [rdi+0x38],esi
    0x214f293: ret
    */
    xp2::unimplemented(0x214f290);
}

// XP2 pending 0x2159a50
bool MilitaryDefense::IsType(xp2::Type<"GameCore::AI::MilitaryDefense::DefenseType"> defType) const {
    /* XP2 assembly
    0x2159a50: cmp    DWORD PTR [rdi+0x30],esi
    0x2159a53: sete   al
    0x2159a56: ret
    */
    xp2::unimplemented(0x2159a50);
}

// XP2 pending 0x2159a60
GameCore::IDType MilitaryDefense::GetId() const {
    /* XP2 assembly
    0x2159a60: mov    eax,DWORD PTR [rdi+0x34]
    0x2159a63: ret
    */
    xp2::unimplemented(0x2159a60);
}

// XP2 pending 0x214fd80
MilitaryDefense::Assignment::Assignment(MilitaryDefense::Assignment &&) {
    /* XP2 assembly
    0x214fd80: push   r14
    0x214fd82: push   rbx
    0x214fd83: push   rax
    0x214fd84: mov    rbx,rsi
    0x214fd87: mov    r14,rdi
    0x214fd8a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214fd8f: mov    eax,DWORD PTR [rbx+0x8]
    0x214fd92: mov    DWORD PTR [r14+0x8],eax
    0x214fd96: add    rsp,0x8
    0x214fd9a: pop    rbx
    0x214fd9b: pop    r14
    0x214fd9d: ret
    */
    xp2::unimplemented(0x214fd80);
}

// XP2 pending 0x214fe20
MilitaryDefense::Assignment::Assignment() {
    /* XP2 assembly
    0x214fe20: push   rbx
    0x214fe21: mov    rbx,rdi
    0x214fe24: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214fe29: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x214fe30: pop    rbx
    0x214fe31: ret
    */
    xp2::unimplemented(0x214fe20);
}

} // namespace xp2::GameCore::AI
