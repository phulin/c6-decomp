#include "xp2/GameCore/AI/GreatWorkBuildingInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2054180
GreatWorkBuildingInfo::GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId, unsigned int index, const GameCore::Definition::Building_GreatWork * slotDef, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2054180: push   rbp
    0x2054181: push   r15
    0x2054183: push   r14
    0x2054185: push   r13
    0x2054187: push   r12
    0x2054189: push   rbx
    0x205418a: sub    rsp,0x38
    0x205418e: mov    QWORD PTR [rsp+0x30],r9
    0x2054193: mov    r14,r8
    0x2054196: mov    r12d,ecx
    0x2054199: mov    r15d,edx
    0x205419c: mov    r13d,esi
    0x205419f: mov    rbx,rdi
    0x20541a2: lea    rdi,[rbx+0x18]
    0x20541a6: mov    QWORD PTR [rsp+0x28],rdi
    0x20541ab: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20541b0: lea    rbp,[rbx+0x1c]
    0x20541b4: mov    rdi,rbp
    0x20541b7: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20541bc: lea    rdi,[rbx+0x28]
    0x20541c0: mov    QWORD PTR [rsp+0x18],rdi
    0x20541c5: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20541ca: test   r14,r14
    0x20541cd: je     20542a7
    0x20541d3: mov    QWORD PTR [rsp+0x20],rbp
    0x20541d8: mov    DWORD PTR [rbx+0x10],r12d
    0x20541dc: mov    DWORD PTR [rbx],r13d
    0x20541df: mov    DWORD PTR [rbx+0x4],r15d
    0x20541e3: mov    rdi,r14
    0x20541e6: call   1e31110 <GameCore::Definition::Building_GreatWork::GetNumSlots() const@plt>
    0x20541eb: mov    DWORD PTR [rbx+0xc],eax
    0x20541ee: mov    rdi,r14
    0x20541f1: call   1f0cfa0 <GameCore::Definition::Building_GreatWork::GetGreatWorkSlotTypeHash() const@plt>
    0x20541f6: mov    edi,eax
    0x20541f8: call   1f5fe90 <GameCore::Definition::Utility::NameToGreatWorkSlotType(int)@plt>
    0x20541fd: mov    DWORD PTR [rbx+0x8],eax
    0x2054200: mov    rdi,r14
    0x2054203: call   1f9d6d0 <GameCore::Definition::Building_GreatWork::IsThemingUniquePerson() const@plt>
    0x2054208: mov    BYTE PTR [rbx+0x14],al
    0x205420b: mov    rdi,r14
    0x205420e: call   1e06070 <GameCore::Definition::Building_GreatWork::IsThemingSameEras() const@plt>
    0x2054213: mov    BYTE PTR [rbx+0x15],al
    0x2054216: mov    rdi,r14
    0x2054219: call   1f19ce0 <GameCore::Definition::Building_GreatWork::GetNonUniquePersonYield() const@plt>
    0x205421e: lea    rdi,[rsp+0x10]
    0x2054223: mov    esi,eax
    0x2054225: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205422a: mov    rbp,QWORD PTR [rsp+0x30]
    0x205422f: mov    rdi,rsp
    0x2054232: lea    rsi,[rsp+0x10]
    0x2054237: mov    edx,0x4
    0x205423c: mov    rcx,rbp
    0x205423f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2054244: mov    rsi,rsp
    0x2054247: mov    rdi,QWORD PTR [rsp+0x28]
    0x205424c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2054251: mov    rdi,r14
    0x2054254: call   1f0fce0 <GameCore::Definition::Building_GreatWork::GetNonUniquePersonTourism() const@plt>
    0x2054259: lea    rdi,[rsp+0x8]
    0x205425e: mov    esi,eax
    0x2054260: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054265: mov    rax,QWORD PTR [rip+0x1ac94fc]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x205426c: mov    edx,DWORD PTR [rax]
    0x205426e: mov    rdi,rsp
    0x2054271: lea    rsi,[rsp+0x8]
    0x2054276: mov    r8d,0xffffffff
    0x205427c: mov    rcx,rbp
    0x205427f: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2054284: mov    rsi,rsp
    0x2054287: mov    rdi,QWORD PTR [rsp+0x20]
    0x205428c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2054291: mov    rdi,r14
    0x2054294: call   1f71fb0 <GameCore::Definition::Building_GreatWork::GetThemingYieldMultiplier() const@plt>
    0x2054299: mov    DWORD PTR [rbx+0x20],eax
    0x205429c: mov    rdi,r14
    0x205429f: call   1f90d20 <GameCore::Definition::Building_GreatWork::GetThemingTourismMultiplier() const@plt>
    0x20542a4: mov    DWORD PTR [rbx+0x24],eax
    0x20542a7: add    rsp,0x38
    0x20542ab: pop    rbx
    0x20542ac: pop    r12
    0x20542ae: pop    r13
    0x20542b0: pop    r14
    0x20542b2: pop    r15
    0x20542b4: pop    rbp
    0x20542b5: ret
    0x20542b6: jmp    20542ba
    0x20542b8: jmp    20542ba
    0x20542ba: mov    rbx,rax
    0x20542bd: mov    rdi,QWORD PTR [rsp+0x18]
    0x20542c2: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20542c7: mov    rdi,rbx
    0x20542ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2054180);
}

// XP2 pending 0x205a230
GreatWorkBuildingInfo::~GreatWorkBuildingInfo() {
    /* XP2 assembly
    0x205a230: add    rdi,0x28
    0x205a234: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x205a230);
}

// XP2 pending 0x205a450
GreatWorkBuildingInfo::GreatWorkBuildingInfo(GameCore::AI::GreatWorkBuildingInfo &&) {
    /* XP2 assembly
    0x205a450: push   r14
    0x205a452: push   rbx
    0x205a453: push   rax
    0x205a454: mov    r14,rsi
    0x205a457: mov    rbx,rdi
    0x205a45a: mov    rax,QWORD PTR [r14+0xe]
    0x205a45e: mov    QWORD PTR [rbx+0xe],rax
    0x205a462: movups xmm0,XMMWORD PTR [r14]
    0x205a466: movups XMMWORD PTR [rbx],xmm0
    0x205a469: lea    rdi,[rbx+0x18]
    0x205a46d: lea    rsi,[r14+0x18]
    0x205a471: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a476: lea    rdi,[rbx+0x1c]
    0x205a47a: lea    rsi,[r14+0x1c]
    0x205a47e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a483: mov    rax,QWORD PTR [r14+0x20]
    0x205a487: mov    QWORD PTR [rbx+0x20],rax
    0x205a48b: add    rbx,0x28
    0x205a48f: add    r14,0x28
    0x205a493: mov    rdi,rbx
    0x205a496: mov    rsi,r14
    0x205a499: add    rsp,0x8
    0x205a49d: pop    rbx
    0x205a49e: pop    r14
    0x205a4a0: jmp    1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    xp2::unimplemented(0x205a450);
}

} // namespace xp2::GameCore::AI
