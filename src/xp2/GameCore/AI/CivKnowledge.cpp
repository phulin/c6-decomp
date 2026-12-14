#include "xp2/GameCore/AI/CivKnowledge.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fcd160
unsigned int CivKnowledge::NumKnownCamps() const {
    /* XP2 assembly
    0x1fcd160: add    rdi,0x638
    0x1fcd167: jmp    1e01d10 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x1fcd160);
}

// XP2 pending 0x1fe5710
unsigned int CivKnowledge::NumKnownCities() const {
    /* XP2 assembly
    0x1fe5710: jmp    1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x1fe5710);
}

// XP2 pending 0x1fe5730
GameCore::FixedPoint CivKnowledge::GetAverageYield(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x1fe5730: push   rbx
    0x1fe5731: mov    rbx,rdi
    0x1fe5734: lea    rdi,[rsi+0x6f0]
    0x1fe573b: movsxd rsi,edx
    0x1fe573e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe5743: mov    rdi,rbx
    0x1fe5746: mov    rsi,rax
    0x1fe5749: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe574e: mov    rax,rbx
    0x1fe5751: pop    rbx
    0x1fe5752: ret
    */
    xp2::unimplemented(0x1fe5730);
}

// XP2 pending 0x1fe5760
GameCore::FixedPoint CivKnowledge::GetYieldError(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x1fe5760: push   rbx
    0x1fe5761: mov    rbx,rdi
    0x1fe5764: lea    rdi,[rsi+0x708]
    0x1fe576b: movsxd rsi,edx
    0x1fe576e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe5773: mov    rdi,rbx
    0x1fe5776: mov    rsi,rax
    0x1fe5779: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe577e: mov    rax,rbx
    0x1fe5781: pop    rbx
    0x1fe5782: ret
    */
    xp2::unimplemented(0x1fe5760);
}

// XP2 pending 0x1ffd320
void CivKnowledge::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x1ffd320: push   r15
    0x1ffd322: push   r14
    0x1ffd324: push   rbx
    0x1ffd325: sub    rsp,0x10
    0x1ffd329: mov    r14,rsi
    0x1ffd32c: mov    rbx,rdi
    0x1ffd32f: mov    DWORD PTR [rsp+0xc],0x7
    0x1ffd337: lea    rsi,[rsp+0xc]
    0x1ffd33c: mov    rdi,r14
    0x1ffd33f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffd344: lea    rsi,[rbx+0x6e8]
    0x1ffd34b: mov    rdi,r14
    0x1ffd34e: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x1ffd353: mov    rdi,r14
    0x1ffd356: mov    rsi,rbx
    0x1ffd359: call   1f92dc0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd35e: lea    rsi,[rbx+0x638]
    0x1ffd365: mov    rdi,r14
    0x1ffd368: call   1f4a9c0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd36d: lea    rsi,[rbx+0x650]
    0x1ffd374: mov    rdi,r14
    0x1ffd377: call   1f7aaa0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd37c: lea    rsi,[rbx+0x618]
    0x1ffd383: mov    rdi,r14
    0x1ffd386: call   1ebf8d0 <Serialization::OStream& Serialization::operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions>(Serialization::OStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> const&)@plt>
    0x1ffd38b: lea    rsi,[rbx+0x668]
    0x1ffd392: mov    rdi,r14
    0x1ffd395: call   1e461f0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd39a: lea    rsi,[rbx+0x18]
    0x1ffd39e: mov    edx,0x40
    0x1ffd3a3: mov    rdi,r14
    0x1ffd3a6: call   1f21d20 <bool Serialization::WriteArray<GameCore::AI::ArmyKnowledge>(Serialization::OStream&, GameCore::AI::ArmyKnowledge const*, unsigned long)@plt>
    0x1ffd3ab: lea    rsi,[rbx+0x680]
    0x1ffd3b2: mov    rdi,r14
    0x1ffd3b5: call   1ea2c70 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::TradeKnowledge const&)@plt>
    0x1ffd3ba: lea    rdi,[rbx+0x6f0]
    0x1ffd3c1: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1ffd3c6: mov    r15,rax
    0x1ffd3c9: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd3ce: mov    rdi,r14
    0x1ffd3d1: mov    rsi,r15
    0x1ffd3d4: mov    rdx,rax
    0x1ffd3d7: call   1f98670 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffd3dc: add    rbx,0x708
    0x1ffd3e3: mov    rdi,rbx
    0x1ffd3e6: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1ffd3eb: mov    rbx,rax
    0x1ffd3ee: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd3f3: mov    rdi,r14
    0x1ffd3f6: mov    rsi,rbx
    0x1ffd3f9: mov    rdx,rax
    0x1ffd3fc: call   1f98670 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffd401: add    rsp,0x10
    0x1ffd405: pop    rbx
    0x1ffd406: pop    r14
    0x1ffd408: pop    r15
    0x1ffd40a: ret
    */
    xp2::unimplemented(0x1ffd320);
}

// XP2 pending 0x1ffd430
void CivKnowledge::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x1ffd430: push   rbp
    0x1ffd431: push   r15
    0x1ffd433: push   r14
    0x1ffd435: push   r13
    0x1ffd437: push   r12
    0x1ffd439: push   rbx
    0x1ffd43a: sub    rsp,0x38
    0x1ffd43e: mov    r14,rsi
    0x1ffd441: mov    r12,rdi
    0x1ffd444: lea    rsi,[rsp+0xc]
    0x1ffd449: mov    rdi,r14
    0x1ffd44c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffd451: lea    rsi,[rsp+0x34]
    0x1ffd456: mov    rdi,r14
    0x1ffd459: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x1ffd45e: mov    eax,DWORD PTR [rsp+0x34]
    0x1ffd462: mov    DWORD PTR [r12+0x6e8],eax
    0x1ffd46a: mov    rdi,r14
    0x1ffd46d: mov    rsi,r12
    0x1ffd470: call   1efa540 <Serialization::IStream& Serialization::operator>><GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd475: lea    rsi,[r12+0x638]
    0x1ffd47d: mov    rdi,r14
    0x1ffd480: call   1f9d370 <Serialization::IStream& Serialization::operator>><GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd485: lea    r15,[r12+0x650]
    0x1ffd48d: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffd491: mov    DWORD PTR [rsp+0x18],0x3
    0x1ffd499: lea    rcx,[rsp+0x18]
    0x1ffd49e: mov    rdi,r14
    0x1ffd4a1: mov    rsi,r15
    0x1ffd4a4: mov    r8,r15
    0x1ffd4a7: call   1f68710 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd4ac: lea    rbx,[r12+0x618]
    0x1ffd4b4: mov    DWORD PTR [rsp+0x18],0x0
    0x1ffd4bc: lea    rsi,[rsp+0x18]
    0x1ffd4c1: mov    rdi,rbx
    0x1ffd4c4: call   1f7abe0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::Reset(int const&)@plt>
    0x1ffd4c9: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffd4cd: mov    DWORD PTR [rsp+0x18],0x7
    0x1ffd4d5: lea    rcx,[rsp+0x18]
    0x1ffd4da: mov    rdi,r14
    0x1ffd4dd: mov    rsi,rbx
    0x1ffd4e0: mov    r8,rbx
    0x1ffd4e3: call   1e28ce0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>&>(Serialization::IStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>&, int, int&&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>&)@plt>
    0x1ffd4e8: lea    rbx,[r12+0x668]
    0x1ffd4f0: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffd4f4: mov    DWORD PTR [rsp+0x18],0x4
    0x1ffd4fc: lea    rcx,[rsp+0x18]
    0x1ffd501: mov    rdi,r14
    0x1ffd504: mov    rsi,rbx
    0x1ffd507: mov    r8,rbx
    0x1ffd50a: call   1e18b10 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd50f: lea    rsi,[r12+0x18]
    0x1ffd514: mov    edx,0x40
    0x1ffd519: mov    rdi,r14
    0x1ffd51c: call   1f7bdf0 <int Serialization::ReadArray<GameCore::AI::ArmyKnowledge>(Serialization::IStream&, GameCore::AI::ArmyKnowledge*, unsigned long)@plt>
    0x1ffd521: lea    rax,[r12+0x680]
    0x1ffd529: cmp    DWORD PTR [rsp+0xc],0x6
    0x1ffd52e: jb     1ffd53d
    0x1ffd530: mov    rdi,r14
    0x1ffd533: mov    rsi,rax
    0x1ffd536: call   1f5c380 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::TradeKnowledge&)@plt>
    0x1ffd53b: jmp    1ffd54d
    0x1ffd53d: mov    esi,DWORD PTR [r12+0x6e8]
    0x1ffd545: mov    rdi,rax
    0x1ffd548: call   1efb6c0 <GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x1ffd54d: lea    r13,[rsp+0x18]
    0x1ffd552: mov    rdi,r13
    0x1ffd555: call   1e60120 <GameCore::AI::PlayerKnowledge::PlayerKnowledge()@plt>
    0x1ffd55a: mov    esi,0x40
    0x1ffd55f: mov    rdi,r15
    0x1ffd562: mov    rdx,r13
    0x1ffd565: call   1e2e810 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::PlayerKnowledge const&)@plt>
    0x1ffd56a: lea    r15,[rsp+0x18]
    0x1ffd56f: mov    rdi,r15
    0x1ffd572: call   1ec6d60 <GameCore::AI::WarKnowledge::WarKnowledge()@plt>
    0x1ffd577: mov    esi,0x40
    0x1ffd57c: mov    rdi,rbx
    0x1ffd57f: mov    rdx,r15
    0x1ffd582: call   1e8b930 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::WarKnowledge const&)@plt>
    0x1ffd587: lea    r15,[r12+0x6f0]
    0x1ffd58f: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd594: mov    rdi,rax
    0x1ffd597: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffd59c: mov    ebx,eax
    0x1ffd59e: lea    r13,[rsp+0x18]
    0x1ffd5a3: xor    esi,esi
    0x1ffd5a5: mov    rdi,r13
    0x1ffd5a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd5ad: mov    rdi,r15
    0x1ffd5b0: mov    esi,ebx
    0x1ffd5b2: mov    rdx,r13
    0x1ffd5b5: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1ffd5ba: add    r12,0x708
    0x1ffd5c1: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd5c6: mov    rdi,rax
    0x1ffd5c9: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffd5ce: mov    ebx,eax
    0x1ffd5d0: lea    r13,[rsp+0x18]
    0x1ffd5d5: xor    esi,esi
    0x1ffd5d7: mov    rdi,r13
    0x1ffd5da: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd5df: mov    rdi,r12
    0x1ffd5e2: mov    esi,ebx
    0x1ffd5e4: mov    rdx,r13
    0x1ffd5e7: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1ffd5ec: cmp    DWORD PTR [rsp+0xc],0x4
    0x1ffd5f1: ja     1ffd6ad
    0x1ffd5f7: lea    rdi,[rsp+0x18]
    0x1ffd5fc: call   1e9e2d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffd601: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd606: mov    rdi,rax
    0x1ffd609: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffd60e: mov    DWORD PTR [rsp+0x10],0x0
    0x1ffd616: lea    rdi,[rsp+0x18]
    0x1ffd61b: lea    rdx,[rsp+0x10]
    0x1ffd620: mov    esi,eax
    0x1ffd622: call   1e35830 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, float const&)@plt>
    0x1ffd627: lea    rdi,[rsp+0x18]
    0x1ffd62c: call   1ef03e0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd631: mov    rbx,rax
    0x1ffd634: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd639: mov    ecx,DWORD PTR [rsp+0xc]
    0x1ffd63d: mov    DWORD PTR [rsp+0x10],0x2
    0x1ffd645: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffd64d: lea    r8,[rsp+0x10]
    0x1ffd652: lea    r9,[rsp+0x14]
    0x1ffd657: mov    rdi,r14
    0x1ffd65a: mov    rsi,rbx
    0x1ffd65d: mov    rdx,rax
    0x1ffd660: call   1ef40e0 <bool Serialization::ReadIndexHashArrayVersioned<float, float, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, float*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, float&&)@plt>
    0x1ffd665: lea    rdi,[rsp+0x18]
    0x1ffd66a: call   1ef03e0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd66f: mov    rbx,rax
    0x1ffd672: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd677: mov    ecx,DWORD PTR [rsp+0xc]
    0x1ffd67b: mov    DWORD PTR [rsp+0x10],0x2
    0x1ffd683: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffd68b: lea    r8,[rsp+0x10]
    0x1ffd690: lea    r9,[rsp+0x14]
    0x1ffd695: mov    rdi,r14
    0x1ffd698: mov    rsi,rbx
    0x1ffd69b: mov    rdx,rax
    0x1ffd69e: call   1ef40e0 <bool Serialization::ReadIndexHashArrayVersioned<float, float, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, float*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, float&&)@plt>
    0x1ffd6a3: lea    rdi,[rsp+0x18]
    0x1ffd6a8: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffd6ad: mov    rdi,r15
    0x1ffd6b0: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd6b5: mov    r15,rax
    0x1ffd6b8: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd6bd: mov    rbx,rax
    0x1ffd6c0: mov    ebp,DWORD PTR [rsp+0xc]
    0x1ffd6c4: mov    DWORD PTR [rsp+0x18],0x5
    0x1ffd6cc: lea    r13,[rsp+0x10]
    0x1ffd6d1: xor    esi,esi
    0x1ffd6d3: mov    rdi,r13
    0x1ffd6d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd6db: lea    r8,[rsp+0x18]
    0x1ffd6e0: mov    rdi,r14
    0x1ffd6e3: mov    rsi,r15
    0x1ffd6e6: mov    rdx,rbx
    0x1ffd6e9: mov    ecx,ebp
    0x1ffd6eb: mov    r9,r13
    0x1ffd6ee: call   1f68520 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffd6f3: mov    rdi,r12
    0x1ffd6f6: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd6fb: mov    r15,rax
    0x1ffd6fe: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd703: mov    rbp,rax
    0x1ffd706: mov    ebx,DWORD PTR [rsp+0xc]
    0x1ffd70a: mov    DWORD PTR [rsp+0x18],0x5
    0x1ffd712: lea    r12,[rsp+0x10]
    0x1ffd717: xor    esi,esi
    0x1ffd719: mov    rdi,r12
    0x1ffd71c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd721: lea    r8,[rsp+0x18]
    0x1ffd726: mov    rdi,r14
    0x1ffd729: mov    rsi,r15
    0x1ffd72c: mov    rdx,rbp
    0x1ffd72f: mov    ecx,ebx
    0x1ffd731: mov    r9,r12
    0x1ffd734: call   1f68520 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffd739: add    rsp,0x38
    0x1ffd73d: pop    rbx
    0x1ffd73e: pop    r12
    0x1ffd740: pop    r13
    0x1ffd742: pop    r14
    0x1ffd744: pop    r15
    0x1ffd746: pop    rbp
    0x1ffd747: ret
    0x1ffd748: jmp    1ffd74e
    0x1ffd74a: jmp    1ffd74e
    0x1ffd74c: jmp    1ffd74e
    0x1ffd74e: mov    rbx,rax
    0x1ffd751: lea    rdi,[rsp+0x18]
    0x1ffd756: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffd75b: mov    rdi,rbx
    0x1ffd75e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffd430);
}

// XP2 pending 0x1ffdbe0
xp2::Type<"AutoVariableString"> CivKnowledge::toString() const {
    /* XP2 assembly
    0x1ffdbe0: push   rbp
    0x1ffdbe1: push   r15
    0x1ffdbe3: push   r14
    0x1ffdbe5: push   r13
    0x1ffdbe7: push   r12
    0x1ffdbe9: push   rbx
    0x1ffdbea: sub    rsp,0x38
    0x1ffdbee: mov    r14,rsi
    0x1ffdbf1: mov    r15,rdi
    0x1ffdbf4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffdbf9: mov    edx,DWORD PTR [r14+0x6e8]
    0x1ffdc00: lea    rsi,[rip+0xe001e9]        # 2dfddf0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2c0>
    0x1ffdc07: xor    eax,eax
    0x1ffdc09: mov    rdi,r15
    0x1ffdc0c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffdc11: mov    rdi,r15
    0x1ffdc14: mov    rsi,r14
    0x1ffdc17: call   1f6b230 <AutoVariableString& operator<< <GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdc1c: lea    rbp,[r14+0x18]
    0x1ffdc20: lea    r12,[rip+0xe001dd]        # 2dfde04 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2d4>
    0x1ffdc27: xor    ebx,ebx
    0x1ffdc29: nop    DWORD PTR [rax+0x0]
    0x1ffdc30: xor    eax,eax
    0x1ffdc32: mov    rdi,r15
    0x1ffdc35: mov    rsi,r12
    0x1ffdc38: mov    edx,ebx
    0x1ffdc3a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdc3f: mov    rdi,r15
    0x1ffdc42: mov    rsi,rbp
    0x1ffdc45: call   1e50750 <operator<<(AutoVariableString&, GameCore::AI::ArmyKnowledge const&)@plt>
    0x1ffdc4a: add    rbx,0x1
    0x1ffdc4e: add    rbp,0x18
    0x1ffdc52: cmp    rbx,0x40
    0x1ffdc56: jb     1ffdc30
    0x1ffdc58: lea    rax,[r14+0x650]
    0x1ffdc5f: mov    QWORD PTR [rsp+0x28],rax
    0x1ffdc64: mov    QWORD PTR [rsp+0x20],r14
    0x1ffdc69: lea    rbx,[r14+0x668]
    0x1ffdc70: xor    r13d,r13d
    0x1ffdc73: lea    rbp,[rsp+0x18]
    0x1ffdc78: lea    r12,[rsp+0x30]
    0x1ffdc7d: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffdc82: mov    rsi,r13
    0x1ffdc85: call   1f4b4e0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdc8a: mov    rdi,rbp
    0x1ffdc8d: mov    rsi,rax
    0x1ffdc90: call   1e3fbc0 <GameCore::AI::PlayerKnowledge::VictoryProgress() const@plt>
    0x1ffdc95: mov    rdi,rbp
    0x1ffdc98: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdc9d: cvtss2sd xmm0,xmm0
    0x1ffdca1: mov    al,0x1
    0x1ffdca3: mov    rdi,r15
    0x1ffdca6: lea    rsi,[rip+0xe00161]        # 2dfde0e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2de>
    0x1ffdcad: mov    edx,r13d
    0x1ffdcb0: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdcb5: mov    rdi,rbx
    0x1ffdcb8: mov    rsi,r13
    0x1ffdcbb: call   1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdcc0: mov    r14,r12
    0x1ffdcc3: mov    rdi,rax
    0x1ffdcc6: call   1e00b60 <GameCore::AI::WarKnowledge::Opponent() const@plt>
    0x1ffdccb: mov    ebp,eax
    0x1ffdccd: mov    rdi,rbx
    0x1ffdcd0: mov    rsi,r13
    0x1ffdcd3: call   1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdcd8: mov    rdi,r14
    0x1ffdcdb: mov    rsi,rax
    0x1ffdcde: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x1ffdce3: mov    r12,r14
    0x1ffdce6: mov    rdi,r14
    0x1ffdce9: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdcee: movss  DWORD PTR [rsp+0x8],xmm0
    0x1ffdcf4: mov    r14,rbx
    0x1ffdcf7: mov    rdi,rbx
    0x1ffdcfa: mov    rsi,r13
    0x1ffdcfd: call   1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdd02: lea    rdi,[rsp+0x10]
    0x1ffdd07: mov    rsi,rax
    0x1ffdd0a: call   1e7c010 <GameCore::AI::WarKnowledge::Goal() const@plt>
    0x1ffdd0f: movss  xmm0,DWORD PTR [rsp+0x8]
    0x1ffdd15: cvtss2sd xmm0,xmm0
    0x1ffdd19: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1ffdd1f: lea    rdi,[rsp+0x10]
    0x1ffdd24: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdd29: cvtss2sd xmm1,xmm0
    0x1ffdd2d: mov    al,0x2
    0x1ffdd2f: mov    rdi,r15
    0x1ffdd32: lea    rsi,[rip+0xe000f0]        # 2dfde29 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2f9>
    0x1ffdd39: mov    edx,ebp
    0x1ffdd3b: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1ffdd41: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdd46: add    r13,0x1
    0x1ffdd4a: cmp    r13,0x40
    0x1ffdd4e: lea    rbp,[rsp+0x18]
    0x1ffdd53: mov    rbx,r14
    0x1ffdd56: jb     1ffdc7d
    0x1ffdd5c: lea    rsi,[rip+0xe000dd]        # 2dfde40 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x310>
    0x1ffdd63: mov    rdi,r15
    0x1ffdd66: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffdd6b: mov    rbx,QWORD PTR [rsp+0x20]
    0x1ffdd70: lea    rsi,[rbx+0x638]
    0x1ffdd77: mov    rdi,r15
    0x1ffdd7a: call   1f40df0 <AutoVariableString& operator<< <GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdd7f: lea    rsi,[rip+0xe000c3]        # 2dfde49 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x319>
    0x1ffdd86: mov    rdi,r15
    0x1ffdd89: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffdd8e: lea    rsi,[rbx+0x6f0]
    0x1ffdd95: mov    rdi,r15
    0x1ffdd98: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdd9d: add    rbx,0x708
    0x1ffdda4: mov    rdi,r15
    0x1ffdda7: mov    rsi,rbx
    0x1ffddaa: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffddaf: mov    rax,r15
    0x1ffddb2: add    rsp,0x38
    0x1ffddb6: pop    rbx
    0x1ffddb7: pop    r12
    0x1ffddb9: pop    r13
    0x1ffddbb: pop    r14
    0x1ffddbd: pop    r15
    0x1ffddbf: pop    rbp
    0x1ffddc0: ret
    0x1ffddc1: jmp    1ffddcb
    0x1ffddc3: jmp    1ffddcb
    0x1ffddc5: jmp    1ffddcb
    0x1ffddc7: jmp    1ffddcb
    0x1ffddc9: jmp    1ffddcb
    0x1ffddcb: mov    rbx,rax
    0x1ffddce: mov    rdi,r15
    0x1ffddd1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffddd6: mov    rdi,rbx
    0x1ffddd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffdbe0);
}

// XP2 pending 0x2000370
CivKnowledge::CivKnowledge() {
    /* XP2 assembly
    0x2000370: push   rbp
    0x2000371: push   r15
    0x2000373: push   r14
    0x2000375: push   r13
    0x2000377: push   r12
    0x2000379: push   rbx
    0x200037a: sub    rsp,0x18
    0x200037e: mov    rbx,rdi
    0x2000381: call   1f58310 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2000386: lea    r14,[rbx+0x18]
    0x200038a: xor    ebp,ebp
    0x200038c: nop    DWORD PTR [rax+0x0]
    0x2000390: lea    rdi,[r14+rbp*1]
    0x2000394: call   1f8f1f0 <GameCore::AI::ArmyKnowledge::ArmyKnowledge()@plt>
    0x2000399: add    rbp,0x18
    0x200039d: cmp    rbp,0x600
    0x20003a4: jne    2000390
    0x20003a6: lea    r15,[rbx+0x618]
    0x20003ad: mov    rdi,r15
    0x20003b0: call   1fb8420 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::IndexList()@plt>
    0x20003b5: lea    r14,[rbx+0x638]
    0x20003bc: mov    rdi,r14
    0x20003bf: call   1f1ab70 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20003c4: lea    rbp,[rbx+0x650]
    0x20003cb: mov    rdi,rbp
    0x20003ce: mov    QWORD PTR [rsp+0x10],r14
    0x20003d3: call   1eac740 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20003d8: lea    r13,[rbx+0x668]
    0x20003df: mov    rdi,r13
    0x20003e2: mov    QWORD PTR [rsp+0x8],rbp
    0x20003e7: call   1e5c260 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20003ec: lea    r14,[rbx+0x680]
    0x20003f3: mov    rdi,r14
    0x20003f6: call   1fa5800 <GameCore::AI::TradeKnowledge::TradeKnowledge()@plt>
    0x20003fb: mov    DWORD PTR [rbx+0x6e8],0xffffffff
    0x2000405: lea    r12,[rbx+0x6f0]
    0x200040c: mov    rdi,r12
    0x200040f: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2000414: lea    rdi,[rbx+0x708]
    0x200041b: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2000420: add    rsp,0x18
    0x2000424: pop    rbx
    0x2000425: pop    r12
    0x2000427: pop    r13
    0x2000429: pop    r14
    0x200042b: pop    r15
    0x200042d: pop    rbp
    0x200042e: ret
    0x200042f: mov    QWORD PTR [rsp],r15
    0x2000433: mov    r15,rax
    0x2000436: mov    rdi,r12
    0x2000439: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200043e: jmp    2000447
    0x2000440: mov    QWORD PTR [rsp],r15
    0x2000444: mov    r15,rax
    0x2000447: mov    rdi,r14
    0x200044a: call   1f30b00 <GameCore::AI::TradeKnowledge::~TradeKnowledge()@plt>
    0x200044f: jmp    2000458
    0x2000451: mov    QWORD PTR [rsp],r15
    0x2000455: mov    r15,rax
    0x2000458: mov    rdi,r13
    0x200045b: call   1f857b0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000460: jmp    2000469
    0x2000462: mov    QWORD PTR [rsp],r15
    0x2000466: mov    r15,rax
    0x2000469: mov    rdi,QWORD PTR [rsp+0x8]
    0x200046e: call   1e1a6d0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000473: jmp    200047c
    0x2000475: mov    QWORD PTR [rsp],r15
    0x2000479: mov    r15,rax
    0x200047c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2000481: call   1e15db0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000486: mov    rdi,QWORD PTR [rsp]
    0x200048a: call   1eb5ab0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x200048f: mov    ebp,0x600
    0x2000494: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20004a0: lea    rdi,[rbx+rbp*1]
    0x20004a4: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x20004a9: add    rbp,0xffffffffffffffe8
    0x20004ad: jne    20004a0
    0x20004af: jmp    20004df
    0x20004b1: mov    QWORD PTR [rsp],r15
    0x20004b5: mov    r15,rax
    0x20004b8: jmp    2000486
    0x20004ba: mov    r15,rax
    0x20004bd: jmp    200048f
    0x20004bf: mov    r15,rax
    0x20004c2: test   rbp,rbp
    0x20004c5: je     20004df
    0x20004c7: nop    WORD PTR [rax+rax*1+0x0]
    0x20004d0: lea    rdi,[rbx+rbp*1]
    0x20004d4: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x20004d9: add    rbp,0xffffffffffffffe8
    0x20004dd: jne    20004d0
    0x20004df: mov    rdi,rbx
    0x20004e2: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20004e7: mov    rdi,r15
    0x20004ea: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2000370);
}

// XP2 pending 0x20004f0
CivKnowledge::~CivKnowledge() {
    /* XP2 assembly
    0x20004f0: push   r15
    0x20004f2: push   r14
    0x20004f4: push   rbx
    0x20004f5: mov    r15,rdi
    0x20004f8: call   1fa4a00 <GameCore::AI::CivKnowledge::Uninitialize()@plt>
    0x20004fd: lea    rdi,[r15+0x708]
    0x2000504: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000509: lea    rdi,[r15+0x6f0]
    0x2000510: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000515: lea    rdi,[r15+0x680]
    0x200051c: call   1f30b00 <GameCore::AI::TradeKnowledge::~TradeKnowledge()@plt>
    0x2000521: lea    rdi,[r15+0x668]
    0x2000528: call   1f857b0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200052d: lea    rdi,[r15+0x650]
    0x2000534: call   1e1a6d0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000539: lea    rdi,[r15+0x638]
    0x2000540: call   1e15db0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000545: lea    rdi,[r15+0x618]
    0x200054c: call   1eb5ab0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x2000551: mov    r14d,0x600
    0x2000557: nop    WORD PTR [rax+rax*1+0x0]
    0x2000560: lea    rdi,[r15+r14*1]
    0x2000564: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x2000569: add    r14,0xffffffffffffffe8
    0x200056d: jne    2000560
    0x200056f: mov    rdi,r15
    0x2000572: pop    rbx
    0x2000573: pop    r14
    0x2000575: pop    r15
    0x2000577: jmp    1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200057c: mov    r14,rax
    0x200057f: lea    rdi,[r15+0x708]
    0x2000586: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200058b: lea    rdi,[r15+0x6f0]
    0x2000592: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000597: lea    rdi,[r15+0x680]
    0x200059e: call   1f30b00 <GameCore::AI::TradeKnowledge::~TradeKnowledge()@plt>
    0x20005a3: lea    rdi,[r15+0x668]
    0x20005aa: call   1f857b0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005af: lea    rdi,[r15+0x650]
    0x20005b6: call   1e1a6d0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005bb: lea    rdi,[r15+0x638]
    0x20005c2: call   1e15db0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005c7: lea    rdi,[r15+0x618]
    0x20005ce: call   1eb5ab0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x20005d3: mov    ebx,0x600
    0x20005d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20005e0: lea    rdi,[r15+rbx*1]
    0x20005e4: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x20005e9: add    rbx,0xffffffffffffffe8
    0x20005ed: jne    20005e0
    0x20005ef: mov    rdi,r15
    0x20005f2: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005f7: mov    rdi,r14
    0x20005fa: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x20004f0);
}

// XP2 pending 0x2000600
void CivKnowledge::Uninitialize() {
    /* XP2 assembly
    0x2000600: push   r15
    0x2000602: push   r14
    0x2000604: push   rbx
    0x2000605: mov    r14,rdi
    0x2000608: mov    DWORD PTR [r14+0x6e8],0xffffffff
    0x2000613: call   1e81690 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x2000618: lea    rdi,[r14+0x6f0]
    0x200061f: call   1f3be70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x2000624: lea    rdi,[r14+0x708]
    0x200062b: call   1f3be70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x2000630: lea    rdi,[r14+0x638]
    0x2000637: call   1e43900 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x200063c: lea    rdi,[r14+0x650]
    0x2000643: call   1eadb60 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000648: lea    rdi,[r14+0x668]
    0x200064f: call   1f848f0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000654: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2000659: test   rax,rax
    0x200065c: je     20006ad
    0x200065e: mov    rdi,rax
    0x2000661: call   1f4f660 <GameCore::Configuration::Game::Instance::GetParticipantsIDs() const@plt>
    0x2000666: mov    r15,rax
    0x2000669: mov    rdi,r15
    0x200066c: call   1ed57f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2000671: mov    rbx,rax
    0x2000674: mov    rdi,r15
    0x2000677: call   1f6e4f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x200067c: mov    r15,rax
    0x200067f: cmp    rbx,r15
    0x2000682: je     20006ad
    0x2000684: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000690: movsxd rax,DWORD PTR [rbx]
    0x2000693: lea    rax,[rax+rax*2]
    0x2000697: lea    rdi,[r14+rax*8]
    0x200069b: add    rdi,0x18
    0x200069f: call   1e1bab0 <GameCore::AI::ArmyKnowledge::Uninitialize()@plt>
    0x20006a4: add    rbx,0x4
    0x20006a8: cmp    r15,rbx
    0x20006ab: jne    2000690
    0x20006ad: pop    rbx
    0x20006ae: pop    r14
    0x20006b0: pop    r15
    0x20006b2: ret
    */
    xp2::unimplemented(0x2000600);
}

// XP2 pending 0x20006c0
void CivKnowledge::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20006c0: push   rbp
    0x20006c1: push   r15
    0x20006c3: push   r14
    0x20006c5: push   rbx
    0x20006c6: sub    rsp,0x18
    0x20006ca: mov    rbx,rsi
    0x20006cd: mov    r14,rdi
    0x20006d0: mov    rdi,rbx
    0x20006d3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20006d8: mov    DWORD PTR [r14+0x6e8],eax
    0x20006df: mov    rdi,rbx
    0x20006e2: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20006e7: test   al,al
    0x20006e9: je     200082d
    0x20006ef: mov    esi,0x14
    0x20006f4: mov    rdi,r14
    0x20006f7: call   1ed5330 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20006fc: lea    rbx,[r14+0x650]
    0x2000703: mov    esi,0x40
    0x2000708: mov    rdi,rbx
    0x200070b: call   1f79a10 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2000710: lea    rdi,[r14+0x668]
    0x2000717: mov    esi,0x40
    0x200071c: call   1fb4a70 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2000721: movsxd rsi,DWORD PTR [r14+0x6e8]
    0x2000728: mov    rdi,rbx
    0x200072b: call   1fa9130 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000730: mov    esi,DWORD PTR [r14+0x6e8]
    0x2000737: mov    rdi,rax
    0x200073a: call   1fa4d00 <GameCore::AI::PlayerKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x200073f: lea    rdi,[r14+0x680]
    0x2000746: mov    esi,DWORD PTR [r14+0x6e8]
    0x200074d: call   1efb6c0 <GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x2000752: lea    rdi,[r14+0x618]
    0x2000759: mov    DWORD PTR [rsp+0x4],0x0
    0x2000761: lea    rsi,[rsp+0x4]
    0x2000766: call   1f7abe0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::Reset(int const&)@plt>
    0x200076b: lea    rbx,[r14+0x6f0]
    0x2000772: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2000777: mov    rdi,rax
    0x200077a: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x200077f: mov    ebp,eax
    0x2000781: lea    r15,[rsp+0x10]
    0x2000786: xor    esi,esi
    0x2000788: mov    rdi,r15
    0x200078b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000790: mov    rdi,rbx
    0x2000793: mov    esi,ebp
    0x2000795: mov    rdx,r15
    0x2000798: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x200079d: lea    rbx,[r14+0x708]
    0x20007a4: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20007a9: mov    rdi,rax
    0x20007ac: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x20007b1: mov    ebp,eax
    0x20007b3: lea    r15,[rsp+0x8]
    0x20007b8: xor    esi,esi
    0x20007ba: mov    rdi,r15
    0x20007bd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20007c2: mov    rdi,rbx
    0x20007c5: mov    esi,ebp
    0x20007c7: mov    rdx,r15
    0x20007ca: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20007cf: call   1e54210 <GameCore::AI::CivKnowledge::InitLogging()@plt>
    0x20007d4: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20007d9: test   rax,rax
    0x20007dc: je     200082d
    0x20007de: mov    rdi,rax
    0x20007e1: call   1f4f660 <GameCore::Configuration::Game::Instance::GetParticipantsIDs() const@plt>
    0x20007e6: mov    rbp,rax
    0x20007e9: mov    rdi,rbp
    0x20007ec: call   1ed57f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20007f1: mov    rbx,rax
    0x20007f4: mov    rdi,rbp
    0x20007f7: call   1f6e4f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20007fc: mov    r15,rax
    0x20007ff: cmp    rbx,r15
    0x2000802: je     200082d
    0x2000804: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000810: movsxd rax,DWORD PTR [rbx]
    0x2000813: lea    rax,[rax+rax*2]
    0x2000817: lea    rdi,[r14+rax*8]
    0x200081b: add    rdi,0x18
    0x200081f: call   1f0f860 <GameCore::AI::ArmyKnowledge::Initialize()@plt>
    0x2000824: add    rbx,0x4
    0x2000828: cmp    r15,rbx
    0x200082b: jne    2000810
    0x200082d: add    rsp,0x18
    0x2000831: pop    rbx
    0x2000832: pop    r14
    0x2000834: pop    r15
    0x2000836: pop    rbp
    0x2000837: ret
    */
    xp2::unimplemented(0x20006c0);
}

// XP2 pending 0x2000840
void CivKnowledge::InitLogging() {
    /* XP2 assembly
    0x2000840: push   r14
    0x2000842: push   rbx
    0x2000843: push   rax
    0x2000844: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2000849: mov    rbx,QWORD PTR [rax]
    0x200084c: lea    rdx,[rip+0xdfd655]        # 2dfdea8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x378>
    0x2000853: lea    r8,[rip+0xdfd564]        # 2dfddbe <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x28e>
    0x200085a: mov    esi,0x17115e42
    0x200085f: xor    ecx,ecx
    0x2000861: mov    rdi,rax
    0x2000864: call   QWORD PTR [rbx+0x40]
    0x2000867: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200086c: mov    rbx,rax
    0x200086f: mov    rax,QWORD PTR [rbx]
    0x2000872: mov    r14,QWORD PTR [rax+0x28]
    0x2000876: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200087b: mov    rcx,QWORD PTR [rax]
    0x200087e: mov    esi,0x10b39140
    0x2000883: mov    rdi,rax
    0x2000886: call   QWORD PTR [rcx+0x20]
    0x2000889: movzx  edx,al
    0x200088c: mov    esi,0x17115e42
    0x2000891: mov    rdi,rbx
    0x2000894: mov    rax,r14
    0x2000897: add    rsp,0x8
    0x200089b: pop    rbx
    0x200089c: pop    r14
    0x200089e: jmp    rax
    */
    xp2::unimplemented(0x2000840);
}

// XP2 pending 0x20008a0
const GameCore::AI::CityKnowledge * CivKnowledge::GetKnownCity(GameCore::Player::CityID id) const {
    /* XP2 assembly
    0x20008a0: push   r15
    0x20008a2: push   r14
    0x20008a4: push   r12
    0x20008a6: push   rbx
    0x20008a7: push   rax
    0x20008a8: mov    r12,rsi
    0x20008ab: mov    r14,rdi
    0x20008ae: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20008b3: mov    rbx,rax
    0x20008b6: mov    rdi,r14
    0x20008b9: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20008be: mov    r15,rax
    0x20008c1: mov    rdi,rsp
    0x20008c4: mov    rsi,r12
    0x20008c7: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20008cc: cmp    rbx,r15
    0x20008cf: je     20008fb
    0x20008d1: mov    r12,rsp
    0x20008d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20008e0: mov    rdi,r12
    0x20008e3: mov    rsi,rbx
    0x20008e6: call   20023b0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const::$_2::operator()(GameCore::AI::CityKnowledge const&) const>
    0x20008eb: test   al,al
    0x20008ed: jne    20008fb
    0x20008ef: add    rbx,0xe0
    0x20008f6: cmp    r15,rbx
    0x20008f9: jne    20008e0
    0x20008fb: mov    rdi,r14
    0x20008fe: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2000903: xor    ecx,ecx
    0x2000905: cmp    rbx,rax
    0x2000908: cmovne rcx,rbx
    0x200090c: mov    rax,rcx
    0x200090f: add    rsp,0x8
    0x2000913: pop    rbx
    0x2000914: pop    r12
    0x2000916: pop    r14
    0x2000918: pop    r15
    0x200091a: ret
    */
    xp2::unimplemented(0x20008a0);
}

// XP2 pending 0x2000920
void CivKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x2000920: push   rbp
    0x2000921: push   r15
    0x2000923: push   r14
    0x2000925: push   r13
    0x2000927: push   r12
    0x2000929: push   rbx
    0x200092a: sub    rsp,0x68
    0x200092e: mov    r13,rdi
    0x2000931: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000936: mov    rbx,rax
    0x2000939: jmp    200094f
    0x200093b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2000940: mov    rdi,rbx
    0x2000943: call   1e35da0 <GameCore::AI::CityKnowledge::IncrementTurn()@plt>
    0x2000948: add    rbx,0xe0
    0x200094f: mov    rdi,r13
    0x2000952: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000957: cmp    rbx,rax
    0x200095a: jne    2000940
    0x200095c: lea    rbx,[r13+0x18]
    0x2000960: mov    ebp,0x600
    0x2000965: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000970: mov    rdi,rbx
    0x2000973: call   1f05c60 <GameCore::AI::ArmyKnowledge::IncrementTurn()@plt>
    0x2000978: add    rbx,0x18
    0x200097c: add    rbp,0xffffffffffffffe8
    0x2000980: jne    2000970
    0x2000982: lea    rbp,[r13+0x650]
    0x2000989: mov    rdi,rbp
    0x200098c: call   1f29d00 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000991: mov    rbx,rax
    0x2000994: mov    rdi,rbp
    0x2000997: call   1e48d40 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x200099c: mov    rbp,rax
    0x200099f: cmp    rbx,rbp
    0x20009a2: je     20009c1
    0x20009a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20009b0: mov    rdi,rbx
    0x20009b3: call   1f63150 <GameCore::AI::PlayerKnowledge::Update()@plt>
    0x20009b8: add    rbx,0x8
    0x20009bc: cmp    rbp,rbx
    0x20009bf: jne    20009b0
    0x20009c1: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x20009c6: mov    r14,rax
    0x20009c9: lea    rbx,[r13+0x668]
    0x20009d0: mov    rdi,rbx
    0x20009d3: call   1f4d120 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20009d8: mov    rbp,rax
    0x20009db: mov    rdi,rbx
    0x20009de: call   1ec0dc0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20009e3: mov    r15,rax
    0x20009e6: cmp    rbp,r15
    0x20009e9: je     2000a2d
    0x20009eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20009f0: mov    rdi,rbp
    0x20009f3: call   1e00b60 <GameCore::AI::WarKnowledge::Opponent() const@plt>
    0x20009f8: cmp    eax,0xffffffff
    0x20009fb: je     2000a24
    0x20009fd: mov    ebx,DWORD PTR [r13+0x6e8]
    0x2000a04: mov    rdi,rbp
    0x2000a07: call   1e00b60 <GameCore::AI::WarKnowledge::Opponent() const@plt>
    0x2000a0c: mov    rdi,r14
    0x2000a0f: mov    esi,ebx
    0x2000a11: mov    edx,eax
    0x2000a13: call   1e886d0 <GameCore::Game::DiplomaticRelations::IsAtWar(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2000a18: test   al,al
    0x2000a1a: jne    2000a24
    0x2000a1c: mov    rdi,rbp
    0x2000a1f: call   1f84930 <GameCore::AI::WarKnowledge::DecayScore()@plt>
    0x2000a24: add    rbp,0x10
    0x2000a28: cmp    r15,rbp
    0x2000a2b: jne    20009f0
    0x2000a2d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2000a32: mov    rdi,rax
    0x2000a35: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2000a3a: mov    r14,rax
    0x2000a3d: mov    edi,DWORD PTR [r13+0x6e8]
    0x2000a44: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2000a49: mov    r15,rax
    0x2000a4c: lea    r12,[r13+0x638]
    0x2000a53: mov    rdi,r12
    0x2000a56: call   1f66730 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000a5b: mov    rbp,rax
    0x2000a5e: jmp    2000a64
    0x2000a60: add    rbp,0x10
    0x2000a64: mov    rdi,r12
    0x2000a67: call   1e068e0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000a6c: cmp    rbp,rax
    0x2000a6f: je     2000acf
    0x2000a71: mov    rdi,r15
    0x2000a74: mov    rsi,rbp
    0x2000a77: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2000a7c: test   al,al
    0x2000a7e: jne    2000a8f
    0x2000a80: mov    rdi,r15
    0x2000a83: mov    rsi,rbp
    0x2000a86: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2000a8b: test   al,al
    0x2000a8d: je     2000a60
    0x2000a8f: mov    rax,QWORD PTR [r14]
    0x2000a92: mov    rdi,r14
    0x2000a95: mov    rsi,rbp
    0x2000a98: call   QWORD PTR [rax+0x78]
    0x2000a9b: test   rax,rax
    0x2000a9e: je     2000abe
    0x2000aa0: mov    rdi,rax
    0x2000aa3: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2000aa8: mov    ebx,eax
    0x2000aaa: mov    rdi,r14
    0x2000aad: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x2000ab2: mov    rdi,rax
    0x2000ab5: call   1e0c1c0 <GameCore::Map::Improvement::Builder::GetBarbarianCampImprovement() const@plt>
    0x2000aba: cmp    ebx,eax
    0x2000abc: je     2000a60
    0x2000abe: mov    rsi,rbp
    0x2000ac1: lea    rbp,[rbp-0x10]
    0x2000ac5: mov    rdi,r12
    0x2000ac8: call   1efc6d0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::BarbarianKnowledge*)@plt>
    0x2000acd: jmp    2000a60
    0x2000acf: mov    rdi,r13
    0x2000ad2: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000ad7: mov    rbp,rax
    0x2000ada: jmp    2000ae7
    0x2000adc: nop    DWORD PTR [rax+0x0]
    0x2000ae0: add    rbp,0xe0
    0x2000ae7: mov    rdi,r13
    0x2000aea: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000aef: cmp    rbp,rax
    0x2000af2: je     2000b6f
    0x2000af4: mov    rdi,rbp
    0x2000af7: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2000afc: mov    rdi,r15
    0x2000aff: mov    rsi,rax
    0x2000b02: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2000b07: test   al,al
    0x2000b09: jne    2000b22
    0x2000b0b: mov    rdi,rbp
    0x2000b0e: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2000b13: mov    rdi,r15
    0x2000b16: mov    rsi,rax
    0x2000b19: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2000b1e: test   al,al
    0x2000b20: je     2000ae0
    0x2000b22: mov    rax,QWORD PTR [r14]
    0x2000b25: mov    rbx,QWORD PTR [rax+0x78]
    0x2000b29: mov    rdi,rbp
    0x2000b2c: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2000b31: mov    rdi,r14
    0x2000b34: mov    rsi,rax
    0x2000b37: call   rbx
    0x2000b39: mov    rcx,QWORD PTR [rax]
    0x2000b3c: mov    rdi,rax
    0x2000b3f: call   QWORD PTR [rcx+0x38]
    0x2000b42: mov    rdi,rax
    0x2000b45: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x2000b4a: mov    rdi,rbp
    0x2000b4d: mov    esi,eax
    0x2000b4f: call   1f6eb40 <GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes) const@plt>
    0x2000b54: test   al,al
    0x2000b56: jne    2000ae0
    0x2000b58: mov    rsi,rbp
    0x2000b5b: lea    rbp,[rbp-0xe0]
    0x2000b62: mov    rdi,r13
    0x2000b65: call   1ea8780 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::CityKnowledge*)@plt>
    0x2000b6a: jmp    2000ae0
    0x2000b6f: lea    r14,[r13+0x708]
    0x2000b76: mov    rdi,r14
    0x2000b79: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000b7e: lea    rbp,[r13+0x6f0]
    0x2000b85: mov    rdi,rbp
    0x2000b88: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000b8d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2000b92: mov    rdi,rax
    0x2000b95: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2000b9a: mov    ebx,eax
    0x2000b9c: lea    r15,[rsp+0x8]
    0x2000ba1: xor    esi,esi
    0x2000ba3: mov    rdi,r15
    0x2000ba6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000bab: mov    rdi,rbp
    0x2000bae: mov    esi,ebx
    0x2000bb0: mov    rdx,r15
    0x2000bb3: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2000bb8: lea    r15,[rsp+0x8]
    0x2000bbd: xor    esi,esi
    0x2000bbf: mov    rdi,r15
    0x2000bc2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000bc7: mov    rdi,r14
    0x2000bca: mov    esi,ebx
    0x2000bcc: mov    rdx,r15
    0x2000bcf: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2000bd4: mov    rdi,r13
    0x2000bd7: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2000bdc: cmp    eax,0x1
    0x2000bdf: jbe    2000e6b
    0x2000be5: mov    DWORD PTR [rsp],eax
    0x2000be8: mov    DWORD PTR [rsp+0x4],ebx
    0x2000bec: mov    QWORD PTR [rsp+0x40],rbp
    0x2000bf1: mov    QWORD PTR [rsp+0x38],r14
    0x2000bf6: mov    rdi,r13
    0x2000bf9: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000bfe: mov    rbx,rax
    0x2000c01: mov    QWORD PTR [rsp+0x18],r13
    0x2000c06: mov    rdi,r13
    0x2000c09: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000c0e: mov    QWORD PTR [rsp+0x10],rbx
    0x2000c13: cmp    rbx,rax
    0x2000c16: je     2000cc8
    0x2000c1c: mov    eax,DWORD PTR [rsp+0x4]
    0x2000c20: mov    QWORD PTR [rsp+0x28],rax
    0x2000c25: mov    r12,QWORD PTR [rsp+0x28]
    0x2000c2a: nop    WORD PTR [rax+rax*1+0x0]
    0x2000c30: cmp    DWORD PTR [rsp+0x4],0x0
    0x2000c35: lea    rbp,[rsp+0x30]
    0x2000c3a: lea    r14,[rsp+0x8]
    0x2000c3f: je     2000ca4
    0x2000c41: mov    rax,QWORD PTR [rsp+0x10]
    0x2000c46: lea    r15,[rax+0x30]
    0x2000c4a: xor    ebx,ebx
    0x2000c4c: nop    DWORD PTR [rax+0x0]
    0x2000c50: mov    rdi,r15
    0x2000c53: mov    rsi,rbx
    0x2000c56: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000c5b: mov    esi,DWORD PTR [rax]
    0x2000c5d: lea    r13,[rsp+0x60]
    0x2000c62: mov    rdi,r13
    0x2000c65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000c6a: mov    rdi,rbp
    0x2000c6d: mov    esi,DWORD PTR [rsp]
    0x2000c70: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000c75: mov    rdi,r14
    0x2000c78: mov    rsi,r13
    0x2000c7b: mov    rdx,rbp
    0x2000c7e: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2000c83: mov    rdi,QWORD PTR [rsp+0x40]
    0x2000c88: mov    rsi,rbx
    0x2000c8b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000c90: mov    rdi,rax
    0x2000c93: mov    rsi,r14
    0x2000c96: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000c9b: add    rbx,0x1
    0x2000c9f: cmp    r12,rbx
    0x2000ca2: jne    2000c50
    0x2000ca4: mov    rbx,QWORD PTR [rsp+0x10]
    0x2000ca9: add    rbx,0xe0
    0x2000cb0: mov    rdi,QWORD PTR [rsp+0x18]
    0x2000cb5: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000cba: mov    QWORD PTR [rsp+0x10],rbx
    0x2000cbf: cmp    rbx,rax
    0x2000cc2: jne    2000c30
    0x2000cc8: mov    rbx,QWORD PTR [rsp+0x18]
    0x2000ccd: mov    rdi,rbx
    0x2000cd0: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000cd5: mov    rbp,rax
    0x2000cd8: mov    rdi,rbx
    0x2000cdb: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000ce0: mov    QWORD PTR [rsp+0x20],rbp
    0x2000ce5: cmp    rbp,rax
    0x2000ce8: mov    eax,DWORD PTR [rsp+0x4]
    0x2000cec: je     2000df6
    0x2000cf2: add    DWORD PTR [rsp],0xffffffff
    0x2000cf6: mov    ecx,eax
    0x2000cf8: mov    QWORD PTR [rsp+0x28],rcx
    0x2000cfd: lea    r15,[rsp+0x8]
    0x2000d02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000d10: test   eax,eax
    0x2000d12: lea    rbp,[rsp+0x50]
    0x2000d17: lea    rbx,[rsp+0x48]
    0x2000d1c: lea    r13,[rsp+0x30]
    0x2000d21: je     2000dce
    0x2000d27: mov    rax,QWORD PTR [rsp+0x20]
    0x2000d2c: lea    rax,[rax+0x30]
    0x2000d30: mov    QWORD PTR [rsp+0x10],rax
    0x2000d35: xor    r12d,r12d
    0x2000d38: nop    DWORD PTR [rax+rax*1+0x0]
    0x2000d40: mov    rdi,QWORD PTR [rsp+0x10]
    0x2000d45: mov    rsi,r12
    0x2000d48: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000d4d: mov    esi,DWORD PTR [rax]
    0x2000d4f: mov    r14,r13
    0x2000d52: lea    r13,[rsp+0x58]
    0x2000d57: mov    rdi,r13
    0x2000d5a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000d5f: mov    rdi,QWORD PTR [rsp+0x40]
    0x2000d64: mov    rsi,r12
    0x2000d67: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000d6c: mov    rdi,r15
    0x2000d6f: mov    rsi,r13
    0x2000d72: mov    r13,r14
    0x2000d75: mov    rdx,rax
    0x2000d78: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2000d7d: mov    rdi,rbp
    0x2000d80: mov    rsi,r15
    0x2000d83: mov    rdx,r15
    0x2000d86: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2000d8b: mov    rdi,rbx
    0x2000d8e: mov    esi,DWORD PTR [rsp]
    0x2000d91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000d96: mov    rdi,r13
    0x2000d99: mov    rsi,rbp
    0x2000d9c: mov    rdx,rbx
    0x2000d9f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2000da4: mov    rdi,QWORD PTR [rsp+0x38]
    0x2000da9: mov    rsi,r12
    0x2000dac: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000db1: mov    rdi,rax
    0x2000db4: mov    rsi,r13
    0x2000db7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000dbc: mov    rcx,QWORD PTR [rsp+0x28]
    0x2000dc1: add    r12,0x1
    0x2000dc5: cmp    rcx,r12
    0x2000dc8: jne    2000d40
    0x2000dce: mov    rbx,QWORD PTR [rsp+0x20]
    0x2000dd3: add    rbx,0xe0
    0x2000dda: mov    rdi,QWORD PTR [rsp+0x18]
    0x2000ddf: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000de4: mov    QWORD PTR [rsp+0x20],rbx
    0x2000de9: cmp    rbx,rax
    0x2000dec: mov    eax,DWORD PTR [rsp+0x4]
    0x2000df0: jne    2000d10
    0x2000df6: test   eax,eax
    0x2000df8: mov    r13,QWORD PTR [rsp+0x18]
    0x2000dfd: mov    rbp,QWORD PTR [rsp+0x38]
    0x2000e02: je     2000e6b
    0x2000e04: mov    r14d,eax
    0x2000e07: xor    ebx,ebx
    0x2000e09: nop    DWORD PTR [rax+0x0]
    0x2000e10: mov    rdi,rbp
    0x2000e13: mov    rsi,rbx
    0x2000e16: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000e1b: mov    rdi,rax
    0x2000e1e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2000e23: ucomiss xmm0,DWORD PTR [rip+0xdfcd56]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x2000e2a: jb     2000e40
    0x2000e2c: sqrtss xmm0,xmm0
    0x2000e30: jmp    2000e45
    0x2000e32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000e40: call   1e66db0 <sqrtf@plt>
    0x2000e45: movss  DWORD PTR [rsp],xmm0
    0x2000e4a: mov    rdi,rbp
    0x2000e4d: mov    rsi,rbx
    0x2000e50: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000e55: mov    rdi,rax
    0x2000e58: movss  xmm0,DWORD PTR [rsp]
    0x2000e5d: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2000e62: add    rbx,0x1
    0x2000e66: cmp    r14,rbx
    0x2000e69: jne    2000e10
    0x2000e6b: lea    rdi,[r13+0x680]
    0x2000e72: call   1e045e0 <GameCore::AI::TradeKnowledge::IncrementTurn()@plt>
    0x2000e77: mov    rdi,r13
    0x2000e7a: call   1e66500 <GameCore::AI::CivKnowledge::GenerateCalculatedValues()@plt>
    0x2000e7f: add    rsp,0x68
    0x2000e83: pop    rbx
    0x2000e84: pop    r12
    0x2000e86: pop    r13
    0x2000e88: pop    r14
    0x2000e8a: pop    r15
    0x2000e8c: pop    rbp
    0x2000e8d: ret
    */
    xp2::unimplemented(0x2000920);
}

// XP2 pending 0x2000e90
void CivKnowledge::GenerateCalculatedValues() {
    /* XP2 assembly
    0x2000e90: push   rbp
    0x2000e91: push   r15
    0x2000e93: push   r14
    0x2000e95: push   r13
    0x2000e97: push   r12
    0x2000e99: push   rbx
    0x2000e9a: sub    rsp,0x18
    0x2000e9e: mov    r13,rdi
    0x2000ea1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2000ea6: mov    esi,DWORD PTR [r13+0x6e8]
    0x2000ead: mov    rdi,rax
    0x2000eb0: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2000eb5: mov    rdi,rax
    0x2000eb8: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2000ebd: mov    QWORD PTR [rsp+0x10],rax
    0x2000ec2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2000ec7: mov    rdi,rax
    0x2000eca: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2000ecf: test   eax,eax
    0x2000ed1: jle    2000f9a
    0x2000ed7: lea    rax,[r13+0x618]
    0x2000ede: mov    QWORD PTR [rsp+0x8],rax
    0x2000ee3: xor    r12d,r12d
    0x2000ee6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2000ef0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2000ef5: mov    rdi,rax
    0x2000ef8: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2000efd: mov    rbx,rax
    0x2000f00: mov    rdi,rbx
    0x2000f03: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2000f08: mov    rbp,rax
    0x2000f0b: mov    rdi,rbx
    0x2000f0e: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2000f13: mov    rbx,rax
    0x2000f16: mov    r14d,0x0
    0x2000f1c: cmp    rbp,rbx
    0x2000f1f: je     2000f70
    0x2000f21: xor    r14d,r14d
    0x2000f24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000f30: mov    r15d,DWORD PTR [rbp+0x0]
    0x2000f34: cmp    r15d,DWORD PTR [r13+0x6e8]
    0x2000f3b: je     2000f67
    0x2000f3d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2000f42: mov    esi,r15d
    0x2000f45: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2000f4a: test   al,al
    0x2000f4c: je     2000f67
    0x2000f4e: mov    rdi,r13
    0x2000f51: mov    esi,r15d
    0x2000f54: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x2000f59: mov    rdi,rax
    0x2000f5c: mov    esi,r12d
    0x2000f5f: call   1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    0x2000f64: add    r14d,eax
    0x2000f67: add    rbp,0x4
    0x2000f6b: cmp    rbx,rbp
    0x2000f6e: jne    2000f30
    0x2000f70: mov    rdi,QWORD PTR [rsp+0x8]
    0x2000f75: mov    esi,r12d
    0x2000f78: call   1ee9300 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::operator[](int)@plt>
    0x2000f7d: mov    DWORD PTR [rax],r14d
    0x2000f80: add    r12d,0x1
    0x2000f84: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2000f89: mov    rdi,rax
    0x2000f8c: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2000f91: cmp    r12d,eax
    0x2000f94: jl     2000ef0
    0x2000f9a: add    rsp,0x18
    0x2000f9e: pop    rbx
    0x2000f9f: pop    r12
    0x2000fa1: pop    r13
    0x2000fa3: pop    r14
    0x2000fa5: pop    r15
    0x2000fa7: pop    rbp
    0x2000fa8: ret
    */
    xp2::unimplemented(0x2000e90);
}

// XP2 pending 0x2000fb0
void CivKnowledge::DestroyCity(const GameCore::Player::ComponentID & id) {
    /* XP2 assembly
    0x2000fb0: push   r15
    0x2000fb2: push   r14
    0x2000fb4: push   r12
    0x2000fb6: push   rbx
    0x2000fb7: push   rax
    0x2000fb8: mov    r12,rsi
    0x2000fbb: mov    r14,rdi
    0x2000fbe: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000fc3: mov    rbx,rax
    0x2000fc6: mov    rdi,r14
    0x2000fc9: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000fce: mov    r15,rax
    0x2000fd1: mov    QWORD PTR [rsp],r12
    0x2000fd5: cmp    rbx,r15
    0x2000fd8: je     2000ffb
    0x2000fda: mov    r12,rsp
    0x2000fdd: nop    DWORD PTR [rax]
    0x2000fe0: mov    rdi,r12
    0x2000fe3: mov    rsi,rbx
    0x2000fe6: call   20023e0 <GameCore::AI::CivKnowledge::DestroyCity(GameCore::Player::ComponentID const&)::$_3::operator()(GameCore::AI::CityKnowledge const&) const>
    0x2000feb: test   al,al
    0x2000fed: jne    2000ffb
    0x2000fef: add    rbx,0xe0
    0x2000ff6: cmp    r15,rbx
    0x2000ff9: jne    2000fe0
    0x2000ffb: mov    rdi,r14
    0x2000ffe: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001003: cmp    rbx,rax
    0x2001006: je     200101e
    0x2001008: mov    rdi,r14
    0x200100b: mov    rsi,rbx
    0x200100e: add    rsp,0x8
    0x2001012: pop    rbx
    0x2001013: pop    r12
    0x2001015: pop    r14
    0x2001017: pop    r15
    0x2001019: jmp    1ea8780 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::CityKnowledge*)@plt>
    0x200101e: add    rsp,0x8
    0x2001022: pop    rbx
    0x2001023: pop    r12
    0x2001025: pop    r14
    0x2001027: pop    r15
    0x2001029: ret
    */
    xp2::unimplemented(0x2000fb0);
}

// XP2 pending 0x2001030
void CivKnowledge::UpdateCity(const GameCore::Player::ComponentID & id) {
    /* XP2 assembly
    0x2001030: push   r15
    0x2001032: push   r14
    0x2001034: push   r13
    0x2001036: push   r12
    0x2001038: push   rbx
    0x2001039: sub    rsp,0xf0
    0x2001040: mov    r15,rdi
    0x2001043: mov    rdi,rsi
    0x2001046: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x200104b: mov    r14,rax
    0x200104e: test   r14,r14
    0x2001051: je     2001107
    0x2001057: mov    rdi,r14
    0x200105a: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x200105f: lea    r13,[rsp+0x8]
    0x2001064: mov    rdi,r13
    0x2001067: mov    rsi,rax
    0x200106a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x200106f: mov    rdi,r15
    0x2001072: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001077: mov    rbx,rax
    0x200107a: mov    rdi,r15
    0x200107d: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001082: mov    r12,rax
    0x2001085: mov    QWORD PTR [rsp+0x10],r13
    0x200108a: cmp    rbx,r12
    0x200108d: je     20010bb
    0x200108f: lea    r13,[rsp+0x10]
    0x2001094: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20010a0: mov    rdi,r13
    0x20010a3: mov    rsi,rbx
    0x20010a6: call   20023f0 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)::$_4::operator()(GameCore::AI::CityKnowledge const&) const>
    0x20010ab: test   al,al
    0x20010ad: jne    20010bb
    0x20010af: add    rbx,0xe0
    0x20010b6: cmp    r12,rbx
    0x20010b9: jne    20010a0
    0x20010bb: mov    rdi,r15
    0x20010be: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20010c3: cmp    rbx,rax
    0x20010c6: jne    20010fc
    0x20010c8: lea    rbx,[rsp+0x10]
    0x20010cd: lea    rsi,[rsp+0x8]
    0x20010d2: mov    rdi,rbx
    0x20010d5: call   1f401d0 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::Player::CityID const&)@plt>
    0x20010da: mov    rdi,r15
    0x20010dd: mov    rsi,rbx
    0x20010e0: call   1ecd6e0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityKnowledge&&)@plt>
    0x20010e5: mov    rdi,r15
    0x20010e8: mov    esi,eax
    0x20010ea: call   1ea0a20 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x20010ef: mov    rbx,rax
    0x20010f2: lea    rdi,[rsp+0x10]
    0x20010f7: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x20010fc: mov    rdi,rbx
    0x20010ff: mov    rsi,r14
    0x2001102: call   1e27af0 <GameCore::AI::CityKnowledge::Update(GameCore::District::Instance const&)@plt>
    0x2001107: add    rsp,0xf0
    0x200110e: pop    rbx
    0x200110f: pop    r12
    0x2001111: pop    r13
    0x2001113: pop    r14
    0x2001115: pop    r15
    0x2001117: ret
    0x2001118: mov    rbx,rax
    0x200111b: lea    rdi,[rsp+0x10]
    0x2001120: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x2001125: mov    rdi,rbx
    0x2001128: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2001030);
}

// XP2 pending 0x2001130
void CivKnowledge::UpdateWonder(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    /* XP2 assembly
    0x2001130: push   rbp
    0x2001131: push   r15
    0x2001133: push   r14
    0x2001135: push   r13
    0x2001137: push   r12
    0x2001139: push   rbx
    0x200113a: sub    rsp,0xe8
    0x2001141: mov    r15,rdx
    0x2001144: mov    r14d,esi
    0x2001147: mov    r12,rdi
    0x200114a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200114f: mov    rcx,QWORD PTR [rax]
    0x2001152: mov    rdi,rax
    0x2001155: mov    rsi,r15
    0x2001158: call   QWORD PTR [rcx+0x78]
    0x200115b: mov    rcx,QWORD PTR [rax]
    0x200115e: mov    rdi,rax
    0x2001161: call   QWORD PTR [rcx+0x38]
    0x2001164: mov    r13,rsp
    0x2001167: mov    rdi,r13
    0x200116a: mov    rsi,rax
    0x200116d: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2001172: mov    rdi,r12
    0x2001175: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x200117a: mov    rbx,rax
    0x200117d: mov    rdi,r12
    0x2001180: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001185: mov    rbp,rax
    0x2001188: mov    QWORD PTR [rsp+0x8],r13
    0x200118d: cmp    rbx,rbp
    0x2001190: je     20011bb
    0x2001192: lea    r13,[rsp+0x8]
    0x2001197: nop    WORD PTR [rax+rax*1+0x0]
    0x20011a0: mov    rdi,r13
    0x20011a3: mov    rsi,rbx
    0x20011a6: call   2002400 <GameCore::AI::CivKnowledge::UpdateWonder(GameCore::BuildingTypes, GameCore::PlotCoord const&)::$_5::operator()(GameCore::AI::CityKnowledge const&) const>
    0x20011ab: test   al,al
    0x20011ad: jne    20011bb
    0x20011af: add    rbx,0xe0
    0x20011b6: cmp    rbp,rbx
    0x20011b9: jne    20011a0
    0x20011bb: mov    rdi,r12
    0x20011be: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20011c3: cmp    rbx,rax
    0x20011c6: jne    20011fa
    0x20011c8: lea    rbx,[rsp+0x8]
    0x20011cd: mov    rsi,rsp
    0x20011d0: mov    rdi,rbx
    0x20011d3: call   1f401d0 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::Player::CityID const&)@plt>
    0x20011d8: mov    rdi,r12
    0x20011db: mov    rsi,rbx
    0x20011de: call   1ecd6e0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityKnowledge&&)@plt>
    0x20011e3: mov    rdi,r12
    0x20011e6: mov    esi,eax
    0x20011e8: call   1ea0a20 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x20011ed: mov    rbx,rax
    0x20011f0: lea    rdi,[rsp+0x8]
    0x20011f5: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x20011fa: mov    rdi,rbx
    0x20011fd: mov    esi,r14d
    0x2001200: mov    rdx,r15
    0x2001203: call   1f28d80 <GameCore::AI::CityKnowledge::Update(GameCore::BuildingTypes, GameCore::PlotCoord const&)@plt>
    0x2001208: add    rsp,0xe8
    0x200120f: pop    rbx
    0x2001210: pop    r12
    0x2001212: pop    r13
    0x2001214: pop    r14
    0x2001216: pop    r15
    0x2001218: pop    rbp
    0x2001219: ret
    0x200121a: mov    rbx,rax
    0x200121d: lea    rdi,[rsp+0x8]
    0x2001222: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x2001227: mov    rdi,rbx
    0x200122a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2001130);
}

// XP2 pending 0x2001230
void CivKnowledge::UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit, const GameCore::PlotCoord & location, unsigned int damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId) {
    /* XP2 assembly
    0x2001230: push   rbp
    0x2001231: push   r15
    0x2001233: push   r14
    0x2001235: push   r13
    0x2001237: push   r12
    0x2001239: push   rbx
    0x200123a: push   rax
    0x200123b: mov    DWORD PTR [rsp+0x4],r9d
    0x2001240: mov    r15d,r8d
    0x2001243: mov    rbx,rcx
    0x2001246: mov    r13d,edx
    0x2001249: mov    r14d,esi
    0x200124c: mov    rbp,rdi
    0x200124f: mov    r12d,DWORD PTR [rsp+0x40]
    0x2001254: mov    rdi,rbx
    0x2001257: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x200125c: test   al,al
    0x200125e: je     2001296
    0x2001260: movsxd rax,r14d
    0x2001263: lea    rax,[rax+rax*2]
    0x2001267: lea    rdi,[rax*8+0x18]
    0x200126f: add    rdi,rbp
    0x2001272: mov    esi,r13d
    0x2001275: mov    rdx,rbx
    0x2001278: mov    ecx,r15d
    0x200127b: mov    r8d,DWORD PTR [rsp+0x4]
    0x2001280: mov    r9d,r12d
    0x2001283: add    rsp,0x8
    0x2001287: pop    rbx
    0x2001288: pop    r12
    0x200128a: pop    r13
    0x200128c: pop    r14
    0x200128e: pop    r15
    0x2001290: pop    rbp
    0x2001291: jmp    1f53560 <GameCore::AI::ArmyKnowledge::AddUnit(GameCore::UnitTypes, GameCore::PlotCoord const&, unsigned int, GameCore::MilitaryFormationTypes, unsigned int)@plt>
    0x2001296: add    rsp,0x8
    0x200129a: pop    rbx
    0x200129b: pop    r12
    0x200129d: pop    r13
    0x200129f: pop    r14
    0x20012a1: pop    r15
    0x20012a3: pop    rbp
    0x20012a4: ret
    */
    xp2::unimplemented(0x2001230);
}

// XP2 pending 0x20012b0
void CivKnowledge::UpdateBarbarianCamp(const GameCore::Map::Plot::Instance & plot) {
    /* XP2 assembly
    0x20012b0: push   r15
    0x20012b2: push   r14
    0x20012b4: push   r13
    0x20012b6: push   r12
    0x20012b8: push   rbx
    0x20012b9: sub    rsp,0x10
    0x20012bd: mov    r14,rsi
    0x20012c0: mov    r15,rdi
    0x20012c3: add    r15,0x638
    0x20012ca: mov    rdi,r15
    0x20012cd: call   1f66730 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20012d2: mov    rbx,rax
    0x20012d5: mov    rdi,r15
    0x20012d8: call   1e068e0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20012dd: mov    r12,rax
    0x20012e0: mov    QWORD PTR [rsp],r14
    0x20012e4: cmp    rbx,r12
    0x20012e7: je     2001308
    0x20012e9: mov    r13,rsp
    0x20012ec: nop    DWORD PTR [rax+0x0]
    0x20012f0: mov    rdi,r13
    0x20012f3: mov    rsi,rbx
    0x20012f6: call   2002410 <GameCore::AI::CivKnowledge::UpdateBarbarianCamp(GameCore::Map::Plot::Instance const&)::$_6::operator()(GameCore::AI::BarbarianKnowledge const&) const>
    0x20012fb: test   al,al
    0x20012fd: jne    2001308
    0x20012ff: add    rbx,0x10
    0x2001303: cmp    r12,rbx
    0x2001306: jne    20012f0
    0x2001308: mov    rdi,r15
    0x200130b: call   1e068e0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001310: cmp    rbx,rax
    0x2001313: jne    2001343
    0x2001315: mov    rbx,rsp
    0x2001318: mov    rdi,rbx
    0x200131b: mov    rsi,r14
    0x200131e: call   1e49c50 <GameCore::AI::BarbarianKnowledge::BarbarianKnowledge(GameCore::Map::Plot::Instance const&)@plt>
    0x2001323: mov    rdi,r15
    0x2001326: mov    rsi,rbx
    0x2001329: call   1f89ea0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BarbarianKnowledge&&)@plt>
    0x200132e: mov    rdi,r15
    0x2001331: mov    esi,eax
    0x2001333: call   1e30090 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x2001338: mov    rbx,rax
    0x200133b: mov    rdi,rsp
    0x200133e: call   1e51a80 <GameCore::AI::BarbarianKnowledge::~BarbarianKnowledge()@plt>
    0x2001343: mov    rdi,rbx
    0x2001346: mov    rsi,r14
    0x2001349: call   1e52c90 <GameCore::AI::BarbarianKnowledge::UpdateCamp(GameCore::Map::Plot::Instance const&)@plt>
    0x200134e: add    rsp,0x10
    0x2001352: pop    rbx
    0x2001353: pop    r12
    0x2001355: pop    r13
    0x2001357: pop    r14
    0x2001359: pop    r15
    0x200135b: ret
    0x200135c: mov    rbx,rax
    0x200135f: mov    rdi,rsp
    0x2001362: call   1e51a80 <GameCore::AI::BarbarianKnowledge::~BarbarianKnowledge()@plt>
    0x2001367: mov    rdi,rbx
    0x200136a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20012b0);
}

// XP2 pending 0x2001370
void CivKnowledge::IntroducePlayer(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2001370: push   rbx
    0x2001371: cmp    esi,0xffffffff
    0x2001374: je     2001396
    0x2001376: movsxd rax,esi
    0x2001379: lea    rax,[rax+rax*2]
    0x200137d: lea    rbx,[rdi+rax*8]
    0x2001381: add    rbx,0x18
    0x2001385: mov    rdi,rbx
    0x2001388: call   1f0f860 <GameCore::AI::ArmyKnowledge::Initialize()@plt>
    0x200138d: mov    rdi,rbx
    0x2001390: pop    rbx
    0x2001391: jmp    1f778a0 <GameCore::AI::ArmyKnowledge::Reset()@plt>
    0x2001396: pop    rbx
    0x2001397: ret
    */
    xp2::unimplemented(0x2001370);
}

// XP2 pending 0x20013a0
void CivKnowledge::RemovePlayer(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x20013a0: push   r15
    0x20013a2: push   r14
    0x20013a4: push   rbx
    0x20013a5: mov    rbx,rdi
    0x20013a8: movsxd r14,esi
    0x20013ab: lea    rax,[r14+r14*2]
    0x20013af: lea    rdi,[rbx+rax*8]
    0x20013b3: add    rdi,0x18
    0x20013b7: call   1f778a0 <GameCore::AI::ArmyKnowledge::Reset()@plt>
    0x20013bc: mov    rdi,rbx
    0x20013bf: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20013c4: mov    r15,rax
    0x20013c7: mov    rdi,rbx
    0x20013ca: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20013cf: mov    rdi,r15
    0x20013d2: mov    rsi,rax
    0x20013d5: mov    edx,r14d
    0x20013d8: call   2001400 <GameCore::AI::CityKnowledge* std::__1::remove_if<GameCore::AI::CityKnowledge*, GameCore::AI::CivKnowledge::RemovePlayer(GameCore::PlayerTypes)::$_7>(GameCore::AI::CityKnowledge*, GameCore::AI::CityKnowledge*, GameCore::AI::CivKnowledge::RemovePlayer(GameCore::PlayerTypes)::$_7)>
    0x20013dd: mov    r14,rax
    0x20013e0: mov    rdi,rbx
    0x20013e3: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20013e8: mov    rdi,rbx
    0x20013eb: mov    rsi,r14
    0x20013ee: mov    rdx,rax
    0x20013f1: pop    rbx
    0x20013f2: pop    r14
    0x20013f4: pop    r15
    0x20013f6: jmp    1f40840 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::CityKnowledge*, GameCore::AI::CityKnowledge*)@plt>
    */
    xp2::unimplemented(0x20013a0);
}

// XP2 pending 0x2001490
bool CivKnowledge::IsAnyoneBuilding(GameCore::BuildingTypes building, bool onlyConsiderOthers) const {
    /* XP2 assembly
    0x2001490: push   rbp
    0x2001491: push   r15
    0x2001493: push   r14
    0x2001495: push   r12
    0x2001497: push   rbx
    0x2001498: mov    r14d,edx
    0x200149b: mov    ebx,esi
    0x200149d: mov    r12,rdi
    0x20014a0: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20014a5: mov    rbp,rax
    0x20014a8: mov    rdi,r12
    0x20014ab: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20014b0: cmp    rbp,rax
    0x20014b3: je     2001512
    0x20014b5: movsxd r15,ebx
    0x20014b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20014c0: lea    rdi,[rbp+0x90]
    0x20014c7: mov    rsi,r15
    0x20014ca: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20014cf: cmp    BYTE PTR [rax],0x0
    0x20014d2: jne    20014e5
    0x20014d4: lea    rdi,[rbp+0x78]
    0x20014d8: mov    rsi,r15
    0x20014db: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20014e0: cmp    BYTE PTR [rax],0x0
    0x20014e3: je     20014fe
    0x20014e5: mov    bl,0x1
    0x20014e7: test   r14b,r14b
    0x20014ea: je     2001514
    0x20014ec: mov    rdi,rbp
    0x20014ef: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20014f4: cmp    eax,DWORD PTR [r12+0x6e8]
    0x20014fc: jne    2001514
    0x20014fe: add    rbp,0xe0
    0x2001505: mov    rdi,r12
    0x2001508: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x200150d: cmp    rbp,rax
    0x2001510: jne    20014c0
    0x2001512: xor    ebx,ebx
    0x2001514: mov    eax,ebx
    0x2001516: pop    rbx
    0x2001517: pop    r12
    0x2001519: pop    r14
    0x200151b: pop    r15
    0x200151d: pop    rbp
    0x200151e: ret
    */
    xp2::unimplemented(0x2001490);
}

// XP2 pending 0x2001520
int CivKnowledge::GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x2001520: movsxd rax,esi
    0x2001523: lea    rax,[rax+rax*2]
    0x2001527: lea    rdi,[rdi+rax*8]
    0x200152b: add    rdi,0x18
    0x200152f: mov    esi,edx
    0x2001531: jmp    1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    */
    xp2::unimplemented(0x2001520);
}

// XP2 pending 0x2001540
int CivKnowledge::GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, unsigned int range, xp2::Type<"GameCore::AI::CivKnowledge::ArmyInfo"> & info, int referenceStrength, unsigned int turnsSinceSeen, bool includeCityAttacks) const {
    /* XP2 assembly
    0x2001540: push   rbp
    0x2001541: push   r15
    0x2001543: push   r14
    0x2001545: push   r13
    0x2001547: push   r12
    0x2001549: push   rbx
    0x200154a: sub    rsp,0x78
    0x200154e: mov    DWORD PTR [rsp+0x28],r9d
    0x2001553: mov    r13d,ecx
    0x2001556: mov    QWORD PTR [rsp+0x38],rdx
    0x200155b: mov    r14d,esi
    0x200155e: mov    rbp,rdi
    0x2001561: mov    QWORD PTR [rsp+0x40],r8
    0x2001566: mov    rdi,r8
    0x2001569: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x200156e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001573: mov    rdi,rax
    0x2001576: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x200157b: mov    r15d,eax
    0x200157e: lea    rdi,[rsp+0x50]
    0x2001583: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001588: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x200158d: mov    rdi,rax
    0x2001590: call   1e1baf0 <GameCore::Game::GlobalParameters::COMBAT_WOUNDED_DAMAGE_MULTIPLIER() const@plt>
    0x2001595: mov    DWORD PTR [rsp+0x24],eax
    0x2001599: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200159e: mov    rdi,rax
    0x20015a1: mov    esi,r14d
    0x20015a4: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20015a9: mov    rdi,rax
    0x20015ac: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20015b1: mov    esi,0x1
    0x20015b6: mov    edx,0x1
    0x20015bb: mov    rdi,rax
    0x20015be: call   1e019e0 <GameCore::Player::Units::GetModifiedArmyCorpsStrength(bool, bool) const@plt>
    0x20015c3: mov    DWORD PTR [rsp+0x18],eax
    0x20015c7: mov    QWORD PTR [rsp+0x30],rbp
    0x20015cc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20015d1: mov    rdi,rax
    0x20015d4: mov    esi,r14d
    0x20015d7: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20015dc: mov    rdi,rax
    0x20015df: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20015e4: xor    ebp,ebp
    0x20015e6: mov    esi,0x1
    0x20015eb: xor    edx,edx
    0x20015ed: mov    rdi,rax
    0x20015f0: call   1e019e0 <GameCore::Player::Units::GetModifiedArmyCorpsStrength(bool, bool) const@plt>
    0x20015f5: mov    DWORD PTR [rsp+0x2c],eax
    0x20015f9: mov    DWORD PTR [rsp+0xc],r14d
    0x20015fe: test   r15d,r15d
    0x2001601: mov    DWORD PTR [rsp+0x14],r13d
    0x2001606: je     2001773
    0x200160c: movsxd rax,DWORD PTR [rsp+0xc]
    0x2001611: lea    rax,[rax+rax*2]
    0x2001615: mov    rcx,QWORD PTR [rsp+0x30]
    0x200161a: lea    rax,[rcx+rax*8]
    0x200161e: add    rax,0x18
    0x2001622: mov    QWORD PTR [rsp+0x48],rax
    0x2001627: xor    ebp,ebp
    0x2001629: xor    r14d,r14d
    0x200162c: mov    DWORD PTR [rsp+0x10],r15d
    0x2001631: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2001640: mov    rdi,QWORD PTR [rsp+0x48]
    0x2001645: mov    esi,r14d
    0x2001648: mov    rdx,QWORD PTR [rsp+0x38]
    0x200164d: mov    ecx,r13d
    0x2001650: lea    r8,[rsp+0x50]
    0x2001655: mov    r9d,DWORD PTR [rsp+0xb0]
    0x200165d: call   1e0b980 <GameCore::AI::ArmyKnowledge::UnitsAt(unsigned int, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int) const@plt>
    0x2001662: mov    r12d,eax
    0x2001665: test   r12d,r12d
    0x2001668: jle    2001766
    0x200166e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001673: mov    rdi,rax
    0x2001676: mov    esi,r14d
    0x2001679: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200167e: mov    r15,rax
    0x2001681: mov    rdi,r15
    0x2001684: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x2001689: mov    ebx,eax
    0x200168b: mov    rdi,r15
    0x200168e: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x2001693: cmp    ebx,eax
    0x2001695: cmovl  ebx,eax
    0x2001698: cmp    ebx,DWORD PTR [rsp+0x28]
    0x200169c: jge    20016b0
    0x200169e: mov    r15d,DWORD PTR [rsp+0x10]
    0x20016a3: jmp    2001766
    0x20016a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20016b0: imul   ebx,r12d
    0x20016b4: add    ebp,ebx
    0x20016b6: lea    rbx,[rsp+0x50]
    0x20016bb: mov    rdi,rbx
    0x20016be: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20016c3: mov    r13,rax
    0x20016c6: mov    rdi,rbx
    0x20016c9: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20016ce: mov    r15,rax
    0x20016d1: cmp    r13,r15
    0x20016d4: mov    ebx,DWORD PTR [rsp+0x24]
    0x20016d8: je     200173c
    0x20016da: nop    WORD PTR [rax+rax*1+0x0]
    0x20016e0: mov    eax,DWORD PTR [r13+0x4]
    0x20016e4: imul   eax,ebx
    0x20016e7: xorps  xmm0,xmm0
    0x20016ea: cvtsi2ss xmm0,eax
    0x20016ee: mulss  xmm0,DWORD PTR [rip+0xdfc48e]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20016f6: cvttss2si eax,xmm0
    0x20016fa: sub    ebp,eax
    0x20016fc: mov    eax,DWORD PTR [r13+0x8]
    0x2001700: cmp    eax,0x2
    0x2001703: je     2001720
    0x2001705: cmp    eax,0x1
    0x2001708: jne    2001733
    0x200170a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x200170f: mov    rdi,rax
    0x2001712: call   1e221b0 <GameCore::Game::GlobalParameters::COMBAT_CORPS_STRENGTH_MODIFIER() const@plt>
    0x2001717: add    ebp,DWORD PTR [rsp+0x18]
    0x200171b: jmp    2001731
    0x200171d: nop    DWORD PTR [rax]
    0x2001720: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2001725: mov    rdi,rax
    0x2001728: call   1e61310 <GameCore::Game::GlobalParameters::COMBAT_ARMY_STRENGTH_MODIFIER() const@plt>
    0x200172d: add    ebp,DWORD PTR [rsp+0x2c]
    0x2001731: add    ebp,eax
    0x2001733: add    r13,0x20
    0x2001737: cmp    r15,r13
    0x200173a: jne    20016e0
    0x200173c: lea    rbx,[rsp+0x68]
    0x2001741: mov    rdi,rbx
    0x2001744: mov    esi,r14d
    0x2001747: mov    edx,r12d
    0x200174a: call   1eba1d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, unsigned int)@plt>
    0x200174f: mov    r13d,DWORD PTR [rsp+0x14]
    0x2001754: mov    r15d,DWORD PTR [rsp+0x10]
    0x2001759: mov    rdi,QWORD PTR [rsp+0x40]
    0x200175e: mov    rsi,rbx
    0x2001761: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001766: add    r14d,0x1
    0x200176a: cmp    r14d,r15d
    0x200176d: jb     2001640
    0x2001773: mov    al,BYTE PTR [rsp+0xb8]
    0x200177a: test   al,al
    0x200177c: je     2001852
    0x2001782: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2001787: mov    r14,rax
    0x200178a: mov    rbx,QWORD PTR [rsp+0x30]
    0x200178f: mov    rdi,rbx
    0x2001792: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2001797: mov    r13,rax
    0x200179a: mov    rdi,rbx
    0x200179d: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20017a2: mov    QWORD PTR [rsp+0x18],rax
    0x20017a7: cmp    r13,rax
    0x20017aa: je     2001852
    0x20017b0: lea    r12,[rsp+0x68]
    0x20017b5: mov    rdi,r13
    0x20017b8: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20017bd: cmp    eax,DWORD PTR [rsp+0xc]
    0x20017c1: jne    2001840
    0x20017c3: lea    r15,[r13+0x48]
    0x20017c7: mov    rdi,r15
    0x20017ca: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20017cf: mov    rbx,rax
    0x20017d2: mov    rdi,r15
    0x20017d5: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20017da: mov    r15,rax
    0x20017dd: cmp    rbx,r15
    0x20017e0: je     2001840
    0x20017e2: sub    r15,rbx
    0x20017e5: add    rbx,0x1c
    0x20017e9: nop    DWORD PTR [rax+0x0]
    0x20017f0: xor    esi,esi
    0x20017f2: mov    rdi,r12
    0x20017f5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20017fa: mov    rdi,rbx
    0x20017fd: mov    rsi,r12
    0x2001800: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2001805: test   al,al
    0x2001807: je     200182a
    0x2001809: lea    rsi,[rbx-0x10]
    0x200180d: mov    rdi,r14
    0x2001810: mov    rdx,QWORD PTR [rsp+0x38]
    0x2001815: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x200181a: cmp    eax,DWORD PTR [rsp+0x14]
    0x200181e: ja     200182a
    0x2001820: mov    rdi,rbx
    0x2001823: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2001828: add    ebp,eax
    0x200182a: add    rbx,0x20
    0x200182e: add    r15,0xffffffffffffffe0
    0x2001832: jne    20017f0
    0x2001834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2001840: add    r13,0xe0
    0x2001847: cmp    r13,QWORD PTR [rsp+0x18]
    0x200184c: jne    20017b5
    0x2001852: lea    rdi,[rsp+0x50]
    0x2001857: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200185c: mov    eax,ebp
    0x200185e: add    rsp,0x78
    0x2001862: pop    rbx
    0x2001863: pop    r12
    0x2001865: pop    r13
    0x2001867: pop    r14
    0x2001869: pop    r15
    0x200186b: pop    rbp
    0x200186c: ret
    0x200186d: jmp    200187b
    0x200186f: jmp    200187b
    0x2001871: jmp    200187b
    0x2001873: jmp    200187b
    0x2001875: jmp    200187b
    0x2001877: jmp    200187b
    0x2001879: jmp    200187b
    0x200187b: mov    rbx,rax
    0x200187e: lea    rdi,[rsp+0x50]
    0x2001883: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001888: mov    rdi,rbx
    0x200188b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2001540);
}

// XP2 pending 0x2001890
bool CivKnowledge::GetFullArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, unsigned int range, xp2::Type<"GameCore::AI::CivKnowledge::ArmyInfo"> & info, unsigned int turnsSinceSeen) const {
    /* XP2 assembly
    0x2001890: push   rbp
    0x2001891: push   r15
    0x2001893: push   r14
    0x2001895: push   r13
    0x2001897: push   r12
    0x2001899: push   rbx
    0x200189a: sub    rsp,0x68
    0x200189e: mov    r13d,r9d
    0x20018a1: mov    r12d,ecx
    0x20018a4: mov    r15,rdx
    0x20018a7: mov    ebp,esi
    0x20018a9: mov    r14,rdi
    0x20018ac: mov    QWORD PTR [rsp+0x8],r8
    0x20018b1: mov    rdi,r8
    0x20018b4: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20018b9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20018be: mov    rdi,rax
    0x20018c1: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20018c6: mov    ebx,eax
    0x20018c8: lea    rdi,[rsp+0x20]
    0x20018cd: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20018d2: mov    DWORD PTR [rsp+0x4],ebx
    0x20018d6: test   ebx,ebx
    0x20018d8: je     200199c
    0x20018de: movsxd rax,ebp
    0x20018e1: lea    rax,[rax+rax*2]
    0x20018e5: lea    rbp,[r14+rax*8]
    0x20018e9: add    rbp,0x18
    0x20018ed: xor    r14d,r14d
    0x20018f0: lea    rbx,[rsp+0x20]
    0x20018f5: mov    QWORD PTR [rsp+0x18],rbp
    0x20018fa: mov    QWORD PTR [rsp+0x10],r15
    0x20018ff: mov    DWORD PTR [rsp],r12d
    0x2001903: mov    r9d,0xffffffff
    0x2001909: mov    rdi,rbp
    0x200190c: mov    esi,r14d
    0x200190f: mov    rdx,r15
    0x2001912: mov    ecx,r12d
    0x2001915: mov    r8,rbx
    0x2001918: call   1e0b980 <GameCore::AI::ArmyKnowledge::UnitsAt(unsigned int, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int) const@plt>
    0x200191d: mov    rdi,rbx
    0x2001920: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001925: mov    rdi,rbx
    0x2001928: mov    r15,rax
    0x200192b: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001930: mov    r12,rax
    0x2001933: cmp    r15,r12
    0x2001936: je     200197f
    0x2001938: nop    DWORD PTR [rax+rax*1+0x0]
    0x2001940: lea    rdi,[rsp+0x38]
    0x2001945: mov    rsi,r15
    0x2001948: call   1e781d0 <GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo const&)@plt>
    0x200194d: cmp    DWORD PTR [rsp+0x44],r13d
    0x2001952: ja     2001976
    0x2001954: lea    rbp,[rsp+0x58]
    0x2001959: mov    rdi,rbp
    0x200195c: mov    esi,r14d
    0x200195f: lea    rdx,[rsp+0x48]
    0x2001964: call   1f967d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, GameCore::PlotCoord const&)@plt>
    0x2001969: mov    rdi,QWORD PTR [rsp+0x8]
    0x200196e: mov    rsi,rbp
    0x2001971: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001976: add    r15,0x20
    0x200197a: cmp    r12,r15
    0x200197d: jne    2001940
    0x200197f: add    r14d,0x1
    0x2001983: cmp    r14d,DWORD PTR [rsp+0x4]
    0x2001988: mov    r12d,DWORD PTR [rsp]
    0x200198c: mov    r15,QWORD PTR [rsp+0x10]
    0x2001991: mov    rbp,QWORD PTR [rsp+0x18]
    0x2001996: jb     2001903
    0x200199c: mov    rdi,QWORD PTR [rsp+0x8]
    0x20019a1: call   1eb6390 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20019a6: test   eax,eax
    0x20019a8: setne  bl
    0x20019ab: lea    rdi,[rsp+0x20]
    0x20019b0: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20019b5: mov    eax,ebx
    0x20019b7: add    rsp,0x68
    0x20019bb: pop    rbx
    0x20019bc: pop    r12
    0x20019be: pop    r13
    0x20019c0: pop    r14
    0x20019c2: pop    r15
    0x20019c4: pop    rbp
    0x20019c5: ret
    0x20019c6: jmp    20019ca
    0x20019c8: jmp    20019ca
    0x20019ca: mov    rbx,rax
    0x20019cd: lea    rdi,[rsp+0x20]
    0x20019d2: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20019d7: mov    rdi,rbx
    0x20019da: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2001890);
}

// XP2 pending 0x20019e0
bool CivKnowledge::GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, xp2::Type<"GameCore::AI::CivKnowledge::ArmyInfo"> & info, unsigned int turnsSinceSeen) const {
    /* XP2 assembly
    0x20019e0: push   rbp
    0x20019e1: push   r15
    0x20019e3: push   r14
    0x20019e5: push   r13
    0x20019e7: push   r12
    0x20019e9: push   rbx
    0x20019ea: sub    rsp,0x68
    0x20019ee: mov    r15d,r9d
    0x20019f1: mov    r12,rcx
    0x20019f4: mov    rbx,rdx
    0x20019f7: mov    ebp,esi
    0x20019f9: mov    r14,rdi
    0x20019fc: mov    QWORD PTR [rsp+0x10],r8
    0x2001a01: mov    rdi,r8
    0x2001a04: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2001a09: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001a0e: mov    rdi,rax
    0x2001a11: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2001a16: mov    r13d,eax
    0x2001a19: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2001a21: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2001a29: test   rbx,rbx
    0x2001a2c: je     2001a3a
    0x2001a2e: mov    rdi,rbx
    0x2001a31: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2001a36: mov    DWORD PTR [rsp+0x4],eax
    0x2001a3a: test   r12,r12
    0x2001a3d: je     2001a4b
    0x2001a3f: mov    rdi,r12
    0x2001a42: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2001a47: mov    DWORD PTR [rsp+0x8],eax
    0x2001a4b: lea    rdi,[rsp+0x20]
    0x2001a50: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001a55: mov    DWORD PTR [rsp+0xc],r13d
    0x2001a5a: test   r13d,r13d
    0x2001a5d: je     2001b16
    0x2001a63: movsxd rax,ebp
    0x2001a66: lea    rax,[rax+rax*2]
    0x2001a6a: lea    rbx,[r14+rax*8]
    0x2001a6e: add    rbx,0x18
    0x2001a72: xor    r13d,r13d
    0x2001a75: lea    rbp,[rsp+0x20]
    0x2001a7a: lea    r12,[rsp+0x58]
    0x2001a7f: mov    QWORD PTR [rsp+0x18],rbx
    0x2001a84: mov    rdi,rbx
    0x2001a87: mov    esi,r13d
    0x2001a8a: mov    edx,DWORD PTR [rsp+0x4]
    0x2001a8e: mov    ecx,DWORD PTR [rsp+0x8]
    0x2001a92: mov    r8,rbp
    0x2001a95: call   1fb4230 <GameCore::AI::ArmyKnowledge::UnitsIn(unsigned int, unsigned int, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2001a9a: mov    rdi,rbp
    0x2001a9d: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001aa2: mov    r14,rax
    0x2001aa5: mov    rdi,rbp
    0x2001aa8: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001aad: mov    rbx,rax
    0x2001ab0: cmp    r14,rbx
    0x2001ab3: je     2001afd
    0x2001ab5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2001ac0: lea    rdi,[rsp+0x38]
    0x2001ac5: mov    rsi,r14
    0x2001ac8: call   1e781d0 <GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo const&)@plt>
    0x2001acd: cmp    DWORD PTR [rsp+0x44],r15d
    0x2001ad2: ja     2001af4
    0x2001ad4: mov    rbp,r12
    0x2001ad7: mov    rdi,rbp
    0x2001ada: mov    esi,r13d
    0x2001add: lea    rdx,[rsp+0x48]
    0x2001ae2: call   1f967d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, GameCore::PlotCoord const&)@plt>
    0x2001ae7: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001aec: mov    rsi,rbp
    0x2001aef: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001af4: add    r14,0x20
    0x2001af8: cmp    rbx,r14
    0x2001afb: jne    2001ac0
    0x2001afd: add    r13d,0x1
    0x2001b01: cmp    r13d,DWORD PTR [rsp+0xc]
    0x2001b06: mov    rbx,QWORD PTR [rsp+0x18]
    0x2001b0b: lea    rbp,[rsp+0x20]
    0x2001b10: jb     2001a84
    0x2001b16: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001b1b: call   1eb6390 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2001b20: test   eax,eax
    0x2001b22: setne  bl
    0x2001b25: lea    rdi,[rsp+0x20]
    0x2001b2a: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001b2f: mov    eax,ebx
    0x2001b31: add    rsp,0x68
    0x2001b35: pop    rbx
    0x2001b36: pop    r12
    0x2001b38: pop    r13
    0x2001b3a: pop    r14
    0x2001b3c: pop    r15
    0x2001b3e: pop    rbp
    0x2001b3f: ret
    0x2001b40: jmp    2001b44
    0x2001b42: jmp    2001b44
    0x2001b44: mov    rbx,rax
    0x2001b47: lea    rdi,[rsp+0x20]
    0x2001b4c: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001b51: mov    rdi,rbx
    0x2001b54: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20019e0);
}

// XP2 pending 0x2001b60
int CivKnowledge::GetArmyStrength(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, unsigned int turnsSinceSeen) const {
    /* XP2 assembly
    0x2001b60: push   rbp
    0x2001b61: push   r15
    0x2001b63: push   r14
    0x2001b65: push   r13
    0x2001b67: push   r12
    0x2001b69: push   rbx
    0x2001b6a: sub    rsp,0x58
    0x2001b6e: mov    DWORD PTR [rsp+0xc],r8d
    0x2001b73: mov    r12,rcx
    0x2001b76: mov    rbp,rdx
    0x2001b79: mov    r15d,esi
    0x2001b7c: mov    r14,rdi
    0x2001b7f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001b84: mov    rdi,rax
    0x2001b87: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2001b8c: mov    DWORD PTR [rsp+0x8],eax
    0x2001b90: mov    r13d,0xffffffff
    0x2001b96: mov    ebx,0xffffffff
    0x2001b9b: test   rbp,rbp
    0x2001b9e: je     2001baa
    0x2001ba0: mov    rdi,rbp
    0x2001ba3: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2001ba8: mov    ebx,eax
    0x2001baa: test   r12,r12
    0x2001bad: je     2001bba
    0x2001baf: mov    rdi,r12
    0x2001bb2: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2001bb7: mov    r13d,eax
    0x2001bba: lea    rdi,[rsp+0x20]
    0x2001bbf: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001bc4: cmp    DWORD PTR [rsp+0x8],0x0
    0x2001bc9: je     2001cdd
    0x2001bcf: movsxd rax,r15d
    0x2001bd2: lea    rax,[rax+rax*2]
    0x2001bd6: lea    rax,[r14+rax*8]
    0x2001bda: add    rax,0x18
    0x2001bde: mov    QWORD PTR [rsp+0x18],rax
    0x2001be3: xor    ebp,ebp
    0x2001be5: xor    r14d,r14d
    0x2001be8: mov    DWORD PTR [rsp+0x14],r13d
    0x2001bed: mov    DWORD PTR [rsp+0x10],ebx
    0x2001bf1: mov    rdi,QWORD PTR [rsp+0x18]
    0x2001bf6: mov    esi,r14d
    0x2001bf9: mov    edx,ebx
    0x2001bfb: mov    ecx,r13d
    0x2001bfe: lea    r8,[rsp+0x20]
    0x2001c03: call   1fb4230 <GameCore::AI::ArmyKnowledge::UnitsIn(unsigned int, unsigned int, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2001c08: test   eax,eax
    0x2001c0a: jle    2001cc3
    0x2001c10: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c15: mov    rdi,rax
    0x2001c18: mov    esi,r14d
    0x2001c1b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c20: mov    rdi,rax
    0x2001c23: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x2001c28: mov    ebx,eax
    0x2001c2a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c2f: mov    rdi,rax
    0x2001c32: mov    esi,r14d
    0x2001c35: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c3a: mov    rdi,rax
    0x2001c3d: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x2001c42: cmp    ebx,eax
    0x2001c44: jle    2001c60
    0x2001c46: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c4b: mov    rdi,rax
    0x2001c4e: mov    esi,r14d
    0x2001c51: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c56: mov    rdi,rax
    0x2001c59: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x2001c5e: jmp    2001c78
    0x2001c60: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c65: mov    rdi,rax
    0x2001c68: mov    esi,r14d
    0x2001c6b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c70: mov    rdi,rax
    0x2001c73: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x2001c78: mov    r15d,eax
    0x2001c7b: lea    rbx,[rsp+0x20]
    0x2001c80: mov    rdi,rbx
    0x2001c83: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001c88: mov    r12,rax
    0x2001c8b: mov    rdi,rbx
    0x2001c8e: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001c93: mov    r13,rax
    0x2001c96: cmp    r12,r13
    0x2001c99: mov    ebx,DWORD PTR [rsp+0xc]
    0x2001c9d: je     2001cc3
    0x2001c9f: nop
    0x2001ca0: lea    rdi,[rsp+0x38]
    0x2001ca5: mov    rsi,r12
    0x2001ca8: call   1e781d0 <GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo const&)@plt>
    0x2001cad: xor    eax,eax
    0x2001caf: cmp    DWORD PTR [rsp+0x44],ebx
    0x2001cb3: ja     2001cb8
    0x2001cb5: mov    eax,r15d
    0x2001cb8: add    ebp,eax
    0x2001cba: add    r12,0x20
    0x2001cbe: cmp    r13,r12
    0x2001cc1: jne    2001ca0
    0x2001cc3: add    r14d,0x1
    0x2001cc7: cmp    r14d,DWORD PTR [rsp+0x8]
    0x2001ccc: mov    r13d,DWORD PTR [rsp+0x14]
    0x2001cd1: mov    ebx,DWORD PTR [rsp+0x10]
    0x2001cd5: jb     2001bf1
    0x2001cdb: jmp    2001cdf
    0x2001cdd: xor    ebp,ebp
    0x2001cdf: lea    rdi,[rsp+0x20]
    0x2001ce4: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001ce9: mov    eax,ebp
    0x2001ceb: add    rsp,0x58
    0x2001cef: pop    rbx
    0x2001cf0: pop    r12
    0x2001cf2: pop    r13
    0x2001cf4: pop    r14
    0x2001cf6: pop    r15
    0x2001cf8: pop    rbp
    0x2001cf9: ret
    0x2001cfa: jmp    2001cfe
    0x2001cfc: jmp    2001cfe
    0x2001cfe: mov    rbx,rax
    0x2001d01: lea    rdi,[rsp+0x20]
    0x2001d06: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001d0b: mov    rdi,rbx
    0x2001d0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2001b60);
}

// XP2 pending 0x2001d20
void CivKnowledge::GetUnseenUnits(GameCore::PlayerTypes playerId, xp2::Type<"GameCore::AI::CivKnowledge::ArmyInfo"> & info, int turnsSinceSeen, int allowedRange) const {
    /* XP2 assembly
    0x2001d20: push   rbp
    0x2001d21: push   r15
    0x2001d23: push   r14
    0x2001d25: push   r13
    0x2001d27: push   r12
    0x2001d29: push   rbx
    0x2001d2a: sub    rsp,0x58
    0x2001d2e: mov    DWORD PTR [rsp+0xc],r8d
    0x2001d33: mov    r14d,ecx
    0x2001d36: mov    r15d,esi
    0x2001d39: mov    rbp,rdi
    0x2001d3c: mov    QWORD PTR [rsp+0x10],rdx
    0x2001d41: mov    rdi,rdx
    0x2001d44: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2001d49: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001d4e: mov    rdi,rax
    0x2001d51: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2001d56: mov    ebx,eax
    0x2001d58: mov    edi,r15d
    0x2001d5b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2001d60: mov    QWORD PTR [rsp+0x18],rax
    0x2001d65: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2001d6a: mov    QWORD PTR [rsp+0x28],rax
    0x2001d6f: lea    rdi,[rsp+0x30]
    0x2001d74: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001d79: mov    DWORD PTR [rsp+0x8],ebx
    0x2001d7d: test   ebx,ebx
    0x2001d7f: je     2001e99
    0x2001d85: movsxd rax,r15d
    0x2001d88: lea    rax,[rax+rax*2]
    0x2001d8c: lea    r15,[rax*8+0x18]
    0x2001d94: add    r15,rbp
    0x2001d97: xor    ebx,ebx
    0x2001d99: lea    rbp,[rsp+0x30]
    0x2001d9e: mov    QWORD PTR [rsp+0x20],r15
    0x2001da3: mov    rdi,r15
    0x2001da6: mov    esi,ebx
    0x2001da8: mov    rdx,rbp
    0x2001dab: call   1ef5230 <GameCore::AI::ArmyKnowledge::Units(unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2001db0: mov    DWORD PTR [rsp+0x4],ebx
    0x2001db4: mov    rdi,rbp
    0x2001db7: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001dbc: mov    r15,rax
    0x2001dbf: mov    rdi,rbp
    0x2001dc2: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001dc7: mov    r13,rax
    0x2001dca: cmp    r15,r13
    0x2001dcd: mov    rbx,QWORD PTR [rsp+0x18]
    0x2001dd2: je     2001e7e
    0x2001dd8: sub    r13,r15
    0x2001ddb: add    r15,0x10
    0x2001ddf: nop
    0x2001de0: cmp    DWORD PTR [r15-0x4],r14d
    0x2001de4: jne    2001e70
    0x2001dea: mov    rdi,rbx
    0x2001ded: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2001df2: mov    esi,DWORD PTR [r15-0x10]
    0x2001df6: mov    rdi,rax
    0x2001df9: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2001dfe: mov    r12,rax
    0x2001e01: test   r12,r12
    0x2001e04: je     2001e70
    0x2001e06: mov    rdi,r12
    0x2001e09: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2001e0e: test   al,al
    0x2001e10: jne    2001e70
    0x2001e12: mov    rdi,r12
    0x2001e15: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2001e1a: mov    rdi,QWORD PTR [rsp+0x28]
    0x2001e1f: mov    rsi,rax
    0x2001e22: mov    rdx,r15
    0x2001e25: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2001e2a: cmp    eax,DWORD PTR [rsp+0xc]
    0x2001e2e: jg     2001e70
    0x2001e30: mov    rdi,r12
    0x2001e33: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2001e38: mov    esi,DWORD PTR [rsp+0x4]
    0x2001e3c: lea    rdi,[rsp+0x48]
    0x2001e41: mov    rdx,rax
    0x2001e44: call   1f967d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, GameCore::PlotCoord const&)@plt>
    0x2001e49: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001e4e: lea    rsi,[rsp+0x48]
    0x2001e53: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001e58: mov    ebx,DWORD PTR [r15-0x10]
    0x2001e5c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001e61: call   1f59410 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2001e66: mov    DWORD PTR [rax+0x4],ebx
    0x2001e69: mov    rbx,QWORD PTR [rsp+0x18]
    0x2001e6e: xchg   ax,ax
    0x2001e70: add    r15,0x20
    0x2001e74: add    r13,0xffffffffffffffe0
    0x2001e78: jne    2001de0
    0x2001e7e: mov    ebx,DWORD PTR [rsp+0x4]
    0x2001e82: add    ebx,0x1
    0x2001e85: cmp    ebx,DWORD PTR [rsp+0x8]
    0x2001e89: mov    r15,QWORD PTR [rsp+0x20]
    0x2001e8e: lea    rbp,[rsp+0x30]
    0x2001e93: jb     2001da3
    0x2001e99: lea    rdi,[rsp+0x30]
    0x2001e9e: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001ea3: add    rsp,0x58
    0x2001ea7: pop    rbx
    0x2001ea8: pop    r12
    0x2001eaa: pop    r13
    0x2001eac: pop    r14
    0x2001eae: pop    r15
    0x2001eb0: pop    rbp
    0x2001eb1: ret
    0x2001eb2: jmp    2001eb6
    0x2001eb4: jmp    2001eb6
    0x2001eb6: mov    rbx,rax
    0x2001eb9: lea    rdi,[rsp+0x30]
    0x2001ebe: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001ec3: mov    rdi,rbx
    0x2001ec6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2001d20);
}

// XP2 pending 0x2001ed0
void CivKnowledge::StartWar(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore) {
    /* XP2 assembly
    0x2001ed0: push   r15
    0x2001ed2: push   r14
    0x2001ed4: push   r12
    0x2001ed6: push   rbx
    0x2001ed7: push   rax
    0x2001ed8: mov    r14,rcx
    0x2001edb: add    rdi,0x668
    0x2001ee2: movsxd rbx,esi
    0x2001ee5: mov    rsi,rbx
    0x2001ee8: call   1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001eed: mov    r15,rax
    0x2001ef0: mov    r12,rsp
    0x2001ef3: mov    rdi,r12
    0x2001ef6: mov    rsi,r14
    0x2001ef9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2001efe: mov    rdi,r15
    0x2001f01: mov    esi,ebx
    0x2001f03: mov    rcx,r12
    0x2001f06: call   1e0c9b0 <GameCore::AI::WarKnowledge::Initialize(GameCore::PlayerTypes, GameCore::WarTypes, FixedPointT<8u>)@plt>
    0x2001f0b: add    rsp,0x8
    0x2001f0f: pop    rbx
    0x2001f10: pop    r12
    0x2001f12: pop    r14
    0x2001f14: pop    r15
    0x2001f16: ret
    */
    xp2::unimplemented(0x2001ed0);
}

// XP2 pending 0x2001f20
void CivKnowledge::UnitKilledBy(const GameCore::Unit::Instance * unit, GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2001f20: push   rbp
    0x2001f21: push   r15
    0x2001f23: push   r14
    0x2001f25: push   rbx
    0x2001f26: push   rax
    0x2001f27: mov    r14d,edx
    0x2001f2a: mov    rbx,rsi
    0x2001f2d: mov    rbp,rdi
    0x2001f30: test   rbx,rbx
    0x2001f33: je     2001f72
    0x2001f35: cmp    r14d,0xffffffff
    0x2001f39: je     2001f72
    0x2001f3b: mov    rdi,rbx
    0x2001f3e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2001f43: lea    r15,[rbp+0x668]
    0x2001f4a: cmp    eax,DWORD PTR [rbp+0x6e8]
    0x2001f50: jne    2001f7d
    0x2001f52: movsxd rsi,r14d
    0x2001f55: mov    rdi,r15
    0x2001f58: call   1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001f5d: mov    rdi,rax
    0x2001f60: mov    rsi,rbx
    0x2001f63: add    rsp,0x8
    0x2001f67: pop    rbx
    0x2001f68: pop    r14
    0x2001f6a: pop    r15
    0x2001f6c: pop    rbp
    0x2001f6d: jmp    1e40670 <GameCore::AI::WarKnowledge::EnemyKilledMyUnit(GameCore::Unit::Instance const*)@plt>
    0x2001f72: add    rsp,0x8
    0x2001f76: pop    rbx
    0x2001f77: pop    r14
    0x2001f79: pop    r15
    0x2001f7b: pop    rbp
    0x2001f7c: ret
    0x2001f7d: mov    rdi,rbx
    0x2001f80: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2001f85: movsxd rsi,eax
    0x2001f88: mov    rdi,r15
    0x2001f8b: call   1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001f90: mov    rdi,rax
    0x2001f93: mov    rsi,rbx
    0x2001f96: add    rsp,0x8
    0x2001f9a: pop    rbx
    0x2001f9b: pop    r14
    0x2001f9d: pop    r15
    0x2001f9f: pop    rbp
    0x2001fa0: jmp    1f996c0 <GameCore::AI::WarKnowledge::KilledEnemyUnit(GameCore::Unit::Instance const*)@plt>
    */
    xp2::unimplemented(0x2001f20);
}

// XP2 pending 0x2001fb0
void CivKnowledge::InitializePlayer(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2001fb0: push   rbp
    0x2001fb1: push   r15
    0x2001fb3: push   r14
    0x2001fb5: push   rbx
    0x2001fb6: push   rax
    0x2001fb7: mov    r14d,esi
    0x2001fba: mov    r15,rdi
    0x2001fbd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2001fc2: mov    rdi,rax
    0x2001fc5: call   1f71270 <GameCore::Player::Manager::GetPlayerToIndex() const@plt>
    0x2001fca: movsxd rcx,r14d
    0x2001fcd: movsxd rbp,DWORD PTR [rax+rcx*4]
    0x2001fd1: lea    rbx,[r15+0x650]
    0x2001fd8: mov    rdi,rbx
    0x2001fdb: call   1f3cd40 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2001fe0: cmp    ebp,eax
    0x2001fe2: jge    2002016
    0x2001fe4: mov    rdi,rbx
    0x2001fe7: mov    rsi,rbp
    0x2001fea: call   1fa9130 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001fef: mov    rdi,rax
    0x2001ff2: mov    esi,r14d
    0x2001ff5: call   1fa4d00 <GameCore::AI::PlayerKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x2001ffa: add    r15,0x680
    0x2002001: mov    rdi,r15
    0x2002004: mov    esi,r14d
    0x2002007: add    rsp,0x8
    0x200200b: pop    rbx
    0x200200c: pop    r14
    0x200200e: pop    r15
    0x2002010: pop    rbp
    0x2002011: jmp    1efb6c0 <GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x2002016: add    rsp,0x8
    0x200201a: pop    rbx
    0x200201b: pop    r14
    0x200201d: pop    r15
    0x200201f: pop    rbp
    0x2002020: ret
    */
    xp2::unimplemented(0x2001fb0);
}

// XP2 pending 0x2002030
const GameCore::AI::PlayerKnowledge & CivKnowledge::GetPlayerKnowledge(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2002030: push   rbp
    0x2002031: push   rbx
    0x2002032: push   rax
    0x2002033: mov    ebp,esi
    0x2002035: mov    rbx,rdi
    0x2002038: add    rbx,0x650
    0x200203f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2002044: mov    rdi,rax
    0x2002047: call   1f71270 <GameCore::Player::Manager::GetPlayerToIndex() const@plt>
    0x200204c: movsxd rcx,ebp
    0x200204f: movsxd rsi,DWORD PTR [rax+rcx*4]
    0x2002053: mov    rdi,rbx
    0x2002056: call   1f4b4e0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x200205b: add    rsp,0x8
    0x200205f: pop    rbx
    0x2002060: pop    rbp
    0x2002061: ret
    */
    xp2::unimplemented(0x2002030);
}

// XP2 pending 0x2002070
void CivKnowledge::LogCivKnowledge() const {
    /* XP2 assembly
    0x2002070: push   rbp
    0x2002071: push   r15
    0x2002073: push   r14
    0x2002075: push   r13
    0x2002077: push   r12
    0x2002079: push   rbx
    0x200207a: sub    rsp,0x28
    0x200207e: mov    rbx,rdi
    0x2002081: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2002086: mov    rcx,QWORD PTR [rax]
    0x2002089: mov    esi,0x17115e42
    0x200208e: mov    rdi,rax
    0x2002091: call   QWORD PTR [rcx+0x48]
    0x2002094: mov    r12,rax
    0x2002097: test   r12,r12
    0x200209a: je     2002331
    0x20020a0: mov    rax,QWORD PTR [r12]
    0x20020a4: mov    rdi,r12
    0x20020a7: call   QWORD PTR [rax+0x38]
    0x20020aa: test   al,al
    0x20020ac: je     2002331
    0x20020b2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20020b7: mov    rdi,rax
    0x20020ba: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20020bf: mov    DWORD PTR [rsp+0x1c],eax
    0x20020c3: lea    rsi,[rip+0xdfac88]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20020ca: mov    rdi,rsp
    0x20020cd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x20020d2: lea    rdi,[rsp+0x10]
    0x20020d7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20020dc: lea    r13,[rbx+0x6f0]
    0x20020e3: mov    QWORD PTR [rsp+0x20],rbx
    0x20020e8: lea    rbx,[rbx+0x708]
    0x20020ef: xor    ebp,ebp
    0x20020f1: lea    r15,[rsp+0x10]
    0x20020f6: jmp    2002104
    0x20020f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2002100: add    rbp,0x1
    0x2002104: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2002109: mov    rdi,rax
    0x200210c: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2002111: mov    eax,eax
    0x2002113: cmp    rbp,rax
    0x2002116: jae    2002193
    0x2002118: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x200211d: mov    rdi,rax
    0x2002120: mov    esi,ebp
    0x2002122: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2002127: mov    rdi,rax
    0x200212a: call   1e0fa60 <GameCore::Definition::Yield::GetYieldType() const@plt>
    0x200212f: mov    r14,rax
    0x2002132: mov    rdi,r13
    0x2002135: mov    rsi,rbp
    0x2002138: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x200213d: mov    rdi,rax
    0x2002140: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2002145: cvtss2sd xmm0,xmm0
    0x2002149: movsd  QWORD PTR [rsp+0x8],xmm0
    0x200214f: mov    rdi,rbx
    0x2002152: mov    rsi,rbp
    0x2002155: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x200215a: mov    rdi,rax
    0x200215d: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2002162: xorps  xmm1,xmm1
    0x2002165: cvtss2sd xmm1,xmm0
    0x2002169: mov    al,0x2
    0x200216b: mov    rdi,r15
    0x200216e: lea    rsi,[rip+0xdfbce6]        # 2dfde5b <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x32b>
    0x2002175: mov    rdx,r14
    0x2002178: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x200217e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2002183: mov    rdi,rsp
    0x2002186: mov    rsi,r15
    0x2002189: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x200218e: jmp    2002100
    0x2002193: mov    rax,QWORD PTR [r12]
    0x2002197: mov    r13,QWORD PTR [rax+0x10]
    0x200219b: mov    rbp,QWORD PTR [rsp+0x20]
    0x20021a0: mov    r15d,DWORD PTR [rbp+0x6e8]
    0x20021a7: mov    rdi,rsp
    0x20021aa: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20021af: mov    rbx,rax
    0x20021b2: mov    r14d,DWORD PTR [rsp+0x1c]
    0x20021b7: lea    rsi,[rip+0xdfbcb1]        # 2dfde6f <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x33f>
    0x20021be: xor    eax,eax
    0x20021c0: mov    rdi,r12
    0x20021c3: mov    edx,r14d
    0x20021c6: mov    ecx,r15d
    0x20021c9: mov    r8,rbx
    0x20021cc: call   r13
    0x20021cf: lea    rdi,[rbp+0x680]
    0x20021d6: call   1f9e520 <GameCore::AI::TradeKnowledge::GetBestTradeCity() const@plt>
    0x20021db: mov    rbx,rax
    0x20021de: mov    rax,QWORD PTR [r12]
    0x20021e2: mov    rax,QWORD PTR [rax+0x10]
    0x20021e6: mov    QWORD PTR [rsp+0x8],rax
    0x20021eb: mov    r15d,DWORD PTR [rbp+0x6e8]
    0x20021f2: lea    rdi,[rbx+0x8]
    0x20021f6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x20021fb: mov    r13d,eax
    0x20021fe: lea    rdi,[rbx+0x58]
    0x2002202: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2002207: cvtss2sd xmm0,xmm0
    0x200220b: lea    rsi,[rip+0xdfbc75]        # 2dfde87 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x357>
    0x2002212: mov    al,0x1
    0x2002214: mov    rdi,r12
    0x2002217: mov    r8d,r13d
    0x200221a: mov    edx,r14d
    0x200221d: mov    ecx,r15d
    0x2002220: call   QWORD PTR [rsp+0x8]
    0x2002224: mov    r15d,r14d
    0x2002227: mov    rdi,rbp
    0x200222a: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x200222f: mov    rbx,rax
    0x2002232: mov    r14,rbp
    0x2002235: mov    rdi,r14
    0x2002238: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x200223d: mov    rbp,rax
    0x2002240: cmp    rbx,rbp
    0x2002243: je     2002271
    0x2002245: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2002250: mov    edx,DWORD PTR [r14+0x6e8]
    0x2002257: mov    rdi,rbx
    0x200225a: mov    esi,r15d
    0x200225d: mov    rcx,r12
    0x2002260: call   1e67bc0 <GameCore::AI::CityKnowledge::LogCityKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x2002265: add    rbx,0xe0
    0x200226c: cmp    rbp,rbx
    0x200226f: jne    2002250
    0x2002271: lea    rbx,[r14+0x18]
    0x2002275: mov    ebp,0x600
    0x200227a: nop    WORD PTR [rax+rax*1+0x0]
    0x2002280: mov    edx,DWORD PTR [r14+0x6e8]
    0x2002287: mov    rdi,rbx
    0x200228a: mov    esi,r15d
    0x200228d: mov    rcx,r12
    0x2002290: call   1eb9bd0 <GameCore::AI::ArmyKnowledge::LogArmyKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x2002295: add    rbx,0x18
    0x2002299: add    rbp,0xffffffffffffffe8
    0x200229d: jne    2002280
    0x200229f: lea    rbp,[r14+0x638]
    0x20022a6: mov    rdi,rbp
    0x20022a9: call   1f9bba0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20022ae: mov    rbx,rax
    0x20022b1: mov    rdi,rbp
    0x20022b4: call   1f75e40 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20022b9: mov    rbp,rax
    0x20022bc: cmp    rbx,rbp
    0x20022bf: je     20022df
    0x20022c1: mov    edx,DWORD PTR [r14+0x6e8]
    0x20022c8: mov    rdi,rbx
    0x20022cb: mov    esi,r15d
    0x20022ce: mov    rcx,r12
    0x20022d1: call   1f08d70 <GameCore::AI::BarbarianKnowledge::LogBarbarianKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x20022d6: add    rbx,0x10
    0x20022da: cmp    rbp,rbx
    0x20022dd: jne    20022c1
    0x20022df: lea    rbp,[r14+0x668]
    0x20022e6: mov    rdi,rbp
    0x20022e9: call   1e01760 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20022ee: mov    rbx,rax
    0x20022f1: mov    rdi,rbp
    0x20022f4: call   1f9f6d0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20022f9: mov    rbp,rax
    0x20022fc: cmp    rbx,rbp
    0x20022ff: je     200231f
    0x2002301: mov    edx,DWORD PTR [r14+0x6e8]
    0x2002308: mov    rdi,rbx
    0x200230b: mov    esi,r15d
    0x200230e: mov    rcx,r12
    0x2002311: call   1e2a1d0 <GameCore::AI::WarKnowledge::LogWarKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x2002316: add    rbx,0x10
    0x200231a: cmp    rbp,rbx
    0x200231d: jne    2002301
    0x200231f: lea    rdi,[rsp+0x10]
    0x2002324: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002329: mov    rdi,rsp
    0x200232c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002331: add    rsp,0x28
    0x2002335: pop    rbx
    0x2002336: pop    r12
    0x2002338: pop    r13
    0x200233a: pop    r14
    0x200233c: pop    r15
    0x200233e: pop    rbp
    0x200233f: ret
    0x2002340: jmp    2002353
    0x2002342: jmp    2002353
    0x2002344: jmp    2002353
    0x2002346: mov    rbx,rax
    0x2002349: jmp    2002360
    0x200234b: jmp    2002353
    0x200234d: jmp    2002353
    0x200234f: jmp    2002353
    0x2002351: jmp    2002353
    0x2002353: mov    rbx,rax
    0x2002356: lea    rdi,[rsp+0x10]
    0x200235b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002360: mov    rdi,rsp
    0x2002363: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002368: mov    rdi,rbx
    0x200236b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2002070);
}

// XP2 pending 0x20039c0
const xp2::Type<"GameCore::AI::CivKnowledge::CityKnowledgeList"> & CivKnowledge::GetKnownCities() const {
    /* XP2 assembly
    0x20039c0: mov    rax,rdi
    0x20039c3: ret
    */
    xp2::unimplemented(0x20039c0);
}

// XP2 pending 0x2004220
const GameCore::AI::ArmyKnowledge & CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2004220: movsxd rax,esi
    0x2004223: lea    rax,[rax+rax*2]
    0x2004227: lea    rax,[rdi+rax*8]
    0x200422b: add    rax,0x18
    0x200422f: ret
    */
    xp2::unimplemented(0x2004220);
}

// XP2 pending 0x206dfa0
const GameCore::AI::WarKnowledge & CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x206dfa0: add    rdi,0x668
    0x206dfa7: movsxd rsi,esi
    0x206dfaa: jmp    1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    */
    xp2::unimplemented(0x206dfa0);
}

// XP2 pending 0x20bd100
int CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    /* XP2 assembly
    0x20bd100: push   rax
    0x20bd101: add    rdi,0x618
    0x20bd108: call   1e24c30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::operator[](int) const@plt>
    0x20bd10d: mov    eax,DWORD PTR [rax]
    0x20bd10f: pop    rcx
    0x20bd110: ret
    */
    xp2::unimplemented(0x20bd100);
}

// XP2 pending 0x2167530
const xp2::Type<"GameCore::AI::CivKnowledge::BarbarianKnowledgeList"> & CivKnowledge::GetKnownBarbCamps() const {
    /* XP2 assembly
    0x2167530: lea    rax,[rdi+0x638]
    0x2167537: ret
    */
    xp2::unimplemented(0x2167530);
}

// XP2 pending 0x2167550
const GameCore::AI::CityKnowledge & CivKnowledge::GetKnownCity(unsigned int i) const {
    /* XP2 assembly
    0x2167550: mov    esi,esi
    0x2167552: jmp    1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    */
    xp2::unimplemented(0x2167550);
}

// XP2 pending 0x21aca50
GameCore::AI::WarKnowledge & CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x21aca50: add    rdi,0x668
    0x21aca57: movsxd rsi,esi
    0x21aca5a: jmp    1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x21aca50);
}

// XP2 pending 0x21b0ed0
GameCore::AI::CivKnowledge & CivKnowledge::operator=(const GameCore::AI::CivKnowledge &) {
    /* XP2 assembly
    0x21b0ed0: push   r15
    0x21b0ed2: push   r14
    0x21b0ed4: push   r13
    0x21b0ed6: push   r12
    0x21b0ed8: push   rbx
    0x21b0ed9: mov    r15,rsi
    0x21b0edc: mov    r14,rdi
    0x21b0edf: call   1eafe20 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0ee4: lea    r12,[r14+0x18]
    0x21b0ee8: lea    rbx,[r15+0x18]
    0x21b0eec: mov    r13d,0x40
    0x21b0ef2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b0f00: mov    rdi,r12
    0x21b0f03: mov    rsi,rbx
    0x21b0f06: call   1ea12c0 <GameCore::AI::ArmyKnowledge::operator=(GameCore::AI::ArmyKnowledge const&)@plt>
    0x21b0f0b: add    r12,0x18
    0x21b0f0f: add    rbx,0x18
    0x21b0f13: add    r13,0xffffffffffffffff
    0x21b0f17: jne    21b0f00
    0x21b0f19: lea    rdi,[r14+0x618]
    0x21b0f20: lea    rsi,[r15+0x618]
    0x21b0f27: call   1f61190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> const&)@plt>
    0x21b0f2c: lea    rdi,[r14+0x638]
    0x21b0f33: lea    rsi,[r15+0x638]
    0x21b0f3a: call   1e7d6b0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f3f: lea    rdi,[r14+0x650]
    0x21b0f46: lea    rsi,[r15+0x650]
    0x21b0f4d: call   1e3f120 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f52: lea    rdi,[r14+0x668]
    0x21b0f59: lea    rsi,[r15+0x668]
    0x21b0f60: call   1e2ffa0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f65: lea    rdi,[r14+0x680]
    0x21b0f6c: lea    rsi,[r15+0x680]
    0x21b0f73: call   1ed9710 <GameCore::AI::TradeKnowledge::operator=(GameCore::AI::TradeKnowledge const&)@plt>
    0x21b0f78: mov    eax,DWORD PTR [r15+0x6e8]
    0x21b0f7f: mov    DWORD PTR [r14+0x6e8],eax
    0x21b0f86: lea    rdi,[r14+0x6f0]
    0x21b0f8d: lea    rsi,[r15+0x6f0]
    0x21b0f94: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f99: lea    rdi,[r14+0x708]
    0x21b0fa0: add    r15,0x708
    0x21b0fa7: mov    rsi,r15
    0x21b0faa: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0faf: mov    rax,r14
    0x21b0fb2: pop    rbx
    0x21b0fb3: pop    r12
    0x21b0fb5: pop    r13
    0x21b0fb7: pop    r14
    0x21b0fb9: pop    r15
    0x21b0fbb: ret
    */
    xp2::unimplemented(0x21b0ed0);
}

// XP2 pending 0x21d6870
const GameCore::AI::TradeKnowledge & CivKnowledge::GetTradeKnowledge() const {
    /* XP2 assembly
    0x21d6870: lea    rax,[rdi+0x680]
    0x21d6877: ret
    */
    xp2::unimplemented(0x21d6870);
}

// XP2 pending 0x2004570
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, unsigned int num) {
    /* XP2 assembly
    0x2004570: mov    DWORD PTR [rdi],esi
    0x2004572: mov    DWORD PTR [rdi+0x4],edx
    0x2004575: add    rdi,0x8
    0x2004579: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x2004570);
}

// XP2 pending 0x20045e0
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location) {
    /* XP2 assembly
    0x20045e0: mov    DWORD PTR [rdi],esi
    0x20045e2: mov    DWORD PTR [rdi+0x4],0x1
    0x20045e9: add    rdi,0x8
    0x20045ed: mov    rsi,rdx
    0x20045f0: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x20045e0);
}

// XP2 pending 0x20086c0
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(CivKnowledge::ArmyUnitInfo &&) {
    /* XP2 assembly
    0x20086c0: mov    rax,QWORD PTR [rsi]
    0x20086c3: mov    QWORD PTR [rdi],rax
    0x20086c6: add    rdi,0x8
    0x20086ca: add    rsi,0x8
    0x20086ce: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x20086c0);
}

// XP2 pending 0x216fc90
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(const CivKnowledge::ArmyUnitInfo &) {
    /* XP2 assembly
    0x216fc90: mov    rax,QWORD PTR [rsi]
    0x216fc93: mov    QWORD PTR [rdi],rax
    0x216fc96: add    rdi,0x8
    0x216fc9a: add    rsi,0x8
    0x216fc9e: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x216fc90);
}

} // namespace xp2::GameCore::AI
