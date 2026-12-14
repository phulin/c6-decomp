#include "xp2/GameCore/AI/BehaviorTree/BlackboardData.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26c60d0
BlackboardData<xp2::Type<"FixedPointT<8>">>::~BlackboardData() {
    /* XP2 assembly
    0x26c60d0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26c60d7: ret
    */
    xp2::unimplemented(0x26c60d0);
}

// XP2 pending 0x26c9100
BlackboardData<xp2::Type<"FixedPointT<8>">>::BlackboardData(const BlackboardData<xp2::Type<"FixedPointT<8>">> &) {
    /* XP2 assembly
    0x26c9100: push   r14
    0x26c9102: push   rbx
    0x26c9103: push   rax
    0x26c9104: mov    rbx,rsi
    0x26c9107: mov    r14,rdi
    0x26c910a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26c910f: mov    eax,DWORD PTR [rbx+0x4]
    0x26c9112: mov    DWORD PTR [r14+0x4],eax
    0x26c9116: add    rsp,0x8
    0x26c911a: pop    rbx
    0x26c911b: pop    r14
    0x26c911d: ret
    */
    xp2::unimplemented(0x26c9100);
}

// XP2 pending 0x26cc480
xp2::Type<"FixedPointT<8>"> & BlackboardData<xp2::Type<"FixedPointT<8>">>::Data() {
    /* XP2 assembly
    0x26cc480: mov    rax,rdi
    0x26cc483: ret
    */
    xp2::unimplemented(0x26cc480);
}

// XP2 pending 0x26cc4a0
int BlackboardData<xp2::Type<"FixedPointT<8>">>::NextUnused() const {
    /* XP2 assembly
    0x26cc4a0: mov    eax,DWORD PTR [rdi+0x4]
    0x26cc4a3: ret
    */
    xp2::unimplemented(0x26cc4a0);
}

// XP2 pending 0x26cc4b0
void BlackboardData<xp2::Type<"FixedPointT<8>">>::Reset() {
    /* XP2 assembly
    0x26cc4b0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cc4b7: ret
    */
    xp2::unimplemented(0x26cc4b0);
}

// XP2 pending 0x26cc500
BlackboardData<xp2::Type<"FixedPointT<8>">>::BlackboardData() {
    /* XP2 assembly
    0x26cc500: push   rbx
    0x26cc501: mov    rbx,rdi
    0x26cc504: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x26cc509: mov    DWORD PTR [rbx+0x4],0xffffffff
    0x26cc510: pop    rbx
    0x26cc511: ret
    */
    xp2::unimplemented(0x26cc500);
}

// XP2 pending 0x26ce0d0
void BlackboardData<xp2::Type<"FixedPointT<8>">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"FixedPointT<8>">> & writeTo) {
    /* XP2 assembly
    0x26ce0d0: push   r14
    0x26ce0d2: push   rbx
    0x26ce0d3: push   rax
    0x26ce0d4: mov    rbx,rsi
    0x26ce0d7: mov    r14,rdi
    0x26ce0da: lea    rsi,[rsp+0x4]
    0x26ce0df: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce0e4: mov    rdi,r14
    0x26ce0e7: mov    rsi,rbx
    0x26ce0ea: call   1f6fc00 <Serialization::operator>>(Serialization::IStream&, FixedPointT<8u>&)@plt>
    0x26ce0ef: add    rbx,0x4
    0x26ce0f3: mov    rdi,r14
    0x26ce0f6: mov    rsi,rbx
    0x26ce0f9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce0fe: add    rsp,0x8
    0x26ce102: pop    rbx
    0x26ce103: pop    r14
    0x26ce105: ret
    */
    xp2::unimplemented(0x26ce0d0);
}

// XP2 pending 0x26cfa10
void BlackboardData<xp2::Type<"FixedPointT<8>">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"FixedPointT<8>">> & readFrom) {
    /* XP2 assembly
    0x26cfa10: push   r14
    0x26cfa12: push   rbx
    0x26cfa13: push   rax
    0x26cfa14: mov    rbx,rsi
    0x26cfa17: mov    r14,rdi
    0x26cfa1a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cfa22: lea    rsi,[rsp+0x4]
    0x26cfa27: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfa2c: mov    rdi,r14
    0x26cfa2f: mov    rsi,rbx
    0x26cfa32: call   1f90de0 <Serialization::operator<<(Serialization::OStream&, FixedPointT<8u> const&)@plt>
    0x26cfa37: add    rbx,0x4
    0x26cfa3b: mov    rdi,r14
    0x26cfa3e: mov    rsi,rbx
    0x26cfa41: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfa46: add    rsp,0x8
    0x26cfa4a: pop    rbx
    0x26cfa4b: pop    r14
    0x26cfa4d: ret
    */
    xp2::unimplemented(0x26cfa10);
}

// XP2 pending 0x26e3e30
const xp2::Type<"FixedPointT<8>"> & BlackboardData<xp2::Type<"FixedPointT<8>">>::Data() const {
    /* XP2 assembly
    0x26e3e30: mov    rax,rdi
    0x26e3e33: ret
    */
    xp2::unimplemented(0x26e3e30);
}

// XP2 pending 0x26c6430
BlackboardData<xp2::Type<"GameCore::PlotCoord">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6430: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26c6437: ret
    */
    xp2::unimplemented(0x26c6430);
}

// XP2 pending 0x26c8540
BlackboardData<xp2::Type<"GameCore::PlotCoord">>::BlackboardData(const BlackboardData<xp2::Type<"GameCore::PlotCoord">> &) {
    /* XP2 assembly
    0x26c8540: push   r14
    0x26c8542: push   rbx
    0x26c8543: push   rax
    0x26c8544: mov    rbx,rsi
    0x26c8547: mov    r14,rdi
    0x26c854a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26c854f: mov    eax,DWORD PTR [rbx+0x8]
    0x26c8552: mov    DWORD PTR [r14+0x8],eax
    0x26c8556: add    rsp,0x8
    0x26c855a: pop    rbx
    0x26c855b: pop    r14
    0x26c855d: ret
    */
    xp2::unimplemented(0x26c8540);
}

// XP2 pending 0x26cb440
GameCore::PlotCoord & BlackboardData<xp2::Type<"GameCore::PlotCoord">>::Data() {
    /* XP2 assembly
    0x26cb440: mov    rax,rdi
    0x26cb443: ret
    */
    xp2::unimplemented(0x26cb440);
}

// XP2 pending 0x26cb470
int BlackboardData<xp2::Type<"GameCore::PlotCoord">>::NextUnused() const {
    /* XP2 assembly
    0x26cb470: mov    eax,DWORD PTR [rdi+0x8]
    0x26cb473: ret
    */
    xp2::unimplemented(0x26cb470);
}

// XP2 pending 0x26cb480
void BlackboardData<xp2::Type<"GameCore::PlotCoord">>::Reset() {
    /* XP2 assembly
    0x26cb480: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26cb487: ret
    */
    xp2::unimplemented(0x26cb480);
}

// XP2 pending 0x26cb4d0
BlackboardData<xp2::Type<"GameCore::PlotCoord">>::BlackboardData() {
    /* XP2 assembly
    0x26cb4d0: push   rbx
    0x26cb4d1: mov    rbx,rdi
    0x26cb4d4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26cb4d9: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x26cb4e0: pop    rbx
    0x26cb4e1: ret
    */
    xp2::unimplemented(0x26cb4d0);
}

// XP2 pending 0x26cdbd0
void BlackboardData<xp2::Type<"GameCore::PlotCoord">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"GameCore::PlotCoord">> & writeTo) {
    /* XP2 assembly
    0x26cdbd0: push   r14
    0x26cdbd2: push   rbx
    0x26cdbd3: push   rax
    0x26cdbd4: mov    rbx,rsi
    0x26cdbd7: mov    r14,rdi
    0x26cdbda: lea    rsi,[rsp+0x4]
    0x26cdbdf: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdbe4: mov    rdi,r14
    0x26cdbe7: mov    rsi,rbx
    0x26cdbea: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x26cdbef: add    rbx,0x8
    0x26cdbf3: mov    rdi,r14
    0x26cdbf6: mov    rsi,rbx
    0x26cdbf9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdbfe: add    rsp,0x8
    0x26cdc02: pop    rbx
    0x26cdc03: pop    r14
    0x26cdc05: ret
    */
    xp2::unimplemented(0x26cdbd0);
}

// XP2 pending 0x26cf0f0
void BlackboardData<xp2::Type<"GameCore::PlotCoord">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"GameCore::PlotCoord">> & readFrom) {
    /* XP2 assembly
    0x26cf0f0: push   r14
    0x26cf0f2: push   rbx
    0x26cf0f3: push   rax
    0x26cf0f4: mov    rbx,rsi
    0x26cf0f7: mov    r14,rdi
    0x26cf0fa: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf102: lea    rsi,[rsp+0x4]
    0x26cf107: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf10c: mov    rdi,r14
    0x26cf10f: mov    rsi,rbx
    0x26cf112: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x26cf117: add    rbx,0x8
    0x26cf11b: mov    rdi,r14
    0x26cf11e: mov    rsi,rbx
    0x26cf121: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf126: add    rsp,0x8
    0x26cf12a: pop    rbx
    0x26cf12b: pop    r14
    0x26cf12d: ret
    */
    xp2::unimplemented(0x26cf0f0);
}

// XP2 pending 0x26e3d80
const GameCore::PlotCoord & BlackboardData<xp2::Type<"GameCore::PlotCoord">>::Data() const {
    /* XP2 assembly
    0x26e3d80: mov    rax,rdi
    0x26e3d83: ret
    */
    xp2::unimplemented(0x26e3d80);
}

// XP2 pending 0x26f06a0
void BlackboardData<xp2::Type<"GameCore::PlotCoord">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f06a0: mov    DWORD PTR [rdi+0x8],esi
    0x26f06a3: ret
    */
    xp2::unimplemented(0x26f06a0);
}

// XP2 pending 0x26c6390
BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6390: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26c6397: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x26c6390);
}

// XP2 pending 0x26c86d0
BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::BlackboardData(const BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> &) {
    /* XP2 assembly
    0x26c86d0: push   r14
    0x26c86d2: push   rbx
    0x26c86d3: push   rax
    0x26c86d4: mov    rbx,rsi
    0x26c86d7: mov    r14,rdi
    0x26c86da: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26c86df: mov    eax,DWORD PTR [rbx+0x8]
    0x26c86e2: mov    DWORD PTR [r14+0x8],eax
    0x26c86e6: add    rsp,0x8
    0x26c86ea: pop    rbx
    0x26c86eb: pop    r14
    0x26c86ed: ret
    */
    xp2::unimplemented(0x26c86d0);
}

// XP2 pending 0x26cb520
xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Data() {
    /* XP2 assembly
    0x26cb520: mov    rax,rdi
    0x26cb523: ret
    */
    xp2::unimplemented(0x26cb520);
}

// XP2 pending 0x26cb550
int BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::NextUnused() const {
    /* XP2 assembly
    0x26cb550: mov    eax,DWORD PTR [rdi+0x8]
    0x26cb553: ret
    */
    xp2::unimplemented(0x26cb550);
}

// XP2 pending 0x26cb560
void BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Reset() {
    /* XP2 assembly
    0x26cb560: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26cb567: ret
    */
    xp2::unimplemented(0x26cb560);
}

// XP2 pending 0x26cb5b0
BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::BlackboardData() {
    /* XP2 assembly
    0x26cb5b0: push   rbx
    0x26cb5b1: mov    rbx,rdi
    0x26cb5b4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26cb5b9: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x26cb5c0: pop    rbx
    0x26cb5c1: ret
    */
    xp2::unimplemented(0x26cb5b0);
}

// XP2 pending 0x26cdd10
void BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & writeTo) {
    /* XP2 assembly
    0x26cdd10: push   r14
    0x26cdd12: push   rbx
    0x26cdd13: push   rax
    0x26cdd14: mov    rbx,rsi
    0x26cdd17: mov    r14,rdi
    0x26cdd1a: lea    rsi,[rsp+0x4]
    0x26cdd1f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdd24: mov    rdi,r14
    0x26cdd27: mov    rsi,rbx
    0x26cdd2a: call   1ed01b0 <Serialization::IStream& Serialization::operator>><Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>(Serialization::IStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)@plt>
    0x26cdd2f: add    rbx,0x8
    0x26cdd33: mov    rdi,r14
    0x26cdd36: mov    rsi,rbx
    0x26cdd39: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdd3e: add    rsp,0x8
    0x26cdd42: pop    rbx
    0x26cdd43: pop    r14
    0x26cdd45: ret
    */
    xp2::unimplemented(0x26cdd10);
}

// XP2 pending 0x26cf2b0
void BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & readFrom) {
    /* XP2 assembly
    0x26cf2b0: push   r14
    0x26cf2b2: push   rbx
    0x26cf2b3: push   rax
    0x26cf2b4: mov    rbx,rsi
    0x26cf2b7: mov    r14,rdi
    0x26cf2ba: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf2c2: lea    rsi,[rsp+0x4]
    0x26cf2c7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf2cc: mov    rdi,r14
    0x26cf2cf: mov    rsi,rbx
    0x26cf2d2: call   1efe430 <Serialization::OStream& Serialization::operator<< <Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>(Serialization::OStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26cf2d7: add    rbx,0x8
    0x26cf2db: mov    rdi,r14
    0x26cf2de: mov    rsi,rbx
    0x26cf2e1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf2e6: add    rsp,0x8
    0x26cf2ea: pop    rbx
    0x26cf2eb: pop    r14
    0x26cf2ed: ret
    */
    xp2::unimplemented(0x26cf2b0);
}

// XP2 pending 0x26e3db0
const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Data() const {
    /* XP2 assembly
    0x26e3db0: mov    rax,rdi
    0x26e3db3: ret
    */
    xp2::unimplemented(0x26e3db0);
}

// XP2 pending 0x26c6610
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6610: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6617: jmp    1e331f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c6610);
}

// XP2 pending 0x26c7e30
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26c7e30: push   r14
    0x26c7e32: push   rbx
    0x26c7e33: push   rax
    0x26c7e34: mov    rbx,rsi
    0x26c7e37: mov    r14,rdi
    0x26c7e3a: call   1f21fe0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c7e3f: mov    eax,DWORD PTR [rbx+0x18]
    0x26c7e42: mov    DWORD PTR [r14+0x18],eax
    0x26c7e46: add    rsp,0x8
    0x26c7e4a: pop    rbx
    0x26c7e4b: pop    r14
    0x26c7e4d: ret
    */
    xp2::unimplemented(0x26c7e30);
}

// XP2 pending 0x26cb1e0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26cb1e0: mov    rax,rdi
    0x26cb1e3: ret
    */
    xp2::unimplemented(0x26cb1e0);
}

// XP2 pending 0x26cb210
int BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26cb210: mov    eax,DWORD PTR [rdi+0x18]
    0x26cb213: ret
    */
    xp2::unimplemented(0x26cb210);
}

// XP2 pending 0x26cb220
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reset() {
    /* XP2 assembly
    0x26cb220: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cb227: ret
    */
    xp2::unimplemented(0x26cb220);
}

// XP2 pending 0x26cb270
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData() {
    /* XP2 assembly
    0x26cb270: push   rbx
    0x26cb271: mov    rbx,rdi
    0x26cb274: call   1ed1230 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cb279: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cb280: pop    rbx
    0x26cb281: ret
    */
    xp2::unimplemented(0x26cb270);
}

// XP2 pending 0x26cd810
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cd810: push   r14
    0x26cd812: push   rbx
    0x26cd813: push   rax
    0x26cd814: mov    rbx,rsi
    0x26cd817: mov    r14,rdi
    0x26cd81a: lea    rsi,[rsp+0x4]
    0x26cd81f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd824: mov    rdi,r14
    0x26cd827: mov    rsi,rbx
    0x26cd82a: call   1f94f10 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd82f: add    rbx,0x18
    0x26cd833: mov    rdi,r14
    0x26cd836: mov    rsi,rbx
    0x26cd839: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd83e: add    rsp,0x8
    0x26cd842: pop    rbx
    0x26cd843: pop    r14
    0x26cd845: ret
    */
    xp2::unimplemented(0x26cd810);
}

// XP2 pending 0x26ceaa0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26ceaa0: push   r14
    0x26ceaa2: push   rbx
    0x26ceaa3: push   rax
    0x26ceaa4: mov    rbx,rsi
    0x26ceaa7: mov    r14,rdi
    0x26ceaaa: mov    DWORD PTR [rsp+0x4],0x1
    0x26ceab2: lea    rsi,[rsp+0x4]
    0x26ceab7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ceabc: mov    rdi,r14
    0x26ceabf: mov    rsi,rbx
    0x26ceac2: call   1ea2420 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26ceac7: add    rbx,0x18
    0x26ceacb: mov    rdi,r14
    0x26ceace: mov    rsi,rbx
    0x26cead1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cead6: add    rsp,0x8
    0x26ceada: pop    rbx
    0x26ceadb: pop    r14
    0x26ceadd: ret
    */
    xp2::unimplemented(0x26ceaa0);
}

// XP2 pending 0x26e3d10
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() const {
    /* XP2 assembly
    0x26e3d10: mov    rax,rdi
    0x26e3d13: ret
    */
    xp2::unimplemented(0x26e3d10);
}

// XP2 pending 0x26f0840
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0840: mov    DWORD PTR [rdi+0x18],esi
    0x26f0843: ret
    */
    xp2::unimplemented(0x26f0840);
}

// XP2 pending 0x26c5eb0
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardData() {
    /* XP2 assembly
    0x26c5eb0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c5eb7: jmp    1f288c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c5eb0);
}

// XP2 pending 0x26c96e0
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26c96e0: push   r14
    0x26c96e2: push   rbx
    0x26c96e3: push   rax
    0x26c96e4: mov    rbx,rsi
    0x26c96e7: mov    r14,rdi
    0x26c96ea: call   1f5cab0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c96ef: mov    eax,DWORD PTR [rbx+0x18]
    0x26c96f2: mov    DWORD PTR [r14+0x18],eax
    0x26c96f6: add    rsp,0x8
    0x26c96fa: pop    rbx
    0x26c96fb: pop    r14
    0x26c96fd: ret
    */
    xp2::unimplemented(0x26c96e0);
}

// XP2 pending 0x26cd3e0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26cd3e0: mov    rax,rdi
    0x26cd3e3: ret
    */
    xp2::unimplemented(0x26cd3e0);
}

// XP2 pending 0x26cd410
int BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26cd410: mov    eax,DWORD PTR [rdi+0x18]
    0x26cd413: ret
    */
    xp2::unimplemented(0x26cd410);
}

// XP2 pending 0x26cd420
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reset() {
    /* XP2 assembly
    0x26cd420: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cd427: ret
    */
    xp2::unimplemented(0x26cd420);
}

// XP2 pending 0x26cd470
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData() {
    /* XP2 assembly
    0x26cd470: push   rbx
    0x26cd471: mov    rbx,rdi
    0x26cd474: call   1fb4bf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cd479: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cd480: pop    rbx
    0x26cd481: ret
    */
    xp2::unimplemented(0x26cd470);
}

// XP2 pending 0x26ce350
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26ce350: push   r14
    0x26ce352: push   rbx
    0x26ce353: push   rax
    0x26ce354: mov    rbx,rsi
    0x26ce357: mov    r14,rdi
    0x26ce35a: lea    rsi,[rsp+0x4]
    0x26ce35f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce364: mov    rdi,r14
    0x26ce367: mov    rsi,rbx
    0x26ce36a: call   1f92970 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26ce36f: add    rbx,0x18
    0x26ce373: mov    rdi,r14
    0x26ce376: mov    rsi,rbx
    0x26ce379: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce37e: add    rsp,0x8
    0x26ce382: pop    rbx
    0x26ce383: pop    r14
    0x26ce385: ret
    */
    xp2::unimplemented(0x26ce350);
}

// XP2 pending 0x26cfea0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cfea0: push   r14
    0x26cfea2: push   rbx
    0x26cfea3: push   rax
    0x26cfea4: mov    rbx,rsi
    0x26cfea7: mov    r14,rdi
    0x26cfeaa: mov    DWORD PTR [rsp+0x4],0x1
    0x26cfeb2: lea    rsi,[rsp+0x4]
    0x26cfeb7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfebc: mov    rdi,r14
    0x26cfebf: mov    rsi,rbx
    0x26cfec2: call   1f85270 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cfec7: add    rbx,0x18
    0x26cfecb: mov    rdi,r14
    0x26cfece: mov    rsi,rbx
    0x26cfed1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfed6: add    rsp,0x8
    0x26cfeda: pop    rbx
    0x26cfedb: pop    r14
    0x26cfedd: ret
    */
    xp2::unimplemented(0x26cfea0);
}

// XP2 pending 0x26e3e90
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() const {
    /* XP2 assembly
    0x26e3e90: mov    rax,rdi
    0x26e3e93: ret
    */
    xp2::unimplemented(0x26e3e90);
}

// XP2 pending 0x26f0a30
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0a30: mov    DWORD PTR [rdi+0x18],esi
    0x26f0a33: ret
    */
    xp2::unimplemented(0x26f0a30);
}

// XP2 pending 0x26c5fc0
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardData() {
    /* XP2 assembly
    0x26c5fc0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c5fc7: jmp    1f26ce0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c5fc0);
}

// XP2 pending 0x26c9290
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26c9290: push   r14
    0x26c9292: push   rbx
    0x26c9293: push   rax
    0x26c9294: mov    rbx,rsi
    0x26c9297: mov    r14,rdi
    0x26c929a: call   1fa15a0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c929f: mov    eax,DWORD PTR [rbx+0x18]
    0x26c92a2: mov    DWORD PTR [r14+0x18],eax
    0x26c92a6: add    rsp,0x8
    0x26c92aa: pop    rbx
    0x26c92ab: pop    r14
    0x26c92ad: ret
    */
    xp2::unimplemented(0x26c9290);
}

// XP2 pending 0x26ccca0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26ccca0: mov    rax,rdi
    0x26ccca3: ret
    */
    xp2::unimplemented(0x26ccca0);
}

// XP2 pending 0x26cccd0
int BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26cccd0: mov    eax,DWORD PTR [rdi+0x18]
    0x26cccd3: ret
    */
    xp2::unimplemented(0x26cccd0);
}

// XP2 pending 0x26ccce0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reset() {
    /* XP2 assembly
    0x26ccce0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26ccce7: ret
    */
    xp2::unimplemented(0x26ccce0);
}

// XP2 pending 0x26ccd30
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData() {
    /* XP2 assembly
    0x26ccd30: push   rbx
    0x26ccd31: mov    rbx,rdi
    0x26ccd34: call   1ea1f90 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26ccd39: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26ccd40: pop    rbx
    0x26ccd41: ret
    */
    xp2::unimplemented(0x26ccd30);
}

// XP2 pending 0x26ce210
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26ce210: push   r14
    0x26ce212: push   rbx
    0x26ce213: push   rax
    0x26ce214: mov    rbx,rsi
    0x26ce217: mov    r14,rdi
    0x26ce21a: lea    rsi,[rsp+0x4]
    0x26ce21f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce224: mov    rdi,r14
    0x26ce227: mov    rsi,rbx
    0x26ce22a: call   1e8ce20 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26ce22f: add    rbx,0x18
    0x26ce233: mov    rdi,r14
    0x26ce236: mov    rsi,rbx
    0x26ce239: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ce23e: add    rsp,0x8
    0x26ce242: pop    rbx
    0x26ce243: pop    r14
    0x26ce245: ret
    */
    xp2::unimplemented(0x26ce210);
}

// XP2 pending 0x26cfbd0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cfbd0: push   r14
    0x26cfbd2: push   rbx
    0x26cfbd3: push   rax
    0x26cfbd4: mov    rbx,rsi
    0x26cfbd7: mov    r14,rdi
    0x26cfbda: mov    DWORD PTR [rsp+0x4],0x1
    0x26cfbe2: lea    rsi,[rsp+0x4]
    0x26cfbe7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfbec: mov    rdi,r14
    0x26cfbef: mov    rsi,rbx
    0x26cfbf2: call   1e7c650 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cfbf7: add    rbx,0x18
    0x26cfbfb: mov    rdi,r14
    0x26cfbfe: mov    rsi,rbx
    0x26cfc01: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cfc06: add    rsp,0x8
    0x26cfc0a: pop    rbx
    0x26cfc0b: pop    r14
    0x26cfc0d: ret
    */
    xp2::unimplemented(0x26cfbd0);
}

// XP2 pending 0x26e3e60
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() const {
    /* XP2 assembly
    0x26e3e60: mov    rax,rdi
    0x26e3e63: ret
    */
    xp2::unimplemented(0x26e3e60);
}

// XP2 pending 0x26f0900
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0900: mov    DWORD PTR [rdi+0x18],esi
    0x26f0903: ret
    */
    xp2::unimplemented(0x26f0900);
}

// XP2 pending 0x26c6280
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6280: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6287: jmp    1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c6280);
}

// XP2 pending 0x26c8860
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26c8860: push   r14
    0x26c8862: push   rbx
    0x26c8863: push   rax
    0x26c8864: mov    rbx,rsi
    0x26c8867: mov    r14,rdi
    0x26c886a: call   1fb79d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c886f: mov    eax,DWORD PTR [rbx+0x18]
    0x26c8872: mov    DWORD PTR [r14+0x18],eax
    0x26c8876: add    rsp,0x8
    0x26c887a: pop    rbx
    0x26c887b: pop    r14
    0x26c887d: ret
    */
    xp2::unimplemented(0x26c8860);
}

// XP2 pending 0x26cbc60
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26cbc60: mov    rax,rdi
    0x26cbc63: ret
    */
    xp2::unimplemented(0x26cbc60);
}

// XP2 pending 0x26cbc90
int BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26cbc90: mov    eax,DWORD PTR [rdi+0x18]
    0x26cbc93: ret
    */
    xp2::unimplemented(0x26cbc90);
}

// XP2 pending 0x26cbca0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reset() {
    /* XP2 assembly
    0x26cbca0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cbca7: ret
    */
    xp2::unimplemented(0x26cbca0);
}

// XP2 pending 0x26cbcf0
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData() {
    /* XP2 assembly
    0x26cbcf0: push   rbx
    0x26cbcf1: mov    rbx,rdi
    0x26cbcf4: call   1f0b500 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cbcf9: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cbd00: pop    rbx
    0x26cbd01: ret
    */
    xp2::unimplemented(0x26cbcf0);
}

// XP2 pending 0x26cde50
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cde50: push   r14
    0x26cde52: push   rbx
    0x26cde53: push   rax
    0x26cde54: mov    rbx,rsi
    0x26cde57: mov    r14,rdi
    0x26cde5a: lea    rsi,[rsp+0x4]
    0x26cde5f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cde64: mov    rdi,r14
    0x26cde67: mov    rsi,rbx
    0x26cde6a: call   1e1a9f0 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cde6f: add    rbx,0x18
    0x26cde73: mov    rdi,r14
    0x26cde76: mov    rsi,rbx
    0x26cde79: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cde7e: add    rsp,0x8
    0x26cde82: pop    rbx
    0x26cde83: pop    r14
    0x26cde85: ret
    */
    xp2::unimplemented(0x26cde50);
}

// XP2 pending 0x26cf470
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cf470: push   r14
    0x26cf472: push   rbx
    0x26cf473: push   rax
    0x26cf474: mov    rbx,rsi
    0x26cf477: mov    r14,rdi
    0x26cf47a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf482: lea    rsi,[rsp+0x4]
    0x26cf487: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf48c: mov    rdi,r14
    0x26cf48f: mov    rsi,rbx
    0x26cf492: call   1f8a970 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cf497: add    rbx,0x18
    0x26cf49b: mov    rdi,r14
    0x26cf49e: mov    rsi,rbx
    0x26cf4a1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf4a6: add    rsp,0x8
    0x26cf4aa: pop    rbx
    0x26cf4ab: pop    r14
    0x26cf4ad: ret
    */
    xp2::unimplemented(0x26cf470);
}

// XP2 pending 0x26e3de0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() const {
    /* XP2 assembly
    0x26e3de0: mov    rax,rdi
    0x26e3de3: ret
    */
    xp2::unimplemented(0x26e3de0);
}

// XP2 pending 0x26f08a0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f08a0: mov    DWORD PTR [rdi+0x18],esi
    0x26f08a3: ret
    */
    xp2::unimplemented(0x26f08a0);
}

// XP2 pending 0x26c6720
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6720: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6727: jmp    1e1f3c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c6720);
}

// XP2 pending 0x26c79e0
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26c79e0: push   r14
    0x26c79e2: push   rbx
    0x26c79e3: push   rax
    0x26c79e4: mov    rbx,rsi
    0x26c79e7: mov    r14,rdi
    0x26c79ea: call   1e18030 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c79ef: mov    eax,DWORD PTR [rbx+0x18]
    0x26c79f2: mov    DWORD PTR [r14+0x18],eax
    0x26c79f6: add    rsp,0x8
    0x26c79fa: pop    rbx
    0x26c79fb: pop    r14
    0x26c79fd: ret
    */
    xp2::unimplemented(0x26c79e0);
}

// XP2 pending 0x26caaa0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26caaa0: mov    rax,rdi
    0x26caaa3: ret
    */
    xp2::unimplemented(0x26caaa0);
}

// XP2 pending 0x26caad0
int BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26caad0: mov    eax,DWORD PTR [rdi+0x18]
    0x26caad3: ret
    */
    xp2::unimplemented(0x26caad0);
}

// XP2 pending 0x26caae0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reset() {
    /* XP2 assembly
    0x26caae0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26caae7: ret
    */
    xp2::unimplemented(0x26caae0);
}

// XP2 pending 0x26cab30
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData() {
    /* XP2 assembly
    0x26cab30: push   rbx
    0x26cab31: mov    rbx,rdi
    0x26cab34: call   1e77710 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cab39: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cab40: pop    rbx
    0x26cab41: ret
    */
    xp2::unimplemented(0x26cab30);
}

// XP2 pending 0x26cd6d0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cd6d0: push   r14
    0x26cd6d2: push   rbx
    0x26cd6d3: push   rax
    0x26cd6d4: mov    rbx,rsi
    0x26cd6d7: mov    r14,rdi
    0x26cd6da: lea    rsi,[rsp+0x4]
    0x26cd6df: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd6e4: mov    rdi,r14
    0x26cd6e7: mov    rsi,rbx
    0x26cd6ea: call   1eaf890 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd6ef: add    rbx,0x18
    0x26cd6f3: mov    rdi,r14
    0x26cd6f6: mov    rsi,rbx
    0x26cd6f9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd6fe: add    rsp,0x8
    0x26cd702: pop    rbx
    0x26cd703: pop    r14
    0x26cd705: ret
    */
    xp2::unimplemented(0x26cd6d0);
}

// XP2 pending 0x26ce7d0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26ce7d0: push   r14
    0x26ce7d2: push   rbx
    0x26ce7d3: push   rax
    0x26ce7d4: mov    rbx,rsi
    0x26ce7d7: mov    r14,rdi
    0x26ce7da: mov    DWORD PTR [rsp+0x4],0x1
    0x26ce7e2: lea    rsi,[rsp+0x4]
    0x26ce7e7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce7ec: mov    rdi,r14
    0x26ce7ef: mov    rsi,rbx
    0x26ce7f2: call   1f919b0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26ce7f7: add    rbx,0x18
    0x26ce7fb: mov    rdi,r14
    0x26ce7fe: mov    rsi,rbx
    0x26ce801: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce806: add    rsp,0x8
    0x26ce80a: pop    rbx
    0x26ce80b: pop    r14
    0x26ce80d: ret
    */
    xp2::unimplemented(0x26ce7d0);
}

// XP2 pending 0x26e3ce0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() const {
    /* XP2 assembly
    0x26e3ce0: mov    rax,rdi
    0x26e3ce3: ret
    */
    xp2::unimplemented(0x26e3ce0);
}

// XP2 pending 0x26f09d0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f09d0: mov    DWORD PTR [rdi+0x18],esi
    0x26f09d3: ret
    */
    xp2::unimplemented(0x26f09d0);
}

// XP2 pending 0x26c6830
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6830: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6837: jmp    1f5bf60 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c6830);
}

// XP2 pending 0x26c7590
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26c7590: push   r14
    0x26c7592: push   rbx
    0x26c7593: push   rax
    0x26c7594: mov    rbx,rsi
    0x26c7597: mov    r14,rdi
    0x26c759a: call   1ebc3a0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c759f: mov    eax,DWORD PTR [rbx+0x18]
    0x26c75a2: mov    DWORD PTR [r14+0x18],eax
    0x26c75a6: add    rsp,0x8
    0x26c75aa: pop    rbx
    0x26c75ab: pop    r14
    0x26c75ad: ret
    */
    xp2::unimplemented(0x26c7590);
}

// XP2 pending 0x26ca360
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26ca360: mov    rax,rdi
    0x26ca363: ret
    */
    xp2::unimplemented(0x26ca360);
}

// XP2 pending 0x26ca390
int BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26ca390: mov    eax,DWORD PTR [rdi+0x18]
    0x26ca393: ret
    */
    xp2::unimplemented(0x26ca390);
}

// XP2 pending 0x26ca3a0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reset() {
    /* XP2 assembly
    0x26ca3a0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26ca3a7: ret
    */
    xp2::unimplemented(0x26ca3a0);
}

// XP2 pending 0x26ca3f0
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData() {
    /* XP2 assembly
    0x26ca3f0: push   rbx
    0x26ca3f1: mov    rbx,rdi
    0x26ca3f4: call   1e6f6f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26ca3f9: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26ca400: pop    rbx
    0x26ca401: ret
    */
    xp2::unimplemented(0x26ca3f0);
}

// XP2 pending 0x26cd590
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cd590: push   r14
    0x26cd592: push   rbx
    0x26cd593: push   rax
    0x26cd594: mov    rbx,rsi
    0x26cd597: mov    r14,rdi
    0x26cd59a: lea    rsi,[rsp+0x4]
    0x26cd59f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd5a4: mov    rdi,r14
    0x26cd5a7: mov    rsi,rbx
    0x26cd5aa: call   1e03770 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cd5af: add    rbx,0x18
    0x26cd5b3: mov    rdi,r14
    0x26cd5b6: mov    rsi,rbx
    0x26cd5b9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd5be: add    rsp,0x8
    0x26cd5c2: pop    rbx
    0x26cd5c3: pop    r14
    0x26cd5c5: ret
    */
    xp2::unimplemented(0x26cd590);
}

// XP2 pending 0x26ce500
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26ce500: push   r14
    0x26ce502: push   rbx
    0x26ce503: push   rax
    0x26ce504: mov    rbx,rsi
    0x26ce507: mov    r14,rdi
    0x26ce50a: mov    DWORD PTR [rsp+0x4],0x1
    0x26ce512: lea    rsi,[rsp+0x4]
    0x26ce517: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce51c: mov    rdi,r14
    0x26ce51f: mov    rsi,rbx
    0x26ce522: call   1dfebb0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26ce527: add    rbx,0x18
    0x26ce52b: mov    rdi,r14
    0x26ce52e: mov    rsi,rbx
    0x26ce531: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ce536: add    rsp,0x8
    0x26ce53a: pop    rbx
    0x26ce53b: pop    r14
    0x26ce53d: ret
    */
    xp2::unimplemented(0x26ce500);
}

// XP2 pending 0x26e3cb0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() const {
    /* XP2 assembly
    0x26e3cb0: mov    rax,rdi
    0x26e3cb3: ret
    */
    xp2::unimplemented(0x26e3cb0);
}

// XP2 pending 0x26f07e0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f07e0: mov    DWORD PTR [rdi+0x18],esi
    0x26f07e3: ret
    */
    xp2::unimplemented(0x26f07e0);
}

// XP2 pending 0x26c6170
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6170: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6177: jmp    1e277f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c6170);
}

// XP2 pending 0x26c8cb0
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> &) {
    /* XP2 assembly
    0x26c8cb0: push   r14
    0x26c8cb2: push   rbx
    0x26c8cb3: push   rax
    0x26c8cb4: mov    rbx,rsi
    0x26c8cb7: mov    r14,rdi
    0x26c8cba: call   1faf530 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c8cbf: mov    eax,DWORD PTR [rbx+0x18]
    0x26c8cc2: mov    DWORD PTR [r14+0x18],eax
    0x26c8cc6: add    rsp,0x8
    0x26c8cca: pop    rbx
    0x26c8ccb: pop    r14
    0x26c8ccd: ret
    */
    xp2::unimplemented(0x26c8cb0);
}

// XP2 pending 0x26cc3a0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26cc3a0: mov    rax,rdi
    0x26cc3a3: ret
    */
    xp2::unimplemented(0x26cc3a0);
}

// XP2 pending 0x26cc3d0
int BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26cc3d0: mov    eax,DWORD PTR [rdi+0x18]
    0x26cc3d3: ret
    */
    xp2::unimplemented(0x26cc3d0);
}

// XP2 pending 0x26cc3e0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Reset() {
    /* XP2 assembly
    0x26cc3e0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cc3e7: ret
    */
    xp2::unimplemented(0x26cc3e0);
}

// XP2 pending 0x26cc430
BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::BlackboardData() {
    /* XP2 assembly
    0x26cc430: push   rbx
    0x26cc431: mov    rbx,rdi
    0x26cc434: call   1eab7b0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cc439: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cc440: pop    rbx
    0x26cc441: ret
    */
    xp2::unimplemented(0x26cc430);
}

// XP2 pending 0x26cdf90
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & writeTo) {
    /* XP2 assembly
    0x26cdf90: push   r14
    0x26cdf92: push   rbx
    0x26cdf93: push   rax
    0x26cdf94: mov    rbx,rsi
    0x26cdf97: mov    r14,rdi
    0x26cdf9a: lea    rsi,[rsp+0x4]
    0x26cdf9f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdfa4: mov    rdi,r14
    0x26cdfa7: mov    rsi,rbx
    0x26cdfaa: call   1eddf70 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26cdfaf: add    rbx,0x18
    0x26cdfb3: mov    rdi,r14
    0x26cdfb6: mov    rsi,rbx
    0x26cdfb9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdfbe: add    rsp,0x8
    0x26cdfc2: pop    rbx
    0x26cdfc3: pop    r14
    0x26cdfc5: ret
    */
    xp2::unimplemented(0x26cdf90);
}

// XP2 pending 0x26cf740
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & readFrom) {
    /* XP2 assembly
    0x26cf740: push   r14
    0x26cf742: push   rbx
    0x26cf743: push   rax
    0x26cf744: mov    rbx,rsi
    0x26cf747: mov    r14,rdi
    0x26cf74a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cf752: lea    rsi,[rsp+0x4]
    0x26cf757: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf75c: mov    rdi,r14
    0x26cf75f: mov    rsi,rbx
    0x26cf762: call   1f54270 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26cf767: add    rbx,0x18
    0x26cf76b: mov    rdi,r14
    0x26cf76e: mov    rsi,rbx
    0x26cf771: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cf776: add    rsp,0x8
    0x26cf77a: pop    rbx
    0x26cf77b: pop    r14
    0x26cf77d: ret
    */
    xp2::unimplemented(0x26cf740);
}

// XP2 pending 0x26e3e10
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Data() const {
    /* XP2 assembly
    0x26e3e10: mov    rax,rdi
    0x26e3e13: ret
    */
    xp2::unimplemented(0x26e3e10);
}

// XP2 pending 0x26f04f0
void BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f04f0: mov    DWORD PTR [rdi+0x18],esi
    0x26f04f3: ret
    */
    xp2::unimplemented(0x26f04f0);
}

// XP2 pending 0x26c64d0
BlackboardData<xp2::Type<"bool">>::~BlackboardData() {
    /* XP2 assembly
    0x26c64d0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26c64d7: ret
    */
    xp2::unimplemented(0x26c64d0);
}

// XP2 pending 0x26cb380
bool & BlackboardData<xp2::Type<"bool">>::Data() {
    /* XP2 assembly
    0x26cb380: mov    rax,rdi
    0x26cb383: ret
    */
    xp2::unimplemented(0x26cb380);
}

// XP2 pending 0x26cb3a0
int BlackboardData<xp2::Type<"bool">>::NextUnused() const {
    /* XP2 assembly
    0x26cb3a0: mov    eax,DWORD PTR [rdi+0x4]
    0x26cb3a3: ret
    */
    xp2::unimplemented(0x26cb3a0);
}

// XP2 pending 0x26cb3b0
void BlackboardData<xp2::Type<"bool">>::Reset() {
    /* XP2 assembly
    0x26cb3b0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cb3b7: ret
    */
    xp2::unimplemented(0x26cb3b0);
}

// XP2 pending 0x26cb400
BlackboardData<xp2::Type<"bool">>::BlackboardData() {
    /* XP2 assembly
    0x26cb400: mov    BYTE PTR [rdi],0x0
    0x26cb403: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cb40a: ret
    */
    xp2::unimplemented(0x26cb400);
}

// XP2 pending 0x26cda90
void BlackboardData<xp2::Type<"bool">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"bool">> & writeTo) {
    /* XP2 assembly
    0x26cda90: push   r14
    0x26cda92: push   rbx
    0x26cda93: push   rax
    0x26cda94: mov    rbx,rsi
    0x26cda97: mov    r14,rdi
    0x26cda9a: lea    rsi,[rsp+0x4]
    0x26cda9f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdaa4: mov    rdi,r14
    0x26cdaa7: mov    rsi,rbx
    0x26cdaaa: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26cdaaf: add    rbx,0x4
    0x26cdab3: mov    rdi,r14
    0x26cdab6: mov    rsi,rbx
    0x26cdab9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cdabe: add    rsp,0x8
    0x26cdac2: pop    rbx
    0x26cdac3: pop    r14
    0x26cdac5: ret
    */
    xp2::unimplemented(0x26cda90);
}

// XP2 pending 0x26cef30
void BlackboardData<xp2::Type<"bool">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"bool">> & readFrom) {
    /* XP2 assembly
    0x26cef30: push   r14
    0x26cef32: push   rbx
    0x26cef33: push   rax
    0x26cef34: mov    rbx,rsi
    0x26cef37: mov    r14,rdi
    0x26cef3a: mov    DWORD PTR [rsp+0x4],0x1
    0x26cef42: lea    rsi,[rsp+0x4]
    0x26cef47: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cef4c: mov    rdi,r14
    0x26cef4f: mov    rsi,rbx
    0x26cef52: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26cef57: add    rbx,0x4
    0x26cef5b: mov    rdi,r14
    0x26cef5e: mov    rsi,rbx
    0x26cef61: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26cef66: add    rsp,0x8
    0x26cef6a: pop    rbx
    0x26cef6b: pop    r14
    0x26cef6d: ret
    */
    xp2::unimplemented(0x26cef30);
}

// XP2 pending 0x26e3d50
const bool & BlackboardData<xp2::Type<"bool">>::Data() const {
    /* XP2 assembly
    0x26e3d50: mov    rax,rdi
    0x26e3d53: ret
    */
    xp2::unimplemented(0x26e3d50);
}

// XP2 pending 0x26f01f0
void BlackboardData<xp2::Type<"bool">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f01f0: mov    DWORD PTR [rdi+0x4],esi
    0x26f01f3: ret
    */
    xp2::unimplemented(0x26f01f0);
}

// XP2 pending 0x26da2d0
const xp2::Type<"FixedPointT<8>"> & BlackboardData<xp2::Type<"const FixedPointT<8>">>::Data() {
    /* XP2 assembly
    0x26da2d0: mov    rax,rdi
    0x26da2d3: ret
    */
    xp2::unimplemented(0x26da2d0);
}

// XP2 pending 0x26f0770
int BlackboardData<xp2::Type<"const FixedPointT<8>">>::NextUnused() const {
    /* XP2 assembly
    0x26f0770: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0773: ret
    */
    xp2::unimplemented(0x26f0770);
}

// XP2 pending 0x26f0780
void BlackboardData<xp2::Type<"const FixedPointT<8>">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0780: mov    DWORD PTR [rdi+0x4],esi
    0x26f0783: ret
    */
    xp2::unimplemented(0x26f0780);
}

// XP2 pending 0x26b2390
const GameCore::PlotCoord & BlackboardData<xp2::Type<"const GameCore::PlotCoord">>::Data() {
    /* XP2 assembly
    0x26b2390: mov    rax,rdi
    0x26b2393: ret
    */
    xp2::unimplemented(0x26b2390);
}

// XP2 pending 0x26f03a0
int BlackboardData<xp2::Type<"const GameCore::PlotCoord">>::NextUnused() const {
    /* XP2 assembly
    0x26f03a0: mov    eax,DWORD PTR [rdi+0x8]
    0x26f03a3: ret
    */
    xp2::unimplemented(0x26f03a0);
}

// XP2 pending 0x26f03b0
void BlackboardData<xp2::Type<"const GameCore::PlotCoord">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f03b0: mov    DWORD PTR [rdi+0x8],esi
    0x26f03b3: ret
    */
    xp2::unimplemented(0x26f03b0);
}

// XP2 pending 0x26d4650
const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & BlackboardData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Data() {
    /* XP2 assembly
    0x26d4650: mov    rax,rdi
    0x26d4653: ret
    */
    xp2::unimplemented(0x26d4650);
}

// XP2 pending 0x26f0700
int BlackboardData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::NextUnused() const {
    /* XP2 assembly
    0x26f0700: mov    eax,DWORD PTR [rdi+0x8]
    0x26f0703: ret
    */
    xp2::unimplemented(0x26f0700);
}

// XP2 pending 0x26f0710
void BlackboardData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0710: mov    DWORD PTR [rdi+0x8],esi
    0x26f0713: ret
    */
    xp2::unimplemented(0x26f0710);
}

// XP2 pending 0x26d1850
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26d1850: mov    rax,rdi
    0x26d1853: ret
    */
    xp2::unimplemented(0x26d1850);
}

// XP2 pending 0x26f02c0
int BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26f02c0: mov    eax,DWORD PTR [rdi+0x18]
    0x26f02c3: ret
    */
    xp2::unimplemented(0x26f02c0);
}

// XP2 pending 0x26f02d0
void BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f02d0: mov    DWORD PTR [rdi+0x18],esi
    0x26f02d3: ret
    */
    xp2::unimplemented(0x26f02d0);
}

// XP2 pending 0x26d19d0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26d19d0: mov    rax,rdi
    0x26d19d3: ret
    */
    xp2::unimplemented(0x26d19d0);
}

// XP2 pending 0x26f0480
int BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26f0480: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0483: ret
    */
    xp2::unimplemented(0x26f0480);
}

// XP2 pending 0x26f0490
void BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0490: mov    DWORD PTR [rdi+0x18],esi
    0x26f0493: ret
    */
    xp2::unimplemented(0x26f0490);
}

// XP2 pending 0x26ddc30
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26ddc30: mov    rax,rdi
    0x26ddc33: ret
    */
    xp2::unimplemented(0x26ddc30);
}

// XP2 pending 0x26f05c0
int BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26f05c0: mov    eax,DWORD PTR [rdi+0x18]
    0x26f05c3: ret
    */
    xp2::unimplemented(0x26f05c0);
}

// XP2 pending 0x26f05d0
void BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f05d0: mov    DWORD PTR [rdi+0x18],esi
    0x26f05d3: ret
    */
    xp2::unimplemented(0x26f05d0);
}

// XP2 pending 0x26d18d0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26d18d0: mov    rax,rdi
    0x26d18d3: ret
    */
    xp2::unimplemented(0x26d18d0);
}

// XP2 pending 0x26f0330
int BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26f0330: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0333: ret
    */
    xp2::unimplemented(0x26f0330);
}

// XP2 pending 0x26f0340
void BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0340: mov    DWORD PTR [rdi+0x18],esi
    0x26f0343: ret
    */
    xp2::unimplemented(0x26f0340);
}

// XP2 pending 0x26d1950
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26d1950: mov    rax,rdi
    0x26d1953: ret
    */
    xp2::unimplemented(0x26d1950);
}

// XP2 pending 0x26f0410
int BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26f0410: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0413: ret
    */
    xp2::unimplemented(0x26f0410);
}

// XP2 pending 0x26f0420
void BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0420: mov    DWORD PTR [rdi+0x18],esi
    0x26f0423: ret
    */
    xp2::unimplemented(0x26f0420);
}

// XP2 pending 0x26d17d0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26d17d0: mov    rax,rdi
    0x26d17d3: ret
    */
    xp2::unimplemented(0x26d17d0);
}

// XP2 pending 0x26f0250
int BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26f0250: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0253: ret
    */
    xp2::unimplemented(0x26f0250);
}

// XP2 pending 0x26f0260
void BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0260: mov    DWORD PTR [rdi+0x18],esi
    0x26f0263: ret
    */
    xp2::unimplemented(0x26f0260);
}

// XP2 pending 0x26d45d0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Data() {
    /* XP2 assembly
    0x26d45d0: mov    rax,rdi
    0x26d45d3: ret
    */
    xp2::unimplemented(0x26d45d0);
}

// XP2 pending 0x26f0a90
int BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::NextUnused() const {
    /* XP2 assembly
    0x26f0a90: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0a93: ret
    */
    xp2::unimplemented(0x26f0a90);
}

// XP2 pending 0x26f0aa0
void BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0aa0: mov    DWORD PTR [rdi+0x18],esi
    0x26f0aa3: ret
    */
    xp2::unimplemented(0x26f0aa0);
}

// XP2 pending 0x26b3810
const bool & BlackboardData<xp2::Type<"const bool">>::Data() {
    /* XP2 assembly
    0x26b3810: mov    rax,rdi
    0x26b3813: ret
    */
    xp2::unimplemented(0x26b3810);
}

// XP2 pending 0x26f0180
int BlackboardData<xp2::Type<"const bool">>::NextUnused() const {
    /* XP2 assembly
    0x26f0180: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0183: ret
    */
    xp2::unimplemented(0x26f0180);
}

// XP2 pending 0x26f0190
void BlackboardData<xp2::Type<"const bool">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0190: mov    DWORD PTR [rdi+0x4],esi
    0x26f0193: ret
    */
    xp2::unimplemented(0x26f0190);
}

// XP2 pending 0x26b3640
const int & BlackboardData<xp2::Type<"const int">>::Data() {
    /* XP2 assembly
    0x26b3640: mov    rax,rdi
    0x26b3643: ret
    */
    xp2::unimplemented(0x26b3640);
}

// XP2 pending 0x26f0550
int BlackboardData<xp2::Type<"const int">>::NextUnused() const {
    /* XP2 assembly
    0x26f0550: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0553: ret
    */
    xp2::unimplemented(0x26f0550);
}

// XP2 pending 0x26f0560
void BlackboardData<xp2::Type<"const int">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0560: mov    DWORD PTR [rdi+0x4],esi
    0x26f0563: ret
    */
    xp2::unimplemented(0x26f0560);
}

// XP2 pending 0x26ddca0
const unsigned int & BlackboardData<xp2::Type<"const unsigned int">>::Data() {
    /* XP2 assembly
    0x26ddca0: mov    rax,rdi
    0x26ddca3: ret
    */
    xp2::unimplemented(0x26ddca0);
}

// XP2 pending 0x26f0630
int BlackboardData<xp2::Type<"const unsigned int">>::NextUnused() const {
    /* XP2 assembly
    0x26f0630: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0633: ret
    */
    xp2::unimplemented(0x26f0630);
}

// XP2 pending 0x26f0640
void BlackboardData<xp2::Type<"const unsigned int">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0640: mov    DWORD PTR [rdi+0x4],esi
    0x26f0643: ret
    */
    xp2::unimplemented(0x26f0640);
}

// XP2 pending 0x26c6570
BlackboardData<xp2::Type<"int">>::~BlackboardData() {
    /* XP2 assembly
    0x26c6570: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26c6577: ret
    */
    xp2::unimplemented(0x26c6570);
}

// XP2 pending 0x26cb2c0
int & BlackboardData<xp2::Type<"int">>::Data() {
    /* XP2 assembly
    0x26cb2c0: mov    rax,rdi
    0x26cb2c3: ret
    */
    xp2::unimplemented(0x26cb2c0);
}

// XP2 pending 0x26cb2e0
int BlackboardData<xp2::Type<"int">>::NextUnused() const {
    /* XP2 assembly
    0x26cb2e0: mov    eax,DWORD PTR [rdi+0x4]
    0x26cb2e3: ret
    */
    xp2::unimplemented(0x26cb2e0);
}

// XP2 pending 0x26cb2f0
void BlackboardData<xp2::Type<"int">>::Reset() {
    /* XP2 assembly
    0x26cb2f0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cb2f7: ret
    */
    xp2::unimplemented(0x26cb2f0);
}

// XP2 pending 0x26cb340
BlackboardData<xp2::Type<"int">>::BlackboardData() {
    /* XP2 assembly
    0x26cb340: movabs rax,0xffffffff00000000
    0x26cb34a: mov    QWORD PTR [rdi],rax
    0x26cb34d: ret
    */
    xp2::unimplemented(0x26cb340);
}

// XP2 pending 0x26cd950
void BlackboardData<xp2::Type<"int">>::Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"int">> & writeTo) {
    /* XP2 assembly
    0x26cd950: push   r14
    0x26cd952: push   rbx
    0x26cd953: push   rax
    0x26cd954: mov    rbx,rsi
    0x26cd957: mov    r14,rdi
    0x26cd95a: lea    rsi,[rsp+0x4]
    0x26cd95f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd964: mov    rdi,r14
    0x26cd967: mov    rsi,rbx
    0x26cd96a: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd96f: add    rbx,0x4
    0x26cd973: mov    rdi,r14
    0x26cd976: mov    rsi,rbx
    0x26cd979: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26cd97e: add    rsp,0x8
    0x26cd982: pop    rbx
    0x26cd983: pop    r14
    0x26cd985: ret
    */
    xp2::unimplemented(0x26cd950);
}

// XP2 pending 0x26ced70
void BlackboardData<xp2::Type<"int">>::Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"int">> & readFrom) {
    /* XP2 assembly
    0x26ced70: push   r14
    0x26ced72: push   rbx
    0x26ced73: push   rax
    0x26ced74: mov    rbx,rsi
    0x26ced77: mov    r14,rdi
    0x26ced7a: mov    DWORD PTR [rsp+0x4],0x1
    0x26ced82: lea    rsi,[rsp+0x4]
    0x26ced87: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ced8c: mov    rdi,r14
    0x26ced8f: mov    rsi,rbx
    0x26ced92: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ced97: add    rbx,0x4
    0x26ced9b: mov    rdi,r14
    0x26ced9e: mov    rsi,rbx
    0x26ceda1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ceda6: add    rsp,0x8
    0x26cedaa: pop    rbx
    0x26cedab: pop    r14
    0x26cedad: ret
    */
    xp2::unimplemented(0x26ced70);
}

// XP2 pending 0x26e3d30
const int & BlackboardData<xp2::Type<"int">>::Data() const {
    /* XP2 assembly
    0x26e3d30: mov    rax,rdi
    0x26e3d33: ret
    */
    xp2::unimplemented(0x26e3d30);
}

// XP2 pending 0x26f0120
void BlackboardData<xp2::Type<"int">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0120: mov    DWORD PTR [rdi+0x4],esi
    0x26f0123: ret
    */
    xp2::unimplemented(0x26f0120);
}

// XP2 pending 0x26dcbe0
unsigned int & BlackboardData<xp2::Type<"unsigned int">>::Data() {
    /* XP2 assembly
    0x26dcbe0: mov    rax,rdi
    0x26dcbe3: ret
    */
    xp2::unimplemented(0x26dcbe0);
}

// XP2 pending 0x26f0960
int BlackboardData<xp2::Type<"unsigned int">>::NextUnused() const {
    /* XP2 assembly
    0x26f0960: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0963: ret
    */
    xp2::unimplemented(0x26f0960);
}

// XP2 pending 0x26f0970
void BlackboardData<xp2::Type<"unsigned int">>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0970: mov    DWORD PTR [rdi+0x4],esi
    0x26f0973: ret
    */
    xp2::unimplemented(0x26f0970);
}

} // namespace xp2::GameCore::AI::BehaviorTree
