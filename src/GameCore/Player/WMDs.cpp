#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::Player {

// XP2 pending 0x242b860
std::vector<int> WMDs::GetWMDs() const {
    /* XP2 assembly
    0x242b860: push   rbx
    0x242b861: mov    rbx,rdi
    0x242b864: add    rsi,0xb0
    0x242b86b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x242b870: mov    rax,rbx
    0x242b873: pop    rbx
    0x242b874: ret
    */
    xp2::unimplemented(0x242b860);
}

// XP2 pending 0x27f6370
int WMDs::GetWMDListSize() const {
    /* XP2 assembly
    0x27f6370: add    rdi,0xb0
    0x27f6377: jmp    1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x27f6370);
}

// Linux XP2 RVA 0x2bc6050
WMDs::WMDs(GameCore::Player::Instance * pkParent)
    : m_pkParent(pkParent), m_aiWMDs("m_aiWMDs", m_syncArchive),
      m_uiWMDArraySize("m_uiWMDArraySize", m_syncArchive) {}

// Linux XP2 RVA 0x2bc6140
WMDs::~WMDs() = default;

// XP2 pending 0x2bc6170
void WMDs::Initialize(GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x2bc6170: push   r14
    0x2bc6172: push   rbx
    0x2bc6173: push   rax
    0x2bc6174: mov    rbx,rsi
    0x2bc6177: mov    r14,rdi
    0x2bc617a: mov    QWORD PTR [r14+0x98],rbx
    0x2bc6181: mov    rdi,rbx
    0x2bc6184: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2bc6189: test   al,al
    0x2bc618b: je     2bc61b9
    0x2bc618d: mov    rdi,rbx
    0x2bc6190: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bc6195: mov    rbx,rsp
    0x2bc6198: xor    edx,edx
    0x2bc619a: mov    ecx,0x29
    0x2bc619f: mov    rdi,rbx
    0x2bc61a2: mov    esi,eax
    0x2bc61a4: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2bc61a9: mov    rdi,rbx
    0x2bc61ac: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bc61b1: mov    rdi,r14
    0x2bc61b4: mov    rsi,rax
    0x2bc61b7: jmp    2bc61c1
    0x2bc61b9: mov    esi,0xffffffff
    0x2bc61be: mov    rdi,r14
    0x2bc61c1: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2bc61c6: mov    rdi,r14
    0x2bc61c9: call   1f256b0 <GameCore::Player::WMDs::Reset()@plt>
    0x2bc61ce: add    rsp,0x8
    0x2bc61d2: pop    rbx
    0x2bc61d3: pop    r14
    0x2bc61d5: ret
    */
    xp2::unimplemented(0x2bc6170);
}

// Linux XP2 RVA 0x2bc61e0
void WMDs::Reset() {
    m_aiWMDs.edit().clear();
    m_aiWMDs.edit().resize(Definitions::GetWMDDefinitions().GetCount());
    m_uiWMDArraySize.edit() = m_aiWMDs.m_value.size();
}

// XP2 pending 0x2bc6260
void WMDs::Uninitialize() {
    /* XP2 assembly
    0x2bc6260: mov    esi,0xffffffff
    0x2bc6265: jmp    1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    */
    xp2::unimplemented(0x2bc6260);
}

// XP2 pending 0x2bc6270
void WMDs::ChangeWeaponCount(GameCore::WMDTypes eWMD, int iDelta) {
    /* XP2 assembly
    0x2bc6270: push   rbp
    0x2bc6271: push   r14
    0x2bc6273: push   rbx
    0x2bc6274: sub    rsp,0x10
    0x2bc6278: mov    ebp,edx
    0x2bc627a: mov    r14,rdi
    0x2bc627d: mov    edi,esi
    0x2bc627f: call   1f15330 <GameCore::Types::GetIndex(GameCore::WMDTypes)@plt>
    0x2bc6284: mov    ebx,eax
    0x2bc6286: cmp    ebx,0xffffffff
    0x2bc6289: je     2bc62f1
    0x2bc628b: lea    rdi,[r14+0xa0]
    0x2bc6292: call   1f3ec30 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::edit()@plt>
    0x2bc6297: movsxd rsi,ebx
    0x2bc629a: mov    rdi,rax
    0x2bc629d: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2bc62a2: add    DWORD PTR [rax],ebp
    0x2bc62a4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2bc62a9: mov    rdi,rax
    0x2bc62ac: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2bc62b1: lea    rdi,[rax+0xf30]
    0x2bc62b8: mov    rsi,QWORD PTR [r14+0x98]
    0x2bc62bf: mov    edx,ebx
    0x2bc62c1: mov    ecx,ebp
    0x2bc62c3: call   1e557b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, int, int)@plt>
    0x2bc62c8: lea    rdi,[rsp+0x8]
    0x2bc62cd: mov    esi,0x23f12549
    0x2bc62d2: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2bc62d7: mov    rdi,QWORD PTR [r14+0x98]
    0x2bc62de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bc62e3: mov    rdi,QWORD PTR [rsp+0x8]
    0x2bc62e8: mov    esi,eax
    0x2bc62ea: mov    edx,ebx
    0x2bc62ec: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2bc62f1: add    rsp,0x10
    0x2bc62f5: pop    rbx
    0x2bc62f6: pop    r14
    0x2bc62f8: pop    rbp
    0x2bc62f9: ret
    */
    xp2::unimplemented(0x2bc6270);
}

// Linux XP2 RVA 0x2bc6300
int WMDs::GetWeaponCount(GameCore::WMDTypes eWMD) const {
    const auto index = Types::GetIndex(eWMD);
    return int(index) == -1 ? -1 : m_aiWMDs.m_value[int(index)];
}

// XP2 pending 0x2bc6330
void WMDs::SetWeaponCount(GameCore::WMDTypes eWMD, int iValue) {
    /* XP2 assembly
    0x2bc6330: push   rbp
    0x2bc6331: push   r14
    0x2bc6333: push   rbx
    0x2bc6334: sub    rsp,0x10
    0x2bc6338: mov    ebp,edx
    0x2bc633a: mov    ebx,esi
    0x2bc633c: mov    r14,rdi
    0x2bc633f: cmp    ebx,0xffffffff
    0x2bc6342: je     2bc6386
    0x2bc6344: lea    rdi,[r14+0xa0]
    0x2bc634b: call   1f3ec30 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::edit()@plt>
    0x2bc6350: movsxd rsi,ebx
    0x2bc6353: mov    rdi,rax
    0x2bc6356: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2bc635b: mov    DWORD PTR [rax],ebp
    0x2bc635d: lea    rdi,[rsp+0x8]
    0x2bc6362: mov    esi,0x23f12549
    0x2bc6367: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2bc636c: mov    rdi,QWORD PTR [r14+0x98]
    0x2bc6373: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bc6378: mov    rdi,QWORD PTR [rsp+0x8]
    0x2bc637d: mov    esi,eax
    0x2bc637f: mov    edx,ebx
    0x2bc6381: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2bc6386: add    rsp,0x10
    0x2bc638a: pop    rbx
    0x2bc638b: pop    r14
    0x2bc638d: pop    rbp
    0x2bc638e: ret
    */
    xp2::unimplemented(0x2bc6330);
}

// XP2 pending 0x2bc6390
bool WMDs::CanDeployWMD(GameCore::WMDTypes eWMD) const {
    /* XP2 assembly
    0x2bc6390: push   rbx
    0x2bc6391: mov    rbx,rdi
    0x2bc6394: mov    edi,esi
    0x2bc6396: call   1f15330 <GameCore::Types::GetIndex(GameCore::WMDTypes)@plt>
    0x2bc639b: cmp    eax,0xffffffff
    0x2bc639e: je     2bc63b2
    0x2bc63a0: mov    rdi,rbx
    0x2bc63a3: mov    esi,eax
    0x2bc63a5: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2bc63aa: mov    ecx,eax
    0x2bc63ac: mov    al,0x1
    0x2bc63ae: test   ecx,ecx
    0x2bc63b0: jg     2bc63b4
    0x2bc63b2: xor    eax,eax
    0x2bc63b4: pop    rbx
    0x2bc63b5: ret
    */
    xp2::unimplemented(0x2bc6390);
}

// Linux XP2 RVA 0x2bc63c0
int WMDs::GetAllWMDCounts() const {
    unsigned int total = 0;
    for (const auto& row : Definitions::GetWMDDefinitions())
        total += GetWeaponCount(static_cast<WMDTypes>(row->GetCollectionIndex()));
    return static_cast<int>(total);
}

// XP2 pending 0x2bc6420
void WMDs::GetWMDCounts(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x2bc6420: push   rbp
    0x2bc6421: push   r15
    0x2bc6423: push   r14
    0x2bc6425: push   r12
    0x2bc6427: push   rbx
    0x2bc6428: mov    r14d,edx
    0x2bc642b: mov    rbx,rsi
    0x2bc642e: mov    r15,rdi
    0x2bc6431: test   rbx,rbx
    0x2bc6434: je     2bc6472
    0x2bc6436: test   r14d,r14d
    0x2bc6439: je     2bc6472
    0x2bc643b: lea    r12,[r15+0xb0]
    0x2bc6442: xor    ebp,ebp
    0x2bc6444: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2bc6450: mov    rdi,r12
    0x2bc6453: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2bc6458: cmp    ebp,eax
    0x2bc645a: jae    2bc6472
    0x2bc645c: mov    rdi,r15
    0x2bc645f: mov    esi,ebp
    0x2bc6461: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2bc6466: mov    DWORD PTR [rbx+rbp*4],eax
    0x2bc6469: add    rbp,0x1
    0x2bc646d: cmp    ebp,r14d
    0x2bc6470: jb     2bc6450
    0x2bc6472: pop    rbx
    0x2bc6473: pop    r12
    0x2bc6475: pop    r14
    0x2bc6477: pop    r15
    0x2bc6479: pop    rbp
    0x2bc647a: ret
    */
    xp2::unimplemented(0x2bc6420);
}

} // namespace GameCore::Player
