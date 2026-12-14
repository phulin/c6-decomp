#include "xp2/GameCore/Map/Player/Visibility/Manager.hpp"

namespace xp2::GameCore::Map::Player::Visibility {

// XP2 pending 0x2bc13d0
void Manager::Validate() {
    /* XP2 assembly
    0x2bc13d0: ret
    */
    xp2::unimplemented(0x2bc13d0);
}

// XP2 pending 0x2bc1430
xp2::Type<"AutoVariableString"> Manager::toString() const {
    /* XP2 assembly
    0x2bc1430: push   r15
    0x2bc1432: push   r14
    0x2bc1434: push   r12
    0x2bc1436: push   rbx
    0x2bc1437: push   rax
    0x2bc1438: mov    r14,rsi
    0x2bc143b: mov    r15,rdi
    0x2bc143e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bc1443: mov    esi,0x200
    0x2bc1448: mov    rdi,r15
    0x2bc144b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2bc1450: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2bc1455: mov    rdi,rax
    0x2bc1458: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2bc145d: mov    r12,rax
    0x2bc1460: mov    rdi,r12
    0x2bc1463: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2bc1468: mov    rbx,rax
    0x2bc146b: mov    rdi,r12
    0x2bc146e: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2bc1473: mov    r12,rax
    0x2bc1476: cmp    rbx,r12
    0x2bc1479: je     2bc149e
    0x2bc147b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2bc1480: mov    esi,DWORD PTR [rbx]
    0x2bc1482: mov    rdi,r14
    0x2bc1485: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2bc148a: mov    rdi,r15
    0x2bc148d: mov    rsi,rax
    0x2bc1490: call   1f28c50 <operator<<(AutoVariableString&, GameCore::Map::Player::Visibility::Instance const&)@plt>
    0x2bc1495: add    rbx,0x4
    0x2bc1499: cmp    r12,rbx
    0x2bc149c: jne    2bc1480
    0x2bc149e: mov    rax,r15
    0x2bc14a1: add    rsp,0x8
    0x2bc14a5: pop    rbx
    0x2bc14a6: pop    r12
    0x2bc14a8: pop    r14
    0x2bc14aa: pop    r15
    0x2bc14ac: ret
    0x2bc14ad: jmp    2bc14b1
    0x2bc14af: jmp    2bc14b1
    0x2bc14b1: mov    rbx,rax
    0x2bc14b4: mov    rdi,r15
    0x2bc14b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc14bc: mov    rdi,rbx
    0x2bc14bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bc1430);
}

// XP2 pending 0x2bc14d0
Manager::Manager() {
    /* XP2 assembly
    0x2bc14d0: mov    DWORD PTR [rdi],0x0
    0x2bc14d6: mov    QWORD PTR [rdi+0x8],0x0
    0x2bc14de: mov    QWORD PTR [rdi+0x18],0xffffffffffffffff
    0x2bc14e6: mov    DWORD PTR [rdi+0x20],0xffffffff
    0x2bc14ed: mov    WORD PTR [rdi+0x2a],0x0
    0x2bc14f3: xorps  xmm0,xmm0
    0x2bc14f6: movups XMMWORD PTR [rdi+0x40],xmm0
    0x2bc14fa: movups XMMWORD PTR [rdi+0x30],xmm0
    0x2bc14fe: mov    QWORD PTR [rdi+0x50],0x0
    0x2bc1506: mov    QWORD PTR [rip+0x104511b],rdi        # 3c06628 <GameCore::Map::Player::Visibility::ms_pkInstance>
    0x2bc150d: ret
    */
    xp2::unimplemented(0x2bc14d0);
}

// XP2 pending 0x2bc1510
Manager::~Manager() {
    /* XP2 assembly
    0x2bc1510: push   r14
    0x2bc1512: push   rbx
    0x2bc1513: push   rax
    0x2bc1514: mov    rbx,rdi
    0x2bc1517: mov    r14,QWORD PTR [rbx+0x50]
    0x2bc151b: mov    QWORD PTR [rbx+0x50],0x0
    0x2bc1523: test   r14,r14
    0x2bc1526: je     2bc1538
    0x2bc1528: mov    rdi,r14
    0x2bc152b: call   1f53b90 <GameCore::Map::Player::Visibility::Instance::~Instance()@plt>
    0x2bc1530: mov    rdi,r14
    0x2bc1533: call   1e79f60 <operator delete(void*)@plt>
    0x2bc1538: mov    r14,QWORD PTR [rbx+0x48]
    0x2bc153c: mov    QWORD PTR [rbx+0x48],0x0
    0x2bc1544: test   r14,r14
    0x2bc1547: je     2bc1559
    0x2bc1549: mov    rdi,r14
    0x2bc154c: call   1f53b90 <GameCore::Map::Player::Visibility::Instance::~Instance()@plt>
    0x2bc1551: mov    rdi,r14
    0x2bc1554: call   1e79f60 <operator delete(void*)@plt>
    0x2bc1559: add    rbx,0x30
    0x2bc155d: mov    rdi,rbx
    0x2bc1560: add    rsp,0x8
    0x2bc1564: pop    rbx
    0x2bc1565: pop    r14
    0x2bc1567: jmp    1f0f9c0 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Map::Player::Visibility::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Map::Player::Visibility::Instance> > > >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2bc1510);
}

// XP2 pending 0x2bc5210
const GameCore::Map::Player::Visibility::Instance & Manager::GetNoVisibilityInstance() const {
    /* XP2 assembly
    0x2bc5210: mov    rax,QWORD PTR [rdi+0x48]
    0x2bc5214: ret
    */
    xp2::unimplemented(0x2bc5210);
}

// XP2 pending 0x2bc5220
GameCore::Map::Player::Visibility::Instance & Manager::EditNoVisibilityInstance() {
    /* XP2 assembly
    0x2bc5220: mov    rax,QWORD PTR [rdi+0x48]
    0x2bc5224: ret
    */
    xp2::unimplemented(0x2bc5220);
}

// XP2 pending 0x2bc5230
const GameCore::Map::Player::Visibility::Instance & Manager::GetAllVisibilityInstance() const {
    /* XP2 assembly
    0x2bc5230: mov    rax,QWORD PTR [rdi+0x50]
    0x2bc5234: ret
    */
    xp2::unimplemented(0x2bc5230);
}

// XP2 pending 0x2bc5240
GameCore::Map::Player::Visibility::Instance & Manager::EditAllVisibilityInstance() {
    /* XP2 assembly
    0x2bc5240: mov    rax,QWORD PTR [rdi+0x50]
    0x2bc5244: ret
    */
    xp2::unimplemented(0x2bc5240);
}

// XP2 pending 0x2bc5250
GameCore::Map::Player::Visibility::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x2bc5250: mov    rax,QWORD PTR [rip+0x10413d1]        # 3c06628 <GameCore::Map::Player::Visibility::ms_pkInstance>
    0x2bc5257: ret
    */
    xp2::unimplemented(0x2bc5250);
}

// XP2 pending 0x2c91ea0
bool Manager::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c91ea0: cmp    DWORD PTR [rdi+0x10],esi
    0x2c91ea3: jbe    2c91eac
    0x2c91ea5: cmp    DWORD PTR [rdi+0x14],edx
    0x2c91ea8: seta   al
    0x2c91eab: ret
    0x2c91eac: xor    eax,eax
    0x2c91eae: ret
    */
    xp2::unimplemented(0x2c91ea0);
}

// XP2 pending 0x2c91ec0
bool Manager::IsValid(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2c91ec0: mov    eax,DWORD PTR [rsi]
    0x2c91ec2: cmp    eax,DWORD PTR [rdi+0x10]
    0x2c91ec5: jae    2c91ed1
    0x2c91ec7: mov    eax,DWORD PTR [rsi+0x4]
    0x2c91eca: cmp    eax,DWORD PTR [rdi+0x14]
    0x2c91ecd: setb   al
    0x2c91ed0: ret
    0x2c91ed1: xor    eax,eax
    0x2c91ed3: ret
    */
    xp2::unimplemented(0x2c91ec0);
}

// XP2 pending 0x2c91f00
bool Manager::IsValid(unsigned int uiPlotIndex) const {
    /* XP2 assembly
    0x2c91f00: mov    eax,DWORD PTR [rdi+0x14]
    0x2c91f03: imul   eax,DWORD PTR [rdi+0x10]
    0x2c91f07: cmp    eax,esi
    0x2c91f09: seta   al
    0x2c91f0c: ret
    */
    xp2::unimplemented(0x2c91f00);
}

} // namespace xp2::GameCore::Map::Player::Visibility
