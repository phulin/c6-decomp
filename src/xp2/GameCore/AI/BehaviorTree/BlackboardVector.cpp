#include "xp2/GameCore/AI/BehaviorTree/BlackboardVector.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26c4cd0
BlackboardVector<xp2::Type<"FixedPointT<8>">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4cd0: push   rbx
    0x26c4cd1: mov    rbx,rdi
    0x26c4cd4: call   1f96b10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4cd9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4ce0: pop    rbx
    0x26c4ce1: ret
    */
    xp2::unimplemented(0x26c4cd0);
}

// XP2 pending 0x26c4db0
BlackboardVector<xp2::Type<"FixedPointT<8>">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4db0: jmp    1ef7200 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4db0);
}

// XP2 pending 0x26c4ef0
void BlackboardVector<xp2::Type<"FixedPointT<8>">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ef0: jmp    1f7b830 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4ef0);
}

// XP2 pending 0x26c5040
void BlackboardVector<xp2::Type<"FixedPointT<8>">>::clear() {
    /* XP2 assembly
    0x26c5040: push   rbx
    0x26c5041: mov    rbx,rdi
    0x26c5044: call   1f68ee0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5049: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5050: pop    rbx
    0x26c5051: ret
    */
    xp2::unimplemented(0x26c5040);
}

// XP2 pending 0x26c58a0
xp2::Type<"FixedPointT<8>"> & BlackboardVector<xp2::Type<"FixedPointT<8>">>::emplace() {
    /* XP2 assembly
    0x26c58a0: push   r14
    0x26c58a2: push   rbx
    0x26c58a3: push   rax
    0x26c58a4: mov    rbx,rdi
    0x26c58a7: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c58ab: test   rsi,rsi
    0x26c58ae: js     26c58d0
    0x26c58b0: mov    rdi,rbx
    0x26c58b3: call   1f27750 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c58b8: mov    r14,rax
    0x26c58bb: mov    rdi,r14
    0x26c58be: call   1e18c70 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::NextUnused() const@plt>
    0x26c58c3: mov    DWORD PTR [rbx+0x18],eax
    0x26c58c6: mov    rdi,r14
    0x26c58c9: call   1e31ec0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Reset()@plt>
    0x26c58ce: jmp    26c58db
    0x26c58d0: mov    rdi,rbx
    0x26c58d3: call   1ec3ec0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c58d8: mov    r14,rax
    0x26c58db: mov    rdi,r14
    0x26c58de: add    rsp,0x8
    0x26c58e2: pop    rbx
    0x26c58e3: pop    r14
    0x26c58e5: jmp    1e9fea0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Data()@plt>
    */
    xp2::unimplemented(0x26c58a0);
}

// XP2 pending 0x26cdfd0
void BlackboardVector<xp2::Type<"FixedPointT<8>">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"FixedPointT<8>">> & writeTo) {
    /* XP2 assembly
    0x26cdfd0: push   r14
    0x26cdfd2: push   rbx
    0x26cdfd3: push   rax
    0x26cdfd4: mov    rbx,rsi
    0x26cdfd7: mov    r14,rdi
    0x26cdfda: lea    rsi,[rsp+0x4]
    0x26cdfdf: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdfe4: mov    rdi,r14
    0x26cdfe7: mov    rsi,rbx
    0x26cdfea: call   1f23fe0 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cdfef: add    rbx,0x18
    0x26cdff3: mov    rdi,r14
    0x26cdff6: mov    rsi,rbx
    0x26cdff9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdffe: add    rsp,0x8
    0x26ce002: pop    rbx
    0x26ce003: pop    r14
    0x26ce005: ret
    */
    xp2::unimplemented(0x26cdfd0);
}

// XP2 pending 0x26cf8a0
void BlackboardVector<xp2::Type<"FixedPointT<8>">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"FixedPointT<8>">> & readFrom) {
    /* XP2 assembly
    0x26cf8a0: push   r14
    0x26cf8a2: push   rbx
    0x26cf8a3: push   rax
    0x26cf8a4: mov    rbx,rsi
    0x26cf8a7: mov    r14,rdi
    0x26cf8aa: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf8b2: lea    rsi,[rsp+0x4]
    0x26cf8b7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf8bc: mov    rdi,r14
    0x26cf8bf: mov    rsi,rbx
    0x26cf8c2: call   1edea00 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cf8c7: add    rbx,0x18
    0x26cf8cb: mov    rdi,r14
    0x26cf8ce: mov    rsi,rbx
    0x26cf8d1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf8d6: add    rsp,0x8
    0x26cf8da: pop    rbx
    0x26cf8db: pop    r14
    0x26cf8dd: ret
    */
    xp2::unimplemented(0x26cf8a0);
}

// XP2 pending 0x26e2ac0
int BlackboardVector<xp2::Type<"FixedPointT<8>">>::emplace(const xp2::Type<"FixedPointT<8>"> & val) {
    /* XP2 assembly
    0x26e2ac0: push   r15
    0x26e2ac2: push   r14
    0x26e2ac4: push   r12
    0x26e2ac6: push   rbx
    0x26e2ac7: push   rax
    0x26e2ac8: mov    r14,rsi
    0x26e2acb: mov    r15,rdi
    0x26e2ace: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e2ad2: test   rbx,rbx
    0x26e2ad5: js     26e2b0b
    0x26e2ad7: mov    rsi,rbx
    0x26e2ada: call   1f27750 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e2adf: mov    r12,rax
    0x26e2ae2: mov    rdi,r12
    0x26e2ae5: call   1e18c70 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::NextUnused() const@plt>
    0x26e2aea: mov    DWORD PTR [r15+0x18],eax
    0x26e2aee: mov    rdi,r12
    0x26e2af1: call   1e31ec0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Reset()@plt>
    0x26e2af6: mov    rdi,r12
    0x26e2af9: call   1e9fea0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Data()@plt>
    0x26e2afe: mov    rdi,rax
    0x26e2b01: mov    rsi,r14
    0x26e2b04: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26e2b09: jmp    26e2b30
    0x26e2b0b: call   1ec3ec0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2b10: mov    rdi,rax
    0x26e2b13: call   1e9fea0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Data()@plt>
    0x26e2b18: mov    rdi,rax
    0x26e2b1b: mov    rsi,r14
    0x26e2b1e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26e2b23: mov    rdi,r15
    0x26e2b26: call   1f90770 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e2b2b: mov    ebx,eax
    0x26e2b2d: add    ebx,0xffffffff
    0x26e2b30: mov    eax,ebx
    0x26e2b32: add    rsp,0x8
    0x26e2b36: pop    rbx
    0x26e2b37: pop    r12
    0x26e2b39: pop    r14
    0x26e2b3b: pop    r15
    0x26e2b3d: ret
    */
    xp2::unimplemented(0x26e2ac0);
}

// XP2 pending 0x26e2b40
const xp2::Type<"FixedPointT<8>"> & BlackboardVector<xp2::Type<"FixedPointT<8>">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2b40: push   rax
    0x26e2b41: movsxd rsi,esi
    0x26e2b44: call   1ecf830 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2b49: mov    rdi,rax
    0x26e2b4c: pop    rax
    0x26e2b4d: jmp    1e61d40 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Data() const@plt>
    */
    xp2::unimplemented(0x26e2b40);
}

// XP2 pending 0x26e3f20
xp2::Type<"FixedPointT<8>"> & BlackboardVector<xp2::Type<"FixedPointT<8>">>::operator[](int index) {
    /* XP2 assembly
    0x26e3f20: push   rax
    0x26e3f21: movsxd rsi,esi
    0x26e3f24: call   1f27750 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f29: mov    rdi,rax
    0x26e3f2c: pop    rax
    0x26e3f2d: jmp    1e9fea0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Data()@plt>
    */
    xp2::unimplemented(0x26e3f20);
}

// XP2 pending 0x26e7510
BlackboardVector<xp2::Type<"FixedPointT<8>">> & BlackboardVector<xp2::Type<"FixedPointT<8>">>::operator=(const BlackboardVector<xp2::Type<"FixedPointT<8>">> &) {
    /* XP2 assembly
    0x26e7510: push   r14
    0x26e7512: push   rbx
    0x26e7513: push   rax
    0x26e7514: mov    r14,rsi
    0x26e7517: mov    rbx,rdi
    0x26e751a: call   1f1d660 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e751f: mov    eax,DWORD PTR [r14+0x18]
    0x26e7523: mov    DWORD PTR [rbx+0x18],eax
    0x26e7526: mov    rax,rbx
    0x26e7529: add    rsp,0x8
    0x26e752d: pop    rbx
    0x26e752e: pop    r14
    0x26e7530: ret
    */
    xp2::unimplemented(0x26e7510);
}

// XP2 pending 0x26c4c50
BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c50: push   rbx
    0x26c4c51: mov    rbx,rdi
    0x26c4c54: call   1ee25e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c59: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c60: pop    rbx
    0x26c4c61: ret
    */
    xp2::unimplemented(0x26c4c50);
}

// XP2 pending 0x26c4df0
BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4df0: jmp    1e95c30 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4df0);
}

// XP2 pending 0x26c4eb0
void BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4eb0: jmp    1fb0740 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4eb0);
}

// XP2 pending 0x26c4fc0
void BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::clear() {
    /* XP2 assembly
    0x26c4fc0: push   rbx
    0x26c4fc1: mov    rbx,rdi
    0x26c4fc4: call   1f36dc0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4fc9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4fd0: pop    rbx
    0x26c4fd1: ret
    */
    xp2::unimplemented(0x26c4fc0);
}

// XP2 pending 0x26c55c0
GameCore::PlotCoord & BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::emplace() {
    /* XP2 assembly
    0x26c55c0: push   r14
    0x26c55c2: push   rbx
    0x26c55c3: push   rax
    0x26c55c4: mov    rbx,rdi
    0x26c55c7: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c55cb: test   rsi,rsi
    0x26c55ce: js     26c55f0
    0x26c55d0: mov    rdi,rbx
    0x26c55d3: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c55d8: mov    r14,rax
    0x26c55db: mov    rdi,r14
    0x26c55de: call   1f726c0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::NextUnused() const@plt>
    0x26c55e3: mov    DWORD PTR [rbx+0x18],eax
    0x26c55e6: mov    rdi,r14
    0x26c55e9: call   1f7ffa0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Reset()@plt>
    0x26c55ee: jmp    26c55fb
    0x26c55f0: mov    rdi,rbx
    0x26c55f3: call   1efffe0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c55f8: mov    r14,rax
    0x26c55fb: mov    rdi,r14
    0x26c55fe: add    rsp,0x8
    0x26c5602: pop    rbx
    0x26c5603: pop    r14
    0x26c5605: jmp    1f9d5f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data()@plt>
    */
    xp2::unimplemented(0x26c55c0);
}

// XP2 pending 0x26cdad0
void BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"GameCore::PlotCoord">> & writeTo) {
    /* XP2 assembly
    0x26cdad0: push   r14
    0x26cdad2: push   rbx
    0x26cdad3: push   rax
    0x26cdad4: mov    rbx,rsi
    0x26cdad7: mov    r14,rdi
    0x26cdada: lea    rsi,[rsp+0x4]
    0x26cdadf: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdae4: mov    rdi,r14
    0x26cdae7: mov    rsi,rbx
    0x26cdaea: call   1f49180 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cdaef: add    rbx,0x18
    0x26cdaf3: mov    rdi,r14
    0x26cdaf6: mov    rsi,rbx
    0x26cdaf9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdafe: add    rsp,0x8
    0x26cdb02: pop    rbx
    0x26cdb03: pop    r14
    0x26cdb05: ret
    */
    xp2::unimplemented(0x26cdad0);
}

// XP2 pending 0x26cef80
void BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"GameCore::PlotCoord">> & readFrom) {
    /* XP2 assembly
    0x26cef80: push   r14
    0x26cef82: push   rbx
    0x26cef83: push   rax
    0x26cef84: mov    rbx,rsi
    0x26cef87: mov    r14,rdi
    0x26cef8a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cef92: lea    rsi,[rsp+0x4]
    0x26cef97: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cef9c: mov    rdi,r14
    0x26cef9f: mov    rsi,rbx
    0x26cefa2: call   1ef4dc0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cefa7: add    rbx,0x18
    0x26cefab: mov    rdi,r14
    0x26cefae: mov    rsi,rbx
    0x26cefb1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cefb6: add    rsp,0x8
    0x26cefba: pop    rbx
    0x26cefbb: pop    r14
    0x26cefbd: ret
    */
    xp2::unimplemented(0x26cef80);
}

// XP2 pending 0x26d50f0
size_t BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::size() const {
    /* XP2 assembly
    0x26d50f0: push   rax
    0x26d50f1: call   1e29ed0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d50f6: mov    eax,eax
    0x26d50f8: pop    rcx
    0x26d50f9: ret
    */
    xp2::unimplemented(0x26d50f0);
}

// XP2 pending 0x26d5100
GameCore::PlotCoord & BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::at(int index) {
    /* XP2 assembly
    0x26d5100: push   rax
    0x26d5101: movsxd rsi,esi
    0x26d5104: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d5109: mov    rdi,rax
    0x26d510c: pop    rax
    0x26d510d: jmp    1f9d5f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data()@plt>
    */
    xp2::unimplemented(0x26d5100);
}

// XP2 pending 0x26e2740
int BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::emplace(const GameCore::PlotCoord & val) {
    /* XP2 assembly
    0x26e2740: push   r15
    0x26e2742: push   r14
    0x26e2744: push   r12
    0x26e2746: push   rbx
    0x26e2747: push   rax
    0x26e2748: mov    r14,rsi
    0x26e274b: mov    r15,rdi
    0x26e274e: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e2752: test   rbx,rbx
    0x26e2755: js     26e2786
    0x26e2757: mov    rsi,rbx
    0x26e275a: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e275f: mov    r12,rax
    0x26e2762: mov    rdi,r12
    0x26e2765: call   1f726c0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::NextUnused() const@plt>
    0x26e276a: mov    DWORD PTR [r15+0x18],eax
    0x26e276e: mov    rdi,r12
    0x26e2771: call   1f7ffa0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Reset()@plt>
    0x26e2776: mov    rdi,r12
    0x26e2779: call   1f9d5f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data()@plt>
    0x26e277e: mov    rcx,QWORD PTR [r14]
    0x26e2781: mov    QWORD PTR [rax],rcx
    0x26e2784: jmp    26e27a6
    0x26e2786: call   1efffe0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e278b: mov    rdi,rax
    0x26e278e: call   1f9d5f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data()@plt>
    0x26e2793: mov    rcx,QWORD PTR [r14]
    0x26e2796: mov    QWORD PTR [rax],rcx
    0x26e2799: mov    rdi,r15
    0x26e279c: call   1e29ed0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e27a1: mov    ebx,eax
    0x26e27a3: add    ebx,0xffffffff
    0x26e27a6: mov    eax,ebx
    0x26e27a8: add    rsp,0x8
    0x26e27ac: pop    rbx
    0x26e27ad: pop    r12
    0x26e27af: pop    r14
    0x26e27b1: pop    r15
    0x26e27b3: ret
    */
    xp2::unimplemented(0x26e2740);
}

// XP2 pending 0x26e27c0
const GameCore::PlotCoord & BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::operator[](int index) const {
    /* XP2 assembly
    0x26e27c0: push   rax
    0x26e27c1: movsxd rsi,esi
    0x26e27c4: call   1ef5520 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e27c9: mov    rdi,rax
    0x26e27cc: pop    rax
    0x26e27cd: jmp    1f8c1d0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data() const@plt>
    */
    xp2::unimplemented(0x26e27c0);
}

// XP2 pending 0x26e3f60
GameCore::PlotCoord & BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::operator[](int index) {
    /* XP2 assembly
    0x26e3f60: push   rax
    0x26e3f61: movsxd rsi,esi
    0x26e3f64: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f69: mov    rdi,rax
    0x26e3f6c: pop    rax
    0x26e3f6d: jmp    1f9d5f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data()@plt>
    */
    xp2::unimplemented(0x26e3f60);
}

// XP2 pending 0x26e7450
BlackboardVector<xp2::Type<"GameCore::PlotCoord">> & BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::operator=(const BlackboardVector<xp2::Type<"GameCore::PlotCoord">> &) {
    /* XP2 assembly
    0x26e7450: push   r14
    0x26e7452: push   rbx
    0x26e7453: push   rax
    0x26e7454: mov    r14,rsi
    0x26e7457: mov    rbx,rdi
    0x26e745a: call   1ec96c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e745f: mov    eax,DWORD PTR [r14+0x18]
    0x26e7463: mov    DWORD PTR [rbx+0x18],eax
    0x26e7466: mov    rax,rbx
    0x26e7469: add    rsp,0x8
    0x26e746d: pop    rbx
    0x26e746e: pop    r14
    0x26e7470: ret
    */
    xp2::unimplemented(0x26e7450);
}

// XP2 pending 0x26f0650
void BlackboardVector<xp2::Type<"GameCore::PlotCoord">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0650: push   rbp
    0x26f0651: push   r14
    0x26f0653: push   rbx
    0x26f0654: mov    ebp,esi
    0x26f0656: mov    rbx,rdi
    0x26f0659: call   1e29ed0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f065e: cmp    eax,ebp
    0x26f0660: jbe    26f0696
    0x26f0662: mov    r14d,ebp
    0x26f0665: mov    rdi,rbx
    0x26f0668: mov    rsi,r14
    0x26f066b: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0670: mov    rdi,rax
    0x26f0673: call   1f726c0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::NextUnused() const@plt>
    0x26f0678: cmp    eax,0xffffffff
    0x26f067b: jne    26f0696
    0x26f067d: mov    rdi,rbx
    0x26f0680: mov    rsi,r14
    0x26f0683: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0688: mov    esi,DWORD PTR [rbx+0x18]
    0x26f068b: mov    rdi,rax
    0x26f068e: call   1e9b4e0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Uninitialize(int)@plt>
    0x26f0693: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0696: pop    rbx
    0x26f0697: pop    r14
    0x26f0699: pop    rbp
    0x26f069a: ret
    */
    xp2::unimplemented(0x26f0650);
}

// XP2 pending 0x26c4c70
BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c70: push   rbx
    0x26c4c71: mov    rbx,rdi
    0x26c4c74: call   1e89db0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c79: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c80: pop    rbx
    0x26c4c81: ret
    */
    xp2::unimplemented(0x26c4c70);
}

// XP2 pending 0x26c4de0
BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4de0: jmp    1ea66e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4de0);
}

// XP2 pending 0x26c4ec0
void BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ec0: jmp    1f28ad0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4ec0);
}

// XP2 pending 0x26c4fe0
void BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::clear() {
    /* XP2 assembly
    0x26c4fe0: push   rbx
    0x26c4fe1: mov    rbx,rdi
    0x26c4fe4: call   1e95f50 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4fe9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4ff0: pop    rbx
    0x26c4ff1: ret
    */
    xp2::unimplemented(0x26c4fe0);
}

// XP2 pending 0x26c5630
xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::emplace() {
    /* XP2 assembly
    0x26c5630: push   r14
    0x26c5632: push   rbx
    0x26c5633: push   rax
    0x26c5634: mov    rbx,rdi
    0x26c5637: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c563b: test   rsi,rsi
    0x26c563e: js     26c5660
    0x26c5640: mov    rdi,rbx
    0x26c5643: call   1eea310 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5648: mov    r14,rax
    0x26c564b: mov    rdi,r14
    0x26c564e: call   1eb68c0 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::NextUnused() const@plt>
    0x26c5653: mov    DWORD PTR [rbx+0x18],eax
    0x26c5656: mov    rdi,r14
    0x26c5659: call   1e61120 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Reset()@plt>
    0x26c565e: jmp    26c566b
    0x26c5660: mov    rdi,rbx
    0x26c5663: call   1ef57b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c5668: mov    r14,rax
    0x26c566b: mov    rdi,r14
    0x26c566e: add    rsp,0x8
    0x26c5672: pop    rbx
    0x26c5673: pop    r14
    0x26c5675: jmp    1ef5e30 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Data()@plt>
    */
    xp2::unimplemented(0x26c5630);
}

// XP2 pending 0x26cdc10
void BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & writeTo) {
    /* XP2 assembly
    0x26cdc10: push   r14
    0x26cdc12: push   rbx
    0x26cdc13: push   rax
    0x26cdc14: mov    rbx,rsi
    0x26cdc17: mov    r14,rdi
    0x26cdc1a: lea    rsi,[rsp+0x4]
    0x26cdc1f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdc24: mov    rdi,r14
    0x26cdc27: mov    rsi,rbx
    0x26cdc2a: call   1eccef0 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cdc2f: add    rbx,0x18
    0x26cdc33: mov    rdi,r14
    0x26cdc36: mov    rsi,rbx
    0x26cdc39: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdc3e: add    rsp,0x8
    0x26cdc42: pop    rbx
    0x26cdc43: pop    r14
    0x26cdc45: ret
    */
    xp2::unimplemented(0x26cdc10);
}

// XP2 pending 0x26cf140
void BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & readFrom) {
    /* XP2 assembly
    0x26cf140: push   r14
    0x26cf142: push   rbx
    0x26cf143: push   rax
    0x26cf144: mov    rbx,rsi
    0x26cf147: mov    r14,rdi
    0x26cf14a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf152: lea    rsi,[rsp+0x4]
    0x26cf157: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf15c: mov    rdi,r14
    0x26cf15f: mov    rsi,rbx
    0x26cf162: call   1e53810 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cf167: add    rbx,0x18
    0x26cf16b: mov    rdi,r14
    0x26cf16e: mov    rsi,rbx
    0x26cf171: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf176: add    rsp,0x8
    0x26cf17a: pop    rbx
    0x26cf17b: pop    r14
    0x26cf17d: ret
    */
    xp2::unimplemented(0x26cf140);
}

// XP2 pending 0x26e2820
int BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::emplace(const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & val) {
    /* XP2 assembly
    0x26e2820: push   r15
    0x26e2822: push   r14
    0x26e2824: push   r12
    0x26e2826: push   rbx
    0x26e2827: push   rax
    0x26e2828: mov    r14,rsi
    0x26e282b: mov    r15,rdi
    0x26e282e: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e2832: test   rbx,rbx
    0x26e2835: js     26e286b
    0x26e2837: mov    rsi,rbx
    0x26e283a: call   1eea310 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e283f: mov    r12,rax
    0x26e2842: mov    rdi,r12
    0x26e2845: call   1eb68c0 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::NextUnused() const@plt>
    0x26e284a: mov    DWORD PTR [r15+0x18],eax
    0x26e284e: mov    rdi,r12
    0x26e2851: call   1e61120 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Reset()@plt>
    0x26e2856: mov    rdi,r12
    0x26e2859: call   1ef5e30 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Data()@plt>
    0x26e285e: mov    rdi,rax
    0x26e2861: mov    rsi,r14
    0x26e2864: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e2869: jmp    26e2890
    0x26e286b: call   1ef57b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2870: mov    rdi,rax
    0x26e2873: call   1ef5e30 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Data()@plt>
    0x26e2878: mov    rdi,rax
    0x26e287b: mov    rsi,r14
    0x26e287e: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e2883: mov    rdi,r15
    0x26e2886: call   1f15fd0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e288b: mov    ebx,eax
    0x26e288d: add    ebx,0xffffffff
    0x26e2890: mov    eax,ebx
    0x26e2892: add    rsp,0x8
    0x26e2896: pop    rbx
    0x26e2897: pop    r12
    0x26e2899: pop    r14
    0x26e289b: pop    r15
    0x26e289d: ret
    */
    xp2::unimplemented(0x26e2820);
}

// XP2 pending 0x26e28a0
const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::operator[](int index) const {
    /* XP2 assembly
    0x26e28a0: push   rax
    0x26e28a1: movsxd rsi,esi
    0x26e28a4: call   1f12550 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e28a9: mov    rdi,rax
    0x26e28ac: pop    rax
    0x26e28ad: jmp    1f46e80 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Data() const@plt>
    */
    xp2::unimplemented(0x26e28a0);
}

// XP2 pending 0x26e3f80
xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::operator[](int index) {
    /* XP2 assembly
    0x26e3f80: push   rax
    0x26e3f81: movsxd rsi,esi
    0x26e3f84: call   1eea310 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f89: mov    rdi,rax
    0x26e3f8c: pop    rax
    0x26e3f8d: jmp    1ef5e30 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Data()@plt>
    */
    xp2::unimplemented(0x26e3f80);
}

// XP2 pending 0x26e7480
BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::operator=(const BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> &) {
    /* XP2 assembly
    0x26e7480: push   r14
    0x26e7482: push   rbx
    0x26e7483: push   rax
    0x26e7484: mov    r14,rsi
    0x26e7487: mov    rbx,rdi
    0x26e748a: call   1f6b1f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e748f: mov    eax,DWORD PTR [r14+0x18]
    0x26e7493: mov    DWORD PTR [rbx+0x18],eax
    0x26e7496: mov    rax,rbx
    0x26e7499: add    rsp,0x8
    0x26e749d: pop    rbx
    0x26e749e: pop    r14
    0x26e74a0: ret
    */
    xp2::unimplemented(0x26e7480);
}

// XP2 pending 0x26c4bf0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4bf0: push   rbx
    0x26c4bf1: mov    rbx,rdi
    0x26c4bf4: call   1ed57c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4bf9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c00: pop    rbx
    0x26c4c01: ret
    */
    xp2::unimplemented(0x26c4bf0);
}

// XP2 pending 0x26c4e20
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e20: jmp    1eb6d70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4e20);
}

// XP2 pending 0x26c4e80
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e80: jmp    1eaf680 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4e80);
}

// XP2 pending 0x26c4f60
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::clear() {
    /* XP2 assembly
    0x26c4f60: push   rbx
    0x26c4f61: mov    rbx,rdi
    0x26c4f64: call   1f0bfc0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f69: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f70: pop    rbx
    0x26c4f71: ret
    */
    xp2::unimplemented(0x26c4f60);
}

// XP2 pending 0x26c5480
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace() {
    /* XP2 assembly
    0x26c5480: push   r14
    0x26c5482: push   rbx
    0x26c5483: push   rax
    0x26c5484: mov    rbx,rdi
    0x26c5487: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c548b: test   rsi,rsi
    0x26c548e: js     26c54b0
    0x26c5490: mov    rdi,rbx
    0x26c5493: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5498: mov    r14,rax
    0x26c549b: mov    rdi,r14
    0x26c549e: call   1e47280 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26c54a3: mov    DWORD PTR [rbx+0x18],eax
    0x26c54a6: mov    rdi,r14
    0x26c54a9: call   1f12300 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26c54ae: jmp    26c54bb
    0x26c54b0: mov    rdi,rbx
    0x26c54b3: call   1f59c20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c54b8: mov    r14,rax
    0x26c54bb: mov    rdi,r14
    0x26c54be: add    rsp,0x8
    0x26c54c2: pop    rbx
    0x26c54c3: pop    r14
    0x26c54c5: jmp    1fae110 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26c5480);
}

// XP2 pending 0x26cd710
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cd710: push   r14
    0x26cd712: push   rbx
    0x26cd713: push   rax
    0x26cd714: mov    rbx,rsi
    0x26cd717: mov    r14,rdi
    0x26cd71a: lea    rsi,[rsp+0x4]
    0x26cd71f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd724: mov    rdi,r14
    0x26cd727: mov    rsi,rbx
    0x26cd72a: call   1f0c800 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd72f: add    rbx,0x18
    0x26cd733: mov    rdi,r14
    0x26cd736: mov    rsi,rbx
    0x26cd739: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd73e: add    rsp,0x8
    0x26cd742: pop    rbx
    0x26cd743: pop    r14
    0x26cd745: ret
    */
    xp2::unimplemented(0x26cd710);
}

// XP2 pending 0x26ce930
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26ce930: push   r14
    0x26ce932: push   rbx
    0x26ce933: push   rax
    0x26ce934: mov    rbx,rsi
    0x26ce937: mov    r14,rdi
    0x26ce93a: mov    DWORD PTR [rsp+0x4],0x1
    0x26ce942: lea    rsi,[rsp+0x4]
    0x26ce947: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce94c: mov    rdi,r14
    0x26ce94f: mov    rsi,rbx
    0x26ce952: call   1ed5c40 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26ce957: add    rbx,0x18
    0x26ce95b: mov    rdi,r14
    0x26ce95e: mov    rsi,rbx
    0x26ce961: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce966: add    rsp,0x8
    0x26ce96a: pop    rbx
    0x26ce96b: pop    r14
    0x26ce96d: ret
    */
    xp2::unimplemented(0x26ce930);
}

// XP2 pending 0x26d7e50
size_t BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d7e50: push   rax
    0x26d7e51: call   1f09820 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d7e56: mov    eax,eax
    0x26d7e58: pop    rcx
    0x26d7e59: ret
    */
    xp2::unimplemented(0x26d7e50);
}

// XP2 pending 0x26d7e60
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d7e60: push   rax
    0x26d7e61: movsxd rsi,esi
    0x26d7e64: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d7e69: mov    rdi,rax
    0x26d7e6c: pop    rax
    0x26d7e6d: jmp    1fae110 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26d7e60);
}

// XP2 pending 0x26e24a0
int BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & val) {
    /* XP2 assembly
    0x26e24a0: push   r15
    0x26e24a2: push   r14
    0x26e24a4: push   r12
    0x26e24a6: push   rbx
    0x26e24a7: push   rax
    0x26e24a8: mov    r14,rsi
    0x26e24ab: mov    r15,rdi
    0x26e24ae: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e24b2: test   rbx,rbx
    0x26e24b5: js     26e24eb
    0x26e24b7: mov    rsi,rbx
    0x26e24ba: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e24bf: mov    r12,rax
    0x26e24c2: mov    rdi,r12
    0x26e24c5: call   1e47280 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26e24ca: mov    DWORD PTR [r15+0x18],eax
    0x26e24ce: mov    rdi,r12
    0x26e24d1: call   1f12300 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26e24d6: mov    rdi,r12
    0x26e24d9: call   1fae110 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e24de: mov    rdi,rax
    0x26e24e1: mov    rsi,r14
    0x26e24e4: call   1ef4ee0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e24e9: jmp    26e2510
    0x26e24eb: call   1f59c20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e24f0: mov    rdi,rax
    0x26e24f3: call   1fae110 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e24f8: mov    rdi,rax
    0x26e24fb: mov    rsi,r14
    0x26e24fe: call   1ef4ee0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2503: mov    rdi,r15
    0x26e2506: call   1f09820 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e250b: mov    ebx,eax
    0x26e250d: add    ebx,0xffffffff
    0x26e2510: mov    eax,ebx
    0x26e2512: add    rsp,0x8
    0x26e2516: pop    rbx
    0x26e2517: pop    r12
    0x26e2519: pop    r14
    0x26e251b: pop    r15
    0x26e251d: ret
    */
    xp2::unimplemented(0x26e24a0);
}

// XP2 pending 0x26e2520
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2520: push   rax
    0x26e2521: movsxd rsi,esi
    0x26e2524: call   1eaf9c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2529: mov    rdi,rax
    0x26e252c: call   1e753b0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2531: pop    rcx
    0x26e2532: ret
    */
    xp2::unimplemented(0x26e2520);
}

// XP2 pending 0x26e3ee0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) {
    /* XP2 assembly
    0x26e3ee0: push   rax
    0x26e3ee1: movsxd rsi,esi
    0x26e3ee4: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3ee9: mov    rdi,rax
    0x26e3eec: pop    rax
    0x26e3eed: jmp    1fae110 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26e3ee0);
}

// XP2 pending 0x26e73c0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26e73c0: push   r14
    0x26e73c2: push   rbx
    0x26e73c3: push   rax
    0x26e73c4: mov    r14,rsi
    0x26e73c7: mov    rbx,rdi
    0x26e73ca: call   1f3c760 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e73cf: mov    eax,DWORD PTR [r14+0x18]
    0x26e73d3: mov    DWORD PTR [rbx+0x18],eax
    0x26e73d6: mov    rax,rbx
    0x26e73d9: add    rsp,0x8
    0x26e73dd: pop    rbx
    0x26e73de: pop    r14
    0x26e73e0: ret
    */
    xp2::unimplemented(0x26e73c0);
}

// XP2 pending 0x26f07f0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f07f0: push   rbp
    0x26f07f1: push   r14
    0x26f07f3: push   rbx
    0x26f07f4: mov    ebp,esi
    0x26f07f6: mov    rbx,rdi
    0x26f07f9: call   1f09820 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f07fe: cmp    eax,ebp
    0x26f0800: jbe    26f0836
    0x26f0802: mov    r14d,ebp
    0x26f0805: mov    rdi,rbx
    0x26f0808: mov    rsi,r14
    0x26f080b: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0810: mov    rdi,rax
    0x26f0813: call   1e47280 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26f0818: cmp    eax,0xffffffff
    0x26f081b: jne    26f0836
    0x26f081d: mov    rdi,rbx
    0x26f0820: mov    rsi,r14
    0x26f0823: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0828: mov    esi,DWORD PTR [rbx+0x18]
    0x26f082b: mov    rdi,rax
    0x26f082e: call   1eacb50 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Uninitialize(int)@plt>
    0x26f0833: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0836: pop    rbx
    0x26f0837: pop    r14
    0x26f0839: pop    rbp
    0x26f083a: ret
    */
    xp2::unimplemented(0x26f07f0);
}

// XP2 pending 0x26c4d10
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4d10: push   rbx
    0x26c4d11: mov    rbx,rdi
    0x26c4d14: call   1e89be0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4d19: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4d20: pop    rbx
    0x26c4d21: ret
    */
    xp2::unimplemented(0x26c4d10);
}

// XP2 pending 0x26c4d90
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4d90: jmp    1ef04f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4d90);
}

// XP2 pending 0x26c4f10
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4f10: jmp    1e898e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4f10);
}

// XP2 pending 0x26c5080
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::clear() {
    /* XP2 assembly
    0x26c5080: push   rbx
    0x26c5081: mov    rbx,rdi
    0x26c5084: call   1f13df0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5089: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5090: pop    rbx
    0x26c5091: ret
    */
    xp2::unimplemented(0x26c5080);
}

// XP2 pending 0x26c5ab0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace() {
    /* XP2 assembly
    0x26c5ab0: push   r14
    0x26c5ab2: push   rbx
    0x26c5ab3: push   rax
    0x26c5ab4: mov    rbx,rdi
    0x26c5ab7: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c5abb: test   rsi,rsi
    0x26c5abe: js     26c5ae0
    0x26c5ac0: mov    rdi,rbx
    0x26c5ac3: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5ac8: mov    r14,rax
    0x26c5acb: mov    rdi,r14
    0x26c5ace: call   1eba900 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26c5ad3: mov    DWORD PTR [rbx+0x18],eax
    0x26c5ad6: mov    rdi,r14
    0x26c5ad9: call   1f6d8a0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26c5ade: jmp    26c5aeb
    0x26c5ae0: mov    rdi,rbx
    0x26c5ae3: call   1f28c90 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c5ae8: mov    r14,rax
    0x26c5aeb: mov    rdi,r14
    0x26c5aee: add    rsp,0x8
    0x26c5af2: pop    rbx
    0x26c5af3: pop    r14
    0x26c5af5: jmp    1f36680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26c5ab0);
}

// XP2 pending 0x26ce250
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26ce250: push   r14
    0x26ce252: push   rbx
    0x26ce253: push   rax
    0x26ce254: mov    rbx,rsi
    0x26ce257: mov    r14,rdi
    0x26ce25a: lea    rsi,[rsp+0x4]
    0x26ce25f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce264: mov    rdi,r14
    0x26ce267: mov    rsi,rbx
    0x26ce26a: call   1e85280 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26ce26f: add    rbx,0x18
    0x26ce273: mov    rdi,r14
    0x26ce276: mov    rsi,rbx
    0x26ce279: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce27e: add    rsp,0x8
    0x26ce282: pop    rbx
    0x26ce283: pop    r14
    0x26ce285: ret
    */
    xp2::unimplemented(0x26ce250);
}

// XP2 pending 0x26cfd30
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cfd30: push   r14
    0x26cfd32: push   rbx
    0x26cfd33: push   rax
    0x26cfd34: mov    rbx,rsi
    0x26cfd37: mov    r14,rdi
    0x26cfd3a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cfd42: lea    rsi,[rsp+0x4]
    0x26cfd47: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfd4c: mov    rdi,r14
    0x26cfd4f: mov    rsi,rbx
    0x26cfd52: call   1f78750 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cfd57: add    rbx,0x18
    0x26cfd5b: mov    rdi,r14
    0x26cfd5e: mov    rsi,rbx
    0x26cfd61: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfd66: add    rsp,0x8
    0x26cfd6a: pop    rbx
    0x26cfd6b: pop    r14
    0x26cfd6d: ret
    */
    xp2::unimplemented(0x26cfd30);
}

// XP2 pending 0x26dcc30
size_t BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26dcc30: push   rax
    0x26dcc31: call   1e108e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcc36: mov    eax,eax
    0x26dcc38: pop    rcx
    0x26dcc39: ret
    */
    xp2::unimplemented(0x26dcc30);
}

// XP2 pending 0x26dcc40
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26dcc40: push   rax
    0x26dcc41: movsxd rsi,esi
    0x26dcc44: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcc49: mov    rdi,rax
    0x26dcc4c: pop    rax
    0x26dcc4d: jmp    1f36680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26dcc40);
}

// XP2 pending 0x26e2c80
int BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & val) {
    /* XP2 assembly
    0x26e2c80: push   r15
    0x26e2c82: push   r14
    0x26e2c84: push   r12
    0x26e2c86: push   rbx
    0x26e2c87: push   rax
    0x26e2c88: mov    r14,rsi
    0x26e2c8b: mov    r15,rdi
    0x26e2c8e: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e2c92: test   rbx,rbx
    0x26e2c95: js     26e2ccb
    0x26e2c97: mov    rsi,rbx
    0x26e2c9a: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e2c9f: mov    r12,rax
    0x26e2ca2: mov    rdi,r12
    0x26e2ca5: call   1eba900 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26e2caa: mov    DWORD PTR [r15+0x18],eax
    0x26e2cae: mov    rdi,r12
    0x26e2cb1: call   1f6d8a0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26e2cb6: mov    rdi,r12
    0x26e2cb9: call   1f36680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2cbe: mov    rdi,rax
    0x26e2cc1: mov    rsi,r14
    0x26e2cc4: call   1f40f00 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2cc9: jmp    26e2cf0
    0x26e2ccb: call   1f28c90 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2cd0: mov    rdi,rax
    0x26e2cd3: call   1f36680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2cd8: mov    rdi,rax
    0x26e2cdb: mov    rsi,r14
    0x26e2cde: call   1f40f00 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2ce3: mov    rdi,r15
    0x26e2ce6: call   1e108e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e2ceb: mov    ebx,eax
    0x26e2ced: add    ebx,0xffffffff
    0x26e2cf0: mov    eax,ebx
    0x26e2cf2: add    rsp,0x8
    0x26e2cf6: pop    rbx
    0x26e2cf7: pop    r12
    0x26e2cf9: pop    r14
    0x26e2cfb: pop    r15
    0x26e2cfd: ret
    */
    xp2::unimplemented(0x26e2c80);
}

// XP2 pending 0x26e2d00
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2d00: push   rax
    0x26e2d01: movsxd rsi,esi
    0x26e2d04: call   1e17680 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2d09: mov    rdi,rax
    0x26e2d0c: call   1e67900 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2d11: pop    rcx
    0x26e2d12: ret
    */
    xp2::unimplemented(0x26e2d00);
}

// XP2 pending 0x26e3fe0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) {
    /* XP2 assembly
    0x26e3fe0: push   rax
    0x26e3fe1: movsxd rsi,esi
    0x26e3fe4: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3fe9: mov    rdi,rax
    0x26e3fec: pop    rax
    0x26e3fed: jmp    1f36680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26e3fe0);
}

// XP2 pending 0x26e7570
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26e7570: push   r14
    0x26e7572: push   rbx
    0x26e7573: push   rax
    0x26e7574: mov    r14,rsi
    0x26e7577: mov    rbx,rdi
    0x26e757a: call   1fb7860 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e757f: mov    eax,DWORD PTR [r14+0x18]
    0x26e7583: mov    DWORD PTR [rbx+0x18],eax
    0x26e7586: mov    rax,rbx
    0x26e7589: add    rsp,0x8
    0x26e758d: pop    rbx
    0x26e758e: pop    r14
    0x26e7590: ret
    */
    xp2::unimplemented(0x26e7570);
}

// XP2 pending 0x26f09e0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f09e0: push   rbp
    0x26f09e1: push   r14
    0x26f09e3: push   rbx
    0x26f09e4: mov    ebp,esi
    0x26f09e6: mov    rbx,rdi
    0x26f09e9: call   1e108e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f09ee: cmp    eax,ebp
    0x26f09f0: jbe    26f0a26
    0x26f09f2: mov    r14d,ebp
    0x26f09f5: mov    rdi,rbx
    0x26f09f8: mov    rsi,r14
    0x26f09fb: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0a00: mov    rdi,rax
    0x26f0a03: call   1eba900 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26f0a08: cmp    eax,0xffffffff
    0x26f0a0b: jne    26f0a26
    0x26f0a0d: mov    rdi,rbx
    0x26f0a10: mov    rsi,r14
    0x26f0a13: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0a18: mov    esi,DWORD PTR [rbx+0x18]
    0x26f0a1b: mov    rdi,rax
    0x26f0a1e: call   1f5e720 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Uninitialize(int)@plt>
    0x26f0a23: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0a26: pop    rbx
    0x26f0a27: pop    r14
    0x26f0a29: pop    rbp
    0x26f0a2a: ret
    */
    xp2::unimplemented(0x26f09e0);
}

// XP2 pending 0x26c4cf0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4cf0: push   rbx
    0x26c4cf1: mov    rbx,rdi
    0x26c4cf4: call   1ed1c40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4cf9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4d00: pop    rbx
    0x26c4d01: ret
    */
    xp2::unimplemented(0x26c4cf0);
}

// XP2 pending 0x26c4da0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4da0: jmp    1f400a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4da0);
}

// XP2 pending 0x26c4f00
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4f00: jmp    1e66b00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4f00);
}

// XP2 pending 0x26c5060
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::clear() {
    /* XP2 assembly
    0x26c5060: push   rbx
    0x26c5061: mov    rbx,rdi
    0x26c5064: call   1e86710 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5069: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5070: pop    rbx
    0x26c5071: ret
    */
    xp2::unimplemented(0x26c5060);
}

// XP2 pending 0x26c59a0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace() {
    /* XP2 assembly
    0x26c59a0: push   r14
    0x26c59a2: push   rbx
    0x26c59a3: push   rax
    0x26c59a4: mov    rbx,rdi
    0x26c59a7: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c59ab: test   rsi,rsi
    0x26c59ae: js     26c59d0
    0x26c59b0: mov    rdi,rbx
    0x26c59b3: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c59b8: mov    r14,rax
    0x26c59bb: mov    rdi,r14
    0x26c59be: call   1f6c1b0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26c59c3: mov    DWORD PTR [rbx+0x18],eax
    0x26c59c6: mov    rdi,r14
    0x26c59c9: call   1f04140 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26c59ce: jmp    26c59db
    0x26c59d0: mov    rdi,rbx
    0x26c59d3: call   1f1da10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c59d8: mov    r14,rax
    0x26c59db: mov    rdi,r14
    0x26c59de: add    rsp,0x8
    0x26c59e2: pop    rbx
    0x26c59e3: pop    r14
    0x26c59e5: jmp    1f3fb30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26c59a0);
}

// XP2 pending 0x26ce110
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26ce110: push   r14
    0x26ce112: push   rbx
    0x26ce113: push   rax
    0x26ce114: mov    rbx,rsi
    0x26ce117: mov    r14,rdi
    0x26ce11a: lea    rsi,[rsp+0x4]
    0x26ce11f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce124: mov    rdi,r14
    0x26ce127: mov    rsi,rbx
    0x26ce12a: call   1f54e00 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26ce12f: add    rbx,0x18
    0x26ce133: mov    rdi,r14
    0x26ce136: mov    rsi,rbx
    0x26ce139: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce13e: add    rsp,0x8
    0x26ce142: pop    rbx
    0x26ce143: pop    r14
    0x26ce145: ret
    */
    xp2::unimplemented(0x26ce110);
}

// XP2 pending 0x26cfa60
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cfa60: push   r14
    0x26cfa62: push   rbx
    0x26cfa63: push   rax
    0x26cfa64: mov    rbx,rsi
    0x26cfa67: mov    r14,rdi
    0x26cfa6a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cfa72: lea    rsi,[rsp+0x4]
    0x26cfa77: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfa7c: mov    rdi,r14
    0x26cfa7f: mov    rsi,rbx
    0x26cfa82: call   1f957b0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cfa87: add    rbx,0x18
    0x26cfa8b: mov    rdi,r14
    0x26cfa8e: mov    rsi,rbx
    0x26cfa91: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfa96: add    rsp,0x8
    0x26cfa9a: pop    rbx
    0x26cfa9b: pop    r14
    0x26cfa9d: ret
    */
    xp2::unimplemented(0x26cfa60);
}

// XP2 pending 0x26d5120
size_t BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d5120: push   rax
    0x26d5121: call   1e4e610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5126: mov    eax,eax
    0x26d5128: pop    rcx
    0x26d5129: ret
    */
    xp2::unimplemented(0x26d5120);
}

// XP2 pending 0x26d5130
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d5130: push   rax
    0x26d5131: movsxd rsi,esi
    0x26d5134: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d5139: mov    rdi,rax
    0x26d513c: pop    rax
    0x26d513d: jmp    1f3fb30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26d5130);
}

// XP2 pending 0x26e2ba0
int BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & val) {
    /* XP2 assembly
    0x26e2ba0: push   r15
    0x26e2ba2: push   r14
    0x26e2ba4: push   r12
    0x26e2ba6: push   rbx
    0x26e2ba7: push   rax
    0x26e2ba8: mov    r14,rsi
    0x26e2bab: mov    r15,rdi
    0x26e2bae: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e2bb2: test   rbx,rbx
    0x26e2bb5: js     26e2beb
    0x26e2bb7: mov    rsi,rbx
    0x26e2bba: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e2bbf: mov    r12,rax
    0x26e2bc2: mov    rdi,r12
    0x26e2bc5: call   1f6c1b0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26e2bca: mov    DWORD PTR [r15+0x18],eax
    0x26e2bce: mov    rdi,r12
    0x26e2bd1: call   1f04140 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26e2bd6: mov    rdi,r12
    0x26e2bd9: call   1f3fb30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2bde: mov    rdi,rax
    0x26e2be1: mov    rsi,r14
    0x26e2be4: call   1ead670 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2be9: jmp    26e2c10
    0x26e2beb: call   1f1da10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2bf0: mov    rdi,rax
    0x26e2bf3: call   1f3fb30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2bf8: mov    rdi,rax
    0x26e2bfb: mov    rsi,r14
    0x26e2bfe: call   1ead670 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2c03: mov    rdi,r15
    0x26e2c06: call   1e4e610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e2c0b: mov    ebx,eax
    0x26e2c0d: add    ebx,0xffffffff
    0x26e2c10: mov    eax,ebx
    0x26e2c12: add    rsp,0x8
    0x26e2c16: pop    rbx
    0x26e2c17: pop    r12
    0x26e2c19: pop    r14
    0x26e2c1b: pop    r15
    0x26e2c1d: ret
    */
    xp2::unimplemented(0x26e2ba0);
}

// XP2 pending 0x26e2c20
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2c20: push   rax
    0x26e2c21: movsxd rsi,esi
    0x26e2c24: call   1ea9320 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2c29: mov    rdi,rax
    0x26e2c2c: call   1f59680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2c31: pop    rcx
    0x26e2c32: ret
    */
    xp2::unimplemented(0x26e2c20);
}

// XP2 pending 0x26e3fc0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) {
    /* XP2 assembly
    0x26e3fc0: push   rax
    0x26e3fc1: movsxd rsi,esi
    0x26e3fc4: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3fc9: mov    rdi,rax
    0x26e3fcc: pop    rax
    0x26e3fcd: jmp    1f3fb30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26e3fc0);
}

// XP2 pending 0x26e7540
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26e7540: push   r14
    0x26e7542: push   rbx
    0x26e7543: push   rax
    0x26e7544: mov    r14,rsi
    0x26e7547: mov    rbx,rdi
    0x26e754a: call   1e40610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e754f: mov    eax,DWORD PTR [r14+0x18]
    0x26e7553: mov    DWORD PTR [rbx+0x18],eax
    0x26e7556: mov    rax,rbx
    0x26e7559: add    rsp,0x8
    0x26e755d: pop    rbx
    0x26e755e: pop    r14
    0x26e7560: ret
    */
    xp2::unimplemented(0x26e7540);
}

// XP2 pending 0x26f08b0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f08b0: push   rbp
    0x26f08b1: push   r14
    0x26f08b3: push   rbx
    0x26f08b4: mov    ebp,esi
    0x26f08b6: mov    rbx,rdi
    0x26f08b9: call   1e4e610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f08be: cmp    eax,ebp
    0x26f08c0: jbe    26f08f6
    0x26f08c2: mov    r14d,ebp
    0x26f08c5: mov    rdi,rbx
    0x26f08c8: mov    rsi,r14
    0x26f08cb: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f08d0: mov    rdi,rax
    0x26f08d3: call   1f6c1b0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26f08d8: cmp    eax,0xffffffff
    0x26f08db: jne    26f08f6
    0x26f08dd: mov    rdi,rbx
    0x26f08e0: mov    rsi,r14
    0x26f08e3: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f08e8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f08eb: mov    rdi,rax
    0x26f08ee: call   1eebcd0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Uninitialize(int)@plt>
    0x26f08f3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f08f6: pop    rbx
    0x26f08f7: pop    r14
    0x26f08f9: pop    rbp
    0x26f08fa: ret
    */
    xp2::unimplemented(0x26f08b0);
}

// XP2 pending 0x26c4c90
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c90: push   rbx
    0x26c4c91: mov    rbx,rdi
    0x26c4c94: call   1ea74f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c99: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4ca0: pop    rbx
    0x26c4ca1: ret
    */
    xp2::unimplemented(0x26c4c90);
}

// XP2 pending 0x26c4dd0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4dd0: jmp    1ef7860 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4dd0);
}

// XP2 pending 0x26c4ed0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ed0: jmp    1f8c020 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4ed0);
}

// XP2 pending 0x26c5000
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::clear() {
    /* XP2 assembly
    0x26c5000: push   rbx
    0x26c5001: mov    rbx,rdi
    0x26c5004: call   1e1eca0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5009: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5010: pop    rbx
    0x26c5011: ret
    */
    xp2::unimplemented(0x26c5000);
}

// XP2 pending 0x26c56f0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace() {
    /* XP2 assembly
    0x26c56f0: push   r14
    0x26c56f2: push   rbx
    0x26c56f3: push   rax
    0x26c56f4: mov    rbx,rdi
    0x26c56f7: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c56fb: test   rsi,rsi
    0x26c56fe: js     26c5720
    0x26c5700: mov    rdi,rbx
    0x26c5703: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5708: mov    r14,rax
    0x26c570b: mov    rdi,r14
    0x26c570e: call   1e00ca0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26c5713: mov    DWORD PTR [rbx+0x18],eax
    0x26c5716: mov    rdi,r14
    0x26c5719: call   1f4db90 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26c571e: jmp    26c572b
    0x26c5720: mov    rdi,rbx
    0x26c5723: call   1e903c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c5728: mov    r14,rax
    0x26c572b: mov    rdi,r14
    0x26c572e: add    rsp,0x8
    0x26c5732: pop    rbx
    0x26c5733: pop    r14
    0x26c5735: jmp    1e03b30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26c56f0);
}

// XP2 pending 0x26cdd50
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cdd50: push   r14
    0x26cdd52: push   rbx
    0x26cdd53: push   rax
    0x26cdd54: mov    rbx,rsi
    0x26cdd57: mov    r14,rdi
    0x26cdd5a: lea    rsi,[rsp+0x4]
    0x26cdd5f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdd64: mov    rdi,r14
    0x26cdd67: mov    rsi,rbx
    0x26cdd6a: call   1e2c270 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cdd6f: add    rbx,0x18
    0x26cdd73: mov    rdi,r14
    0x26cdd76: mov    rsi,rbx
    0x26cdd79: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdd7e: add    rsp,0x8
    0x26cdd82: pop    rbx
    0x26cdd83: pop    r14
    0x26cdd85: ret
    */
    xp2::unimplemented(0x26cdd50);
}

// XP2 pending 0x26cf300
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cf300: push   r14
    0x26cf302: push   rbx
    0x26cf303: push   rax
    0x26cf304: mov    rbx,rsi
    0x26cf307: mov    r14,rdi
    0x26cf30a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf312: lea    rsi,[rsp+0x4]
    0x26cf317: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf31c: mov    rdi,r14
    0x26cf31f: mov    rsi,rbx
    0x26cf322: call   1e97160 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cf327: add    rbx,0x18
    0x26cf32b: mov    rdi,r14
    0x26cf32e: mov    rsi,rbx
    0x26cf331: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf336: add    rsp,0x8
    0x26cf33a: pop    rbx
    0x26cf33b: pop    r14
    0x26cf33d: ret
    */
    xp2::unimplemented(0x26cf300);
}

// XP2 pending 0x26dcb60
size_t BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26dcb60: push   rax
    0x26dcb61: call   1eea8f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcb66: mov    eax,eax
    0x26dcb68: pop    rcx
    0x26dcb69: ret
    */
    xp2::unimplemented(0x26dcb60);
}

// XP2 pending 0x26dcb70
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26dcb70: push   rax
    0x26dcb71: movsxd rsi,esi
    0x26dcb74: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcb79: mov    rdi,rax
    0x26dcb7c: pop    rax
    0x26dcb7d: jmp    1e03b30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26dcb70);
}

// XP2 pending 0x26e2900
int BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & val) {
    /* XP2 assembly
    0x26e2900: push   r15
    0x26e2902: push   r14
    0x26e2904: push   r12
    0x26e2906: push   rbx
    0x26e2907: push   rax
    0x26e2908: mov    r14,rsi
    0x26e290b: mov    r15,rdi
    0x26e290e: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e2912: test   rbx,rbx
    0x26e2915: js     26e294b
    0x26e2917: mov    rsi,rbx
    0x26e291a: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e291f: mov    r12,rax
    0x26e2922: mov    rdi,r12
    0x26e2925: call   1e00ca0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26e292a: mov    DWORD PTR [r15+0x18],eax
    0x26e292e: mov    rdi,r12
    0x26e2931: call   1f4db90 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26e2936: mov    rdi,r12
    0x26e2939: call   1e03b30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e293e: mov    rdi,rax
    0x26e2941: mov    rsi,r14
    0x26e2944: call   1e7a030 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2949: jmp    26e2970
    0x26e294b: call   1e903c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2950: mov    rdi,rax
    0x26e2953: call   1e03b30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2958: mov    rdi,rax
    0x26e295b: mov    rsi,r14
    0x26e295e: call   1e7a030 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2963: mov    rdi,r15
    0x26e2966: call   1eea8f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e296b: mov    ebx,eax
    0x26e296d: add    ebx,0xffffffff
    0x26e2970: mov    eax,ebx
    0x26e2972: add    rsp,0x8
    0x26e2976: pop    rbx
    0x26e2977: pop    r12
    0x26e2979: pop    r14
    0x26e297b: pop    r15
    0x26e297d: ret
    */
    xp2::unimplemented(0x26e2900);
}

// XP2 pending 0x26e2980
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2980: push   rax
    0x26e2981: movsxd rsi,esi
    0x26e2984: call   1f47660 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2989: mov    rdi,rax
    0x26e298c: call   1e83390 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2991: pop    rcx
    0x26e2992: ret
    */
    xp2::unimplemented(0x26e2980);
}

// XP2 pending 0x26e3fa0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) {
    /* XP2 assembly
    0x26e3fa0: push   rax
    0x26e3fa1: movsxd rsi,esi
    0x26e3fa4: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3fa9: mov    rdi,rax
    0x26e3fac: pop    rax
    0x26e3fad: jmp    1e03b30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26e3fa0);
}

// XP2 pending 0x26e74b0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26e74b0: push   r14
    0x26e74b2: push   rbx
    0x26e74b3: push   rax
    0x26e74b4: mov    r14,rsi
    0x26e74b7: mov    rbx,rdi
    0x26e74ba: call   1e4c960 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e74bf: mov    eax,DWORD PTR [r14+0x18]
    0x26e74c3: mov    DWORD PTR [rbx+0x18],eax
    0x26e74c6: mov    rax,rbx
    0x26e74c9: add    rsp,0x8
    0x26e74cd: pop    rbx
    0x26e74ce: pop    r14
    0x26e74d0: ret
    */
    xp2::unimplemented(0x26e74b0);
}

// XP2 pending 0x26f0850
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0850: push   rbp
    0x26f0851: push   r14
    0x26f0853: push   rbx
    0x26f0854: mov    ebp,esi
    0x26f0856: mov    rbx,rdi
    0x26f0859: call   1eea8f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f085e: cmp    eax,ebp
    0x26f0860: jbe    26f0896
    0x26f0862: mov    r14d,ebp
    0x26f0865: mov    rdi,rbx
    0x26f0868: mov    rsi,r14
    0x26f086b: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0870: mov    rdi,rax
    0x26f0873: call   1e00ca0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26f0878: cmp    eax,0xffffffff
    0x26f087b: jne    26f0896
    0x26f087d: mov    rdi,rbx
    0x26f0880: mov    rsi,r14
    0x26f0883: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0888: mov    esi,DWORD PTR [rbx+0x18]
    0x26f088b: mov    rdi,rax
    0x26f088e: call   1f94720 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Uninitialize(int)@plt>
    0x26f0893: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0896: pop    rbx
    0x26f0897: pop    r14
    0x26f0899: pop    rbp
    0x26f089a: ret
    */
    xp2::unimplemented(0x26f0850);
}

// XP2 pending 0x26c4bd0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4bd0: push   rbx
    0x26c4bd1: mov    rbx,rdi
    0x26c4bd4: call   1f64220 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4bd9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4be0: pop    rbx
    0x26c4be1: ret
    */
    xp2::unimplemented(0x26c4bd0);
}

// XP2 pending 0x26c4e30
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e30: jmp    1f34210 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4e30);
}

// XP2 pending 0x26c4e70
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e70: jmp    1ec1f80 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4e70);
}

// XP2 pending 0x26c4f40
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::clear() {
    /* XP2 assembly
    0x26c4f40: push   rbx
    0x26c4f41: mov    rbx,rdi
    0x26c4f44: call   1e0e9c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f49: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f50: pop    rbx
    0x26c4f51: ret
    */
    xp2::unimplemented(0x26c4f40);
}

// XP2 pending 0x26c5370
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace() {
    /* XP2 assembly
    0x26c5370: push   r14
    0x26c5372: push   rbx
    0x26c5373: push   rax
    0x26c5374: mov    rbx,rdi
    0x26c5377: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c537b: test   rsi,rsi
    0x26c537e: js     26c53a0
    0x26c5380: mov    rdi,rbx
    0x26c5383: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5388: mov    r14,rax
    0x26c538b: mov    rdi,r14
    0x26c538e: call   1f82e90 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26c5393: mov    DWORD PTR [rbx+0x18],eax
    0x26c5396: mov    rdi,r14
    0x26c5399: call   1e1a300 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26c539e: jmp    26c53ab
    0x26c53a0: mov    rdi,rbx
    0x26c53a3: call   1f591d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c53a8: mov    r14,rax
    0x26c53ab: mov    rdi,r14
    0x26c53ae: add    rsp,0x8
    0x26c53b2: pop    rbx
    0x26c53b3: pop    r14
    0x26c53b5: jmp    1ea1e20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26c5370);
}

// XP2 pending 0x26cd5d0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cd5d0: push   r14
    0x26cd5d2: push   rbx
    0x26cd5d3: push   rax
    0x26cd5d4: mov    rbx,rsi
    0x26cd5d7: mov    r14,rdi
    0x26cd5da: lea    rsi,[rsp+0x4]
    0x26cd5df: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd5e4: mov    rdi,r14
    0x26cd5e7: mov    rsi,rbx
    0x26cd5ea: call   1ec0810 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd5ef: add    rbx,0x18
    0x26cd5f3: mov    rdi,r14
    0x26cd5f6: mov    rsi,rbx
    0x26cd5f9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd5fe: add    rsp,0x8
    0x26cd602: pop    rbx
    0x26cd603: pop    r14
    0x26cd605: ret
    */
    xp2::unimplemented(0x26cd5d0);
}

// XP2 pending 0x26ce660
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26ce660: push   r14
    0x26ce662: push   rbx
    0x26ce663: push   rax
    0x26ce664: mov    rbx,rsi
    0x26ce667: mov    r14,rdi
    0x26ce66a: mov    DWORD PTR [rsp+0x4],0x1
    0x26ce672: lea    rsi,[rsp+0x4]
    0x26ce677: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce67c: mov    rdi,r14
    0x26ce67f: mov    rsi,rbx
    0x26ce682: call   1e801b0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26ce687: add    rbx,0x18
    0x26ce68b: mov    rdi,r14
    0x26ce68e: mov    rsi,rbx
    0x26ce691: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce696: add    rsp,0x8
    0x26ce69a: pop    rbx
    0x26ce69b: pop    r14
    0x26ce69d: ret
    */
    xp2::unimplemented(0x26ce660);
}

// XP2 pending 0x26dcc00
size_t BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26dcc00: push   rax
    0x26dcc01: call   1ecb1a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcc06: mov    eax,eax
    0x26dcc08: pop    rcx
    0x26dcc09: ret
    */
    xp2::unimplemented(0x26dcc00);
}

// XP2 pending 0x26dcc10
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26dcc10: push   rax
    0x26dcc11: movsxd rsi,esi
    0x26dcc14: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcc19: mov    rdi,rax
    0x26dcc1c: pop    rax
    0x26dcc1d: jmp    1ea1e20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26dcc10);
}

// XP2 pending 0x26e23c0
int BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & val) {
    /* XP2 assembly
    0x26e23c0: push   r15
    0x26e23c2: push   r14
    0x26e23c4: push   r12
    0x26e23c6: push   rbx
    0x26e23c7: push   rax
    0x26e23c8: mov    r14,rsi
    0x26e23cb: mov    r15,rdi
    0x26e23ce: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e23d2: test   rbx,rbx
    0x26e23d5: js     26e240b
    0x26e23d7: mov    rsi,rbx
    0x26e23da: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e23df: mov    r12,rax
    0x26e23e2: mov    rdi,r12
    0x26e23e5: call   1f82e90 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26e23ea: mov    DWORD PTR [r15+0x18],eax
    0x26e23ee: mov    rdi,r12
    0x26e23f1: call   1e1a300 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26e23f6: mov    rdi,r12
    0x26e23f9: call   1ea1e20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e23fe: mov    rdi,rax
    0x26e2401: mov    rsi,r14
    0x26e2404: call   1e76a70 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2409: jmp    26e2430
    0x26e240b: call   1f591d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2410: mov    rdi,rax
    0x26e2413: call   1ea1e20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2418: mov    rdi,rax
    0x26e241b: mov    rsi,r14
    0x26e241e: call   1e76a70 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2423: mov    rdi,r15
    0x26e2426: call   1ecb1a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e242b: mov    ebx,eax
    0x26e242d: add    ebx,0xffffffff
    0x26e2430: mov    eax,ebx
    0x26e2432: add    rsp,0x8
    0x26e2436: pop    rbx
    0x26e2437: pop    r12
    0x26e2439: pop    r14
    0x26e243b: pop    r15
    0x26e243d: ret
    */
    xp2::unimplemented(0x26e23c0);
}

// XP2 pending 0x26e2440
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2440: push   rax
    0x26e2441: movsxd rsi,esi
    0x26e2444: call   1f075c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2449: mov    rdi,rax
    0x26e244c: call   1f63a50 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2451: pop    rcx
    0x26e2452: ret
    */
    xp2::unimplemented(0x26e2440);
}

// XP2 pending 0x26e3ec0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) {
    /* XP2 assembly
    0x26e3ec0: push   rax
    0x26e3ec1: movsxd rsi,esi
    0x26e3ec4: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3ec9: mov    rdi,rax
    0x26e3ecc: pop    rax
    0x26e3ecd: jmp    1ea1e20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26e3ec0);
}

// XP2 pending 0x26e7390
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26e7390: push   r14
    0x26e7392: push   rbx
    0x26e7393: push   rax
    0x26e7394: mov    r14,rsi
    0x26e7397: mov    rbx,rdi
    0x26e739a: call   1e65ef0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e739f: mov    eax,DWORD PTR [r14+0x18]
    0x26e73a3: mov    DWORD PTR [rbx+0x18],eax
    0x26e73a6: mov    rax,rbx
    0x26e73a9: add    rsp,0x8
    0x26e73ad: pop    rbx
    0x26e73ae: pop    r14
    0x26e73b0: ret
    */
    xp2::unimplemented(0x26e7390);
}

// XP2 pending 0x26f0980
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0980: push   rbp
    0x26f0981: push   r14
    0x26f0983: push   rbx
    0x26f0984: mov    ebp,esi
    0x26f0986: mov    rbx,rdi
    0x26f0989: call   1ecb1a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f098e: cmp    eax,ebp
    0x26f0990: jbe    26f09c6
    0x26f0992: mov    r14d,ebp
    0x26f0995: mov    rdi,rbx
    0x26f0998: mov    rsi,r14
    0x26f099b: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f09a0: mov    rdi,rax
    0x26f09a3: call   1f82e90 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26f09a8: cmp    eax,0xffffffff
    0x26f09ab: jne    26f09c6
    0x26f09ad: mov    rdi,rbx
    0x26f09b0: mov    rsi,r14
    0x26f09b3: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f09b8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f09bb: mov    rdi,rax
    0x26f09be: call   1f1df40 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Uninitialize(int)@plt>
    0x26f09c3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f09c6: pop    rbx
    0x26f09c7: pop    r14
    0x26f09c9: pop    rbp
    0x26f09ca: ret
    */
    xp2::unimplemented(0x26f0980);
}

// XP2 pending 0x26c4bb0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4bb0: push   rbx
    0x26c4bb1: mov    rbx,rdi
    0x26c4bb4: call   1eb7d20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4bb9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4bc0: pop    rbx
    0x26c4bc1: ret
    */
    xp2::unimplemented(0x26c4bb0);
}

// XP2 pending 0x26c4e40
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e40: jmp    1f5cd30 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4e40);
}

// XP2 pending 0x26c4e60
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e60: jmp    1f66990 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4e60);
}

// XP2 pending 0x26c4f20
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::clear() {
    /* XP2 assembly
    0x26c4f20: push   rbx
    0x26c4f21: mov    rbx,rdi
    0x26c4f24: call   1e32710 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f29: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f30: pop    rbx
    0x26c4f31: ret
    */
    xp2::unimplemented(0x26c4f20);
}

// XP2 pending 0x26c5260
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace() {
    /* XP2 assembly
    0x26c5260: push   r14
    0x26c5262: push   rbx
    0x26c5263: push   rax
    0x26c5264: mov    rbx,rdi
    0x26c5267: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c526b: test   rsi,rsi
    0x26c526e: js     26c5290
    0x26c5270: mov    rdi,rbx
    0x26c5273: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5278: mov    r14,rax
    0x26c527b: mov    rdi,r14
    0x26c527e: call   1f51a60 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26c5283: mov    DWORD PTR [rbx+0x18],eax
    0x26c5286: mov    rdi,r14
    0x26c5289: call   1eab300 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26c528e: jmp    26c529b
    0x26c5290: mov    rdi,rbx
    0x26c5293: call   1f7f840 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c5298: mov    r14,rax
    0x26c529b: mov    rdi,r14
    0x26c529e: add    rsp,0x8
    0x26c52a2: pop    rbx
    0x26c52a3: pop    r14
    0x26c52a5: jmp    1ecb6d0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26c5260);
}

// XP2 pending 0x26cd490
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cd490: push   r14
    0x26cd492: push   rbx
    0x26cd493: push   rax
    0x26cd494: mov    rbx,rsi
    0x26cd497: mov    r14,rdi
    0x26cd49a: lea    rsi,[rsp+0x4]
    0x26cd49f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd4a4: mov    rdi,r14
    0x26cd4a7: mov    rsi,rbx
    0x26cd4aa: call   1ee7cd0 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd4af: add    rbx,0x18
    0x26cd4b3: mov    rdi,r14
    0x26cd4b6: mov    rsi,rbx
    0x26cd4b9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd4be: add    rsp,0x8
    0x26cd4c2: pop    rbx
    0x26cd4c3: pop    r14
    0x26cd4c5: ret
    */
    xp2::unimplemented(0x26cd490);
}

// XP2 pending 0x26ce390
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26ce390: push   r14
    0x26ce392: push   rbx
    0x26ce393: push   rax
    0x26ce394: mov    rbx,rsi
    0x26ce397: mov    r14,rdi
    0x26ce39a: mov    DWORD PTR [rsp+0x4],0x1
    0x26ce3a2: lea    rsi,[rsp+0x4]
    0x26ce3a7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce3ac: mov    rdi,r14
    0x26ce3af: mov    rsi,rbx
    0x26ce3b2: call   1e00d30 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26ce3b7: add    rbx,0x18
    0x26ce3bb: mov    rdi,r14
    0x26ce3be: mov    rsi,rbx
    0x26ce3c1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce3c6: add    rsp,0x8
    0x26ce3ca: pop    rbx
    0x26ce3cb: pop    r14
    0x26ce3cd: ret
    */
    xp2::unimplemented(0x26ce390);
}

// XP2 pending 0x26d7df0
size_t BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d7df0: push   rax
    0x26d7df1: call   1ea6e70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d7df6: mov    eax,eax
    0x26d7df8: pop    rcx
    0x26d7df9: ret
    */
    xp2::unimplemented(0x26d7df0);
}

// XP2 pending 0x26d7e00
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d7e00: push   rax
    0x26d7e01: movsxd rsi,esi
    0x26d7e04: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d7e09: mov    rdi,rax
    0x26d7e0c: pop    rax
    0x26d7e0d: jmp    1ecb6d0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26d7e00);
}

// XP2 pending 0x26e22e0
int BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & val) {
    /* XP2 assembly
    0x26e22e0: push   r15
    0x26e22e2: push   r14
    0x26e22e4: push   r12
    0x26e22e6: push   rbx
    0x26e22e7: push   rax
    0x26e22e8: mov    r14,rsi
    0x26e22eb: mov    r15,rdi
    0x26e22ee: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e22f2: test   rbx,rbx
    0x26e22f5: js     26e232b
    0x26e22f7: mov    rsi,rbx
    0x26e22fa: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e22ff: mov    r12,rax
    0x26e2302: mov    rdi,r12
    0x26e2305: call   1f51a60 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26e230a: mov    DWORD PTR [r15+0x18],eax
    0x26e230e: mov    rdi,r12
    0x26e2311: call   1eab300 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26e2316: mov    rdi,r12
    0x26e2319: call   1ecb6d0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e231e: mov    rdi,rax
    0x26e2321: mov    rsi,r14
    0x26e2324: call   1e103e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2329: jmp    26e2350
    0x26e232b: call   1f7f840 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2330: mov    rdi,rax
    0x26e2333: call   1ecb6d0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2338: mov    rdi,rax
    0x26e233b: mov    rsi,r14
    0x26e233e: call   1e103e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2343: mov    rdi,r15
    0x26e2346: call   1ea6e70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e234b: mov    ebx,eax
    0x26e234d: add    ebx,0xffffffff
    0x26e2350: mov    eax,ebx
    0x26e2352: add    rsp,0x8
    0x26e2356: pop    rbx
    0x26e2357: pop    r12
    0x26e2359: pop    r14
    0x26e235b: pop    r15
    0x26e235d: ret
    */
    xp2::unimplemented(0x26e22e0);
}

// XP2 pending 0x26e2360
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2360: push   rax
    0x26e2361: movsxd rsi,esi
    0x26e2364: call   1e40890 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2369: mov    rdi,rax
    0x26e236c: call   1ebbfb0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2371: pop    rcx
    0x26e2372: ret
    */
    xp2::unimplemented(0x26e2360);
}

// XP2 pending 0x26e3ea0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) {
    /* XP2 assembly
    0x26e3ea0: push   rax
    0x26e3ea1: movsxd rsi,esi
    0x26e3ea4: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3ea9: mov    rdi,rax
    0x26e3eac: pop    rax
    0x26e3ead: jmp    1ecb6d0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26e3ea0);
}

// XP2 pending 0x26e7360
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26e7360: push   r14
    0x26e7362: push   rbx
    0x26e7363: push   rax
    0x26e7364: mov    r14,rsi
    0x26e7367: mov    rbx,rdi
    0x26e736a: call   1f0a740 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e736f: mov    eax,DWORD PTR [r14+0x18]
    0x26e7373: mov    DWORD PTR [rbx+0x18],eax
    0x26e7376: mov    rax,rbx
    0x26e7379: add    rsp,0x8
    0x26e737d: pop    rbx
    0x26e737e: pop    r14
    0x26e7380: ret
    */
    xp2::unimplemented(0x26e7360);
}

// XP2 pending 0x26f0790
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0790: push   rbp
    0x26f0791: push   r14
    0x26f0793: push   rbx
    0x26f0794: mov    ebp,esi
    0x26f0796: mov    rbx,rdi
    0x26f0799: call   1ea6e70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f079e: cmp    eax,ebp
    0x26f07a0: jbe    26f07d6
    0x26f07a2: mov    r14d,ebp
    0x26f07a5: mov    rdi,rbx
    0x26f07a8: mov    rsi,r14
    0x26f07ab: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f07b0: mov    rdi,rax
    0x26f07b3: call   1f51a60 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26f07b8: cmp    eax,0xffffffff
    0x26f07bb: jne    26f07d6
    0x26f07bd: mov    rdi,rbx
    0x26f07c0: mov    rsi,r14
    0x26f07c3: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f07c8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f07cb: mov    rdi,rax
    0x26f07ce: call   1e66340 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Uninitialize(int)@plt>
    0x26f07d3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f07d6: pop    rbx
    0x26f07d7: pop    r14
    0x26f07d9: pop    rbp
    0x26f07da: ret
    */
    xp2::unimplemented(0x26f0790);
}

// XP2 pending 0x26c4cb0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4cb0: push   rbx
    0x26c4cb1: mov    rbx,rdi
    0x26c4cb4: call   1e3dea0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4cb9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4cc0: pop    rbx
    0x26c4cc1: ret
    */
    xp2::unimplemented(0x26c4cb0);
}

// XP2 pending 0x26c4dc0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4dc0: jmp    1ecfb10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4dc0);
}

// XP2 pending 0x26c4ee0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ee0: jmp    1e98100 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4ee0);
}

// XP2 pending 0x26c5020
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::clear() {
    /* XP2 assembly
    0x26c5020: push   rbx
    0x26c5021: mov    rbx,rdi
    0x26c5024: call   1f86470 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5029: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5030: pop    rbx
    0x26c5031: ret
    */
    xp2::unimplemented(0x26c5020);
}

// XP2 pending 0x26c5800
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::emplace() {
    /* XP2 assembly
    0x26c5800: push   r14
    0x26c5802: push   rbx
    0x26c5803: push   rax
    0x26c5804: mov    rbx,rdi
    0x26c5807: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c580b: test   rsi,rsi
    0x26c580e: js     26c5830
    0x26c5810: mov    rdi,rbx
    0x26c5813: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5818: mov    r14,rax
    0x26c581b: mov    rdi,r14
    0x26c581e: call   1f2f360 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26c5823: mov    DWORD PTR [rbx+0x18],eax
    0x26c5826: mov    rdi,r14
    0x26c5829: call   1ebed00 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26c582e: jmp    26c583b
    0x26c5830: mov    rdi,rbx
    0x26c5833: call   1e4a2c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c5838: mov    r14,rax
    0x26c583b: mov    rdi,r14
    0x26c583e: add    rsp,0x8
    0x26c5842: pop    rbx
    0x26c5843: pop    r14
    0x26c5845: jmp    1e613e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26c5800);
}

// XP2 pending 0x26cde90
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cde90: push   r14
    0x26cde92: push   rbx
    0x26cde93: push   rax
    0x26cde94: mov    rbx,rsi
    0x26cde97: mov    r14,rdi
    0x26cde9a: lea    rsi,[rsp+0x4]
    0x26cde9f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdea4: mov    rdi,r14
    0x26cdea7: mov    rsi,rbx
    0x26cdeaa: call   1e4c050 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cdeaf: add    rbx,0x18
    0x26cdeb3: mov    rdi,r14
    0x26cdeb6: mov    rsi,rbx
    0x26cdeb9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdebe: add    rsp,0x8
    0x26cdec2: pop    rbx
    0x26cdec3: pop    r14
    0x26cdec5: ret
    */
    xp2::unimplemented(0x26cde90);
}

// XP2 pending 0x26cf5d0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cf5d0: push   r14
    0x26cf5d2: push   rbx
    0x26cf5d3: push   rax
    0x26cf5d4: mov    rbx,rsi
    0x26cf5d7: mov    r14,rdi
    0x26cf5da: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf5e2: lea    rsi,[rsp+0x4]
    0x26cf5e7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf5ec: mov    rdi,r14
    0x26cf5ef: mov    rsi,rbx
    0x26cf5f2: call   1f63680 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cf5f7: add    rbx,0x18
    0x26cf5fb: mov    rdi,r14
    0x26cf5fe: mov    rsi,rbx
    0x26cf601: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf606: add    rsp,0x8
    0x26cf60a: pop    rbx
    0x26cf60b: pop    r14
    0x26cf60d: ret
    */
    xp2::unimplemented(0x26cf5d0);
}

// XP2 pending 0x26d3310
size_t BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d3310: push   rax
    0x26d3311: call   1f90230 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3316: mov    eax,eax
    0x26d3318: pop    rcx
    0x26d3319: ret
    */
    xp2::unimplemented(0x26d3310);
}

// XP2 pending 0x26d3320
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d3320: push   rax
    0x26d3321: movsxd rsi,esi
    0x26d3324: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d3329: mov    rdi,rax
    0x26d332c: pop    rax
    0x26d332d: jmp    1e613e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26d3320);
}

// XP2 pending 0x26e29e0
int BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & val) {
    /* XP2 assembly
    0x26e29e0: push   r15
    0x26e29e2: push   r14
    0x26e29e4: push   r12
    0x26e29e6: push   rbx
    0x26e29e7: push   rax
    0x26e29e8: mov    r14,rsi
    0x26e29eb: mov    r15,rdi
    0x26e29ee: movsxd rbx,DWORD PTR [r15+0x18]
    0x26e29f2: test   rbx,rbx
    0x26e29f5: js     26e2a2b
    0x26e29f7: mov    rsi,rbx
    0x26e29fa: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e29ff: mov    r12,rax
    0x26e2a02: mov    rdi,r12
    0x26e2a05: call   1f2f360 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26e2a0a: mov    DWORD PTR [r15+0x18],eax
    0x26e2a0e: mov    rdi,r12
    0x26e2a11: call   1ebed00 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Reset()@plt>
    0x26e2a16: mov    rdi,r12
    0x26e2a19: call   1e613e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2a1e: mov    rdi,rax
    0x26e2a21: mov    rsi,r14
    0x26e2a24: call   1e1d490 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2a29: jmp    26e2a50
    0x26e2a2b: call   1e4a2c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e2a30: mov    rdi,rax
    0x26e2a33: call   1e613e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    0x26e2a38: mov    rdi,rax
    0x26e2a3b: mov    rsi,r14
    0x26e2a3e: call   1e1d490 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2a43: mov    rdi,r15
    0x26e2a46: call   1f90230 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e2a4b: mov    ebx,eax
    0x26e2a4d: add    ebx,0xffffffff
    0x26e2a50: mov    eax,ebx
    0x26e2a52: add    rsp,0x8
    0x26e2a56: pop    rbx
    0x26e2a57: pop    r12
    0x26e2a59: pop    r14
    0x26e2a5b: pop    r15
    0x26e2a5d: ret
    */
    xp2::unimplemented(0x26e29e0);
}

// XP2 pending 0x26e2a60
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2a60: push   rax
    0x26e2a61: movsxd rsi,esi
    0x26e2a64: call   1f30150 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2a69: mov    rdi,rax
    0x26e2a6c: call   1ebea40 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2a71: pop    rcx
    0x26e2a72: ret
    */
    xp2::unimplemented(0x26e2a60);
}

// XP2 pending 0x26e4000
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::operator[](int index) {
    /* XP2 assembly
    0x26e4000: push   rax
    0x26e4001: movsxd rsi,esi
    0x26e4004: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e4009: mov    rdi,rax
    0x26e400c: pop    rax
    0x26e400d: jmp    1e613e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    xp2::unimplemented(0x26e4000);
}

// XP2 pending 0x26e74e0
BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26e74e0: push   r14
    0x26e74e2: push   rbx
    0x26e74e3: push   rax
    0x26e74e4: mov    r14,rsi
    0x26e74e7: mov    rbx,rdi
    0x26e74ea: call   1eb87a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e74ef: mov    eax,DWORD PTR [r14+0x18]
    0x26e74f3: mov    DWORD PTR [rbx+0x18],eax
    0x26e74f6: mov    rax,rbx
    0x26e74f9: add    rsp,0x8
    0x26e74fd: pop    rbx
    0x26e74fe: pop    r14
    0x26e7500: ret
    */
    xp2::unimplemented(0x26e74e0);
}

// XP2 pending 0x26f04a0
void BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f04a0: push   rbp
    0x26f04a1: push   r14
    0x26f04a3: push   rbx
    0x26f04a4: mov    ebp,esi
    0x26f04a6: mov    rbx,rdi
    0x26f04a9: call   1f90230 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f04ae: cmp    eax,ebp
    0x26f04b0: jbe    26f04e6
    0x26f04b2: mov    r14d,ebp
    0x26f04b5: mov    rdi,rbx
    0x26f04b8: mov    rsi,r14
    0x26f04bb: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f04c0: mov    rdi,rax
    0x26f04c3: call   1f2f360 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::NextUnused() const@plt>
    0x26f04c8: cmp    eax,0xffffffff
    0x26f04cb: jne    26f04e6
    0x26f04cd: mov    rdi,rbx
    0x26f04d0: mov    rsi,r14
    0x26f04d3: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f04d8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f04db: mov    rdi,rax
    0x26f04de: call   1f83560 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Uninitialize(int)@plt>
    0x26f04e3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f04e6: pop    rbx
    0x26f04e7: pop    r14
    0x26f04e9: pop    rbp
    0x26f04ea: ret
    */
    xp2::unimplemented(0x26f04a0);
}

// XP2 pending 0x26c4c30
BlackboardVector<xp2::Type<"bool">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c30: push   rbx
    0x26c4c31: mov    rbx,rdi
    0x26c4c34: call   1f612f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c39: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c40: pop    rbx
    0x26c4c41: ret
    */
    xp2::unimplemented(0x26c4c30);
}

// XP2 pending 0x26c4e00
BlackboardVector<xp2::Type<"bool">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e00: jmp    1f4bb10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4e00);
}

// XP2 pending 0x26c4ea0
void BlackboardVector<xp2::Type<"bool">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ea0: jmp    1eb8320 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4ea0);
}

// XP2 pending 0x26c4fa0
void BlackboardVector<xp2::Type<"bool">>::clear() {
    /* XP2 assembly
    0x26c4fa0: push   rbx
    0x26c4fa1: mov    rbx,rdi
    0x26c4fa4: call   1ef5190 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4fa9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4fb0: pop    rbx
    0x26c4fb1: ret
    */
    xp2::unimplemented(0x26c4fa0);
}

// XP2 pending 0x26c5570
bool & BlackboardVector<xp2::Type<"bool">>::emplace() {
    /* XP2 assembly
    0x26c5570: push   r14
    0x26c5572: push   rbx
    0x26c5573: push   rax
    0x26c5574: mov    rbx,rdi
    0x26c5577: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c557b: test   rsi,rsi
    0x26c557e: js     26c55a0
    0x26c5580: mov    rdi,rbx
    0x26c5583: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5588: mov    r14,rax
    0x26c558b: mov    rdi,r14
    0x26c558e: call   1e7afd0 <GameCore::AI::BehaviorTree::BlackboardData<bool>::NextUnused() const@plt>
    0x26c5593: mov    DWORD PTR [rbx+0x18],eax
    0x26c5596: mov    rdi,r14
    0x26c5599: call   1e29420 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Reset()@plt>
    0x26c559e: jmp    26c55ab
    0x26c55a0: mov    rdi,rbx
    0x26c55a3: call   1f840f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c55a8: mov    r14,rax
    0x26c55ab: mov    rdi,r14
    0x26c55ae: add    rsp,0x8
    0x26c55b2: pop    rbx
    0x26c55b3: pop    r14
    0x26c55b5: jmp    1ed6d00 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data()@plt>
    */
    xp2::unimplemented(0x26c5570);
}

// XP2 pending 0x26cd990
void BlackboardVector<xp2::Type<"bool">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"bool">> & writeTo) {
    /* XP2 assembly
    0x26cd990: push   r14
    0x26cd992: push   rbx
    0x26cd993: push   rax
    0x26cd994: mov    rbx,rsi
    0x26cd997: mov    r14,rdi
    0x26cd99a: lea    rsi,[rsp+0x4]
    0x26cd99f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd9a4: mov    rdi,r14
    0x26cd9a7: mov    rsi,rbx
    0x26cd9aa: call   1f79a60 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd9af: add    rbx,0x18
    0x26cd9b3: mov    rdi,r14
    0x26cd9b6: mov    rsi,rbx
    0x26cd9b9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd9be: add    rsp,0x8
    0x26cd9c2: pop    rbx
    0x26cd9c3: pop    r14
    0x26cd9c5: ret
    */
    xp2::unimplemented(0x26cd990);
}

// XP2 pending 0x26cedc0
void BlackboardVector<xp2::Type<"bool">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"bool">> & readFrom) {
    /* XP2 assembly
    0x26cedc0: push   r14
    0x26cedc2: push   rbx
    0x26cedc3: push   rax
    0x26cedc4: mov    rbx,rsi
    0x26cedc7: mov    r14,rdi
    0x26cedca: mov    DWORD PTR [rsp+0x4],0x1
    0x26cedd2: lea    rsi,[rsp+0x4]
    0x26cedd7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ceddc: mov    rdi,r14
    0x26ceddf: mov    rsi,rbx
    0x26cede2: call   1e3f8e0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cede7: add    rbx,0x18
    0x26cedeb: mov    rdi,r14
    0x26cedee: mov    rsi,rbx
    0x26cedf1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cedf6: add    rsp,0x8
    0x26cedfa: pop    rbx
    0x26cedfb: pop    r14
    0x26cedfd: ret
    */
    xp2::unimplemented(0x26cedc0);
}

// XP2 pending 0x26d7e20
size_t BlackboardVector<xp2::Type<"bool">>::size() const {
    /* XP2 assembly
    0x26d7e20: push   rax
    0x26d7e21: call   1ef1d00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d7e26: mov    eax,eax
    0x26d7e28: pop    rcx
    0x26d7e29: ret
    */
    xp2::unimplemented(0x26d7e20);
}

// XP2 pending 0x26d7e30
bool & BlackboardVector<xp2::Type<"bool">>::at(int index) {
    /* XP2 assembly
    0x26d7e30: push   rax
    0x26d7e31: movsxd rsi,esi
    0x26d7e34: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d7e39: mov    rdi,rax
    0x26d7e3c: pop    rax
    0x26d7e3d: jmp    1ed6d00 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data()@plt>
    */
    xp2::unimplemented(0x26d7e30);
}

// XP2 pending 0x26e2660
int BlackboardVector<xp2::Type<"bool">>::emplace(const bool & val) {
    /* XP2 assembly
    0x26e2660: push   rbp
    0x26e2661: push   r15
    0x26e2663: push   r14
    0x26e2665: push   r12
    0x26e2667: push   rbx
    0x26e2668: mov    r15,rsi
    0x26e266b: mov    r14,rdi
    0x26e266e: movsxd rbx,DWORD PTR [r14+0x18]
    0x26e2672: test   rbx,rbx
    0x26e2675: js     26e26a9
    0x26e2677: mov    rdi,r14
    0x26e267a: mov    rsi,rbx
    0x26e267d: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e2682: mov    r12,rax
    0x26e2685: mov    rdi,r12
    0x26e2688: call   1e7afd0 <GameCore::AI::BehaviorTree::BlackboardData<bool>::NextUnused() const@plt>
    0x26e268d: mov    DWORD PTR [r14+0x18],eax
    0x26e2691: mov    rdi,r12
    0x26e2694: call   1e29420 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Reset()@plt>
    0x26e2699: mov    bpl,BYTE PTR [r15]
    0x26e269c: mov    rdi,r12
    0x26e269f: call   1ed6d00 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data()@plt>
    0x26e26a4: mov    BYTE PTR [rax],bpl
    0x26e26a7: jmp    26e26cb
    0x26e26a9: mov    bl,BYTE PTR [r15]
    0x26e26ac: mov    rdi,r14
    0x26e26af: call   1f840f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e26b4: mov    rdi,rax
    0x26e26b7: call   1ed6d00 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data()@plt>
    0x26e26bc: mov    BYTE PTR [rax],bl
    0x26e26be: mov    rdi,r14
    0x26e26c1: call   1ef1d00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e26c6: mov    ebx,eax
    0x26e26c8: add    ebx,0xffffffff
    0x26e26cb: mov    eax,ebx
    0x26e26cd: pop    rbx
    0x26e26ce: pop    r12
    0x26e26d0: pop    r14
    0x26e26d2: pop    r15
    0x26e26d4: pop    rbp
    0x26e26d5: ret
    */
    xp2::unimplemented(0x26e2660);
}

// XP2 pending 0x26e26e0
const bool & BlackboardVector<xp2::Type<"bool">>::operator[](int index) const {
    /* XP2 assembly
    0x26e26e0: push   rax
    0x26e26e1: movsxd rsi,esi
    0x26e26e4: call   1e1da00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e26e9: mov    rdi,rax
    0x26e26ec: pop    rax
    0x26e26ed: jmp    1f6fe80 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data() const@plt>
    */
    xp2::unimplemented(0x26e26e0);
}

// XP2 pending 0x26e3f40
bool & BlackboardVector<xp2::Type<"bool">>::operator[](int index) {
    /* XP2 assembly
    0x26e3f40: push   rax
    0x26e3f41: movsxd rsi,esi
    0x26e3f44: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f49: mov    rdi,rax
    0x26e3f4c: pop    rax
    0x26e3f4d: jmp    1ed6d00 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data()@plt>
    */
    xp2::unimplemented(0x26e3f40);
}

// XP2 pending 0x26e7420
BlackboardVector<xp2::Type<"bool">> & BlackboardVector<xp2::Type<"bool">>::operator=(const BlackboardVector<xp2::Type<"bool">> &) {
    /* XP2 assembly
    0x26e7420: push   r14
    0x26e7422: push   rbx
    0x26e7423: push   rax
    0x26e7424: mov    r14,rsi
    0x26e7427: mov    rbx,rdi
    0x26e742a: call   1ec8150 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e742f: mov    eax,DWORD PTR [r14+0x18]
    0x26e7433: mov    DWORD PTR [rbx+0x18],eax
    0x26e7436: mov    rax,rbx
    0x26e7439: add    rsp,0x8
    0x26e743d: pop    rbx
    0x26e743e: pop    r14
    0x26e7440: ret
    */
    xp2::unimplemented(0x26e7420);
}

// XP2 pending 0x26f01a0
void BlackboardVector<xp2::Type<"bool">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f01a0: push   rbp
    0x26f01a1: push   r14
    0x26f01a3: push   rbx
    0x26f01a4: mov    ebp,esi
    0x26f01a6: mov    rbx,rdi
    0x26f01a9: call   1ef1d00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f01ae: cmp    eax,ebp
    0x26f01b0: jbe    26f01e6
    0x26f01b2: mov    r14d,ebp
    0x26f01b5: mov    rdi,rbx
    0x26f01b8: mov    rsi,r14
    0x26f01bb: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f01c0: mov    rdi,rax
    0x26f01c3: call   1e7afd0 <GameCore::AI::BehaviorTree::BlackboardData<bool>::NextUnused() const@plt>
    0x26f01c8: cmp    eax,0xffffffff
    0x26f01cb: jne    26f01e6
    0x26f01cd: mov    rdi,rbx
    0x26f01d0: mov    rsi,r14
    0x26f01d3: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f01d8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f01db: mov    rdi,rax
    0x26f01de: call   1e766a0 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Uninitialize(int)@plt>
    0x26f01e3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f01e6: pop    rbx
    0x26f01e7: pop    r14
    0x26f01e9: pop    rbp
    0x26f01ea: ret
    */
    xp2::unimplemented(0x26f01a0);
}

// XP2 pending 0x26da280
size_t BlackboardVector<xp2::Type<"const FixedPointT<8>">>::size() const {
    /* XP2 assembly
    0x26da280: push   rax
    0x26da281: call   1e37e70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26da286: mov    eax,eax
    0x26da288: pop    rcx
    0x26da289: ret
    */
    xp2::unimplemented(0x26da280);
}

// XP2 pending 0x26da290
const xp2::Type<"FixedPointT<8>"> & BlackboardVector<xp2::Type<"const FixedPointT<8>">>::at(int index) {
    /* XP2 assembly
    0x26da290: push   rax
    0x26da291: movsxd rsi,esi
    0x26da294: call   1e36a90 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26da299: mov    rdi,rax
    0x26da29c: pop    rax
    0x26da29d: jmp    1f5b6c0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>::Data()@plt>
    */
    xp2::unimplemented(0x26da290);
}

// XP2 pending 0x26f0720
void BlackboardVector<xp2::Type<"const FixedPointT<8>">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0720: push   rbp
    0x26f0721: push   r14
    0x26f0723: push   rbx
    0x26f0724: mov    ebp,esi
    0x26f0726: mov    rbx,rdi
    0x26f0729: call   1e37e70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f072e: cmp    eax,ebp
    0x26f0730: jbe    26f0766
    0x26f0732: mov    r14d,ebp
    0x26f0735: mov    rdi,rbx
    0x26f0738: mov    rsi,r14
    0x26f073b: call   1e36a90 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0740: mov    rdi,rax
    0x26f0743: call   1e477c0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>::NextUnused() const@plt>
    0x26f0748: cmp    eax,0xffffffff
    0x26f074b: jne    26f0766
    0x26f074d: mov    rdi,rbx
    0x26f0750: mov    rsi,r14
    0x26f0753: call   1e36a90 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0758: mov    esi,DWORD PTR [rbx+0x18]
    0x26f075b: mov    rdi,rax
    0x26f075e: call   1ec7120 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>::Uninitialize(int)@plt>
    0x26f0763: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0766: pop    rbx
    0x26f0767: pop    r14
    0x26f0769: pop    rbp
    0x26f076a: ret
    */
    xp2::unimplemented(0x26f0720);
}

// XP2 pending 0x26b2330
size_t BlackboardVector<xp2::Type<"const GameCore::PlotCoord">>::size() const {
    /* XP2 assembly
    0x26b2330: push   rax
    0x26b2331: call   1f8f600 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2336: mov    eax,eax
    0x26b2338: pop    rcx
    0x26b2339: ret
    */
    xp2::unimplemented(0x26b2330);
}

// XP2 pending 0x26b2340
const GameCore::PlotCoord & BlackboardVector<xp2::Type<"const GameCore::PlotCoord">>::at(int index) {
    /* XP2 assembly
    0x26b2340: push   rax
    0x26b2341: movsxd rsi,esi
    0x26b2344: call   1e44640 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b2349: mov    rdi,rax
    0x26b234c: pop    rax
    0x26b234d: jmp    1f5e3b0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>::Data()@plt>
    */
    xp2::unimplemented(0x26b2340);
}

// XP2 pending 0x26f0350
void BlackboardVector<xp2::Type<"const GameCore::PlotCoord">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0350: push   rbp
    0x26f0351: push   r14
    0x26f0353: push   rbx
    0x26f0354: mov    ebp,esi
    0x26f0356: mov    rbx,rdi
    0x26f0359: call   1f8f600 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f035e: cmp    eax,ebp
    0x26f0360: jbe    26f0396
    0x26f0362: mov    r14d,ebp
    0x26f0365: mov    rdi,rbx
    0x26f0368: mov    rsi,r14
    0x26f036b: call   1e44640 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0370: mov    rdi,rax
    0x26f0373: call   1f830f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>::NextUnused() const@plt>
    0x26f0378: cmp    eax,0xffffffff
    0x26f037b: jne    26f0396
    0x26f037d: mov    rdi,rbx
    0x26f0380: mov    rsi,r14
    0x26f0383: call   1e44640 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0388: mov    esi,DWORD PTR [rbx+0x18]
    0x26f038b: mov    rdi,rax
    0x26f038e: call   1f27120 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>::Uninitialize(int)@plt>
    0x26f0393: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0396: pop    rbx
    0x26f0397: pop    r14
    0x26f0399: pop    rbp
    0x26f039a: ret
    */
    xp2::unimplemented(0x26f0350);
}

// XP2 pending 0x26d45f0
size_t BlackboardVector<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::size() const {
    /* XP2 assembly
    0x26d45f0: push   rax
    0x26d45f1: call   1ebda00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d45f6: mov    eax,eax
    0x26d45f8: pop    rcx
    0x26d45f9: ret
    */
    xp2::unimplemented(0x26d45f0);
}

// XP2 pending 0x26d4600
const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & BlackboardVector<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::at(int index) {
    /* XP2 assembly
    0x26d4600: push   rax
    0x26d4601: movsxd rsi,esi
    0x26d4604: call   1f9efb0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d4609: mov    rdi,rax
    0x26d460c: pop    rax
    0x26d460d: jmp    1e29f00 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Data()@plt>
    */
    xp2::unimplemented(0x26d4600);
}

// XP2 pending 0x26f06b0
void BlackboardVector<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f06b0: push   rbp
    0x26f06b1: push   r14
    0x26f06b3: push   rbx
    0x26f06b4: mov    ebp,esi
    0x26f06b6: mov    rbx,rdi
    0x26f06b9: call   1ebda00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f06be: cmp    eax,ebp
    0x26f06c0: jbe    26f06f6
    0x26f06c2: mov    r14d,ebp
    0x26f06c5: mov    rdi,rbx
    0x26f06c8: mov    rsi,r14
    0x26f06cb: call   1f9efb0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f06d0: mov    rdi,rax
    0x26f06d3: call   1f54b90 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::NextUnused() const@plt>
    0x26f06d8: cmp    eax,0xffffffff
    0x26f06db: jne    26f06f6
    0x26f06dd: mov    rdi,rbx
    0x26f06e0: mov    rsi,r14
    0x26f06e3: call   1f9efb0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f06e8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f06eb: mov    rdi,rax
    0x26f06ee: call   1e51cd0 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Uninitialize(int)@plt>
    0x26f06f3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f06f6: pop    rbx
    0x26f06f7: pop    r14
    0x26f06f9: pop    rbp
    0x26f06fa: ret
    */
    xp2::unimplemented(0x26f06b0);
}

// XP2 pending 0x26d17f0
size_t BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d17f0: push   rax
    0x26d17f1: call   1f812a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d17f6: mov    eax,eax
    0x26d17f8: pop    rcx
    0x26d17f9: ret
    */
    xp2::unimplemented(0x26d17f0);
}

// XP2 pending 0x26d1800
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d1800: push   rax
    0x26d1801: movsxd rsi,esi
    0x26d1804: call   1e67620 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1809: mov    rdi,rax
    0x26d180c: pop    rax
    0x26d180d: jmp    1edc5a0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    xp2::unimplemented(0x26d1800);
}

// XP2 pending 0x26f0270
void BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0270: push   rbp
    0x26f0271: push   r14
    0x26f0273: push   rbx
    0x26f0274: mov    ebp,esi
    0x26f0276: mov    rbx,rdi
    0x26f0279: call   1f812a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f027e: cmp    eax,ebp
    0x26f0280: jbe    26f02b6
    0x26f0282: mov    r14d,ebp
    0x26f0285: mov    rdi,rbx
    0x26f0288: mov    rsi,r14
    0x26f028b: call   1e67620 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0290: mov    rdi,rax
    0x26f0293: call   1e1c740 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::NextUnused() const@plt>
    0x26f0298: cmp    eax,0xffffffff
    0x26f029b: jne    26f02b6
    0x26f029d: mov    rdi,rbx
    0x26f02a0: mov    rsi,r14
    0x26f02a3: call   1e67620 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f02a8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f02ab: mov    rdi,rax
    0x26f02ae: call   1ea98e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Uninitialize(int)@plt>
    0x26f02b3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f02b6: pop    rbx
    0x26f02b7: pop    r14
    0x26f02b9: pop    rbp
    0x26f02ba: ret
    */
    xp2::unimplemented(0x26f0270);
}

// XP2 pending 0x26d1970
size_t BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d1970: push   rax
    0x26d1971: call   1e540b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d1976: mov    eax,eax
    0x26d1978: pop    rcx
    0x26d1979: ret
    */
    xp2::unimplemented(0x26d1970);
}

// XP2 pending 0x26d1980
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d1980: push   rax
    0x26d1981: movsxd rsi,esi
    0x26d1984: call   1fae6d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1989: mov    rdi,rax
    0x26d198c: pop    rax
    0x26d198d: jmp    1ea36f0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    xp2::unimplemented(0x26d1980);
}

// XP2 pending 0x26f0430
void BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0430: push   rbp
    0x26f0431: push   r14
    0x26f0433: push   rbx
    0x26f0434: mov    ebp,esi
    0x26f0436: mov    rbx,rdi
    0x26f0439: call   1e540b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f043e: cmp    eax,ebp
    0x26f0440: jbe    26f0476
    0x26f0442: mov    r14d,ebp
    0x26f0445: mov    rdi,rbx
    0x26f0448: mov    rsi,r14
    0x26f044b: call   1fae6d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0450: mov    rdi,rax
    0x26f0453: call   1eb5aa0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::NextUnused() const@plt>
    0x26f0458: cmp    eax,0xffffffff
    0x26f045b: jne    26f0476
    0x26f045d: mov    rdi,rbx
    0x26f0460: mov    rsi,r14
    0x26f0463: call   1fae6d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0468: mov    esi,DWORD PTR [rbx+0x18]
    0x26f046b: mov    rdi,rax
    0x26f046e: call   1e0b520 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Uninitialize(int)@plt>
    0x26f0473: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0476: pop    rbx
    0x26f0477: pop    r14
    0x26f0479: pop    rbp
    0x26f047a: ret
    */
    xp2::unimplemented(0x26f0430);
}

// XP2 pending 0x26ddbd0
size_t BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26ddbd0: push   rax
    0x26ddbd1: call   1f3fb20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ddbd6: mov    eax,eax
    0x26ddbd8: pop    rcx
    0x26ddbd9: ret
    */
    xp2::unimplemented(0x26ddbd0);
}

// XP2 pending 0x26ddbe0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26ddbe0: push   rax
    0x26ddbe1: movsxd rsi,esi
    0x26ddbe4: call   1f52d50 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26ddbe9: mov    rdi,rax
    0x26ddbec: pop    rax
    0x26ddbed: jmp    1f76db0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    xp2::unimplemented(0x26ddbe0);
}

// XP2 pending 0x26f0570
void BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0570: push   rbp
    0x26f0571: push   r14
    0x26f0573: push   rbx
    0x26f0574: mov    ebp,esi
    0x26f0576: mov    rbx,rdi
    0x26f0579: call   1f3fb20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f057e: cmp    eax,ebp
    0x26f0580: jbe    26f05b6
    0x26f0582: mov    r14d,ebp
    0x26f0585: mov    rdi,rbx
    0x26f0588: mov    rsi,r14
    0x26f058b: call   1f52d50 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0590: mov    rdi,rax
    0x26f0593: call   1f2e420 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::NextUnused() const@plt>
    0x26f0598: cmp    eax,0xffffffff
    0x26f059b: jne    26f05b6
    0x26f059d: mov    rdi,rbx
    0x26f05a0: mov    rsi,r14
    0x26f05a3: call   1f52d50 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f05a8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f05ab: mov    rdi,rax
    0x26f05ae: call   1f62ac0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Uninitialize(int)@plt>
    0x26f05b3: mov    DWORD PTR [rbx+0x18],ebp
    0x26f05b6: pop    rbx
    0x26f05b7: pop    r14
    0x26f05b9: pop    rbp
    0x26f05ba: ret
    */
    xp2::unimplemented(0x26f0570);
}

// XP2 pending 0x26d1870
size_t BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d1870: push   rax
    0x26d1871: call   1f82010 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d1876: mov    eax,eax
    0x26d1878: pop    rcx
    0x26d1879: ret
    */
    xp2::unimplemented(0x26d1870);
}

// XP2 pending 0x26d1880
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d1880: push   rax
    0x26d1881: movsxd rsi,esi
    0x26d1884: call   1e37ff0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1889: mov    rdi,rax
    0x26d188c: pop    rax
    0x26d188d: jmp    1ebda10 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    xp2::unimplemented(0x26d1880);
}

// XP2 pending 0x26f02e0
void BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f02e0: push   rbp
    0x26f02e1: push   r14
    0x26f02e3: push   rbx
    0x26f02e4: mov    ebp,esi
    0x26f02e6: mov    rbx,rdi
    0x26f02e9: call   1f82010 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f02ee: cmp    eax,ebp
    0x26f02f0: jbe    26f0326
    0x26f02f2: mov    r14d,ebp
    0x26f02f5: mov    rdi,rbx
    0x26f02f8: mov    rsi,r14
    0x26f02fb: call   1e37ff0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0300: mov    rdi,rax
    0x26f0303: call   1f39930 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::NextUnused() const@plt>
    0x26f0308: cmp    eax,0xffffffff
    0x26f030b: jne    26f0326
    0x26f030d: mov    rdi,rbx
    0x26f0310: mov    rsi,r14
    0x26f0313: call   1e37ff0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0318: mov    esi,DWORD PTR [rbx+0x18]
    0x26f031b: mov    rdi,rax
    0x26f031e: call   1ed51e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Uninitialize(int)@plt>
    0x26f0323: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0326: pop    rbx
    0x26f0327: pop    r14
    0x26f0329: pop    rbp
    0x26f032a: ret
    */
    xp2::unimplemented(0x26f02e0);
}

// XP2 pending 0x26d18f0
size_t BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d18f0: push   rax
    0x26d18f1: call   1ee0f10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d18f6: mov    eax,eax
    0x26d18f8: pop    rcx
    0x26d18f9: ret
    */
    xp2::unimplemented(0x26d18f0);
}

// XP2 pending 0x26d1900
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d1900: push   rax
    0x26d1901: movsxd rsi,esi
    0x26d1904: call   1fa4220 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1909: mov    rdi,rax
    0x26d190c: pop    rax
    0x26d190d: jmp    1e25ef0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    xp2::unimplemented(0x26d1900);
}

// XP2 pending 0x26f03c0
void BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f03c0: push   rbp
    0x26f03c1: push   r14
    0x26f03c3: push   rbx
    0x26f03c4: mov    ebp,esi
    0x26f03c6: mov    rbx,rdi
    0x26f03c9: call   1ee0f10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f03ce: cmp    eax,ebp
    0x26f03d0: jbe    26f0406
    0x26f03d2: mov    r14d,ebp
    0x26f03d5: mov    rdi,rbx
    0x26f03d8: mov    rsi,r14
    0x26f03db: call   1fa4220 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f03e0: mov    rdi,rax
    0x26f03e3: call   1ef2590 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::NextUnused() const@plt>
    0x26f03e8: cmp    eax,0xffffffff
    0x26f03eb: jne    26f0406
    0x26f03ed: mov    rdi,rbx
    0x26f03f0: mov    rsi,r14
    0x26f03f3: call   1fa4220 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f03f8: mov    esi,DWORD PTR [rbx+0x18]
    0x26f03fb: mov    rdi,rax
    0x26f03fe: call   1fafe20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Uninitialize(int)@plt>
    0x26f0403: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0406: pop    rbx
    0x26f0407: pop    r14
    0x26f0409: pop    rbp
    0x26f040a: ret
    */
    xp2::unimplemented(0x26f03c0);
}

// XP2 pending 0x26d1770
size_t BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d1770: push   rax
    0x26d1771: call   1ee1510 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d1776: mov    eax,eax
    0x26d1778: pop    rcx
    0x26d1779: ret
    */
    xp2::unimplemented(0x26d1770);
}

// XP2 pending 0x26d1780
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d1780: push   rax
    0x26d1781: movsxd rsi,esi
    0x26d1784: call   1f8e420 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1789: mov    rdi,rax
    0x26d178c: pop    rax
    0x26d178d: jmp    1f18dc0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    xp2::unimplemented(0x26d1780);
}

// XP2 pending 0x26f0200
void BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0200: push   rbp
    0x26f0201: push   r14
    0x26f0203: push   rbx
    0x26f0204: mov    ebp,esi
    0x26f0206: mov    rbx,rdi
    0x26f0209: call   1ee1510 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f020e: cmp    eax,ebp
    0x26f0210: jbe    26f0246
    0x26f0212: mov    r14d,ebp
    0x26f0215: mov    rdi,rbx
    0x26f0218: mov    rsi,r14
    0x26f021b: call   1f8e420 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0220: mov    rdi,rax
    0x26f0223: call   1f21f20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::NextUnused() const@plt>
    0x26f0228: cmp    eax,0xffffffff
    0x26f022b: jne    26f0246
    0x26f022d: mov    rdi,rbx
    0x26f0230: mov    rsi,r14
    0x26f0233: call   1f8e420 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0238: mov    esi,DWORD PTR [rbx+0x18]
    0x26f023b: mov    rdi,rax
    0x26f023e: call   1f72b00 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Uninitialize(int)@plt>
    0x26f0243: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0246: pop    rbx
    0x26f0247: pop    r14
    0x26f0249: pop    rbp
    0x26f024a: ret
    */
    xp2::unimplemented(0x26f0200);
}

// XP2 pending 0x26d4570
size_t BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::size() const {
    /* XP2 assembly
    0x26d4570: push   rax
    0x26d4571: call   1e89570 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d4576: mov    eax,eax
    0x26d4578: pop    rcx
    0x26d4579: ret
    */
    xp2::unimplemented(0x26d4570);
}

// XP2 pending 0x26d4580
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::at(int index) {
    /* XP2 assembly
    0x26d4580: push   rax
    0x26d4581: movsxd rsi,esi
    0x26d4584: call   1e18850 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d4589: mov    rdi,rax
    0x26d458c: pop    rax
    0x26d458d: jmp    1eca5e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    xp2::unimplemented(0x26d4580);
}

// XP2 pending 0x26f0a40
void BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0a40: push   rbp
    0x26f0a41: push   r14
    0x26f0a43: push   rbx
    0x26f0a44: mov    ebp,esi
    0x26f0a46: mov    rbx,rdi
    0x26f0a49: call   1e89570 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f0a4e: cmp    eax,ebp
    0x26f0a50: jbe    26f0a86
    0x26f0a52: mov    r14d,ebp
    0x26f0a55: mov    rdi,rbx
    0x26f0a58: mov    rsi,r14
    0x26f0a5b: call   1e18850 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0a60: mov    rdi,rax
    0x26f0a63: call   1e4f380 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::NextUnused() const@plt>
    0x26f0a68: cmp    eax,0xffffffff
    0x26f0a6b: jne    26f0a86
    0x26f0a6d: mov    rdi,rbx
    0x26f0a70: mov    rsi,r14
    0x26f0a73: call   1e18850 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0a78: mov    esi,DWORD PTR [rbx+0x18]
    0x26f0a7b: mov    rdi,rax
    0x26f0a7e: call   1f11890 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Uninitialize(int)@plt>
    0x26f0a83: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0a86: pop    rbx
    0x26f0a87: pop    r14
    0x26f0a89: pop    rbp
    0x26f0a8a: ret
    */
    xp2::unimplemented(0x26f0a40);
}

// XP2 pending 0x26b37c0
size_t BlackboardVector<xp2::Type<"const bool">>::size() const {
    /* XP2 assembly
    0x26b37c0: push   rax
    0x26b37c1: call   1e98990 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b37c6: mov    eax,eax
    0x26b37c8: pop    rcx
    0x26b37c9: ret
    */
    xp2::unimplemented(0x26b37c0);
}

// XP2 pending 0x26b37d0
const bool & BlackboardVector<xp2::Type<"const bool">>::at(int index) {
    /* XP2 assembly
    0x26b37d0: push   rax
    0x26b37d1: movsxd rsi,esi
    0x26b37d4: call   1fae3f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b37d9: mov    rdi,rax
    0x26b37dc: pop    rax
    0x26b37dd: jmp    1ed4640 <GameCore::AI::BehaviorTree::BlackboardData<bool const>::Data()@plt>
    */
    xp2::unimplemented(0x26b37d0);
}

// XP2 pending 0x26f0130
void BlackboardVector<xp2::Type<"const bool">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0130: push   rbp
    0x26f0131: push   r14
    0x26f0133: push   rbx
    0x26f0134: mov    ebp,esi
    0x26f0136: mov    rbx,rdi
    0x26f0139: call   1e98990 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f013e: cmp    eax,ebp
    0x26f0140: jbe    26f0176
    0x26f0142: mov    r14d,ebp
    0x26f0145: mov    rdi,rbx
    0x26f0148: mov    rsi,r14
    0x26f014b: call   1fae3f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0150: mov    rdi,rax
    0x26f0153: call   1e704f0 <GameCore::AI::BehaviorTree::BlackboardData<bool const>::NextUnused() const@plt>
    0x26f0158: cmp    eax,0xffffffff
    0x26f015b: jne    26f0176
    0x26f015d: mov    rdi,rbx
    0x26f0160: mov    rsi,r14
    0x26f0163: call   1fae3f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0168: mov    esi,DWORD PTR [rbx+0x18]
    0x26f016b: mov    rdi,rax
    0x26f016e: call   1f43a80 <GameCore::AI::BehaviorTree::BlackboardData<bool const>::Uninitialize(int)@plt>
    0x26f0173: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0176: pop    rbx
    0x26f0177: pop    r14
    0x26f0179: pop    rbp
    0x26f017a: ret
    */
    xp2::unimplemented(0x26f0130);
}

// XP2 pending 0x26b35f0
size_t BlackboardVector<xp2::Type<"const int">>::size() const {
    /* XP2 assembly
    0x26b35f0: push   rax
    0x26b35f1: call   1ed3d00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b35f6: mov    eax,eax
    0x26b35f8: pop    rcx
    0x26b35f9: ret
    */
    xp2::unimplemented(0x26b35f0);
}

// XP2 pending 0x26b3600
const int & BlackboardVector<xp2::Type<"const int">>::at(int index) {
    /* XP2 assembly
    0x26b3600: push   rax
    0x26b3601: movsxd rsi,esi
    0x26b3604: call   1f233f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b3609: mov    rdi,rax
    0x26b360c: pop    rax
    0x26b360d: jmp    1ea4da0 <GameCore::AI::BehaviorTree::BlackboardData<int const>::Data()@plt>
    */
    xp2::unimplemented(0x26b3600);
}

// XP2 pending 0x26f0500
void BlackboardVector<xp2::Type<"const int">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0500: push   rbp
    0x26f0501: push   r14
    0x26f0503: push   rbx
    0x26f0504: mov    ebp,esi
    0x26f0506: mov    rbx,rdi
    0x26f0509: call   1ed3d00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f050e: cmp    eax,ebp
    0x26f0510: jbe    26f0546
    0x26f0512: mov    r14d,ebp
    0x26f0515: mov    rdi,rbx
    0x26f0518: mov    rsi,r14
    0x26f051b: call   1f233f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0520: mov    rdi,rax
    0x26f0523: call   1e92000 <GameCore::AI::BehaviorTree::BlackboardData<int const>::NextUnused() const@plt>
    0x26f0528: cmp    eax,0xffffffff
    0x26f052b: jne    26f0546
    0x26f052d: mov    rdi,rbx
    0x26f0530: mov    rsi,r14
    0x26f0533: call   1f233f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0538: mov    esi,DWORD PTR [rbx+0x18]
    0x26f053b: mov    rdi,rax
    0x26f053e: call   1e3b900 <GameCore::AI::BehaviorTree::BlackboardData<int const>::Uninitialize(int)@plt>
    0x26f0543: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0546: pop    rbx
    0x26f0547: pop    r14
    0x26f0549: pop    rbp
    0x26f054a: ret
    */
    xp2::unimplemented(0x26f0500);
}

// XP2 pending 0x26ddc50
size_t BlackboardVector<xp2::Type<"const unsigned int">>::size() const {
    /* XP2 assembly
    0x26ddc50: push   rax
    0x26ddc51: call   1f61c30 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ddc56: mov    eax,eax
    0x26ddc58: pop    rcx
    0x26ddc59: ret
    */
    xp2::unimplemented(0x26ddc50);
}

// XP2 pending 0x26ddc60
const unsigned int & BlackboardVector<xp2::Type<"const unsigned int">>::at(int index) {
    /* XP2 assembly
    0x26ddc60: push   rax
    0x26ddc61: movsxd rsi,esi
    0x26ddc64: call   1e0a4e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26ddc69: mov    rdi,rax
    0x26ddc6c: pop    rax
    0x26ddc6d: jmp    1e43930 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>::Data()@plt>
    */
    xp2::unimplemented(0x26ddc60);
}

// XP2 pending 0x26f05e0
void BlackboardVector<xp2::Type<"const unsigned int">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f05e0: push   rbp
    0x26f05e1: push   r14
    0x26f05e3: push   rbx
    0x26f05e4: mov    ebp,esi
    0x26f05e6: mov    rbx,rdi
    0x26f05e9: call   1f61c30 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f05ee: cmp    eax,ebp
    0x26f05f0: jbe    26f0626
    0x26f05f2: mov    r14d,ebp
    0x26f05f5: mov    rdi,rbx
    0x26f05f8: mov    rsi,r14
    0x26f05fb: call   1e0a4e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0600: mov    rdi,rax
    0x26f0603: call   1e11d10 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>::NextUnused() const@plt>
    0x26f0608: cmp    eax,0xffffffff
    0x26f060b: jne    26f0626
    0x26f060d: mov    rdi,rbx
    0x26f0610: mov    rsi,r14
    0x26f0613: call   1e0a4e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0618: mov    esi,DWORD PTR [rbx+0x18]
    0x26f061b: mov    rdi,rax
    0x26f061e: call   1eed930 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>::Uninitialize(int)@plt>
    0x26f0623: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0626: pop    rbx
    0x26f0627: pop    r14
    0x26f0629: pop    rbp
    0x26f062a: ret
    */
    xp2::unimplemented(0x26f05e0);
}

// XP2 pending 0x26c4c10
BlackboardVector<xp2::Type<"int">>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c10: push   rbx
    0x26c4c11: mov    rbx,rdi
    0x26c4c14: call   1ea63d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c19: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c20: pop    rbx
    0x26c4c21: ret
    */
    xp2::unimplemented(0x26c4c10);
}

// XP2 pending 0x26c4e10
BlackboardVector<xp2::Type<"int">>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e10: jmp    1e84570 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4e10);
}

// XP2 pending 0x26c4e90
void BlackboardVector<xp2::Type<"int">>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e90: jmp    1e1b2e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x26c4e90);
}

// XP2 pending 0x26c4f80
void BlackboardVector<xp2::Type<"int">>::clear() {
    /* XP2 assembly
    0x26c4f80: push   rbx
    0x26c4f81: mov    rbx,rdi
    0x26c4f84: call   1e69960 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f89: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f90: pop    rbx
    0x26c4f91: ret
    */
    xp2::unimplemented(0x26c4f80);
}

// XP2 pending 0x26c5520
int & BlackboardVector<xp2::Type<"int">>::emplace() {
    /* XP2 assembly
    0x26c5520: push   r14
    0x26c5522: push   rbx
    0x26c5523: push   rax
    0x26c5524: mov    rbx,rdi
    0x26c5527: movsxd rsi,DWORD PTR [rbx+0x18]
    0x26c552b: test   rsi,rsi
    0x26c552e: js     26c5550
    0x26c5530: mov    rdi,rbx
    0x26c5533: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26c5538: mov    r14,rax
    0x26c553b: mov    rdi,r14
    0x26c553e: call   1eaaf50 <GameCore::AI::BehaviorTree::BlackboardData<int>::NextUnused() const@plt>
    0x26c5543: mov    DWORD PTR [rbx+0x18],eax
    0x26c5546: mov    rdi,r14
    0x26c5549: call   1e91880 <GameCore::AI::BehaviorTree::BlackboardData<int>::Reset()@plt>
    0x26c554e: jmp    26c555b
    0x26c5550: mov    rdi,rbx
    0x26c5553: call   1fa1f60 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26c5558: mov    r14,rax
    0x26c555b: mov    rdi,r14
    0x26c555e: add    rsp,0x8
    0x26c5562: pop    rbx
    0x26c5563: pop    r14
    0x26c5565: jmp    1e91a00 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data()@plt>
    */
    xp2::unimplemented(0x26c5520);
}

// XP2 pending 0x26cd850
void BlackboardVector<xp2::Type<"int">>::Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"int">> & writeTo) {
    /* XP2 assembly
    0x26cd850: push   r14
    0x26cd852: push   rbx
    0x26cd853: push   rax
    0x26cd854: mov    rbx,rsi
    0x26cd857: mov    r14,rdi
    0x26cd85a: lea    rsi,[rsp+0x4]
    0x26cd85f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd864: mov    rdi,r14
    0x26cd867: mov    rsi,rbx
    0x26cd86a: call   1f24610 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd86f: add    rbx,0x18
    0x26cd873: mov    rdi,r14
    0x26cd876: mov    rsi,rbx
    0x26cd879: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd87e: add    rsp,0x8
    0x26cd882: pop    rbx
    0x26cd883: pop    r14
    0x26cd885: ret
    */
    xp2::unimplemented(0x26cd850);
}

// XP2 pending 0x26cec00
void BlackboardVector<xp2::Type<"int">>::Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"int">> & readFrom) {
    /* XP2 assembly
    0x26cec00: push   r14
    0x26cec02: push   rbx
    0x26cec03: push   rax
    0x26cec04: mov    rbx,rsi
    0x26cec07: mov    r14,rdi
    0x26cec0a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cec12: lea    rsi,[rsp+0x4]
    0x26cec17: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cec1c: mov    rdi,r14
    0x26cec1f: mov    rsi,rbx
    0x26cec22: call   1f6d3a0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cec27: add    rbx,0x18
    0x26cec2b: mov    rdi,r14
    0x26cec2e: mov    rsi,rbx
    0x26cec31: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cec36: add    rsp,0x8
    0x26cec3a: pop    rbx
    0x26cec3b: pop    r14
    0x26cec3d: ret
    */
    xp2::unimplemented(0x26cec00);
}

// XP2 pending 0x26d50c0
size_t BlackboardVector<xp2::Type<"int">>::size() const {
    /* XP2 assembly
    0x26d50c0: push   rax
    0x26d50c1: call   1f84740 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d50c6: mov    eax,eax
    0x26d50c8: pop    rcx
    0x26d50c9: ret
    */
    xp2::unimplemented(0x26d50c0);
}

// XP2 pending 0x26d50d0
int & BlackboardVector<xp2::Type<"int">>::at(int index) {
    /* XP2 assembly
    0x26d50d0: push   rax
    0x26d50d1: movsxd rsi,esi
    0x26d50d4: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d50d9: mov    rdi,rax
    0x26d50dc: pop    rax
    0x26d50dd: jmp    1e91a00 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data()@plt>
    */
    xp2::unimplemented(0x26d50d0);
}

// XP2 pending 0x26e2580
int BlackboardVector<xp2::Type<"int">>::emplace(const int & val) {
    /* XP2 assembly
    0x26e2580: push   rbp
    0x26e2581: push   r15
    0x26e2583: push   r14
    0x26e2585: push   r12
    0x26e2587: push   rbx
    0x26e2588: mov    r15,rsi
    0x26e258b: mov    r14,rdi
    0x26e258e: movsxd rbx,DWORD PTR [r14+0x18]
    0x26e2592: test   rbx,rbx
    0x26e2595: js     26e25c8
    0x26e2597: mov    rdi,r14
    0x26e259a: mov    rsi,rbx
    0x26e259d: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e25a2: mov    r12,rax
    0x26e25a5: mov    rdi,r12
    0x26e25a8: call   1eaaf50 <GameCore::AI::BehaviorTree::BlackboardData<int>::NextUnused() const@plt>
    0x26e25ad: mov    DWORD PTR [r14+0x18],eax
    0x26e25b1: mov    rdi,r12
    0x26e25b4: call   1e91880 <GameCore::AI::BehaviorTree::BlackboardData<int>::Reset()@plt>
    0x26e25b9: mov    ebp,DWORD PTR [r15]
    0x26e25bc: mov    rdi,r12
    0x26e25bf: call   1e91a00 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data()@plt>
    0x26e25c4: mov    DWORD PTR [rax],ebp
    0x26e25c6: jmp    26e25ea
    0x26e25c8: mov    ebx,DWORD PTR [r15]
    0x26e25cb: mov    rdi,r14
    0x26e25ce: call   1fa1f60 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26e25d3: mov    rdi,rax
    0x26e25d6: call   1e91a00 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data()@plt>
    0x26e25db: mov    DWORD PTR [rax],ebx
    0x26e25dd: mov    rdi,r14
    0x26e25e0: call   1f84740 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e25e5: mov    ebx,eax
    0x26e25e7: add    ebx,0xffffffff
    0x26e25ea: mov    eax,ebx
    0x26e25ec: pop    rbx
    0x26e25ed: pop    r12
    0x26e25ef: pop    r14
    0x26e25f1: pop    r15
    0x26e25f3: pop    rbp
    0x26e25f4: ret
    */
    xp2::unimplemented(0x26e2580);
}

// XP2 pending 0x26e2600
const int & BlackboardVector<xp2::Type<"int">>::operator[](int index) const {
    /* XP2 assembly
    0x26e2600: push   rax
    0x26e2601: movsxd rsi,esi
    0x26e2604: call   1ee83f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2609: mov    rdi,rax
    0x26e260c: pop    rax
    0x26e260d: jmp    1e658e0 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data() const@plt>
    */
    xp2::unimplemented(0x26e2600);
}

// XP2 pending 0x26e3f00
int & BlackboardVector<xp2::Type<"int">>::operator[](int index) {
    /* XP2 assembly
    0x26e3f00: push   rax
    0x26e3f01: movsxd rsi,esi
    0x26e3f04: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f09: mov    rdi,rax
    0x26e3f0c: pop    rax
    0x26e3f0d: jmp    1e91a00 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data()@plt>
    */
    xp2::unimplemented(0x26e3f00);
}

// XP2 pending 0x26e73f0
BlackboardVector<xp2::Type<"int">> & BlackboardVector<xp2::Type<"int">>::operator=(const BlackboardVector<xp2::Type<"int">> &) {
    /* XP2 assembly
    0x26e73f0: push   r14
    0x26e73f2: push   rbx
    0x26e73f3: push   rax
    0x26e73f4: mov    r14,rsi
    0x26e73f7: mov    rbx,rdi
    0x26e73fa: call   1f02f20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e73ff: mov    eax,DWORD PTR [r14+0x18]
    0x26e7403: mov    DWORD PTR [rbx+0x18],eax
    0x26e7406: mov    rax,rbx
    0x26e7409: add    rsp,0x8
    0x26e740d: pop    rbx
    0x26e740e: pop    r14
    0x26e7410: ret
    */
    xp2::unimplemented(0x26e73f0);
}

// XP2 pending 0x26f00d0
void BlackboardVector<xp2::Type<"int">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f00d0: push   rbp
    0x26f00d1: push   r14
    0x26f00d3: push   rbx
    0x26f00d4: mov    ebp,esi
    0x26f00d6: mov    rbx,rdi
    0x26f00d9: call   1f84740 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f00de: cmp    eax,ebp
    0x26f00e0: jbe    26f0116
    0x26f00e2: mov    r14d,ebp
    0x26f00e5: mov    rdi,rbx
    0x26f00e8: mov    rsi,r14
    0x26f00eb: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f00f0: mov    rdi,rax
    0x26f00f3: call   1eaaf50 <GameCore::AI::BehaviorTree::BlackboardData<int>::NextUnused() const@plt>
    0x26f00f8: cmp    eax,0xffffffff
    0x26f00fb: jne    26f0116
    0x26f00fd: mov    rdi,rbx
    0x26f0100: mov    rsi,r14
    0x26f0103: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0108: mov    esi,DWORD PTR [rbx+0x18]
    0x26f010b: mov    rdi,rax
    0x26f010e: call   1ecf1e0 <GameCore::AI::BehaviorTree::BlackboardData<int>::Uninitialize(int)@plt>
    0x26f0113: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0116: pop    rbx
    0x26f0117: pop    r14
    0x26f0119: pop    rbp
    0x26f011a: ret
    */
    xp2::unimplemented(0x26f00d0);
}

// XP2 pending 0x26dcb90
size_t BlackboardVector<xp2::Type<"unsigned int">>::size() const {
    /* XP2 assembly
    0x26dcb90: push   rax
    0x26dcb91: call   1e579e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcb96: mov    eax,eax
    0x26dcb98: pop    rcx
    0x26dcb99: ret
    */
    xp2::unimplemented(0x26dcb90);
}

// XP2 pending 0x26dcba0
unsigned int & BlackboardVector<xp2::Type<"unsigned int">>::at(int index) {
    /* XP2 assembly
    0x26dcba0: push   rax
    0x26dcba1: movsxd rsi,esi
    0x26dcba4: call   1f4b7b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcba9: mov    rdi,rax
    0x26dcbac: pop    rax
    0x26dcbad: jmp    1efc5d0 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int>::Data()@plt>
    */
    xp2::unimplemented(0x26dcba0);
}

// XP2 pending 0x26f0910
void BlackboardVector<xp2::Type<"unsigned int">>::free(unsigned int num) {
    /* XP2 assembly
    0x26f0910: push   rbp
    0x26f0911: push   r14
    0x26f0913: push   rbx
    0x26f0914: mov    ebp,esi
    0x26f0916: mov    rbx,rdi
    0x26f0919: call   1e579e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f091e: cmp    eax,ebp
    0x26f0920: jbe    26f0956
    0x26f0922: mov    r14d,ebp
    0x26f0925: mov    rdi,rbx
    0x26f0928: mov    rsi,r14
    0x26f092b: call   1f4b7b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0930: mov    rdi,rax
    0x26f0933: call   1ed0d90 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int>::NextUnused() const@plt>
    0x26f0938: cmp    eax,0xffffffff
    0x26f093b: jne    26f0956
    0x26f093d: mov    rdi,rbx
    0x26f0940: mov    rsi,r14
    0x26f0943: call   1f4b7b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f0948: mov    esi,DWORD PTR [rbx+0x18]
    0x26f094b: mov    rdi,rax
    0x26f094e: call   1f9c790 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int>::Uninitialize(int)@plt>
    0x26f0953: mov    DWORD PTR [rbx+0x18],ebp
    0x26f0956: pop    rbx
    0x26f0957: pop    r14
    0x26f0959: pop    rbp
    0x26f095a: ret
    */
    xp2::unimplemented(0x26f0910);
}

} // namespace xp2::GameCore::AI::BehaviorTree
