#include "xp2/GameCore/Player/Culture.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a71590
Culture::~Culture() {
    /* XP2 assembly
    0x2a71590: push   rbx
    0x2a71591: mov    rbx,rdi
    0x2a71594: lea    rdi,[rbx+0x8a8]
    0x2a7159b: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715a0: lea    rdi,[rbx+0x890]
    0x2a715a7: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715ac: lea    rdi,[rbx+0x878]
    0x2a715b3: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715b8: lea    rdi,[rbx+0x860]
    0x2a715bf: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715c4: lea    rdi,[rbx+0x848]
    0x2a715cb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715d0: lea    rdi,[rbx+0x830]
    0x2a715d7: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715dc: lea    rdi,[rbx+0x818]
    0x2a715e3: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715e8: lea    rdi,[rbx+0x800]
    0x2a715ef: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715f4: lea    rdi,[rbx+0x7e8]
    0x2a715fb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71600: lea    rdi,[rbx+0x7d0]
    0x2a71607: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7160c: lea    rdi,[rbx+0x7a0]
    0x2a71613: call   1eeb7d0 <FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71618: lea    rdi,[rbx+0x770]
    0x2a7161f: call   1efdd90 <FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71624: lea    rdi,[rbx+0x740]
    0x2a7162b: call   1e05470 <FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71630: lea    rdi,[rbx+0x728]
    0x2a71637: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7163c: lea    rdi,[rbx+0x6f8]
    0x2a71643: call   1f70da0 <FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71648: lea    rdi,[rbx+0x6e0]
    0x2a7164f: call   1f81960 <FAutoVariable<bool, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71654: lea    rdi,[rbx+0x6b0]
    0x2a7165b: call   1e85330 <FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71660: lea    rdi,[rbx+0x680]
    0x2a71667: call   1f34630 <FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7166c: lea    rdi,[rbx+0x650]
    0x2a71673: call   1e21760 <FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71678: lea    rdi,[rbx+0x638]
    0x2a7167f: call   1f6bb90 <FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71684: lea    rdi,[rbx+0x620]
    0x2a7168b: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71690: lea    rdi,[rbx+0x5f0]
    0x2a71697: call   1f9a270 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7169c: lea    rdi,[rbx+0x5d8]
    0x2a716a3: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716a8: lea    rdi,[rbx+0x5c0]
    0x2a716af: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716b4: lea    rdi,[rbx+0x5a8]
    0x2a716bb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716c0: lea    rdi,[rbx+0x590]
    0x2a716c7: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716cc: lea    rdi,[rbx+0x578]
    0x2a716d3: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716d8: lea    rdi,[rbx+0x560]
    0x2a716df: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716e4: lea    rdi,[rbx+0x548]
    0x2a716eb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716f0: lea    rdi,[rbx+0x530]
    0x2a716f7: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716fc: lea    rdi,[rbx+0x518]
    0x2a71703: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71708: lea    rdi,[rbx+0x500]
    0x2a7170f: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71714: lea    rdi,[rbx+0x4d8]
    0x2a7171b: call   1e37220 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71720: lea    rdi,[rbx+0x4b0]
    0x2a71727: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7172c: lea    rdi,[rbx+0x488]
    0x2a71733: call   1f4b8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71738: lea    rdi,[rbx+0x470]
    0x2a7173f: call   1fb81e0 <FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71744: lea    rdi,[rbx+0x458]
    0x2a7174b: call   1f81960 <FAutoVariable<bool, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71750: lea    rdi,[rbx+0x440]
    0x2a71757: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7175c: lea    rdi,[rbx+0x428]
    0x2a71763: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71768: lea    rdi,[rbx+0x3e0]
    0x2a7176f: call   1f19080 <FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71774: lea    rdi,[rbx+0x3c8]
    0x2a7177b: call   1f88510 <FAutoVariable<unsigned int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71780: lea    rdi,[rbx+0x3a0]
    0x2a71787: call   1f4b8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7178c: lea    rdi,[rbx+0x378]
    0x2a71793: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71798: lea    rdi,[rbx+0x350]
    0x2a7179f: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717a4: lea    rdi,[rbx+0x328]
    0x2a717ab: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717b0: lea    rdi,[rbx+0x300]
    0x2a717b7: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717bc: lea    rdi,[rbx+0x2d8]
    0x2a717c3: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717c8: lea    rdi,[rbx+0x2b0]
    0x2a717cf: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717d4: lea    rdi,[rbx+0x288]
    0x2a717db: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717e0: lea    rdi,[rbx+0x260]
    0x2a717e7: call   1e38100 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717ec: lea    rdi,[rbx+0x238]
    0x2a717f3: call   1ed2930 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717f8: lea    rdi,[rbx+0x210]
    0x2a717ff: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71804: lea    rdi,[rbx+0x1e8]
    0x2a7180b: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71810: lea    rdi,[rbx+0x1c0]
    0x2a71817: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7181c: lea    rdi,[rbx+0x198]
    0x2a71823: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71828: lea    rdi,[rbx+0x170]
    0x2a7182f: call   1f06150 <FAutoVariable<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71834: lea    rdi,[rbx+0x148]
    0x2a7183b: call   1e37220 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71840: lea    rdi,[rbx+0x120]
    0x2a71847: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7184c: lea    rdi,[rbx+0x100]
    0x2a71853: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71858: lea    rdi,[rbx+0xe8]
    0x2a7185f: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71864: lea    rdi,[rbx+0xd0]
    0x2a7186b: call   1eb05d0 <FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71870: lea    rdi,[rbx+0xb8]
    0x2a71877: call   1eb05d0 <FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7187c: lea    rdi,[rbx+0xa0]
    0x2a71883: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71888: lea    rdi,[rbx+0x98]
    0x2a7188f: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a71894: mov    rdi,rbx
    0x2a71897: pop    rbx
    0x2a71898: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2a71590);
}

// XP2 pending 0x2a718a0
GameCore::Player::Culture & Culture::operator=(const GameCore::Player::Culture & rhs) {
    /* XP2 assembly
    0x2a718a0: push   r14
    0x2a718a2: push   rbx
    0x2a718a3: push   rax
    0x2a718a4: mov    rbx,rsi
    0x2a718a7: mov    r14,rdi
    0x2a718aa: lea    rdi,[r14+0xb8]
    0x2a718b1: lea    rsi,[rbx+0xc8]
    0x2a718b8: call   1f4e5f0 <void CopyAssignment<GameCore::GovernmentTypes, FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>&, GameCore::GovernmentTypes const&)@plt>
    0x2a718bd: lea    rdi,[r14+0xd0]
    0x2a718c4: lea    rsi,[rbx+0xe0]
    0x2a718cb: call   1f4e5f0 <void CopyAssignment<GameCore::GovernmentTypes, FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>&, GameCore::GovernmentTypes const&)@plt>
    0x2a718d0: lea    rdi,[r14+0xe8]
    0x2a718d7: lea    rsi,[rbx+0xf8]
    0x2a718de: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a718e3: lea    rdi,[r14+0x100]
    0x2a718ea: lea    rsi,[rbx+0x110]
    0x2a718f1: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a718f6: mov    al,BYTE PTR [rbx+0x118]
    0x2a718fc: mov    BYTE PTR [r14+0x118],al
    0x2a71903: lea    rdi,[r14+0x120]
    0x2a7190a: lea    rsi,[rbx+0x130]
    0x2a71911: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71916: lea    rdi,[r14+0x148]
    0x2a7191d: lea    rsi,[rbx+0x158]
    0x2a71924: call   1e1e050 <void CopyAssignment<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71929: lea    rdi,[r14+0x170]
    0x2a71930: lea    rsi,[rbx+0x180]
    0x2a71937: call   1f7cb40 <void CopyAssignment<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a7193c: lea    rdi,[r14+0x198]
    0x2a71943: lea    rsi,[rbx+0x1a8]
    0x2a7194a: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a7194f: lea    rdi,[r14+0x1c0]
    0x2a71956: lea    rsi,[rbx+0x1d0]
    0x2a7195d: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71962: lea    rdi,[r14+0x1e8]
    0x2a71969: lea    rsi,[rbx+0x1f8]
    0x2a71970: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71975: lea    rdi,[r14+0x210]
    0x2a7197c: lea    rsi,[rbx+0x220]
    0x2a71983: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71988: lea    rdi,[r14+0x238]
    0x2a7198f: lea    rsi,[rbx+0x248]
    0x2a71996: call   1e5ed80 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a7199b: lea    rdi,[r14+0x260]
    0x2a719a2: lea    rsi,[rbx+0x270]
    0x2a719a9: call   1e08000 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719ae: lea    rdi,[r14+0x288]
    0x2a719b5: lea    rsi,[rbx+0x298]
    0x2a719bc: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719c1: lea    rdi,[r14+0x2b0]
    0x2a719c8: lea    rsi,[rbx+0x2c0]
    0x2a719cf: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719d4: lea    rdi,[r14+0x2d8]
    0x2a719db: lea    rsi,[rbx+0x2e8]
    0x2a719e2: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719e7: lea    rdi,[r14+0x300]
    0x2a719ee: lea    rsi,[rbx+0x310]
    0x2a719f5: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719fa: lea    rdi,[r14+0x328]
    0x2a71a01: lea    rsi,[rbx+0x338]
    0x2a71a08: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a0d: lea    rdi,[r14+0x350]
    0x2a71a14: lea    rsi,[rbx+0x360]
    0x2a71a1b: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a20: lea    rdi,[r14+0x378]
    0x2a71a27: lea    rsi,[rbx+0x388]
    0x2a71a2e: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a33: lea    rdi,[r14+0x3a0]
    0x2a71a3a: lea    rsi,[rbx+0x3b0]
    0x2a71a41: call   1ebe9d0 <void CopyAssignment<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a46: lea    rdi,[r14+0x3c8]
    0x2a71a4d: lea    rsi,[rbx+0x3d8]
    0x2a71a54: call   1e37e10 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::Player::Culture> >(FAutoVariable<unsigned int, GameCore::Player::Culture>&, unsigned int const&)@plt>
    0x2a71a59: lea    rdi,[r14+0x3e0]
    0x2a71a60: lea    rsi,[rbx+0x3f0]
    0x2a71a67: call   1e47e40 <void CopyAssignment<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture> >(FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture>&, GameCore::Utilities::Queue<GameCore::CivicTypes, 4> const&)@plt>
    0x2a71a6c: lea    rdi,[r14+0x428]
    0x2a71a73: lea    rsi,[rbx+0x438]
    0x2a71a7a: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71a7f: lea    rdi,[r14+0x440]
    0x2a71a86: lea    rsi,[rbx+0x450]
    0x2a71a8d: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71a92: lea    rdi,[r14+0x458]
    0x2a71a99: lea    rsi,[rbx+0x468]
    0x2a71aa0: call   1f5bf50 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Player::Culture> >(FAutoVariable<bool, GameCore::Player::Culture>&, bool const&)@plt>
    0x2a71aa5: lea    rdi,[r14+0x470]
    0x2a71aac: lea    rsi,[rbx+0x480]
    0x2a71ab3: call   1e5cb00 <void CopyAssignment<GameCore::CivicTypes, FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture>&, GameCore::CivicTypes const&)@plt>
    0x2a71ab8: lea    rdi,[r14+0x488]
    0x2a71abf: lea    rsi,[rbx+0x498]
    0x2a71ac6: call   1ebe9d0 <void CopyAssignment<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71acb: lea    rdi,[r14+0x4b0]
    0x2a71ad2: lea    rsi,[rbx+0x4c0]
    0x2a71ad9: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71ade: lea    rdi,[r14+0x4d8]
    0x2a71ae5: lea    rsi,[rbx+0x4e8]
    0x2a71aec: call   1e1e050 <void CopyAssignment<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71af1: lea    rdi,[r14+0x500]
    0x2a71af8: lea    rsi,[rbx+0x510]
    0x2a71aff: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b04: lea    rdi,[r14+0x518]
    0x2a71b0b: lea    rsi,[rbx+0x528]
    0x2a71b12: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71b17: lea    rdi,[r14+0x530]
    0x2a71b1e: lea    rsi,[rbx+0x540]
    0x2a71b25: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71b2a: lea    rdi,[r14+0x548]
    0x2a71b31: lea    rsi,[rbx+0x558]
    0x2a71b38: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b3d: lea    rdi,[r14+0x560]
    0x2a71b44: lea    rsi,[rbx+0x570]
    0x2a71b4b: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b50: lea    rdi,[r14+0x578]
    0x2a71b57: lea    rsi,[rbx+0x588]
    0x2a71b5e: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b63: lea    rdi,[r14+0x590]
    0x2a71b6a: lea    rsi,[rbx+0x5a0]
    0x2a71b71: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71b76: lea    rdi,[r14+0x5a8]
    0x2a71b7d: lea    rsi,[rbx+0x5b8]
    0x2a71b84: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b89: lea    rdi,[r14+0x5c0]
    0x2a71b90: lea    rsi,[rbx+0x5d0]
    0x2a71b97: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b9c: lea    rdi,[r14+0x5d8]
    0x2a71ba3: lea    rsi,[rbx+0x5e8]
    0x2a71baa: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71baf: lea    rdi,[r14+0x5f0]
    0x2a71bb6: lea    rsi,[rbx+0x600]
    0x2a71bbd: call   1e28880 <void CopyAssignment<eastl::vector<int, eastl::allocator>, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2a71bc2: lea    rdi,[r14+0x620]
    0x2a71bc9: lea    rsi,[rbx+0x630]
    0x2a71bd0: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71bd5: lea    rdi,[r14+0x638]
    0x2a71bdc: lea    rsi,[rbx+0x648]
    0x2a71be3: call   1ede360 <void CopyAssignment<GameCore::BuildingTypes, FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture>&, GameCore::BuildingTypes const&)@plt>
    0x2a71be8: lea    rdi,[r14+0x650]
    0x2a71bef: lea    rsi,[rbx+0x660]
    0x2a71bf6: call   1e67bf0 <void CopyAssignment<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::TourismLocation, eastl::allocator> const&)@plt>
    0x2a71bfb: lea    rdi,[r14+0x680]
    0x2a71c02: lea    rsi,[rbx+0x690]
    0x2a71c09: call   1f2df70 <void CopyAssignment<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator> const&)@plt>
    0x2a71c0e: lea    rdi,[r14+0x6b0]
    0x2a71c15: lea    rsi,[rbx+0x6c0]
    0x2a71c1c: call   1f95b70 <void CopyAssignment<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator> const&)@plt>
    0x2a71c21: lea    rdi,[r14+0x6e0]
    0x2a71c28: lea    rsi,[rbx+0x6f0]
    0x2a71c2f: call   1f5bf50 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Player::Culture> >(FAutoVariable<bool, GameCore::Player::Culture>&, bool const&)@plt>
    0x2a71c34: lea    rdi,[r14+0x6f8]
    0x2a71c3b: lea    rsi,[rbx+0x708]
    0x2a71c42: call   1ea3ba0 <void CopyAssignment<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator> const&)@plt>
    0x2a71c47: lea    rdi,[r14+0x728]
    0x2a71c4e: lea    rsi,[rbx+0x738]
    0x2a71c55: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71c5a: lea    rdi,[r14+0x740]
    0x2a71c61: lea    rsi,[rbx+0x750]
    0x2a71c68: call   1ef0dc0 <void CopyAssignment<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator> const&)@plt>
    0x2a71c6d: lea    rdi,[r14+0x770]
    0x2a71c74: lea    rsi,[rbx+0x780]
    0x2a71c7b: call   1f0fd00 <void CopyAssignment<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator> const&)@plt>
    0x2a71c80: lea    rdi,[r14+0x7a0]
    0x2a71c87: lea    rsi,[rbx+0x7b0]
    0x2a71c8e: call   1ec8b90 <void CopyAssignment<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator> const&)@plt>
    0x2a71c93: lea    rdi,[r14+0x7d0]
    0x2a71c9a: lea    rsi,[rbx+0x7e0]
    0x2a71ca1: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71ca6: lea    rdi,[r14+0x7e8]
    0x2a71cad: lea    rsi,[rbx+0x7f8]
    0x2a71cb4: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71cb9: lea    rdi,[r14+0x800]
    0x2a71cc0: lea    rsi,[rbx+0x810]
    0x2a71cc7: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71ccc: lea    rdi,[r14+0x818]
    0x2a71cd3: lea    rsi,[rbx+0x828]
    0x2a71cda: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71cdf: lea    rdi,[r14+0x830]
    0x2a71ce6: lea    rsi,[rbx+0x840]
    0x2a71ced: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71cf2: lea    rdi,[r14+0x848]
    0x2a71cf9: lea    rsi,[rbx+0x858]
    0x2a71d00: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d05: lea    rdi,[r14+0x860]
    0x2a71d0c: lea    rsi,[rbx+0x870]
    0x2a71d13: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d18: lea    rdi,[r14+0x878]
    0x2a71d1f: lea    rsi,[rbx+0x888]
    0x2a71d26: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d2b: lea    rdi,[r14+0x890]
    0x2a71d32: lea    rsi,[rbx+0x8a0]
    0x2a71d39: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d3e: lea    rdi,[r14+0x8a8]
    0x2a71d45: add    rbx,0x8b8
    0x2a71d4c: mov    rsi,rbx
    0x2a71d4f: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d54: mov    rax,r14
    0x2a71d57: add    rsp,0x8
    0x2a71d5b: pop    rbx
    0x2a71d5c: pop    r14
    0x2a71d5e: ret
    */
    xp2::unimplemented(0x2a718a0);
}

// XP2 pending 0x2a75ba0
bool Culture::DoesLockExist(GameCore::PolicyTypes ePolicy) const {
    /* XP2 assembly
    0x2a75ba0: mov    al,0x1
    0x2a75ba2: ret
    */
    xp2::unimplemented(0x2a75ba0);
}

// XP2 pending 0x2a75bb0
bool Culture::DoesLockExist(GameCore::GovernmentTypes eGovernment) const {
    /* XP2 assembly
    0x2a75bb0: mov    al,0x1
    0x2a75bb2: ret
    */
    xp2::unimplemented(0x2a75bb0);
}

// XP2 pending 0x2a76420
const char * Culture::GetTypeName(GameCore::PolicyTypes ePolicy) {
    /* XP2 assembly
    0x2a76420: push   rbx
    0x2a76421: mov    ebx,esi
    0x2a76423: cmp    ebx,0xffffffff
    0x2a76426: je     2a76445
    0x2a76428: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2a7642d: mov    rdi,rax
    0x2a76430: mov    esi,ebx
    0x2a76432: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2a76437: test   rax,rax
    0x2a7643a: je     2a76445
    0x2a7643c: mov    rdi,rax
    0x2a7643f: pop    rbx
    0x2a76440: jmp    1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2a76445: lea    rax,[rip+0x4e227b]        # 2f586c7 <Serialization::CurrentVersion+0x76b>
    0x2a7644c: pop    rbx
    0x2a7644d: ret
    */
    xp2::unimplemented(0x2a76420);
}

// XP2 pending 0x2a76450
const char * Culture::GetTypeName(GameCore::GovernmentTypes eGovernment) {
    /* XP2 assembly
    0x2a76450: push   rbx
    0x2a76451: mov    ebx,esi
    0x2a76453: cmp    ebx,0xffffffff
    0x2a76456: je     2a76475
    0x2a76458: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2a7645d: mov    rdi,rax
    0x2a76460: mov    esi,ebx
    0x2a76462: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2a76467: test   rax,rax
    0x2a7646a: je     2a76475
    0x2a7646c: mov    rdi,rax
    0x2a7646f: pop    rbx
    0x2a76470: jmp    1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2a76475: lea    rax,[rip+0x4e225f]        # 2f586db <Serialization::CurrentVersion+0x77f>
    0x2a7647c: pop    rbx
    0x2a7647d: ret
    */
    xp2::unimplemented(0x2a76450);
}

// XP2 pending 0x2a76480
const char * Culture::GetTypeName(GameCore::CivicTypes eCivic) {
    /* XP2 assembly
    0x2a76480: push   rbx
    0x2a76481: mov    ebx,esi
    0x2a76483: cmp    ebx,0xffffffff
    0x2a76486: je     2a764a5
    0x2a76488: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2a7648d: mov    rdi,rax
    0x2a76490: mov    esi,ebx
    0x2a76492: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2a76497: test   rax,rax
    0x2a7649a: je     2a764a5
    0x2a7649c: mov    rdi,rax
    0x2a7649f: pop    rbx
    0x2a764a0: jmp    1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2a764a5: lea    rax,[rip+0x4e2247]        # 2f586f3 <Serialization::CurrentVersion+0x797>
    0x2a764ac: pop    rbx
    0x2a764ad: ret
    */
    xp2::unimplemented(0x2a76480);
}

// XP2 pending 0x2a78050
bool Culture::HasCivicsFor(GameCore::BuildingTypes building) const {
    /* XP2 assembly
    0x2a78050: push   rbp
    0x2a78051: push   r15
    0x2a78053: push   r14
    0x2a78055: push   r13
    0x2a78057: push   r12
    0x2a78059: push   rbx
    0x2a7805a: sub    rsp,0x28
    0x2a7805e: mov    ebx,esi
    0x2a78060: mov    r14,rdi
    0x2a78063: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2a78068: mov    r15,rax
    0x2a7806b: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2a78070: mov    rdi,rax
    0x2a78073: mov    esi,ebx
    0x2a78075: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2a7807a: mov    rbx,rax
    0x2a7807d: test   rbx,rbx
    0x2a78080: setne  r12b
    0x2a78084: je     2a78136
    0x2a7808a: mov    rdi,rbx
    0x2a7808d: call   1eba550 <GameCore::Definition::Building::GetPrereqCivic() const@plt>
    0x2a78092: test   rax,rax
    0x2a78095: je     2a7813b
    0x2a7809b: mov    rdi,rbx
    0x2a7809e: call   1eba550 <GameCore::Definition::Building::GetPrereqCivic() const@plt>
    0x2a780a3: mov    rdi,rax
    0x2a780a6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2a780ab: mov    DWORD PTR [rsp+0xc],eax
    0x2a780af: mov    rdi,r15
    0x2a780b2: call   1f847e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin() const@plt>
    0x2a780b7: mov    rbx,rax
    0x2a780ba: mov    rdi,r15
    0x2a780bd: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x2a780c2: mov    rbp,rax
    0x2a780c5: lea    rax,[rsp+0xc]
    0x2a780ca: mov    QWORD PTR [rsp+0x20],rax
    0x2a780cf: cmp    rbx,rbp
    0x2a780d2: mov    QWORD PTR [rsp+0x10],r14
    0x2a780d7: je     2a78110
    0x2a780d9: lea    r13,[rsp+0x20]
    0x2a780de: lea    r14,[rsp+0x18]
    0x2a780e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a780f0: mov    rax,QWORD PTR [rbx]
    0x2a780f3: mov    QWORD PTR [rsp+0x18],rax
    0x2a780f8: mov    rdi,r13
    0x2a780fb: mov    rsi,r14
    0x2a780fe: call   2a7d5b0 <GameCore::Player::Culture::HasCivicsFor(GameCore::BuildingTypes) const::$_4::operator()(GameCore::Definition::Civic const* const&) const>
    0x2a78103: test   al,al
    0x2a78105: jne    2a78110
    0x2a78107: add    rbx,0x8
    0x2a7810b: cmp    rbp,rbx
    0x2a7810e: jne    2a780f0
    0x2a78110: mov    rdi,r15
    0x2a78113: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x2a78118: cmp    rbx,rax
    0x2a7811b: je     2a7813e
    0x2a7811d: mov    rdi,QWORD PTR [rbx]
    0x2a78120: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2a78125: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a7812a: mov    esi,eax
    0x2a7812c: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2a78131: mov    r12d,eax
    0x2a78134: jmp    2a7813e
    0x2a78136: xor    r12d,r12d
    0x2a78139: jmp    2a7813e
    0x2a7813b: mov    r12b,0x1
    0x2a7813e: mov    eax,r12d
    0x2a78141: add    rsp,0x28
    0x2a78145: pop    rbx
    0x2a78146: pop    r12
    0x2a78148: pop    r13
    0x2a7814a: pop    r14
    0x2a7814c: pop    r15
    0x2a7814e: pop    rbp
    0x2a7814f: ret
    */
    xp2::unimplemented(0x2a78050);
}

// XP2 pending 0x2a78250
bool Culture::HasCivicsFor(GameCore::DistrictTypes district) const {
    /* XP2 assembly
    0x2a78250: push   rbp
    0x2a78251: push   r15
    0x2a78253: push   r14
    0x2a78255: push   r13
    0x2a78257: push   r12
    0x2a78259: push   rbx
    0x2a7825a: sub    rsp,0x28
    0x2a7825e: mov    ebx,esi
    0x2a78260: mov    r14,rdi
    0x2a78263: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2a78268: mov    r15,rax
    0x2a7826b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a78270: mov    rdi,rax
    0x2a78273: mov    esi,ebx
    0x2a78275: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a7827a: mov    rbx,rax
    0x2a7827d: test   rbx,rbx
    0x2a78280: setne  r12b
    0x2a78284: je     2a78336
    0x2a7828a: mov    rdi,rbx
    0x2a7828d: call   1ecc7a0 <GameCore::Definition::District::GetPrereqCivic() const@plt>
    0x2a78292: test   rax,rax
    0x2a78295: je     2a7833b
    0x2a7829b: mov    rdi,rbx
    0x2a7829e: call   1ecc7a0 <GameCore::Definition::District::GetPrereqCivic() const@plt>
    0x2a782a3: mov    rdi,rax
    0x2a782a6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2a782ab: mov    DWORD PTR [rsp+0xc],eax
    0x2a782af: mov    rdi,r15
    0x2a782b2: call   1f847e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin() const@plt>
    0x2a782b7: mov    rbx,rax
    0x2a782ba: mov    rdi,r15
    0x2a782bd: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x2a782c2: mov    rbp,rax
    0x2a782c5: lea    rax,[rsp+0xc]
    0x2a782ca: mov    QWORD PTR [rsp+0x20],rax
    0x2a782cf: cmp    rbx,rbp
    0x2a782d2: mov    QWORD PTR [rsp+0x10],r14
    0x2a782d7: je     2a78310
    0x2a782d9: lea    r13,[rsp+0x20]
    0x2a782de: lea    r14,[rsp+0x18]
    0x2a782e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a782f0: mov    rax,QWORD PTR [rbx]
    0x2a782f3: mov    QWORD PTR [rsp+0x18],rax
    0x2a782f8: mov    rdi,r13
    0x2a782fb: mov    rsi,r14
    0x2a782fe: call   2a7d5f0 <GameCore::Player::Culture::HasCivicsFor(GameCore::DistrictTypes) const::$_6::operator()(GameCore::Definition::Civic const* const&) const>
    0x2a78303: test   al,al
    0x2a78305: jne    2a78310
    0x2a78307: add    rbx,0x8
    0x2a7830b: cmp    rbp,rbx
    0x2a7830e: jne    2a782f0
    0x2a78310: mov    rdi,r15
    0x2a78313: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x2a78318: cmp    rbx,rax
    0x2a7831b: je     2a7833e
    0x2a7831d: mov    rdi,QWORD PTR [rbx]
    0x2a78320: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2a78325: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a7832a: mov    esi,eax
    0x2a7832c: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2a78331: mov    r12d,eax
    0x2a78334: jmp    2a7833e
    0x2a78336: xor    r12d,r12d
    0x2a78339: jmp    2a7833e
    0x2a7833b: mov    r12b,0x1
    0x2a7833e: mov    eax,r12d
    0x2a78341: add    rsp,0x28
    0x2a78345: pop    rbx
    0x2a78346: pop    r12
    0x2a78348: pop    r13
    0x2a7834a: pop    r14
    0x2a7834c: pop    r15
    0x2a7834e: pop    rbp
    0x2a7834f: ret
    */
    xp2::unimplemented(0x2a78250);
}

// XP2 pending 0x2a783c0
GameCore::CivicTypes Culture::FindFeatureModifiedUnlock(GameCore::FeatureTypes eFeature) const {
    /* XP2 assembly
    0x2a783c0: push   rbp
    0x2a783c1: push   r14
    0x2a783c3: push   rbx
    0x2a783c4: mov    ebp,esi
    0x2a783c6: mov    r14,rdi
    0x2a783c9: add    r14,0x708
    0x2a783d0: mov    rdi,r14
    0x2a783d3: call   1e288f0 <eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>::begin() const@plt>
    0x2a783d8: mov    rbx,rax
    0x2a783db: mov    rdi,r14
    0x2a783de: call   1f89fa0 <eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>::end() const@plt>
    0x2a783e3: mov    rcx,rax
    0x2a783e6: mov    eax,0xffffffff
    0x2a783eb: cmp    rbx,rcx
    0x2a783ee: je     2a78402
    0x2a783f0: cmp    DWORD PTR [rbx],ebp
    0x2a783f2: je     2a783ff
    0x2a783f4: add    rbx,0x8
    0x2a783f8: cmp    rcx,rbx
    0x2a783fb: jne    2a783f0
    0x2a783fd: jmp    2a78402
    0x2a783ff: mov    eax,DWORD PTR [rbx+0x4]
    0x2a78402: pop    rbx
    0x2a78403: pop    r14
    0x2a78405: pop    rbp
    0x2a78406: ret
    */
    xp2::unimplemented(0x2a783c0);
}

// XP2 pending 0x2a79b40
bool Culture::IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2a79b40: push   rbp
    0x2a79b41: push   r15
    0x2a79b43: push   r14
    0x2a79b45: push   r13
    0x2a79b47: push   r12
    0x2a79b49: push   rbx
    0x2a79b4a: sub    rsp,0x18
    0x2a79b4e: mov    ebp,esi
    0x2a79b50: mov    r13,rdi
    0x2a79b53: cmp    ebp,0xffffffff
    0x2a79b56: je     2a79c4e
    0x2a79b5c: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2a79b61: mov    rdi,rax
    0x2a79b64: mov    esi,ebp
    0x2a79b66: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2a79b6b: mov    r14,rax
    0x2a79b6e: mov    rdi,r14
    0x2a79b71: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x2a79b76: mov    rdi,r13
    0x2a79b79: test   al,al
    0x2a79b7b: je     2a79b84
    0x2a79b7d: call   1e20090 <GameCore::Player::Culture::GetAutoThemedWondersWithXSlots() const@plt>
    0x2a79b82: jmp    2a79b89
    0x2a79b84: call   1f24140 <GameCore::Player::Culture::GetAutoThemedBuildingsWithXSlots() const@plt>
    0x2a79b89: mov    r15d,eax
    0x2a79b8c: mov    rdi,r13
    0x2a79b8f: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a79b94: mov    rdi,rax
    0x2a79b97: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a79b9c: mov    rdi,rax
    0x2a79b9f: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2a79ba4: mov    QWORD PTR [rsp+0x10],rax
    0x2a79ba9: mov    rdi,r13
    0x2a79bac: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a79bb1: mov    rdi,rax
    0x2a79bb4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a79bb9: mov    rdi,rax
    0x2a79bbc: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a79bc1: mov    QWORD PTR [rsp+0x8],rax
    0x2a79bc6: lea    rdi,[rsp+0x10]
    0x2a79bcb: lea    rsi,[rsp+0x8]
    0x2a79bd0: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a79bd5: test   al,al
    0x2a79bd7: je     2a79c4e
    0x2a79bd9: lea    rbp,[rsp+0x10]
    0x2a79bde: lea    r12,[rsp+0x8]
    0x2a79be3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a79bf0: mov    rdi,rbp
    0x2a79bf3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a79bf8: mov    rdi,rax
    0x2a79bfb: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2a79c00: mov    rbx,rax
    0x2a79c03: mov    rdi,r14
    0x2a79c06: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2a79c0b: mov    rdi,rbx
    0x2a79c0e: mov    esi,eax
    0x2a79c10: call   1e8edb0 <GameCore::City::Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes) const@plt>
    0x2a79c15: cmp    eax,r15d
    0x2a79c18: jge    2a79c5f
    0x2a79c1a: mov    rdi,rbp
    0x2a79c1d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2a79c22: mov    rdi,r13
    0x2a79c25: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a79c2a: mov    rdi,rax
    0x2a79c2d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a79c32: mov    rdi,rax
    0x2a79c35: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a79c3a: mov    QWORD PTR [rsp+0x8],rax
    0x2a79c3f: mov    rdi,rbp
    0x2a79c42: mov    rsi,r12
    0x2a79c45: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a79c4a: test   al,al
    0x2a79c4c: jne    2a79bf0
    0x2a79c4e: xor    eax,eax
    0x2a79c50: add    rsp,0x18
    0x2a79c54: pop    rbx
    0x2a79c55: pop    r12
    0x2a79c57: pop    r13
    0x2a79c59: pop    r14
    0x2a79c5b: pop    r15
    0x2a79c5d: pop    rbp
    0x2a79c5e: ret
    0x2a79c5f: mov    al,0x1
    0x2a79c61: jmp    2a79c50
    */
    xp2::unimplemented(0x2a79b40);
}

// XP2 pending 0x2a79ed0
xp2::Type<"Localization::String"> Culture::GetTourismTooltipAt(int iPlotIndex) const {
    /* XP2 assembly
    0x2a79ed0: push   rbp
    0x2a79ed1: push   r14
    0x2a79ed3: push   rbx
    0x2a79ed4: mov    r14d,edx
    0x2a79ed7: mov    rbp,rsi
    0x2a79eda: mov    rbx,rdi
    0x2a79edd: lea    rsi,[rip+0x382e6e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a79ee4: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2a79ee9: mov    rdi,rbp
    0x2a79eec: mov    esi,r14d
    0x2a79eef: mov    rdx,rbx
    0x2a79ef2: call   1f40fe0 <GameCore::Player::Culture::GetTourismAt(int, Localization::String*) const@plt>
    0x2a79ef7: mov    rax,rbx
    0x2a79efa: pop    rbx
    0x2a79efb: pop    r14
    0x2a79efd: pop    rbp
    0x2a79efe: ret
    0x2a79eff: mov    rbp,rax
    0x2a79f02: mov    rdi,rbx
    0x2a79f05: call   1e2f960 <Localization::String::~String()@plt>
    0x2a79f0a: mov    rdi,rbp
    0x2a79f0d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a79ed0);
}

// XP2 pending 0x2a79f20
int Culture::GetTourismAt(int iPlotIndex, xp2::Type<"Localization::String"> * pkDetailsString) const {
    /* XP2 assembly
    0x2a79f20: push   rbp
    0x2a79f21: push   r15
    0x2a79f23: push   r14
    0x2a79f25: push   r13
    0x2a79f27: push   r12
    0x2a79f29: push   rbx
    0x2a79f2a: sub    rsp,0x788
    0x2a79f31: mov    r15,rdx
    0x2a79f34: mov    rbp,rdi
    0x2a79f37: mov    DWORD PTR [rsp+0xc],esi
    0x2a79f3b: lea    rbx,[rip+0x382e10]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a79f42: lea    rdi,[rsp+0x1f8]
    0x2a79f4a: mov    rsi,rbx
    0x2a79f4d: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2a79f52: lea    rdi,[rsp+0xd8]
    0x2a79f5a: mov    rsi,rbx
    0x2a79f5d: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2a79f62: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a79f67: mov    rcx,QWORD PTR [rax]
    0x2a79f6a: mov    esi,DWORD PTR [rsp+0xc]
    0x2a79f6e: mov    rdi,rax
    0x2a79f71: call   QWORD PTR [rcx+0x48]
    0x2a79f74: lea    rdi,[rsp+0xc8]
    0x2a79f7c: mov    rsi,rax
    0x2a79f7f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2a79f84: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a79f89: mov    rcx,QWORD PTR [rax]
    0x2a79f8c: mov    esi,DWORD PTR [rsp+0xc]
    0x2a79f90: mov    rdi,rax
    0x2a79f93: call   QWORD PTR [rcx+0x48]
    0x2a79f96: mov    rbx,rax
    0x2a79f99: mov    rdi,rbx
    0x2a79f9c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2a79fa1: cmp    eax,0xffffffff
    0x2a79fa4: je     2a7a152
    0x2a79faa: mov    rdi,rbx
    0x2a79fad: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2a79fb2: mov    edi,eax
    0x2a79fb4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a79fb9: mov    QWORD PTR [rsp+0x20],rax
    0x2a79fbe: mov    QWORD PTR [rsp+0x158],rbp
    0x2a79fc6: mov    rdi,rbp
    0x2a79fc9: call   1f4dc90 <GameCore::Player::Culture::GetTourismModifier() const@plt>
    0x2a79fce: mov    QWORD PTR [rsp+0x18],rax
    0x2a79fd3: mov    rax,QWORD PTR [rbx]
    0x2a79fd6: mov    rdi,rbx
    0x2a79fd9: call   QWORD PTR [rax+0x38]
    0x2a79fdc: mov    rdi,rax
    0x2a79fdf: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2a79fe4: mov    r13d,eax
    0x2a79fe7: mov    rdi,rbx
    0x2a79fea: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2a79fef: mov    r12d,eax
    0x2a79ff2: mov    rdi,rbx
    0x2a79ff5: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2a79ffa: mov    ebp,eax
    0x2a79ffc: cmp    r13d,0xffffffff
    0x2a7a000: mov    QWORD PTR [rsp+0xc0],r15
    0x2a7a008: mov    QWORD PTR [rsp+0x10],rbx
    0x2a7a00d: je     2a7a15a
    0x2a7a013: mov    rax,QWORD PTR [rbx]
    0x2a7a016: mov    rdi,rbx
    0x2a7a019: call   QWORD PTR [rax+0x38]
    0x2a7a01c: lea    rdi,[rsp+0x28]
    0x2a7a021: mov    rsi,rax
    0x2a7a024: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a7a029: lea    rdi,[rsp+0x28]
    0x2a7a02e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2a7a033: mov    rbx,rax
    0x2a7a036: test   rbx,rbx
    0x2a7a039: je     2a7aad1
    0x2a7a03f: xor    r14d,r14d
    0x2a7a042: mov    rdi,rbx
    0x2a7a045: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2a7a04a: lea    rsi,[rsp+0xc8]
    0x2a7a052: mov    rdi,rax
    0x2a7a055: call   1f870f0 <GameCore::City::Districts::GetDistrictAt(GameCore::PlotCoord const&) const@plt>
    0x2a7a05a: mov    r12,rax
    0x2a7a05d: test   r12,r12
    0x2a7a060: je     2a7aad4
    0x2a7a066: lea    rdi,[rsp+0xa8]
    0x2a7a06e: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2a7a073: mov    rdi,rbx
    0x2a7a076: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2a7a07b: mov    esi,DWORD PTR [rsp+0xc]
    0x2a7a07f: lea    rdx,[rsp+0xa8]
    0x2a7a087: mov    rdi,rax
    0x2a7a08a: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2a7a08f: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a7a094: mov    rdi,rax
    0x2a7a097: mov    esi,r13d
    0x2a7a09a: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a7a09f: mov    rdi,rax
    0x2a7a0a2: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x2a7a0a7: test   al,al
    0x2a7a0a9: je     2a7a388
    0x2a7a0af: lea    rdi,[rsp+0xa8]
    0x2a7a0b7: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a7a0bc: test   eax,eax
    0x2a7a0be: je     2a7a388
    0x2a7a0c4: lea    rsi,[rip+0x4de8f7]        # 2f589c2 <Serialization::CurrentVersion+0xa66>
    0x2a7a0cb: lea    rdi,[rsp+0x28]
    0x2a7a0d0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a0d5: lea    rdi,[rsp+0x1f8]
    0x2a7a0dd: lea    rsi,[rsp+0x28]
    0x2a7a0e2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a0e7: lea    rdi,[rsp+0x28]
    0x2a7a0ec: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a0f1: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2a7a0f6: mov    rbp,rax
    0x2a7a0f9: lea    rdi,[rsp+0xa8]
    0x2a7a101: xor    esi,esi
    0x2a7a103: call   1e659f0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2a7a108: mov    esi,DWORD PTR [rax]
    0x2a7a10a: mov    rdi,rbp
    0x2a7a10d: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2a7a112: mov    rdi,rax
    0x2a7a115: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2a7a11a: lea    rdi,[rsp+0x1f8]
    0x2a7a122: mov    rsi,rax
    0x2a7a125: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7a12a: lea    rsi,[rip+0x4de8a8]        # 2f589d9 <Serialization::CurrentVersion+0xa7d>
    0x2a7a131: lea    rdi,[rsp+0x28]
    0x2a7a136: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a13b: lea    rdi,[rsp+0xd8]
    0x2a7a143: lea    rsi,[rsp+0x28]
    0x2a7a148: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a14d: jmp    2a7a3f0
    0x2a7a152: xor    r15d,r15d
    0x2a7a155: jmp    2a7b272
    0x2a7a15a: cmp    r12d,0xffffffff
    0x2a7a15e: je     2a7a9e0
    0x2a7a164: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2a7a169: mov    r13,rax
    0x2a7a16c: call   1ea3320 <GameCore::Definitions::GetImprovement_TourismDefinitions()@plt>
    0x2a7a171: mov    rbp,rax
    0x2a7a174: mov    rdi,r13
    0x2a7a177: mov    esi,r12d
    0x2a7a17a: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2a7a17f: mov    rdi,rax
    0x2a7a182: call   1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x2a7a187: mov    rdi,rbp
    0x2a7a18a: mov    esi,eax
    0x2a7a18c: call   1ee1260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::Find(unsigned int) const@plt>
    0x2a7a191: mov    rbp,rax
    0x2a7a194: test   rbp,rbp
    0x2a7a197: je     2a7aad1
    0x2a7a19d: mov    rdi,rbp
    0x2a7a1a0: call   1f29310 <GameCore::Definition::Improvement_Tourism::GetPrereqCivicReference() const@plt>
    0x2a7a1a5: test   rax,rax
    0x2a7a1a8: je     2a7a1d9
    0x2a7a1aa: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a7a1af: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7a1b4: mov    rbx,rax
    0x2a7a1b7: mov    rdi,rbp
    0x2a7a1ba: call   1f29310 <GameCore::Definition::Improvement_Tourism::GetPrereqCivicReference() const@plt>
    0x2a7a1bf: mov    rdi,rax
    0x2a7a1c2: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2a7a1c7: mov    rdi,rbx
    0x2a7a1ca: mov    esi,eax
    0x2a7a1cc: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2a7a1d1: test   al,al
    0x2a7a1d3: je     2a7aad1
    0x2a7a1d9: mov    rdi,rbp
    0x2a7a1dc: call   1e8a510 <GameCore::Definition::Improvement_Tourism::GetPrereqTechReference() const@plt>
    0x2a7a1e1: test   rax,rax
    0x2a7a1e4: je     2a7a215
    0x2a7a1e6: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a7a1eb: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2a7a1f0: mov    rbx,rax
    0x2a7a1f3: mov    rdi,rbp
    0x2a7a1f6: call   1e8a510 <GameCore::Definition::Improvement_Tourism::GetPrereqTechReference() const@plt>
    0x2a7a1fb: mov    rdi,rax
    0x2a7a1fe: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2a7a203: mov    rdi,rbx
    0x2a7a206: mov    esi,eax
    0x2a7a208: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2a7a20d: test   al,al
    0x2a7a20f: je     2a7aad1
    0x2a7a215: xor    r14d,r14d
    0x2a7a218: mov    rdi,rbp
    0x2a7a21b: call   1e7bb60 <GameCore::Definition::Improvement_Tourism::GetTourismSourceHash() const@plt>
    0x2a7a220: mov    edi,eax
    0x2a7a222: call   1e42a60 <GameCore::Definition::Utility::NameToTourismSourceType(int)@plt>
    0x2a7a227: mov    r15d,eax
    0x2a7a22a: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a7a22f: mov    rax,QWORD PTR [rdi]
    0x2a7a232: call   QWORD PTR [rax+0x38]
    0x2a7a235: lea    rdi,[rsp+0x28]
    0x2a7a23a: mov    rsi,rax
    0x2a7a23d: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a7a242: lea    rdi,[rsp+0x28]
    0x2a7a247: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2a7a24c: mov    rbp,rax
    0x2a7a24f: test   rbp,rbp
    0x2a7a252: je     2a7aad4
    0x2a7a258: mov    rdi,rbp
    0x2a7a25b: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a7a260: mov    rdi,rbp
    0x2a7a263: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a7a268: mov    rdi,rax
    0x2a7a26b: mov    esi,r12d
    0x2a7a26e: call   1eb61e0 <GameCore::City::Culture::GetImprovementTourismModifier(GameCore::ImprovementTypes) const@plt>
    0x2a7a273: mov    edi,r15d
    0x2a7a276: mov    rsi,QWORD PTR [rsp+0x10]
    0x2a7a27b: mov    edx,eax
    0x2a7a27d: call   1f37520 <GameCore::City::Culture::GetTourismFromImprovementOnPlot(GameCore::TourismSourceTypes, GameCore::Map::Plot::Instance const*, int)@plt>
    0x2a7a282: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a7a287: lea    ecx,[rcx+0x64]
    0x2a7a28a: imul   eax,ecx
    0x2a7a28d: cdqe
    0x2a7a28f: imul   r14,rax,0x51eb851f
    0x2a7a296: mov    rax,r14
    0x2a7a299: shr    rax,0x3f
    0x2a7a29d: sar    r14,0x25
    0x2a7a2a1: add    r14d,eax
    0x2a7a2a4: cmp    QWORD PTR [rsp+0xc0],0x0
    0x2a7a2ad: je     2a7aad4
    0x2a7a2b3: lea    rsi,[rip+0x4de708]        # 2f589c2 <Serialization::CurrentVersion+0xa66>
    0x2a7a2ba: lea    rdi,[rsp+0x28]
    0x2a7a2bf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a2c4: lea    rdi,[rsp+0x1f8]
    0x2a7a2cc: lea    rsi,[rsp+0x28]
    0x2a7a2d1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a2d6: lea    rdi,[rsp+0x28]
    0x2a7a2db: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a2e0: mov    rdi,r13
    0x2a7a2e3: mov    esi,r12d
    0x2a7a2e6: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2a7a2eb: mov    rdi,rax
    0x2a7a2ee: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x2a7a2f3: lea    rdi,[rsp+0x1f8]
    0x2a7a2fb: mov    rsi,rax
    0x2a7a2fe: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7a303: cmp    r15d,0x4
    0x2a7a307: je     2a7b2a1
    0x2a7a30d: cmp    r15d,0x6
    0x2a7a311: jne    2a7b2e5
    0x2a7a317: mov    rdi,r13
    0x2a7a31a: mov    esi,r12d
    0x2a7a31d: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2a7a322: mov    rbx,rax
    0x2a7a325: test   rbx,rbx
    0x2a7a328: je     2a7aad4
    0x2a7a32e: lea    rsi,[rip+0x4de7b0]        # 2f58ae5 <Serialization::CurrentVersion+0xb89>
    0x2a7a335: lea    rdi,[rsp+0x28]
    0x2a7a33a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a33f: lea    rdi,[rsp+0xd8]
    0x2a7a347: lea    rsi,[rsp+0x28]
    0x2a7a34c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a351: lea    rdi,[rsp+0x28]
    0x2a7a356: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a35b: mov    rdi,rbx
    0x2a7a35e: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x2a7a363: lea    rdi,[rsp+0xd8]
    0x2a7a36b: mov    rsi,rax
    0x2a7a36e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7a373: lea    rdi,[rsp+0xd8]
    0x2a7a37b: mov    esi,r14d
    0x2a7a37e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7a383: jmp    2a7aad4
    0x2a7a388: lea    rsi,[rip+0x4de633]        # 2f589c2 <Serialization::CurrentVersion+0xa66>
    0x2a7a38f: lea    rdi,[rsp+0x28]
    0x2a7a394: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a399: lea    rdi,[rsp+0x1f8]
    0x2a7a3a1: lea    rsi,[rsp+0x28]
    0x2a7a3a6: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a3ab: lea    rdi,[rsp+0x28]
    0x2a7a3b0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a3b5: mov    rdi,r12
    0x2a7a3b8: call   1f72f70 <GameCore::District::Instance::GetName() const@plt>
    0x2a7a3bd: lea    rdi,[rsp+0x1f8]
    0x2a7a3c5: mov    rsi,rax
    0x2a7a3c8: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7a3cd: lea    rsi,[rip+0x4de625]        # 2f589f9 <Serialization::CurrentVersion+0xa9d>
    0x2a7a3d4: lea    rdi,[rsp+0x28]
    0x2a7a3d9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a3de: lea    rdi,[rsp+0xd8]
    0x2a7a3e6: lea    rsi,[rsp+0x28]
    0x2a7a3eb: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a3f0: lea    rdi,[rsp+0x28]
    0x2a7a3f5: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a3fa: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a7a3ff: mov    rdi,rax
    0x2a7a402: mov    esi,r13d
    0x2a7a405: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a7a40a: mov    rdi,rax
    0x2a7a40d: call   1fa1db0 <GameCore::Definition::District::IsAllowsHolyCity() const@plt>
    0x2a7a412: xor    r14d,r14d
    0x2a7a415: test   al,al
    0x2a7a417: je     2a7a595
    0x2a7a41d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a7a422: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7a427: mov    rdi,rax
    0x2a7a42a: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x2a7a42f: test   rax,rax
    0x2a7a432: je     2a7a595
    0x2a7a438: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a7a43d: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7a442: mov    rdi,rax
    0x2a7a445: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x2a7a44a: mov    rdi,rax
    0x2a7a44d: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2a7a452: mov    ebp,eax
    0x2a7a454: mov    rdi,rbx
    0x2a7a457: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2a7a45c: cmp    ebp,eax
    0x2a7a45e: jne    2a7a595
    0x2a7a464: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a7a469: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7a46e: mov    rdi,rax
    0x2a7a471: call   1f71e60 <GameCore::Player::Religion::GetReligionCreated() const@plt>
    0x2a7a476: test   rax,rax
    0x2a7a479: je     2a7a595
    0x2a7a47f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7a484: mov    rdi,rax
    0x2a7a487: call   1e3d0a0 <GameCore::Game::GlobalParameters::TOURISM_FROM_HOLY_CITY() const@plt>
    0x2a7a48c: mov    r15d,eax
    0x2a7a48f: lea    rdi,[rsp+0x28]
    0x2a7a494: lea    rsi,[rsp+0xd8]
    0x2a7a49c: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a4a1: lea    rsi,[rip+0x4de573]        # 2f58a1b <Serialization::CurrentVersion+0xabf>
    0x2a7a4a8: lea    rdi,[rsp+0x160]
    0x2a7a4b0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a4b5: lea    rdi,[rsp+0xd8]
    0x2a7a4bd: lea    rsi,[rsp+0x160]
    0x2a7a4c5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a4ca: lea    rdi,[rsp+0x160]
    0x2a7a4d2: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a4d7: lea    rdi,[rsp+0x688]
    0x2a7a4df: lea    rsi,[rsp+0x28]
    0x2a7a4e4: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a4e9: lea    rdi,[rsp+0xd8]
    0x2a7a4f1: lea    rsi,[rsp+0x688]
    0x2a7a4f9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7a4fe: lea    rdi,[rsp+0x688]
    0x2a7a506: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a50b: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a7a510: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7a515: mov    rdi,rax
    0x2a7a518: call   1f71e60 <GameCore::Player::Religion::GetReligionCreated() const@plt>
    0x2a7a51d: lea    rdi,[rsp+0x160]
    0x2a7a525: mov    rsi,rax
    0x2a7a528: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2a7a52d: lea    rdi,[rsp+0x160]
    0x2a7a535: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a7a53a: lea    rdi,[rsp+0xd8]
    0x2a7a542: mov    rsi,rax
    0x2a7a545: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7a54a: mov    rax,QWORD PTR [rsp+0x18]
    0x2a7a54f: lea    eax,[rax+0x64]
    0x2a7a552: imul   r15d,eax
    0x2a7a556: movsxd rax,r15d
    0x2a7a559: imul   r14,rax,0x51eb851f
    0x2a7a560: mov    rax,r14
    0x2a7a563: shr    rax,0x3f
    0x2a7a567: sar    r14,0x25
    0x2a7a56b: add    r14d,eax
    0x2a7a56e: lea    rdi,[rsp+0x160]
    0x2a7a576: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a7a57b: lea    rdi,[rsp+0xd8]
    0x2a7a583: mov    esi,r14d
    0x2a7a586: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7a58b: lea    rdi,[rsp+0x28]
    0x2a7a590: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a595: mov    rdi,r12
    0x2a7a598: call   1e3f7b0 <GameCore::District::Instance::GetTourismChange() const@plt>
    0x2a7a59d: mov    ebp,eax
    0x2a7a59f: test   ebp,ebp
    0x2a7a5a1: jle    2a7a664
    0x2a7a5a7: lea    rdi,[rsp+0x28]
    0x2a7a5ac: lea    rsi,[rsp+0xd8]
    0x2a7a5b4: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a5b9: lea    rsi,[rip+0x4de483]        # 2f58a43 <Serialization::CurrentVersion+0xae7>
    0x2a7a5c0: lea    rdi,[rsp+0x160]
    0x2a7a5c8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a5cd: lea    rdi,[rsp+0xd8]
    0x2a7a5d5: lea    rsi,[rsp+0x160]
    0x2a7a5dd: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a5e2: lea    rdi,[rsp+0x160]
    0x2a7a5ea: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a5ef: lea    rdi,[rsp+0x608]
    0x2a7a5f7: lea    rsi,[rsp+0x28]
    0x2a7a5fc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a601: lea    rdi,[rsp+0xd8]
    0x2a7a609: lea    rsi,[rsp+0x608]
    0x2a7a611: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7a616: mov    rax,QWORD PTR [rsp+0x18]
    0x2a7a61b: lea    eax,[rax+0x64]
    0x2a7a61e: imul   ebp,eax
    0x2a7a621: movsxd rax,ebp
    0x2a7a624: imul   rbp,rax,0x51eb851f
    0x2a7a62b: mov    rax,rbp
    0x2a7a62e: shr    rax,0x3f
    0x2a7a632: sar    rbp,0x25
    0x2a7a636: add    ebp,eax
    0x2a7a638: lea    rdi,[rsp+0x608]
    0x2a7a640: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a645: lea    rdi,[rsp+0xd8]
    0x2a7a64d: mov    esi,ebp
    0x2a7a64f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7a654: add    ebp,r14d
    0x2a7a657: lea    rdi,[rsp+0x28]
    0x2a7a65c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a661: mov    r14d,ebp
    0x2a7a664: mov    rdi,r12
    0x2a7a667: call   1f1de70 <GameCore::District::Instance::GetAllCalculatedTourismAdjacencyYieldModifier() const@plt>
    0x2a7a66c: mov    ebp,eax
    0x2a7a66e: test   ebp,ebp
    0x2a7a670: jle    2a7a733
    0x2a7a676: lea    rdi,[rsp+0x28]
    0x2a7a67b: lea    rsi,[rsp+0xd8]
    0x2a7a683: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a688: lea    rsi,[rip+0x4de3df]        # 2f58a6e <Serialization::CurrentVersion+0xb12>
    0x2a7a68f: lea    rdi,[rsp+0x160]
    0x2a7a697: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a69c: lea    rdi,[rsp+0xd8]
    0x2a7a6a4: lea    rsi,[rsp+0x160]
    0x2a7a6ac: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a6b1: lea    rdi,[rsp+0x160]
    0x2a7a6b9: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a6be: lea    rdi,[rsp+0x588]
    0x2a7a6c6: lea    rsi,[rsp+0x28]
    0x2a7a6cb: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a6d0: lea    rdi,[rsp+0xd8]
    0x2a7a6d8: lea    rsi,[rsp+0x588]
    0x2a7a6e0: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7a6e5: mov    rax,QWORD PTR [rsp+0x18]
    0x2a7a6ea: lea    eax,[rax+0x64]
    0x2a7a6ed: imul   ebp,eax
    0x2a7a6f0: movsxd rax,ebp
    0x2a7a6f3: imul   rbp,rax,0x51eb851f
    0x2a7a6fa: mov    rax,rbp
    0x2a7a6fd: shr    rax,0x3f
    0x2a7a701: sar    rbp,0x25
    0x2a7a705: add    ebp,eax
    0x2a7a707: lea    rdi,[rsp+0x588]
    0x2a7a70f: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a714: lea    rdi,[rsp+0xd8]
    0x2a7a71c: mov    esi,ebp
    0x2a7a71e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7a723: add    ebp,r14d
    0x2a7a726: lea    rdi,[rsp+0x28]
    0x2a7a72b: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a730: mov    r14d,ebp
    0x2a7a733: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a7a738: mov    rdi,rax
    0x2a7a73b: mov    esi,r13d
    0x2a7a73e: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a7a743: mov    rdi,rax
    0x2a7a746: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x2a7a74b: test   al,al
    0x2a7a74d: mov    QWORD PTR [rsp+0x1e8],rbx
    0x2a7a755: je     2a7a85b
    0x2a7a75b: lea    rdi,[rsp+0xa8]
    0x2a7a763: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a7a768: test   eax,eax
    0x2a7a76a: je     2a7a85b
    0x2a7a770: mov    rdi,rbx
    0x2a7a773: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2a7a778: mov    rbx,rax
    0x2a7a77b: lea    rdi,[rsp+0xa8]
    0x2a7a783: xor    esi,esi
    0x2a7a785: call   1e659f0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2a7a78a: mov    esi,DWORD PTR [rax]
    0x2a7a78c: mov    rdi,rbx
    0x2a7a78f: call   1f92d10 <GameCore::City::Buildings::GetTourismFromOneWonder(GameCore::BuildingTypes) const@plt>
    0x2a7a794: mov    ebx,eax
    0x2a7a796: test   ebx,ebx
    0x2a7a798: jle    2a7a85b
    0x2a7a79e: lea    rdi,[rsp+0x28]
    0x2a7a7a3: lea    rsi,[rsp+0xd8]
    0x2a7a7ab: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a7b0: lea    rsi,[rip+0x4de2e0]        # 2f58a97 <Serialization::CurrentVersion+0xb3b>
    0x2a7a7b7: lea    rdi,[rsp+0x160]
    0x2a7a7bf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a7c4: lea    rdi,[rsp+0xd8]
    0x2a7a7cc: lea    rsi,[rsp+0x160]
    0x2a7a7d4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a7d9: lea    rdi,[rsp+0x160]
    0x2a7a7e1: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a7e6: lea    rdi,[rsp+0x508]
    0x2a7a7ee: lea    rsi,[rsp+0x28]
    0x2a7a7f3: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a7f8: lea    rdi,[rsp+0xd8]
    0x2a7a800: lea    rsi,[rsp+0x508]
    0x2a7a808: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7a80d: mov    rax,QWORD PTR [rsp+0x18]
    0x2a7a812: lea    eax,[rax+0x64]
    0x2a7a815: imul   ebx,eax
    0x2a7a818: movsxd rax,ebx
    0x2a7a81b: imul   rbx,rax,0x51eb851f
    0x2a7a822: mov    rax,rbx
    0x2a7a825: shr    rax,0x3f
    0x2a7a829: sar    rbx,0x25
    0x2a7a82d: add    ebx,eax
    0x2a7a82f: lea    rdi,[rsp+0x508]
    0x2a7a837: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a83c: lea    rdi,[rsp+0xd8]
    0x2a7a844: mov    esi,ebx
    0x2a7a846: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7a84b: add    ebx,r14d
    0x2a7a84e: lea    rdi,[rsp+0x28]
    0x2a7a853: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a858: mov    r14d,ebx
    0x2a7a85b: lea    rbp,[rsp+0xa8]
    0x2a7a863: mov    rdi,rbp
    0x2a7a866: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2a7a86b: mov    rbx,rax
    0x2a7a86e: mov    rdi,rbp
    0x2a7a871: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2a7a876: mov    QWORD PTR [rsp+0x1e0],rax
    0x2a7a87e: cmp    rbx,rax
    0x2a7a881: je     2a7a9ce
    0x2a7a887: mov    rax,QWORD PTR [rsp+0x18]
    0x2a7a88c: lea    eax,[rax+0x64]
    0x2a7a88f: mov    DWORD PTR [rsp+0xd4],eax
    0x2a7a896: lea    r12,[rsp+0xd8]
    0x2a7a89e: mov    rbp,r12
    0x2a7a8a1: mov    QWORD PTR [rsp+0x1f0],rbx
    0x2a7a8a9: mov    r15d,DWORD PTR [rbx]
    0x2a7a8ac: mov    rbx,QWORD PTR [rsp+0x1e8]
    0x2a7a8b4: mov    rdi,rbx
    0x2a7a8b7: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2a7a8bc: mov    esi,0x1
    0x2a7a8c1: mov    rdi,rax
    0x2a7a8c4: mov    edx,r15d
    0x2a7a8c7: call   1f62630 <GameCore::City::Buildings::GetBuildingTourismFromGreatWorks(bool, GameCore::BuildingTypes) const@plt>
    0x2a7a8cc: mov    r12d,eax
    0x2a7a8cf: mov    rdi,rbx
    0x2a7a8d2: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2a7a8d7: xor    esi,esi
    0x2a7a8d9: mov    rdi,rax
    0x2a7a8dc: mov    edx,r15d
    0x2a7a8df: call   1f62630 <GameCore::City::Buildings::GetBuildingTourismFromGreatWorks(bool, GameCore::BuildingTypes) const@plt>
    0x2a7a8e4: mov    r13d,eax
    0x2a7a8e7: add    r13d,r12d
    0x2a7a8ea: jle    2a7a9b1
    0x2a7a8f0: lea    rdi,[rsp+0x28]
    0x2a7a8f5: mov    r12,rbp
    0x2a7a8f8: mov    rsi,r12
    0x2a7a8fb: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a900: lea    rbx,[rsp+0x160]
    0x2a7a908: mov    rdi,rbx
    0x2a7a90b: lea    rsi,[rip+0x4de1aa]        # 2f58abc <Serialization::CurrentVersion+0xb60>
    0x2a7a912: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7a917: mov    rdi,r12
    0x2a7a91a: mov    rsi,rbx
    0x2a7a91d: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7a922: mov    rdi,rbx
    0x2a7a925: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a92a: lea    rbx,[rsp+0x708]
    0x2a7a932: mov    rdi,rbx
    0x2a7a935: lea    rsi,[rsp+0x28]
    0x2a7a93a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7a93f: mov    rdi,r12
    0x2a7a942: mov    rsi,rbx
    0x2a7a945: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7a94a: mov    rdi,rbx
    0x2a7a94d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a952: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2a7a957: mov    rdi,rax
    0x2a7a95a: mov    esi,r15d
    0x2a7a95d: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2a7a962: mov    rdi,rax
    0x2a7a965: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2a7a96a: mov    rdi,r12
    0x2a7a96d: mov    rsi,rax
    0x2a7a970: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7a975: imul   r13d,DWORD PTR [rsp+0xd4]
    0x2a7a97e: movsxd rax,r13d
    0x2a7a981: imul   rbx,rax,0x51eb851f
    0x2a7a988: mov    rax,rbx
    0x2a7a98b: shr    rax,0x3f
    0x2a7a98f: sar    rbx,0x25
    0x2a7a993: add    ebx,eax
    0x2a7a995: mov    rdi,r12
    0x2a7a998: mov    esi,ebx
    0x2a7a99a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7a99f: add    ebx,r14d
    0x2a7a9a2: lea    rdi,[rsp+0x28]
    0x2a7a9a7: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7a9ac: mov    r14d,ebx
    0x2a7a9af: jmp    2a7a9b4
    0x2a7a9b1: mov    r12,rbp
    0x2a7a9b4: mov    rbx,QWORD PTR [rsp+0x1f0]
    0x2a7a9bc: add    rbx,0x4
    0x2a7a9c0: cmp    QWORD PTR [rsp+0x1e0],rbx
    0x2a7a9c8: jne    2a7a89e
    0x2a7a9ce: lea    rdi,[rsp+0xa8]
    0x2a7a9d6: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a7a9db: jmp    2a7aad4
    0x2a7a9e0: cmp    ebp,0xffffffff
    0x2a7a9e3: je     2a7aad1
    0x2a7a9e9: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2a7a9ee: mov    r15,rax
    0x2a7a9f1: xor    r14d,r14d
    0x2a7a9f4: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a7a9f9: mov    rax,QWORD PTR [rdi]
    0x2a7a9fc: call   QWORD PTR [rax+0x38]
    0x2a7a9ff: lea    rdi,[rsp+0x28]
    0x2a7aa04: mov    rsi,rax
    0x2a7aa07: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a7aa0c: lea    rdi,[rsp+0x28]
    0x2a7aa11: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2a7aa16: test   rax,rax
    0x2a7aa19: je     2a7aad4
    0x2a7aa1f: mov    rdi,rax
    0x2a7aa22: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a7aa27: mov    rdi,rax
    0x2a7aa2a: call   1e287c0 <GameCore::City::Culture::GetTourismPerFeature() const@plt>
    0x2a7aa2f: mov    r14d,eax
    0x2a7aa32: cmp    QWORD PTR [rsp+0xc0],0x0
    0x2a7aa3b: je     2a7aad4
    0x2a7aa41: lea    rsi,[rip+0x4ddf7a]        # 2f589c2 <Serialization::CurrentVersion+0xa66>
    0x2a7aa48: lea    rdi,[rsp+0x28]
    0x2a7aa4d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7aa52: lea    rdi,[rsp+0x1f8]
    0x2a7aa5a: lea    rsi,[rsp+0x28]
    0x2a7aa5f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7aa64: lea    rdi,[rsp+0x28]
    0x2a7aa69: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7aa6e: mov    rdi,r15
    0x2a7aa71: mov    esi,ebp
    0x2a7aa73: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2a7aa78: mov    rdi,rax
    0x2a7aa7b: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2a7aa80: lea    rdi,[rsp+0x1f8]
    0x2a7aa88: mov    rsi,rax
    0x2a7aa8b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7aa90: lea    rsi,[rip+0x4de0d2]        # 2f58b69 <Serialization::CurrentVersion+0xc0d>
    0x2a7aa97: lea    rdi,[rsp+0x28]
    0x2a7aa9c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7aaa1: lea    rdi,[rsp+0xd8]
    0x2a7aaa9: lea    rsi,[rsp+0x28]
    0x2a7aaae: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7aab3: mov    rbx,r14
    0x2a7aab6: lea    rdi,[rsp+0x28]
    0x2a7aabb: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7aac0: lea    rdi,[rsp+0xd8]
    0x2a7aac8: mov    esi,ebx
    0x2a7aaca: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7aacf: jmp    2a7aad4
    0x2a7aad1: xor    r14d,r14d
    0x2a7aad4: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x2a7aad9: mov    rbx,rax
    0x2a7aadc: lea    rbp,[rsp+0x280]
    0x2a7aae4: lea    rsi,[rsp+0xc8]
    0x2a7aaec: mov    rdi,rbp
    0x2a7aaef: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2a7aaf4: mov    rdi,rbx
    0x2a7aaf7: mov    rsi,rbp
    0x2a7aafa: call   1e009b0 <GameCore::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2a7aaff: mov    rbx,rax
    0x2a7ab02: test   rbx,rbx
    0x2a7ab05: mov    r12,QWORD PTR [rsp+0xc0]
    0x2a7ab0d: mov    r13,QWORD PTR [rsp+0x158]
    0x2a7ab15: je     2a7ac14
    0x2a7ab1b: lea    rdi,[rbx+0x8]
    0x2a7ab1f: xor    esi,esi
    0x2a7ab21: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a7ab26: mov    eax,DWORD PTR [rax]
    0x2a7ab28: cmp    eax,DWORD PTR [rsp+0xc]
    0x2a7ab2c: mov    r15,r14
    0x2a7ab2f: jne    2a7ac17
    0x2a7ab35: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x2a7ab3a: mov    r14,QWORD PTR [rsp+0x10]
    0x2a7ab3f: mov    esi,DWORD PTR [rsp+0xc]
    0x2a7ab43: mov    rdi,rax
    0x2a7ab46: call   1fb1af0 <GameCore::Game::NationalParks::GetTourismFromParkAt(int) const@plt>
    0x2a7ab4b: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a7ab50: lea    ecx,[rcx+0x64]
    0x2a7ab53: imul   eax,ecx
    0x2a7ab56: cdqe
    0x2a7ab58: imul   rbp,rax,0x51eb851f
    0x2a7ab5f: mov    rax,rbp
    0x2a7ab62: shr    rax,0x3f
    0x2a7ab66: sar    rbp,0x25
    0x2a7ab6a: add    ebp,eax
    0x2a7ab6c: add    r15d,ebp
    0x2a7ab6f: test   r12,r12
    0x2a7ab72: je     2a7ac1c
    0x2a7ab78: lea    rsi,[rip+0x4dde43]        # 2f589c2 <Serialization::CurrentVersion+0xa66>
    0x2a7ab7f: lea    rdi,[rsp+0x28]
    0x2a7ab84: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7ab89: lea    rdi,[rsp+0x1f8]
    0x2a7ab91: lea    rsi,[rsp+0x28]
    0x2a7ab96: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7ab9b: lea    rdi,[rsp+0x28]
    0x2a7aba0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7aba5: lea    rdi,[rsp+0x28]
    0x2a7abaa: mov    rsi,rbx
    0x2a7abad: call   1f1c2b0 <GameCore::Game::ParkData::GetName() const@plt>
    0x2a7abb2: lea    rdi,[rsp+0x28]
    0x2a7abb7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a7abbc: lea    rdi,[rsp+0x1f8]
    0x2a7abc4: mov    rsi,rax
    0x2a7abc7: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7abcc: lea    rdi,[rsp+0x28]
    0x2a7abd1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a7abd6: lea    rsi,[rip+0x4ddfb4]        # 2f58b91 <Serialization::CurrentVersion+0xc35>
    0x2a7abdd: lea    rdi,[rsp+0x28]
    0x2a7abe2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7abe7: lea    rdi,[rsp+0xd8]
    0x2a7abef: lea    rsi,[rsp+0x28]
    0x2a7abf4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7abf9: lea    rdi,[rsp+0x28]
    0x2a7abfe: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7ac03: lea    rdi,[rsp+0xd8]
    0x2a7ac0b: mov    esi,ebp
    0x2a7ac0d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7ac12: jmp    2a7ac1c
    0x2a7ac14: mov    r15,r14
    0x2a7ac17: mov    r14,QWORD PTR [rsp+0x10]
    0x2a7ac1c: mov    rax,QWORD PTR [r14]
    0x2a7ac1f: mov    rdi,r14
    0x2a7ac22: call   QWORD PTR [rax+0x38]
    0x2a7ac25: lea    rdi,[rsp+0x28]
    0x2a7ac2a: mov    rsi,rax
    0x2a7ac2d: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a7ac32: lea    rdi,[rsp+0x28]
    0x2a7ac37: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2a7ac3c: mov    rbx,rax
    0x2a7ac3f: test   rbx,rbx
    0x2a7ac42: je     2a7ad3e
    0x2a7ac48: mov    r14,r15
    0x2a7ac4b: mov    rdi,rbx
    0x2a7ac4e: call   1f22fe0 <GameCore::City::Instance::GetPower() const@plt>
    0x2a7ac53: mov    rbp,rax
    0x2a7ac56: lea    r15,[rsp+0x278]
    0x2a7ac5e: lea    rsi,[rsp+0xc8]
    0x2a7ac66: mov    rdi,r15
    0x2a7ac69: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2a7ac6e: lea    rdi,[rsp+0x28]
    0x2a7ac73: mov    rsi,rbp
    0x2a7ac76: mov    rdx,r15
    0x2a7ac79: call   1f798a0 <GameCore::City::Power::GetFreePowerAtPlot(GameCore::PlotCoord) const@plt>
    0x2a7ac7e: lea    rdi,[rsp+0x28]
    0x2a7ac83: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a7ac88: mov    ebp,eax
    0x2a7ac8a: test   ebp,ebp
    0x2a7ac8c: mov    r15,r14
    0x2a7ac8f: jle    2a7ad39
    0x2a7ac95: mov    rdi,rbx
    0x2a7ac98: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a7ac9d: mov    r14,QWORD PTR [rsp+0x10]
    0x2a7aca2: mov    rdi,rax
    0x2a7aca5: call   1eff250 <GameCore::City::Culture::GetTourismFromGreenEnergyModifier() const@plt>
    0x2a7acaa: test   eax,eax
    0x2a7acac: jle    2a7ad3e
    0x2a7acb2: imul   ecx,ebp,0x64
    0x2a7acb5: add    eax,ecx
    0x2a7acb7: cdqe
    0x2a7acb9: imul   rax,rax,0x51eb851f
    0x2a7acc0: mov    rcx,rax
    0x2a7acc3: shr    rcx,0x3f
    0x2a7acc7: sar    rax,0x25
    0x2a7accb: add    eax,ecx
    0x2a7accd: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a7acd2: add    ecx,0x64
    0x2a7acd5: imul   ecx,eax
    0x2a7acd8: movsxd rax,ecx
    0x2a7acdb: imul   rbx,rax,0x51eb851f
    0x2a7ace2: mov    rax,rbx
    0x2a7ace5: shr    rax,0x3f
    0x2a7ace9: sar    rbx,0x25
    0x2a7aced: add    ebx,eax
    0x2a7acef: add    r15d,ebx
    0x2a7acf2: test   r12,r12
    0x2a7acf5: je     2a7b272
    0x2a7acfb: lea    rsi,[rip+0x4ddead]        # 2f58baf <Serialization::CurrentVersion+0xc53>
    0x2a7ad02: lea    rdi,[rsp+0x28]
    0x2a7ad07: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7ad0c: lea    rdi,[rsp+0xd8]
    0x2a7ad14: lea    rsi,[rsp+0x28]
    0x2a7ad19: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7ad1e: lea    rdi,[rsp+0x28]
    0x2a7ad23: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7ad28: lea    rdi,[rsp+0xd8]
    0x2a7ad30: mov    esi,ebx
    0x2a7ad32: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7ad37: jmp    2a7ad3e
    0x2a7ad39: mov    r14,QWORD PTR [rsp+0x10]
    0x2a7ad3e: test   r12,r12
    0x2a7ad41: je     2a7b272
    0x2a7ad47: test   r15d,r15d
    0x2a7ad4a: jle    2a7b272
    0x2a7ad50: mov    rax,QWORD PTR [r14]
    0x2a7ad53: mov    rdi,r14
    0x2a7ad56: call   QWORD PTR [rax+0x38]
    0x2a7ad59: lea    rdi,[rsp+0x28]
    0x2a7ad5e: mov    rsi,rax
    0x2a7ad61: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a7ad66: lea    rdi,[rsp+0x28]
    0x2a7ad6b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2a7ad70: mov    rbx,rax
    0x2a7ad73: test   rbx,rbx
    0x2a7ad76: je     2a7b026
    0x2a7ad7c: mov    rdi,rbx
    0x2a7ad7f: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a7ad84: mov    rdi,rax
    0x2a7ad87: call   1e05ad0 <GameCore::City::Culture::GetMinEraEnhancedTourism() const@plt>
    0x2a7ad8c: cmp    eax,0xffffffff
    0x2a7ad8f: je     2a7b026
    0x2a7ad95: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2a7ad9a: mov    rbp,rax
    0x2a7ad9d: mov    rdi,rbx
    0x2a7ada0: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a7ada5: mov    rdi,rax
    0x2a7ada8: call   1e05ad0 <GameCore::City::Culture::GetMinEraEnhancedTourism() const@plt>
    0x2a7adad: mov    rdi,rbp
    0x2a7adb0: mov    esi,eax
    0x2a7adb2: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2a7adb7: mov    r14,rax
    0x2a7adba: test   r14,r14
    0x2a7adbd: je     2a7b026
    0x2a7adc3: lea    rdi,[rsp+0x28]
    0x2a7adc8: lea    rsi,[rsp+0xd8]
    0x2a7add0: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7add5: lea    rsi,[rip+0x4dddf9]        # 2f58bd5 <Serialization::CurrentVersion+0xc79>
    0x2a7addc: lea    rdi,[rsp+0x160]
    0x2a7ade4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7ade9: lea    rdi,[rsp+0xd8]
    0x2a7adf1: lea    rsi,[rsp+0x160]
    0x2a7adf9: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7adfe: lea    rdi,[rsp+0x160]
    0x2a7ae06: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7ae0b: lea    rdi,[rsp+0x488]
    0x2a7ae13: lea    rsi,[rsp+0x28]
    0x2a7ae18: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7ae1d: lea    rdi,[rsp+0xd8]
    0x2a7ae25: lea    rsi,[rsp+0x488]
    0x2a7ae2d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7ae32: lea    rdi,[rsp+0x488]
    0x2a7ae3a: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7ae3f: mov    rdi,rbx
    0x2a7ae42: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2a7ae47: mov    rdi,rax
    0x2a7ae4a: call   1f99900 <GameCore::City::Culture::GetEnhancedTourismModifier() const@plt>
    0x2a7ae4f: lea    rdi,[rsp+0xd8]
    0x2a7ae57: mov    esi,eax
    0x2a7ae59: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7ae5e: mov    rdi,r14
    0x2a7ae61: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x2a7ae66: lea    rdi,[rsp+0xd8]
    0x2a7ae6e: mov    rsi,rax
    0x2a7ae71: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7ae76: lea    rsi,[rip+0x4ddd75]        # 2f58bf2 <Serialization::CurrentVersion+0xc96>
    0x2a7ae7d: lea    rdi,[rsp+0x160]
    0x2a7ae85: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7ae8a: mov    QWORD PTR [rsp+0x10],r15
    0x2a7ae8f: lea    rdi,[rsp+0x160]
    0x2a7ae97: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a7ae9c: lea    rdi,[rsp+0xa8]
    0x2a7aea4: mov    rsi,rax
    0x2a7aea7: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2a7aeac: lea    rdi,[rsp+0x160]
    0x2a7aeb4: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7aeb9: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2a7aebe: mov    rdi,rax
    0x2a7aec1: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2a7aec6: mov    rbx,rax
    0x2a7aec9: mov    rdi,rbx
    0x2a7aecc: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2a7aed1: mov    rbp,rax
    0x2a7aed4: mov    rdi,rbx
    0x2a7aed7: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2a7aedc: mov    r13,rax
    0x2a7aedf: cmp    rbp,r13
    0x2a7aee2: je     2a7afdd
    0x2a7aee8: mov    r12b,0x1
    0x2a7aeeb: lea    r15,[rsp+0x160]
    0x2a7aef3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a7af00: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a7af04: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7af09: mov    ebx,eax
    0x2a7af0b: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a7af10: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7af15: cmp    ebx,eax
    0x2a7af17: je     2a7afd0
    0x2a7af1d: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2a7af22: mov    rbx,rax
    0x2a7af25: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a7af29: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x2a7af2e: mov    rdi,rax
    0x2a7af31: call   1fb8d70 <GameCore::Player::Eras::GetEra() const@plt>
    0x2a7af36: mov    rdi,rbx
    0x2a7af39: mov    esi,eax
    0x2a7af3b: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2a7af40: test   rax,rax
    0x2a7af43: je     2a7afd0
    0x2a7af49: mov    rdi,rax
    0x2a7af4c: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2a7af51: mov    ebx,eax
    0x2a7af53: mov    rdi,r14
    0x2a7af56: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2a7af5b: cmp    ebx,eax
    0x2a7af5d: jl     2a7afd0
    0x2a7af5f: test   r12b,0x1
    0x2a7af63: jne    2a7af7b
    0x2a7af65: lea    rdi,[rsp+0xa8]
    0x2a7af6d: lea    rsi,[rip+0x3b17f0]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2a7af74: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a7af79: jmp    2a7af92
    0x2a7af7b: lea    rdi,[rsp+0xa8]
    0x2a7af83: lea    rsi,[rip+0x381dc8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a7af8a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2a7af8f: xor    r12d,r12d
    0x2a7af92: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a7af96: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2a7af9b: mov    rdi,rax
    0x2a7af9e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x2a7afa3: mov    rdi,r15
    0x2a7afa6: mov    rsi,rax
    0x2a7afa9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7afae: mov    rdi,r15
    0x2a7afb1: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a7afb6: lea    rdi,[rsp+0xa8]
    0x2a7afbe: mov    rsi,rax
    0x2a7afc1: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a7afc6: mov    rdi,r15
    0x2a7afc9: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7afce: xchg   ax,ax
    0x2a7afd0: add    rbp,0x8
    0x2a7afd4: cmp    r13,rbp
    0x2a7afd7: jne    2a7af00
    0x2a7afdd: lea    rdi,[rsp+0xa8]
    0x2a7afe5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a7afea: lea    rdi,[rsp+0xd8]
    0x2a7aff2: mov    rsi,rax
    0x2a7aff5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2a7affa: lea    rdi,[rsp+0xa8]
    0x2a7b002: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a7b007: lea    rdi,[rsp+0x28]
    0x2a7b00c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b011: mov    r12,QWORD PTR [rsp+0xc0]
    0x2a7b019: mov    r13,QWORD PTR [rsp+0x158]
    0x2a7b021: mov    r15,QWORD PTR [rsp+0x10]
    0x2a7b026: add    r13,0x660
    0x2a7b02d: mov    rdi,r13
    0x2a7b030: call   1e36e50 <eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>::begin() const@plt>
    0x2a7b035: mov    rbx,rax
    0x2a7b038: mov    rdi,r13
    0x2a7b03b: call   1fb71f0 <eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>::end() const@plt>
    0x2a7b040: lea    rdx,[rsp+0xc]
    0x2a7b045: mov    rdi,rbx
    0x2a7b048: mov    rsi,rax
    0x2a7b04b: call   2a7b690 <GameCore::Player::TourismLocation const* eastl::find_if<GameCore::Player::TourismLocation const*, GameCore::Player::Culture::GetTourismAt(int, Localization::String*) const::$_10>(GameCore::Player::TourismLocation const*, GameCore::Player::TourismLocation const*, GameCore::Player::Culture::GetTourismAt(int, Localization::String*) const::$_10)>
    0x2a7b050: mov    rbx,rax
    0x2a7b053: mov    rdi,r13
    0x2a7b056: call   1fb71f0 <eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>::end() const@plt>
    0x2a7b05b: cmp    rbx,rax
    0x2a7b05e: je     2a7b12d
    0x2a7b064: cmp    DWORD PTR [rbx+0x4],0x0
    0x2a7b068: jle    2a7b1e2
    0x2a7b06e: lea    rdi,[rsp+0x28]
    0x2a7b073: lea    rsi,[rsp+0xd8]
    0x2a7b07b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b080: lea    rsi,[rip+0x4ddb8d]        # 2f58c14 <Serialization::CurrentVersion+0xcb8>
    0x2a7b087: lea    rdi,[rsp+0x160]
    0x2a7b08f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b094: lea    rdi,[rsp+0xd8]
    0x2a7b09c: lea    rsi,[rsp+0x160]
    0x2a7b0a4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b0a9: lea    rdi,[rsp+0x160]
    0x2a7b0b1: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b0b6: lea    rdi,[rsp+0x408]
    0x2a7b0be: lea    rsi,[rsp+0x28]
    0x2a7b0c3: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b0c8: lea    rdi,[rsp+0xd8]
    0x2a7b0d0: lea    rsi,[rsp+0x408]
    0x2a7b0d8: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b0dd: lea    rdi,[rsp+0x408]
    0x2a7b0e5: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b0ea: mov    esi,DWORD PTR [rbx+0x4]
    0x2a7b0ed: lea    rdi,[rsp+0xd8]
    0x2a7b0f5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b0fa: add    rbx,0x8
    0x2a7b0fe: mov    rdi,rbx
    0x2a7b101: call   1f81fd0 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::size() const@plt>
    0x2a7b106: test   eax,eax
    0x2a7b108: je     2a7b1c9
    0x2a7b10e: xor    esi,esi
    0x2a7b110: mov    rdi,rbx
    0x2a7b113: call   1e50e40 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a7b118: mov    esi,DWORD PTR [rax+0x4]
    0x2a7b11b: lea    rdi,[rsp+0x1f8]
    0x2a7b123: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b128: jmp    2a7b1d8
    0x2a7b12d: lea    rdi,[rsp+0x28]
    0x2a7b132: lea    rsi,[rsp+0xd8]
    0x2a7b13a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b13f: lea    rsi,[rip+0x4ddace]        # 2f58c14 <Serialization::CurrentVersion+0xcb8>
    0x2a7b146: lea    rdi,[rsp+0x160]
    0x2a7b14e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b153: lea    rdi,[rsp+0xd8]
    0x2a7b15b: lea    rsi,[rsp+0x160]
    0x2a7b163: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b168: lea    rdi,[rsp+0x160]
    0x2a7b170: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b175: lea    rdi,[rsp+0x388]
    0x2a7b17d: lea    rsi,[rsp+0x28]
    0x2a7b182: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b187: lea    rdi,[rsp+0xd8]
    0x2a7b18f: lea    rsi,[rsp+0x388]
    0x2a7b197: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b19c: lea    rdi,[rsp+0x388]
    0x2a7b1a4: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b1a9: lea    rdi,[rsp+0xd8]
    0x2a7b1b1: xor    esi,esi
    0x2a7b1b3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b1b8: lea    rdi,[rsp+0x1f8]
    0x2a7b1c0: xor    esi,esi
    0x2a7b1c2: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b1c7: jmp    2a7b1d8
    0x2a7b1c9: lea    rdi,[rsp+0x1f8]
    0x2a7b1d1: xor    esi,esi
    0x2a7b1d3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b1d8: lea    rdi,[rsp+0x28]
    0x2a7b1dd: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b1e2: lea    rsi,[rip+0x4dda49]        # 2f58c32 <Serialization::CurrentVersion+0xcd6>
    0x2a7b1e9: lea    rdi,[rsp+0x28]
    0x2a7b1ee: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b1f3: lea    rdi,[rsp+0x308]
    0x2a7b1fb: lea    rsi,[rsp+0x1f8]
    0x2a7b203: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b208: lea    rdi,[rsp+0x28]
    0x2a7b20d: lea    rsi,[rsp+0x308]
    0x2a7b215: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b21a: lea    rdi,[rsp+0x308]
    0x2a7b222: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b227: lea    rdi,[rsp+0x288]
    0x2a7b22f: lea    rsi,[rsp+0xd8]
    0x2a7b237: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b23c: lea    rdi,[rsp+0x28]
    0x2a7b241: lea    rsi,[rsp+0x288]
    0x2a7b249: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b24e: lea    rdi,[rsp+0x288]
    0x2a7b256: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b25b: lea    rsi,[rsp+0x28]
    0x2a7b260: mov    rdi,r12
    0x2a7b263: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b268: lea    rdi,[rsp+0x28]
    0x2a7b26d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b272: lea    rdi,[rsp+0xd8]
    0x2a7b27a: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b27f: lea    rdi,[rsp+0x1f8]
    0x2a7b287: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b28c: mov    eax,r15d
    0x2a7b28f: add    rsp,0x788
    0x2a7b296: pop    rbx
    0x2a7b297: pop    r12
    0x2a7b299: pop    r13
    0x2a7b29b: pop    r14
    0x2a7b29d: pop    r15
    0x2a7b29f: pop    rbp
    0x2a7b2a0: ret
    0x2a7b2a1: lea    rsi,[rip+0x4dd869]        # 2f58b11 <Serialization::CurrentVersion+0xbb5>
    0x2a7b2a8: lea    rdi,[rsp+0x28]
    0x2a7b2ad: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b2b2: lea    rdi,[rsp+0xd8]
    0x2a7b2ba: lea    rsi,[rsp+0x28]
    0x2a7b2bf: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b2c4: mov    rbx,r14
    0x2a7b2c7: lea    rdi,[rsp+0x28]
    0x2a7b2cc: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b2d1: lea    rdi,[rsp+0xd8]
    0x2a7b2d9: mov    esi,ebx
    0x2a7b2db: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b2e0: jmp    2a7aad4
    0x2a7b2e5: lea    rsi,[rip+0x4dd852]        # 2f58b3e <Serialization::CurrentVersion+0xbe2>
    0x2a7b2ec: lea    rdi,[rsp+0x28]
    0x2a7b2f1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b2f6: lea    rdi,[rsp+0xd8]
    0x2a7b2fe: lea    rsi,[rsp+0x28]
    0x2a7b303: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b308: mov    rbx,r14
    0x2a7b30b: lea    rdi,[rsp+0x28]
    0x2a7b310: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b315: lea    rdi,[rsp+0xd8]
    0x2a7b31d: mov    esi,ebx
    0x2a7b31f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b324: jmp    2a7aad4
    0x2a7b329: mov    rbx,rax
    0x2a7b32c: jmp    2a7b638
    0x2a7b331: jmp    2a7b5e5
    0x2a7b336: mov    rbx,rax
    0x2a7b339: jmp    2a7b638
    0x2a7b33e: jmp    2a7b5e5
    0x2a7b343: mov    rbx,rax
    0x2a7b346: jmp    2a7b638
    0x2a7b34b: jmp    2a7b5e5
    0x2a7b350: mov    rbx,rax
    0x2a7b353: lea    rdi,[rsp+0x160]
    0x2a7b35b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a7b360: jmp    2a7b647
    0x2a7b365: mov    rbx,rax
    0x2a7b368: lea    rdi,[rsp+0x688]
    0x2a7b370: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b375: jmp    2a7b647
    0x2a7b37a: jmp    2a7b610
    0x2a7b37f: jmp    2a7b644
    0x2a7b384: jmp    2a7b653
    0x2a7b389: jmp    2a7b5e5
    0x2a7b38e: mov    rbx,rax
    0x2a7b391: jmp    2a7b638
    0x2a7b396: jmp    2a7b5e5
    0x2a7b39b: mov    rbx,rax
    0x2a7b39e: jmp    2a7b638
    0x2a7b3a3: jmp    2a7b5e5
    0x2a7b3a8: mov    rbx,rax
    0x2a7b3ab: jmp    2a7b638
    0x2a7b3b0: jmp    2a7b5e5
    0x2a7b3b5: mov    rbx,rax
    0x2a7b3b8: lea    rdi,[rsp+0x508]
    0x2a7b3c0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b3c5: jmp    2a7b647
    0x2a7b3ca: jmp    2a7b610
    0x2a7b3cf: jmp    2a7b644
    0x2a7b3d4: jmp    2a7b653
    0x2a7b3d9: jmp    2a7b644
    0x2a7b3de: jmp    2a7b644
    0x2a7b3e3: jmp    2a7b628
    0x2a7b3e8: jmp    2a7b5e5
    0x2a7b3ed: jmp    2a7b644
    0x2a7b3f2: jmp    2a7b653
    0x2a7b3f7: jmp    2a7b644
    0x2a7b3fc: jmp    2a7b653
    0x2a7b401: jmp    2a7b5e5
    0x2a7b406: jmp    2a7b628
    0x2a7b40b: mov    rbx,rax
    0x2a7b40e: jmp    2a7b638
    0x2a7b413: mov    rbx,rax
    0x2a7b416: lea    rdi,[rsp+0x488]
    0x2a7b41e: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b423: jmp    2a7b638
    0x2a7b428: jmp    2a7b531
    0x2a7b42d: mov    rbx,rax
    0x2a7b430: jmp    2a7b638
    0x2a7b435: jmp    2a7b5e5
    0x2a7b43a: jmp    2a7b644
    0x2a7b43f: mov    rbx,rax
    0x2a7b442: lea    rdi,[rsp+0x388]
    0x2a7b44a: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b44f: jmp    2a7b638
    0x2a7b454: jmp    2a7b531
    0x2a7b459: mov    rbx,rax
    0x2a7b45c: jmp    2a7b638
    0x2a7b461: jmp    2a7b5e5
    0x2a7b466: jmp    2a7b5e5
    0x2a7b46b: mov    rbx,rax
    0x2a7b46e: jmp    2a7b638
    0x2a7b473: jmp    2a7b5e5
    0x2a7b478: mov    rbx,rax
    0x2a7b47b: lea    rdi,[rsp+0x408]
    0x2a7b483: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b488: jmp    2a7b638
    0x2a7b48d: jmp    2a7b531
    0x2a7b492: mov    rbx,rax
    0x2a7b495: jmp    2a7b638
    0x2a7b49a: jmp    2a7b5e5
    0x2a7b49f: jmp    2a7b653
    0x2a7b4a4: mov    rbx,rax
    0x2a7b4a7: lea    rdi,[rsp+0x588]
    0x2a7b4af: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b4b4: jmp    2a7b647
    0x2a7b4b9: jmp    2a7b610
    0x2a7b4be: jmp    2a7b644
    0x2a7b4c3: jmp    2a7b653
    0x2a7b4c8: mov    rbx,rax
    0x2a7b4cb: lea    rdi,[rsp+0x608]
    0x2a7b4d3: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b4d8: jmp    2a7b647
    0x2a7b4dd: jmp    2a7b610
    0x2a7b4e2: jmp    2a7b644
    0x2a7b4e7: jmp    2a7b653
    0x2a7b4ec: mov    rbx,rax
    0x2a7b4ef: jmp    2a7b638
    0x2a7b4f4: jmp    2a7b5e5
    0x2a7b4f9: mov    rbx,rax
    0x2a7b4fc: lea    rdi,[rsp+0x28]
    0x2a7b501: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a7b506: jmp    2a7b663
    0x2a7b50b: jmp    2a7b5e5
    0x2a7b510: mov    rbx,rax
    0x2a7b513: jmp    2a7b638
    0x2a7b518: jmp    2a7b5e5
    0x2a7b51d: jmp    2a7b644
    0x2a7b522: jmp    2a7b653
    0x2a7b527: jmp    2a7b644
    0x2a7b52c: jmp    2a7b653
    0x2a7b531: mov    rbx,rax
    0x2a7b534: lea    rdi,[rsp+0x160]
    0x2a7b53c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b541: jmp    2a7b638
    0x2a7b546: jmp    2a7b5e5
    0x2a7b54b: jmp    2a7b5e5
    0x2a7b550: jmp    2a7b5e5
    0x2a7b555: jmp    2a7b5e5
    0x2a7b55a: jmp    2a7b5e5
    0x2a7b55f: jmp    2a7b653
    0x2a7b564: jmp    2a7b5e5
    0x2a7b566: jmp    2a7b5e5
    0x2a7b568: jmp    2a7b5e5
    0x2a7b56a: jmp    2a7b5e5
    0x2a7b56c: jmp    2a7b644
    0x2a7b571: jmp    2a7b644
    0x2a7b576: jmp    2a7b5e5
    0x2a7b578: mov    rbx,rax
    0x2a7b57b: lea    rdi,[rsp+0x288]
    0x2a7b583: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b588: jmp    2a7b638
    0x2a7b58d: mov    rbx,rax
    0x2a7b590: lea    rdi,[rsp+0x308]
    0x2a7b598: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b59d: jmp    2a7b638
    0x2a7b5a2: jmp    2a7b5e5
    0x2a7b5a4: jmp    2a7b5e5
    0x2a7b5a6: mov    rbx,rax
    0x2a7b5a9: jmp    2a7b638
    0x2a7b5ae: mov    rbx,rax
    0x2a7b5b1: jmp    2a7b638
    0x2a7b5b6: mov    rbx,rax
    0x2a7b5b9: jmp    2a7b638
    0x2a7b5bb: jmp    2a7b5e5
    0x2a7b5bd: jmp    2a7b5e5
    0x2a7b5bf: jmp    2a7b653
    0x2a7b5c4: jmp    2a7b5e5
    0x2a7b5c6: mov    rbx,rax
    0x2a7b5c9: jmp    2a7b638
    0x2a7b5cb: jmp    2a7b5e5
    0x2a7b5cd: jmp    2a7b5e5
    0x2a7b5cf: mov    rbx,rax
    0x2a7b5d2: jmp    2a7b670
    0x2a7b5d7: jmp    2a7b5e5
    0x2a7b5d9: jmp    2a7b5e5
    0x2a7b5db: jmp    2a7b5e5
    0x2a7b5dd: jmp    2a7b5e5
    0x2a7b5df: jmp    2a7b653
    0x2a7b5e1: jmp    2a7b5e5
    0x2a7b5e3: jmp    2a7b5e5
    0x2a7b5e5: mov    rbx,rax
    0x2a7b5e8: jmp    2a7b663
    0x2a7b5ea: mov    rbx,rax
    0x2a7b5ed: lea    rdi,[rsp+0x160]
    0x2a7b5f5: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b5fa: jmp    2a7b62b
    0x2a7b5fc: jmp    2a7b628
    0x2a7b5fe: mov    rbx,rax
    0x2a7b601: lea    rdi,[rsp+0x708]
    0x2a7b609: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b60e: jmp    2a7b647
    0x2a7b610: mov    rbx,rax
    0x2a7b613: lea    rdi,[rsp+0x160]
    0x2a7b61b: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b620: jmp    2a7b647
    0x2a7b622: jmp    2a7b644
    0x2a7b624: jmp    2a7b628
    0x2a7b626: jmp    2a7b653
    0x2a7b628: mov    rbx,rax
    0x2a7b62b: lea    rdi,[rsp+0xa8]
    0x2a7b633: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a7b638: lea    rdi,[rsp+0x28]
    0x2a7b63d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b642: jmp    2a7b663
    0x2a7b644: mov    rbx,rax
    0x2a7b647: lea    rdi,[rsp+0x28]
    0x2a7b64c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b651: jmp    2a7b656
    0x2a7b653: mov    rbx,rax
    0x2a7b656: lea    rdi,[rsp+0xa8]
    0x2a7b65e: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a7b663: lea    rdi,[rsp+0xd8]
    0x2a7b66b: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b670: lea    rdi,[rsp+0x1f8]
    0x2a7b678: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b67d: mov    rdi,rbx
    0x2a7b680: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a79f20);
}

// XP2 pending 0x2a7b700
xp2::Type<"Localization::String"> Culture::GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2a7b700: push   rbp
    0x2a7b701: push   r15
    0x2a7b703: push   r14
    0x2a7b705: push   r13
    0x2a7b707: push   r12
    0x2a7b709: push   rbx
    0x2a7b70a: sub    rsp,0x518
    0x2a7b711: mov    r12d,edx
    0x2a7b714: mov    r14,rsi
    0x2a7b717: mov    r13,rdi
    0x2a7b71a: call   1eeb740 <Localization::String::String()@plt>
    0x2a7b71f: lea    rdi,[rsp+0x98]
    0x2a7b727: call   1eeb740 <Localization::String::String()@plt>
    0x2a7b72c: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2a7b731: mov    QWORD PTR [rsp+0x8],rax
    0x2a7b736: mov    rdi,r14
    0x2a7b739: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7b73e: mov    rdi,rax
    0x2a7b741: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7b746: mov    rdi,rax
    0x2a7b749: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x2a7b74e: mov    ebx,eax
    0x2a7b750: mov    edi,r12d
    0x2a7b753: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a7b758: mov    QWORD PTR [rsp+0x10],rax
    0x2a7b75d: mov    rdi,rax
    0x2a7b760: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7b765: mov    rdi,rax
    0x2a7b768: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2a7b76d: mov    r15d,eax
    0x2a7b770: lea    rdi,[rsp+0x18]
    0x2a7b775: mov    rsi,r14
    0x2a7b778: mov    edx,r12d
    0x2a7b77b: call   1e12dd0 <GameCore::Player::Culture::ComputeTourismOn(GameCore::PlayerTypes) const@plt>
    0x2a7b780: lea    rdi,[rsp+0x18]
    0x2a7b785: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a7b78a: mov    ebp,eax
    0x2a7b78c: lea    rsi,[rip+0x4dd4b8]        # 2f58c4b <Serialization::CurrentVersion+0xcef>
    0x2a7b793: lea    rdi,[rsp+0x18]
    0x2a7b798: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b79d: lea    rsi,[rsp+0x18]
    0x2a7b7a2: mov    rdi,r13
    0x2a7b7a5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b7aa: lea    rdi,[rsp+0x18]
    0x2a7b7af: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b7b4: mov    rdi,r13
    0x2a7b7b7: mov    esi,ebp
    0x2a7b7b9: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b7be: lea    rdi,[rsp+0x18]
    0x2a7b7c3: mov    rsi,r14
    0x2a7b7c6: mov    edx,r12d
    0x2a7b7c9: call   1e03350 <GameCore::Player::Culture::GetTourismOn(GameCore::PlayerTypes) const@plt>
    0x2a7b7ce: lea    rdi,[rsp+0x18]
    0x2a7b7d3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a7b7d8: mov    rdi,r13
    0x2a7b7db: mov    esi,eax
    0x2a7b7dd: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b7e2: lea    rdi,[rsp+0x18]
    0x2a7b7e7: xor    esi,esi
    0x2a7b7e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a7b7ee: lea    rbp,[r14+0x528]
    0x2a7b7f5: lea    rsi,[rsp+0x18]
    0x2a7b7fa: mov    rdi,rbp
    0x2a7b7fd: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x2a7b802: test   al,al
    0x2a7b804: je     2a7b891
    0x2a7b80a: mov    rdi,rsp
    0x2a7b80d: mov    rsi,rbp
    0x2a7b810: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a7b815: lea    rdi,[rsp+0x98]
    0x2a7b81d: mov    rsi,r13
    0x2a7b820: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b825: lea    rsi,[rip+0x4dd451]        # 2f58c7d <Serialization::CurrentVersion+0xd21>
    0x2a7b82c: lea    rdi,[rsp+0x18]
    0x2a7b831: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b836: lea    rsi,[rsp+0x18]
    0x2a7b83b: mov    rdi,r13
    0x2a7b83e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b843: lea    rdi,[rsp+0x18]
    0x2a7b848: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b84d: lea    rdi,[rsp+0x498]
    0x2a7b855: lea    rsi,[rsp+0x98]
    0x2a7b85d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b862: lea    rsi,[rsp+0x498]
    0x2a7b86a: mov    rdi,r13
    0x2a7b86d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b872: lea    rdi,[rsp+0x498]
    0x2a7b87a: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b87f: mov    rdi,rsp
    0x2a7b882: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a7b887: mov    rdi,r13
    0x2a7b88a: mov    esi,eax
    0x2a7b88c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b891: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a7b896: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7b89b: mov    rdi,rax
    0x2a7b89e: call   1e3c230 <GameCore::Player::Culture::GetReligiousTourismReduction() const@plt>
    0x2a7b8a3: mov    ebp,eax
    0x2a7b8a5: test   ebp,ebp
    0x2a7b8a7: jle    2a7b92f
    0x2a7b8ad: mov    rdi,r14
    0x2a7b8b0: call   1e026b0 <GameCore::Player::Culture::IsAlwaysFullReligiousTourism() const@plt>
    0x2a7b8b5: test   al,al
    0x2a7b8b7: jne    2a7b92f
    0x2a7b8b9: lea    rdi,[rsp+0x98]
    0x2a7b8c1: mov    rsi,r13
    0x2a7b8c4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b8c9: lea    rsi,[rip+0x4dd3e2]        # 2f58cb2 <Serialization::CurrentVersion+0xd56>
    0x2a7b8d0: lea    rdi,[rsp+0x18]
    0x2a7b8d5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b8da: lea    rsi,[rsp+0x18]
    0x2a7b8df: mov    rdi,r13
    0x2a7b8e2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b8e7: lea    rdi,[rsp+0x18]
    0x2a7b8ec: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b8f1: lea    rdi,[rsp+0x418]
    0x2a7b8f9: lea    rsi,[rsp+0x98]
    0x2a7b901: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b906: lea    rsi,[rsp+0x418]
    0x2a7b90e: mov    rdi,r13
    0x2a7b911: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b916: lea    rdi,[rsp+0x418]
    0x2a7b91e: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b923: neg    ebp
    0x2a7b925: mov    rdi,r13
    0x2a7b928: mov    esi,ebp
    0x2a7b92a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b92f: cmp    ebx,r15d
    0x2a7b932: je     2a7b9ce
    0x2a7b938: cmp    ebx,0xffffffff
    0x2a7b93b: je     2a7b9ce
    0x2a7b941: cmp    r15d,0xffffffff
    0x2a7b945: je     2a7b9ce
    0x2a7b94b: lea    rdi,[rsp+0x98]
    0x2a7b953: mov    rsi,r13
    0x2a7b956: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b95b: lea    rsi,[rip+0x4dd38d]        # 2f58cef <Serialization::CurrentVersion+0xd93>
    0x2a7b962: lea    rdi,[rsp+0x18]
    0x2a7b967: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b96c: lea    rsi,[rsp+0x18]
    0x2a7b971: mov    rdi,r13
    0x2a7b974: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b979: lea    rdi,[rsp+0x18]
    0x2a7b97e: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b983: lea    rdi,[rsp+0x398]
    0x2a7b98b: lea    rsi,[rsp+0x98]
    0x2a7b993: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b998: lea    rsi,[rsp+0x398]
    0x2a7b9a0: mov    rdi,r13
    0x2a7b9a3: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b9a8: lea    rdi,[rsp+0x398]
    0x2a7b9b0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b9b5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7b9ba: mov    rdi,rax
    0x2a7b9bd: call   1ea2d80 <GameCore::Game::GlobalParameters::TOURISM_DIFFERENT_RELIGION_REDUCTION() const@plt>
    0x2a7b9c2: neg    eax
    0x2a7b9c4: mov    rdi,r13
    0x2a7b9c7: mov    esi,eax
    0x2a7b9c9: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b9ce: mov    rdi,r14
    0x2a7b9d1: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7b9d6: mov    rdi,rax
    0x2a7b9d9: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7b9de: mov    rdi,rax
    0x2a7b9e1: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x2a7b9e6: mov    ebp,eax
    0x2a7b9e8: mov    r15,QWORD PTR [rsp+0x10]
    0x2a7b9ed: mov    rdi,r15
    0x2a7b9f0: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7b9f5: mov    rdi,rax
    0x2a7b9f8: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x2a7b9fd: mov    ebx,eax
    0x2a7b9ff: cmp    ebx,0xffffffff
    0x2a7ba02: je     2a7bacf
    0x2a7ba08: cmp    ebp,0xffffffff
    0x2a7ba0b: je     2a7bacf
    0x2a7ba11: cmp    ebp,ebx
    0x2a7ba13: je     2a7bacf
    0x2a7ba19: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a7ba1e: mov    esi,ebp
    0x2a7ba20: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2a7ba25: mov    rdi,rax
    0x2a7ba28: call   1e90050 <GameCore::Definition::Government::GetOtherGovernmentIntolerance() const@plt>
    0x2a7ba2d: mov    r12d,eax
    0x2a7ba30: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a7ba35: mov    esi,ebx
    0x2a7ba37: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2a7ba3c: mov    rdi,rax
    0x2a7ba3f: call   1e90050 <GameCore::Definition::Government::GetOtherGovernmentIntolerance() const@plt>
    0x2a7ba44: mov    ebx,eax
    0x2a7ba46: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7ba4b: mov    rdi,rax
    0x2a7ba4e: call   1f49560 <GameCore::Game::GlobalParameters::TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER() const@plt>
    0x2a7ba53: mov    ebp,eax
    0x2a7ba55: lea    rdi,[rsp+0x98]
    0x2a7ba5d: mov    rsi,r13
    0x2a7ba60: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7ba65: lea    rsi,[rip+0x4dd2c0]        # 2f58d2c <Serialization::CurrentVersion+0xdd0>
    0x2a7ba6c: lea    rdi,[rsp+0x18]
    0x2a7ba71: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7ba76: lea    rsi,[rsp+0x18]
    0x2a7ba7b: mov    rdi,r13
    0x2a7ba7e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7ba83: lea    rdi,[rsp+0x18]
    0x2a7ba88: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7ba8d: lea    rdi,[rsp+0x318]
    0x2a7ba95: lea    rsi,[rsp+0x98]
    0x2a7ba9d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7baa2: lea    rsi,[rsp+0x318]
    0x2a7baaa: mov    rdi,r13
    0x2a7baad: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bab2: add    ebx,r12d
    0x2a7bab5: imul   ebp,ebx
    0x2a7bab8: lea    rdi,[rsp+0x318]
    0x2a7bac0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bac5: mov    rdi,r13
    0x2a7bac8: mov    esi,ebp
    0x2a7baca: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bacf: mov    rdi,r15
    0x2a7bad2: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7bad7: mov    rdi,rax
    0x2a7bada: call   1f13110 <GameCore::Player::Culture::GetOverallTourismReduction() const@plt>
    0x2a7badf: mov    ebp,eax
    0x2a7bae1: test   ebp,ebp
    0x2a7bae3: jle    2a7bb5b
    0x2a7bae5: lea    rdi,[rsp+0x98]
    0x2a7baed: mov    rsi,r13
    0x2a7baf0: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7baf5: lea    rsi,[rip+0x4dd266]        # 2f58d62 <Serialization::CurrentVersion+0xe06>
    0x2a7bafc: lea    rdi,[rsp+0x18]
    0x2a7bb01: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bb06: lea    rsi,[rsp+0x18]
    0x2a7bb0b: mov    rdi,r13
    0x2a7bb0e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bb13: lea    rdi,[rsp+0x18]
    0x2a7bb18: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bb1d: lea    rdi,[rsp+0x298]
    0x2a7bb25: lea    rsi,[rsp+0x98]
    0x2a7bb2d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bb32: lea    rsi,[rsp+0x298]
    0x2a7bb3a: mov    rdi,r13
    0x2a7bb3d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bb42: lea    rdi,[rsp+0x298]
    0x2a7bb4a: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bb4f: neg    ebp
    0x2a7bb51: mov    rdi,r13
    0x2a7bb54: mov    esi,ebp
    0x2a7bb56: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bb5b: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x2a7bb60: mov    rbx,rax
    0x2a7bb63: mov    rdi,r14
    0x2a7bb66: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bb6b: mov    rdi,rax
    0x2a7bb6e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bb73: mov    ebp,eax
    0x2a7bb75: mov    rdi,r15
    0x2a7bb78: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bb7d: mov    rdi,rbx
    0x2a7bb80: mov    esi,ebp
    0x2a7bb82: mov    edx,eax
    0x2a7bb84: call   1f89a50 <GameCore::Trade::Manager::HasAnyRoute(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2a7bb89: test   al,al
    0x2a7bb8b: je     2a7bc20
    0x2a7bb91: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7bb96: mov    rdi,rax
    0x2a7bb99: call   1fa5cc0 <GameCore::Game::GlobalParameters::TOURISM_TRADE_ROUTE_BONUS() const@plt>
    0x2a7bb9e: mov    ebx,eax
    0x2a7bba0: mov    rdi,r14
    0x2a7bba3: call   1f82e10 <GameCore::Player::Culture::GetExtraTradeRouteTourismModifier() const@plt>
    0x2a7bba8: mov    ebp,eax
    0x2a7bbaa: lea    rdi,[rsp+0x98]
    0x2a7bbb2: mov    rsi,r13
    0x2a7bbb5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bbba: lea    rsi,[rip+0x4dd1df]        # 2f58da0 <Serialization::CurrentVersion+0xe44>
    0x2a7bbc1: lea    rdi,[rsp+0x18]
    0x2a7bbc6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bbcb: lea    rsi,[rsp+0x18]
    0x2a7bbd0: mov    rdi,r13
    0x2a7bbd3: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bbd8: lea    rdi,[rsp+0x18]
    0x2a7bbdd: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bbe2: lea    rdi,[rsp+0x218]
    0x2a7bbea: lea    rsi,[rsp+0x98]
    0x2a7bbf2: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bbf7: lea    rsi,[rsp+0x218]
    0x2a7bbff: mov    rdi,r13
    0x2a7bc02: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bc07: add    ebp,ebx
    0x2a7bc09: lea    rdi,[rsp+0x218]
    0x2a7bc11: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bc16: mov    rdi,r13
    0x2a7bc19: mov    esi,ebp
    0x2a7bc1b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bc20: mov    rdi,r14
    0x2a7bc23: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bc28: mov    rdi,rax
    0x2a7bc2b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2a7bc30: mov    rbx,rax
    0x2a7bc33: mov    rdi,r15
    0x2a7bc36: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bc3b: mov    rdi,rbx
    0x2a7bc3e: mov    esi,eax
    0x2a7bc40: call   1f39730 <GameCore::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const@plt>
    0x2a7bc45: test   al,al
    0x2a7bc47: je     2a7bcd0
    0x2a7bc4d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7bc52: mov    rdi,rax
    0x2a7bc55: call   1f50510 <GameCore::Game::GlobalParameters::TOURISM_OPEN_BORDERS_BONUS() const@plt>
    0x2a7bc5a: mov    ebx,eax
    0x2a7bc5c: lea    rdi,[rsp+0x98]
    0x2a7bc64: mov    rsi,r13
    0x2a7bc67: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bc6c: lea    rsi,[rip+0x4dd164]        # 2f58dd7 <Serialization::CurrentVersion+0xe7b>
    0x2a7bc73: lea    rdi,[rsp+0x18]
    0x2a7bc78: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bc7d: lea    rsi,[rsp+0x18]
    0x2a7bc82: mov    rdi,r13
    0x2a7bc85: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bc8a: lea    rdi,[rsp+0x18]
    0x2a7bc8f: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bc94: lea    rdi,[rsp+0x198]
    0x2a7bc9c: lea    rsi,[rsp+0x98]
    0x2a7bca4: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bca9: lea    rsi,[rsp+0x198]
    0x2a7bcb1: mov    rdi,r13
    0x2a7bcb4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bcb9: lea    rdi,[rsp+0x198]
    0x2a7bcc1: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bcc6: mov    rdi,r13
    0x2a7bcc9: mov    esi,ebx
    0x2a7bccb: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bcd0: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x2a7bcd5: mov    rbx,rax
    0x2a7bcd8: mov    rdi,r14
    0x2a7bcdb: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bce0: mov    rdi,rax
    0x2a7bce3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bce8: mov    rdi,rbx
    0x2a7bceb: mov    esi,eax
    0x2a7bced: call   1f60820 <GameCore::Game::Economic::Manager::IsAllowedToUse(GameCore::PlayerTypes) const@plt>
    0x2a7bcf2: test   al,al
    0x2a7bcf4: je     2a7bd8e
    0x2a7bcfa: mov    rdi,r14
    0x2a7bcfd: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bd02: mov    rdi,rax
    0x2a7bd05: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bd0a: mov    rdi,rbx
    0x2a7bd0d: mov    esi,eax
    0x2a7bd0f: call   1f801b0 <GameCore::Game::Economic::Manager::GetTourismFromMonopolies(GameCore::PlayerTypes) const@plt>
    0x2a7bd14: mov    ebp,eax
    0x2a7bd16: test   ebp,ebp
    0x2a7bd18: jle    2a7bd8e
    0x2a7bd1a: lea    rdi,[rsp+0x98]
    0x2a7bd22: mov    rsi,r13
    0x2a7bd25: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bd2a: lea    rsi,[rip+0x4dd0de]        # 2f58e0f <Serialization::CurrentVersion+0xeb3>
    0x2a7bd31: lea    rdi,[rsp+0x18]
    0x2a7bd36: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bd3b: lea    rsi,[rsp+0x18]
    0x2a7bd40: mov    rdi,r13
    0x2a7bd43: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bd48: lea    rdi,[rsp+0x18]
    0x2a7bd4d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bd52: lea    rdi,[rsp+0x118]
    0x2a7bd5a: lea    rsi,[rsp+0x98]
    0x2a7bd62: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bd67: lea    rsi,[rsp+0x118]
    0x2a7bd6f: mov    rdi,r13
    0x2a7bd72: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bd77: lea    rdi,[rsp+0x118]
    0x2a7bd7f: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bd84: mov    rdi,r13
    0x2a7bd87: mov    esi,ebp
    0x2a7bd89: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bd8e: lea    rdi,[rsp+0x98]
    0x2a7bd96: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bd9b: mov    rax,r13
    0x2a7bd9e: add    rsp,0x518
    0x2a7bda5: pop    rbx
    0x2a7bda6: pop    r12
    0x2a7bda8: pop    r13
    0x2a7bdaa: pop    r14
    0x2a7bdac: pop    r15
    0x2a7bdae: pop    rbp
    0x2a7bdaf: ret
    0x2a7bdb0: mov    rbp,rax
    0x2a7bdb3: lea    rdi,[rsp+0x118]
    0x2a7bdbb: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bdc0: jmp    2a7beb7
    0x2a7bdc5: jmp    2a7be84
    0x2a7bdca: jmp    2a7beb4
    0x2a7bdcf: mov    rbp,rax
    0x2a7bdd2: lea    rdi,[rsp+0x418]
    0x2a7bdda: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bddf: jmp    2a7beb7
    0x2a7bde4: jmp    2a7be84
    0x2a7bde9: jmp    2a7beb4
    0x2a7bdee: mov    rbp,rax
    0x2a7bdf1: lea    rdi,[rsp+0x198]
    0x2a7bdf9: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bdfe: jmp    2a7beb7
    0x2a7be03: jmp    2a7be84
    0x2a7be05: jmp    2a7beb4
    0x2a7be0a: mov    rbp,rax
    0x2a7be0d: lea    rdi,[rsp+0x218]
    0x2a7be15: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be1a: jmp    2a7beb7
    0x2a7be1f: jmp    2a7be84
    0x2a7be21: jmp    2a7beb4
    0x2a7be26: mov    rbp,rax
    0x2a7be29: lea    rdi,[rsp+0x318]
    0x2a7be31: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be36: jmp    2a7beb7
    0x2a7be38: jmp    2a7be84
    0x2a7be3a: jmp    2a7beb4
    0x2a7be3c: mov    rbp,rax
    0x2a7be3f: lea    rdi,[rsp+0x398]
    0x2a7be47: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be4c: jmp    2a7beb7
    0x2a7be4e: jmp    2a7be84
    0x2a7be50: jmp    2a7beb4
    0x2a7be52: mov    rbp,rax
    0x2a7be55: lea    rdi,[rsp+0x498]
    0x2a7be5d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be62: jmp    2a7beb7
    0x2a7be64: jmp    2a7be84
    0x2a7be66: jmp    2a7beb4
    0x2a7be68: mov    rbp,rax
    0x2a7be6b: lea    rdi,[rsp+0x298]
    0x2a7be73: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be78: jmp    2a7beb7
    0x2a7be7a: jmp    2a7be84
    0x2a7be7c: jmp    2a7beb4
    0x2a7be7e: jmp    2a7beb4
    0x2a7be80: jmp    2a7beb4
    0x2a7be82: jmp    2a7beb4
    0x2a7be84: mov    rbp,rax
    0x2a7be87: lea    rdi,[rsp+0x18]
    0x2a7be8c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be91: jmp    2a7beb7
    0x2a7be93: jmp    2a7beb4
    0x2a7be95: jmp    2a7beb4
    0x2a7be97: jmp    2a7beb4
    0x2a7be99: jmp    2a7beb4
    0x2a7be9b: jmp    2a7beb4
    0x2a7be9d: mov    rbp,rax
    0x2a7bea0: jmp    2a7bec4
    0x2a7bea2: jmp    2a7beb4
    0x2a7bea4: jmp    2a7beb4
    0x2a7bea6: jmp    2a7beb4
    0x2a7bea8: jmp    2a7beb4
    0x2a7beaa: jmp    2a7beb4
    0x2a7beac: jmp    2a7beb4
    0x2a7beae: jmp    2a7beb4
    0x2a7beb0: jmp    2a7beb4
    0x2a7beb2: jmp    2a7beb4
    0x2a7beb4: mov    rbp,rax
    0x2a7beb7: lea    rdi,[rsp+0x98]
    0x2a7bebf: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bec4: mov    rdi,r13
    0x2a7bec7: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7becc: mov    rdi,rbp
    0x2a7becf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a7b700);
}

// XP2 pending 0x2a7bee0
bool Culture::HasGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::Player::CityID * pCityId, GameCore::BuildingTypes * pBuilding, int * pSlot) const {
    /* XP2 assembly
    0x2a7bee0: push   rbp
    0x2a7bee1: push   r15
    0x2a7bee3: push   r14
    0x2a7bee5: push   r13
    0x2a7bee7: push   r12
    0x2a7bee9: push   rbx
    0x2a7beea: sub    rsp,0x18
    0x2a7beee: mov    QWORD PTR [rsp+0x10],r8
    0x2a7bef3: mov    r15,rcx
    0x2a7bef6: mov    r12,rdx
    0x2a7bef9: mov    r13d,esi
    0x2a7befc: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bf01: mov    rdi,rax
    0x2a7bf04: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a7bf09: mov    rbx,rax
    0x2a7bf0c: mov    rdi,rbx
    0x2a7bf0f: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2a7bf14: mov    QWORD PTR [rsp+0x8],rax
    0x2a7bf19: mov    rdi,rbx
    0x2a7bf1c: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a7bf21: mov    QWORD PTR [rsp],rax
    0x2a7bf25: lea    rdi,[rsp+0x8]
    0x2a7bf2a: mov    rsi,rsp
    0x2a7bf2d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a7bf32: test   al,al
    0x2a7bf34: je     2a7bf82
    0x2a7bf36: lea    rbp,[rsp+0x8]
    0x2a7bf3b: mov    r14,rsp
    0x2a7bf3e: xchg   ax,ax
    0x2a7bf40: mov    rdi,rbp
    0x2a7bf43: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a7bf48: mov    rdi,rax
    0x2a7bf4b: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2a7bf50: mov    rdi,rax
    0x2a7bf53: mov    esi,r13d
    0x2a7bf56: call   1f7d090 <GameCore::City::Buildings::IsInCity(GameCore::GreatWorkListIndex) const@plt>
    0x2a7bf5b: test   al,al
    0x2a7bf5d: jne    2a7bf89
    0x2a7bf5f: mov    rdi,rbp
    0x2a7bf62: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2a7bf67: mov    rdi,rbx
    0x2a7bf6a: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a7bf6f: mov    QWORD PTR [rsp],rax
    0x2a7bf73: mov    rdi,rbp
    0x2a7bf76: mov    rsi,r14
    0x2a7bf79: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a7bf7e: test   al,al
    0x2a7bf80: jne    2a7bf40
    0x2a7bf82: xor    eax,eax
    0x2a7bf84: jmp    2a7c05d
    0x2a7bf89: test   r12,r12
    0x2a7bf8c: je     2a7c05b
    0x2a7bf92: lea    rdi,[rsp+0x8]
    0x2a7bf97: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a7bf9c: mov    rbx,rsp
    0x2a7bf9f: mov    rdi,rbx
    0x2a7bfa2: mov    rsi,rax
    0x2a7bfa5: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2a7bfaa: mov    rdi,r12
    0x2a7bfad: mov    rsi,rbx
    0x2a7bfb0: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2a7bfb5: test   r15,r15
    0x2a7bfb8: je     2a7c05b
    0x2a7bfbe: lea    rdi,[rsp+0x8]
    0x2a7bfc3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a7bfc8: mov    rdi,rax
    0x2a7bfcb: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2a7bfd0: mov    rdi,rax
    0x2a7bfd3: call   1f4b490 <GameCore::City::Buildings::GetGreatWorkBuildings() const@plt>
    0x2a7bfd8: mov    rbx,rax
    0x2a7bfdb: mov    rdi,rbx
    0x2a7bfde: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2a7bfe3: mov    r14,rax
    0x2a7bfe6: mov    rdi,rbx
    0x2a7bfe9: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2a7bfee: mov    r12,rax
    0x2a7bff1: cmp    r14,r12
    0x2a7bff4: jne    2a7c001
    0x2a7bff6: jmp    2a7c05b
    0x2a7bff8: add    r14,0x20
    0x2a7bffc: cmp    r14,r12
    0x2a7bfff: je     2a7c05b
    0x2a7c001: lea    rbp,[r14+0x8]
    0x2a7c005: mov    rdi,rbp
    0x2a7c008: call   1f39430 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a7c00d: test   eax,eax
    0x2a7c00f: je     2a7bff8
    0x2a7c011: xor    ebx,ebx
    0x2a7c013: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a7c020: mov    rdi,rbp
    0x2a7c023: mov    rsi,rbx
    0x2a7c026: call   1ef24d0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2a7c02b: cmp    DWORD PTR [rax+0x4],r13d
    0x2a7c02f: je     2a7c046
    0x2a7c031: add    rbx,0x1
    0x2a7c035: mov    rdi,rbp
    0x2a7c038: call   1f39430 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a7c03d: mov    eax,eax
    0x2a7c03f: cmp    rbx,rax
    0x2a7c042: jb     2a7c020
    0x2a7c044: jmp    2a7bff8
    0x2a7c046: mov    eax,DWORD PTR [r14]
    0x2a7c049: mov    DWORD PTR [r15],eax
    0x2a7c04c: cmp    QWORD PTR [rsp+0x10],0x0
    0x2a7c052: je     2a7c05b
    0x2a7c054: mov    rax,QWORD PTR [rsp+0x10]
    0x2a7c059: mov    DWORD PTR [rax],ebx
    0x2a7c05b: mov    al,0x1
    0x2a7c05d: add    rsp,0x18
    0x2a7c061: pop    rbx
    0x2a7c062: pop    r12
    0x2a7c064: pop    r13
    0x2a7c066: pop    r14
    0x2a7c068: pop    r15
    0x2a7c06a: pop    rbp
    0x2a7c06b: ret
    */
    xp2::unimplemented(0x2a7bee0);
}

} // namespace xp2::GameCore::Player
