#include "xp2/GameCore/AI/BehaviorTree/SharedData.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26e2b70
void SharedData<xp2::Type<"FixedPointT<8>">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2b70: mov    QWORD PTR [rdi],rsi
    0x26e2b73: mov    DWORD PTR [rdi+0x8],edx
    0x26e2b76: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2b79: ret
    */
    xp2::unimplemented(0x26e2b70);
}

// XP2 pending 0x26d4f00
GameCore::PlotCoord * SharedData<xp2::Type<"GameCore::PlotCoord">>::Get() {
    /* XP2 assembly
    0x26d4f00: push   r14
    0x26d4f02: push   rbx
    0x26d4f03: push   rax
    0x26d4f04: mov    rbx,rdi
    0x26d4f07: mov    rdi,QWORD PTR [rbx]
    0x26d4f0a: test   rdi,rdi
    0x26d4f0d: je     26d4f34
    0x26d4f0f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d4f13: mov    eax,0xffffffff
    0x26d4f18: cmp    r14,rax
    0x26d4f1b: je     26d4f34
    0x26d4f1d: call   1e10f00 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::size() const@plt>
    0x26d4f22: cmp    rax,r14
    0x26d4f25: jbe    26d4f34
    0x26d4f27: mov    rdi,QWORD PTR [rbx]
    0x26d4f2a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d4f2d: call   1e2cee0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::at(int)@plt>
    0x26d4f32: jmp    26d4f36
    0x26d4f34: xor    eax,eax
    0x26d4f36: add    rsp,0x8
    0x26d4f3a: pop    rbx
    0x26d4f3b: pop    r14
    0x26d4f3d: ret
    */
    xp2::unimplemented(0x26d4f00);
}

// XP2 pending 0x26d5080
const GameCore::PlotCoord * SharedData<xp2::Type<"GameCore::PlotCoord">>::Get() const {
    /* XP2 assembly
    0x26d5080: push   r14
    0x26d5082: push   rbx
    0x26d5083: push   rax
    0x26d5084: mov    rbx,rdi
    0x26d5087: mov    rdi,QWORD PTR [rbx]
    0x26d508a: test   rdi,rdi
    0x26d508d: je     26d50b4
    0x26d508f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d5093: mov    eax,0xffffffff
    0x26d5098: cmp    r14,rax
    0x26d509b: je     26d50b4
    0x26d509d: call   1e10f00 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::size() const@plt>
    0x26d50a2: cmp    rax,r14
    0x26d50a5: jbe    26d50b4
    0x26d50a7: mov    rdi,QWORD PTR [rbx]
    0x26d50aa: mov    esi,DWORD PTR [rbx+0xc]
    0x26d50ad: call   1e2cee0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::at(int)@plt>
    0x26d50b2: jmp    26d50b6
    0x26d50b4: xor    eax,eax
    0x26d50b6: add    rsp,0x8
    0x26d50ba: pop    rbx
    0x26d50bb: pop    r14
    0x26d50bd: ret
    */
    xp2::unimplemented(0x26d5080);
}

// XP2 pending 0x26e27f0
void SharedData<xp2::Type<"GameCore::PlotCoord">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e27f0: mov    QWORD PTR [rdi],rsi
    0x26e27f3: mov    DWORD PTR [rdi+0x8],edx
    0x26e27f6: mov    DWORD PTR [rdi+0xc],ecx
    0x26e27f9: ret
    */
    xp2::unimplemented(0x26e27f0);
}

// XP2 pending 0x26ee370
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>"> SharedData<xp2::Type<"GameCore::PlotCoord">>::Zero() {
    /* XP2 assembly
    0x26ee370: xor    eax,eax
    0x26ee372: mov    rdx,0xffffffffffffffff
    0x26ee379: ret
    */
    xp2::unimplemented(0x26ee370);
}

// XP2 pending 0x26ee5d0
void SharedData<xp2::Type<"GameCore::PlotCoord">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee5d0: push   rbx
    0x26ee5d1: mov    rbx,rdi
    0x26ee5d4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee5d7: cmp    eax,0xffffffff
    0x26ee5da: je     26ee5e8
    0x26ee5dc: mov    rdi,rsi
    0x26ee5df: mov    esi,eax
    0x26ee5e1: call   1ec5960 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>* GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee5e6: jmp    26ee5ea
    0x26ee5e8: xor    eax,eax
    0x26ee5ea: mov    QWORD PTR [rbx],rax
    0x26ee5ed: pop    rbx
    0x26ee5ee: ret
    */
    xp2::unimplemented(0x26ee5d0);
}

// XP2 pending 0x26eece0
void SharedData<xp2::Type<"GameCore::PlotCoord">>::Release() {
    /* XP2 assembly
    0x26eece0: mov    rax,rdi
    0x26eece3: mov    rdi,QWORD PTR [rax]
    0x26eece6: test   rdi,rdi
    0x26eece9: je     26eecf3
    0x26eeceb: mov    esi,DWORD PTR [rax+0xc]
    0x26eecee: jmp    1e99410 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::free(unsigned int)@plt>
    0x26eecf3: ret
    */
    xp2::unimplemented(0x26eece0);
}

// XP2 pending 0x26ef310
void SharedData<xp2::Type<"GameCore::PlotCoord">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef310: push   r14
    0x26ef312: push   rbx
    0x26ef313: push   rax
    0x26ef314: mov    r14,rsi
    0x26ef317: mov    rbx,rdi
    0x26ef31a: lea    rsi,[rbx+0x8]
    0x26ef31e: mov    rdi,r14
    0x26ef321: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef326: lea    rsi,[rbx+0xc]
    0x26ef32a: mov    rdi,r14
    0x26ef32d: add    rsp,0x8
    0x26ef331: pop    rbx
    0x26ef332: pop    r14
    0x26ef334: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef310);
}

// XP2 pending 0x26efbc0
void SharedData<xp2::Type<"GameCore::PlotCoord">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efbc0: push   r14
    0x26efbc2: push   rbx
    0x26efbc3: push   rax
    0x26efbc4: mov    r14,rsi
    0x26efbc7: mov    rbx,rdi
    0x26efbca: lea    rsi,[rbx+0x8]
    0x26efbce: mov    rdi,r14
    0x26efbd1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efbd6: mov    rdi,rbx
    0x26efbd9: call   1f7def0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get() const@plt>
    0x26efbde: test   rax,rax
    0x26efbe1: je     26efbe8
    0x26efbe3: mov    eax,DWORD PTR [rbx+0xc]
    0x26efbe6: jmp    26efbed
    0x26efbe8: mov    eax,0xffffffff
    0x26efbed: mov    DWORD PTR [rsp+0x4],eax
    0x26efbf1: lea    rsi,[rsp+0x4]
    0x26efbf6: mov    rdi,r14
    0x26efbf9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efbfe: add    rsp,0x8
    0x26efc02: pop    rbx
    0x26efc03: pop    r14
    0x26efc05: ret
    */
    xp2::unimplemented(0x26efbc0);
}

// XP2 pending 0x26e28d0
void SharedData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e28d0: mov    QWORD PTR [rdi],rsi
    0x26e28d3: mov    DWORD PTR [rdi+0x8],edx
    0x26e28d6: mov    DWORD PTR [rdi+0xc],ecx
    0x26e28d9: ret
    */
    xp2::unimplemented(0x26e28d0);
}

// XP2 pending 0x26d7340
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d7340: push   r14
    0x26d7342: push   rbx
    0x26d7343: push   rax
    0x26d7344: mov    rbx,rdi
    0x26d7347: mov    rdi,QWORD PTR [rbx]
    0x26d734a: test   rdi,rdi
    0x26d734d: je     26d7374
    0x26d734f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d7353: mov    eax,0xffffffff
    0x26d7358: cmp    r14,rax
    0x26d735b: je     26d7374
    0x26d735d: call   1ebce40 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26d7362: cmp    rax,r14
    0x26d7365: jbe    26d7374
    0x26d7367: mov    rdi,QWORD PTR [rbx]
    0x26d736a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d736d: call   1f640f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26d7372: jmp    26d7376
    0x26d7374: xor    eax,eax
    0x26d7376: add    rsp,0x8
    0x26d737a: pop    rbx
    0x26d737b: pop    r14
    0x26d737d: ret
    */
    xp2::unimplemented(0x26d7340);
}

// XP2 pending 0x26dcae0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26dcae0: push   r14
    0x26dcae2: push   rbx
    0x26dcae3: push   rax
    0x26dcae4: mov    rbx,rdi
    0x26dcae7: mov    rdi,QWORD PTR [rbx]
    0x26dcaea: test   rdi,rdi
    0x26dcaed: je     26dcb14
    0x26dcaef: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dcaf3: mov    eax,0xffffffff
    0x26dcaf8: cmp    r14,rax
    0x26dcafb: je     26dcb14
    0x26dcafd: call   1ebce40 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26dcb02: cmp    rax,r14
    0x26dcb05: jbe    26dcb14
    0x26dcb07: mov    rdi,QWORD PTR [rbx]
    0x26dcb0a: mov    esi,DWORD PTR [rbx+0xc]
    0x26dcb0d: call   1f640f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26dcb12: jmp    26dcb16
    0x26dcb14: xor    eax,eax
    0x26dcb16: add    rsp,0x8
    0x26dcb1a: pop    rbx
    0x26dcb1b: pop    r14
    0x26dcb1d: ret
    */
    xp2::unimplemented(0x26dcae0);
}

// XP2 pending 0x26e2550
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2550: mov    QWORD PTR [rdi],rsi
    0x26e2553: mov    DWORD PTR [rdi+0x8],edx
    0x26e2556: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2559: ret
    */
    xp2::unimplemented(0x26e2550);
}

// XP2 pending 0x26ee3f0
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Zero() {
    /* XP2 assembly
    0x26ee3f0: xor    eax,eax
    0x26ee3f2: mov    rdx,0xffffffffffffffff
    0x26ee3f9: ret
    */
    xp2::unimplemented(0x26ee3f0);
}

// XP2 pending 0x26ee650
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee650: push   rbx
    0x26ee651: mov    rbx,rdi
    0x26ee654: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee657: cmp    eax,0xffffffff
    0x26ee65a: je     26ee668
    0x26ee65c: mov    rdi,rsi
    0x26ee65f: mov    esi,eax
    0x26ee661: call   1e95470 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee666: jmp    26ee66a
    0x26ee668: xor    eax,eax
    0x26ee66a: mov    QWORD PTR [rbx],rax
    0x26ee66d: pop    rbx
    0x26ee66e: ret
    */
    xp2::unimplemented(0x26ee650);
}

// XP2 pending 0x26eed60
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eed60: mov    rax,rdi
    0x26eed63: mov    rdi,QWORD PTR [rax]
    0x26eed66: test   rdi,rdi
    0x26eed69: je     26eed73
    0x26eed6b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed6e: jmp    1f9acb0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eed73: ret
    */
    xp2::unimplemented(0x26eed60);
}

// XP2 pending 0x26ef400
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef400: push   r14
    0x26ef402: push   rbx
    0x26ef403: push   rax
    0x26ef404: mov    r14,rsi
    0x26ef407: mov    rbx,rdi
    0x26ef40a: lea    rsi,[rbx+0x8]
    0x26ef40e: mov    rdi,r14
    0x26ef411: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef416: lea    rsi,[rbx+0xc]
    0x26ef41a: mov    rdi,r14
    0x26ef41d: add    rsp,0x8
    0x26ef421: pop    rbx
    0x26ef422: pop    r14
    0x26ef424: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef400);
}

// XP2 pending 0x26efda0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efda0: push   r14
    0x26efda2: push   rbx
    0x26efda3: push   rax
    0x26efda4: mov    r14,rsi
    0x26efda7: mov    rbx,rdi
    0x26efdaa: lea    rsi,[rbx+0x8]
    0x26efdae: mov    rdi,r14
    0x26efdb1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efdb6: mov    rdi,rbx
    0x26efdb9: call   1e71d70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26efdbe: test   rax,rax
    0x26efdc1: je     26efdc8
    0x26efdc3: mov    eax,DWORD PTR [rbx+0xc]
    0x26efdc6: jmp    26efdcd
    0x26efdc8: mov    eax,0xffffffff
    0x26efdcd: mov    DWORD PTR [rsp+0x4],eax
    0x26efdd1: lea    rsi,[rsp+0x4]
    0x26efdd6: mov    rdi,r14
    0x26efdd9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efdde: add    rsp,0x8
    0x26efde2: pop    rbx
    0x26efde3: pop    r14
    0x26efde5: ret
    */
    xp2::unimplemented(0x26efda0);
}

// XP2 pending 0x26dca80
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26dca80: push   r14
    0x26dca82: push   rbx
    0x26dca83: push   rax
    0x26dca84: mov    rbx,rdi
    0x26dca87: mov    rdi,QWORD PTR [rbx]
    0x26dca8a: test   rdi,rdi
    0x26dca8d: je     26dcab4
    0x26dca8f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dca93: mov    eax,0xffffffff
    0x26dca98: cmp    r14,rax
    0x26dca9b: je     26dcab4
    0x26dca9d: call   1f85890 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26dcaa2: cmp    rax,r14
    0x26dcaa5: jbe    26dcab4
    0x26dcaa7: mov    rdi,QWORD PTR [rbx]
    0x26dcaaa: mov    esi,DWORD PTR [rbx+0xc]
    0x26dcaad: call   1f842b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26dcab2: jmp    26dcab6
    0x26dcab4: xor    eax,eax
    0x26dcab6: add    rsp,0x8
    0x26dcaba: pop    rbx
    0x26dcabb: pop    r14
    0x26dcabd: ret
    */
    xp2::unimplemented(0x26dca80);
}

// XP2 pending 0x26e2d30
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2d30: mov    QWORD PTR [rdi],rsi
    0x26e2d33: mov    DWORD PTR [rdi+0x8],edx
    0x26e2d36: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2d39: ret
    */
    xp2::unimplemented(0x26e2d30);
}

// XP2 pending 0x26ee6f0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee6f0: push   rbx
    0x26ee6f1: mov    rbx,rdi
    0x26ee6f4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee6f7: cmp    eax,0xffffffff
    0x26ee6fa: je     26ee708
    0x26ee6fc: mov    rdi,rsi
    0x26ee6ff: mov    esi,eax
    0x26ee701: call   1e76840 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee706: jmp    26ee70a
    0x26ee708: xor    eax,eax
    0x26ee70a: mov    QWORD PTR [rbx],rax
    0x26ee70d: pop    rbx
    0x26ee70e: ret
    */
    xp2::unimplemented(0x26ee6f0);
}

// XP2 pending 0x26eee00
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eee00: mov    rax,rdi
    0x26eee03: mov    rdi,QWORD PTR [rax]
    0x26eee06: test   rdi,rdi
    0x26eee09: je     26eee13
    0x26eee0b: mov    esi,DWORD PTR [rax+0xc]
    0x26eee0e: jmp    1f09980 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eee13: ret
    */
    xp2::unimplemented(0x26eee00);
}

// XP2 pending 0x26ef4f0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef4f0: push   r14
    0x26ef4f2: push   rbx
    0x26ef4f3: push   rax
    0x26ef4f4: mov    r14,rsi
    0x26ef4f7: mov    rbx,rdi
    0x26ef4fa: lea    rsi,[rbx+0x8]
    0x26ef4fe: mov    rdi,r14
    0x26ef501: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef506: lea    rsi,[rbx+0xc]
    0x26ef50a: mov    rdi,r14
    0x26ef50d: add    rsp,0x8
    0x26ef511: pop    rbx
    0x26ef512: pop    r14
    0x26ef514: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef4f0);
}

// XP2 pending 0x26effb0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26effb0: push   r14
    0x26effb2: push   rbx
    0x26effb3: push   rax
    0x26effb4: mov    r14,rsi
    0x26effb7: mov    rbx,rdi
    0x26effba: lea    rsi,[rbx+0x8]
    0x26effbe: mov    rdi,r14
    0x26effc1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26effc6: mov    rdi,rbx
    0x26effc9: call   1f59a60 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26effce: test   rax,rax
    0x26effd1: je     26effd8
    0x26effd3: mov    eax,DWORD PTR [rbx+0xc]
    0x26effd6: jmp    26effdd
    0x26effd8: mov    eax,0xffffffff
    0x26effdd: mov    DWORD PTR [rsp+0x4],eax
    0x26effe1: lea    rsi,[rsp+0x4]
    0x26effe6: mov    rdi,r14
    0x26effe9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26effee: add    rsp,0x8
    0x26efff2: pop    rbx
    0x26efff3: pop    r14
    0x26efff5: ret
    */
    xp2::unimplemented(0x26effb0);
}

// XP2 pending 0x26f0000
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26f0000: push   r14
    0x26f0002: push   rbx
    0x26f0003: push   rax
    0x26f0004: mov    rbx,rdi
    0x26f0007: mov    rdi,QWORD PTR [rbx]
    0x26f000a: test   rdi,rdi
    0x26f000d: je     26f0034
    0x26f000f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26f0013: mov    eax,0xffffffff
    0x26f0018: cmp    r14,rax
    0x26f001b: je     26f0034
    0x26f001d: call   1f85890 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26f0022: cmp    rax,r14
    0x26f0025: jbe    26f0034
    0x26f0027: mov    rdi,QWORD PTR [rbx]
    0x26f002a: mov    esi,DWORD PTR [rbx+0xc]
    0x26f002d: call   1f842b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26f0032: jmp    26f0036
    0x26f0034: xor    eax,eax
    0x26f0036: add    rsp,0x8
    0x26f003a: pop    rbx
    0x26f003b: pop    r14
    0x26f003d: ret
    */
    xp2::unimplemented(0x26f0000);
}

// XP2 pending 0x26d4f40
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d4f40: push   r14
    0x26d4f42: push   rbx
    0x26d4f43: push   rax
    0x26d4f44: mov    rbx,rdi
    0x26d4f47: mov    rdi,QWORD PTR [rbx]
    0x26d4f4a: test   rdi,rdi
    0x26d4f4d: je     26d4f74
    0x26d4f4f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d4f53: mov    eax,0xffffffff
    0x26d4f58: cmp    r14,rax
    0x26d4f5b: je     26d4f74
    0x26d4f5d: call   1e499d0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26d4f62: cmp    rax,r14
    0x26d4f65: jbe    26d4f74
    0x26d4f67: mov    rdi,QWORD PTR [rbx]
    0x26d4f6a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d4f6d: call   1e1b730 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26d4f72: jmp    26d4f76
    0x26d4f74: xor    eax,eax
    0x26d4f76: add    rsp,0x8
    0x26d4f7a: pop    rbx
    0x26d4f7b: pop    r14
    0x26d4f7d: ret
    */
    xp2::unimplemented(0x26d4f40);
}

// XP2 pending 0x26d5020
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26d5020: push   r14
    0x26d5022: push   rbx
    0x26d5023: push   rax
    0x26d5024: mov    rbx,rdi
    0x26d5027: mov    rdi,QWORD PTR [rbx]
    0x26d502a: test   rdi,rdi
    0x26d502d: je     26d5054
    0x26d502f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d5033: mov    eax,0xffffffff
    0x26d5038: cmp    r14,rax
    0x26d503b: je     26d5054
    0x26d503d: call   1e499d0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26d5042: cmp    rax,r14
    0x26d5045: jbe    26d5054
    0x26d5047: mov    rdi,QWORD PTR [rbx]
    0x26d504a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d504d: call   1e1b730 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26d5052: jmp    26d5056
    0x26d5054: xor    eax,eax
    0x26d5056: add    rsp,0x8
    0x26d505a: pop    rbx
    0x26d505b: pop    r14
    0x26d505d: ret
    */
    xp2::unimplemented(0x26d5020);
}

// XP2 pending 0x26e2c50
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2c50: mov    QWORD PTR [rdi],rsi
    0x26e2c53: mov    DWORD PTR [rdi+0x8],edx
    0x26e2c56: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2c59: ret
    */
    xp2::unimplemented(0x26e2c50);
}

// XP2 pending 0x26ee3c0
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Zero() {
    /* XP2 assembly
    0x26ee3c0: xor    eax,eax
    0x26ee3c2: mov    rdx,0xffffffffffffffff
    0x26ee3c9: ret
    */
    xp2::unimplemented(0x26ee3c0);
}

// XP2 pending 0x26ee690
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee690: push   rbx
    0x26ee691: mov    rbx,rdi
    0x26ee694: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee697: cmp    eax,0xffffffff
    0x26ee69a: je     26ee6a8
    0x26ee69c: mov    rdi,rsi
    0x26ee69f: mov    esi,eax
    0x26ee6a1: call   1edc530 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee6a6: jmp    26ee6aa
    0x26ee6a8: xor    eax,eax
    0x26ee6aa: mov    QWORD PTR [rbx],rax
    0x26ee6ad: pop    rbx
    0x26ee6ae: ret
    */
    xp2::unimplemented(0x26ee690);
}

// XP2 pending 0x26eeda0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eeda0: mov    rax,rdi
    0x26eeda3: mov    rdi,QWORD PTR [rax]
    0x26eeda6: test   rdi,rdi
    0x26eeda9: je     26eedb3
    0x26eedab: mov    esi,DWORD PTR [rax+0xc]
    0x26eedae: jmp    1ee3a90 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eedb3: ret
    */
    xp2::unimplemented(0x26eeda0);
}

// XP2 pending 0x26ef460
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef460: push   r14
    0x26ef462: push   rbx
    0x26ef463: push   rax
    0x26ef464: mov    r14,rsi
    0x26ef467: mov    rbx,rdi
    0x26ef46a: lea    rsi,[rbx+0x8]
    0x26ef46e: mov    rdi,r14
    0x26ef471: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef476: lea    rsi,[rbx+0xc]
    0x26ef47a: mov    rdi,r14
    0x26ef47d: add    rsp,0x8
    0x26ef481: pop    rbx
    0x26ef482: pop    r14
    0x26ef484: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef460);
}

// XP2 pending 0x26efe40
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efe40: push   r14
    0x26efe42: push   rbx
    0x26efe43: push   rax
    0x26efe44: mov    r14,rsi
    0x26efe47: mov    rbx,rdi
    0x26efe4a: lea    rsi,[rbx+0x8]
    0x26efe4e: mov    rdi,r14
    0x26efe51: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efe56: mov    rdi,rbx
    0x26efe59: call   1e51c70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26efe5e: test   rax,rax
    0x26efe61: je     26efe68
    0x26efe63: mov    eax,DWORD PTR [rbx+0xc]
    0x26efe66: jmp    26efe6d
    0x26efe68: mov    eax,0xffffffff
    0x26efe6d: mov    DWORD PTR [rsp+0x4],eax
    0x26efe71: lea    rsi,[rsp+0x4]
    0x26efe76: mov    rdi,r14
    0x26efe79: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efe7e: add    rsp,0x8
    0x26efe82: pop    rbx
    0x26efe83: pop    r14
    0x26efe85: ret
    */
    xp2::unimplemented(0x26efe40);
}

// XP2 pending 0x26dc9c0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26dc9c0: push   r14
    0x26dc9c2: push   rbx
    0x26dc9c3: push   rax
    0x26dc9c4: mov    rbx,rdi
    0x26dc9c7: mov    rdi,QWORD PTR [rbx]
    0x26dc9ca: test   rdi,rdi
    0x26dc9cd: je     26dc9f4
    0x26dc9cf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dc9d3: mov    eax,0xffffffff
    0x26dc9d8: cmp    r14,rax
    0x26dc9db: je     26dc9f4
    0x26dc9dd: call   1f9e4a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26dc9e2: cmp    rax,r14
    0x26dc9e5: jbe    26dc9f4
    0x26dc9e7: mov    rdi,QWORD PTR [rbx]
    0x26dc9ea: mov    esi,DWORD PTR [rbx+0xc]
    0x26dc9ed: call   1ea5170 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26dc9f2: jmp    26dc9f6
    0x26dc9f4: xor    eax,eax
    0x26dc9f6: add    rsp,0x8
    0x26dc9fa: pop    rbx
    0x26dc9fb: pop    r14
    0x26dc9fd: ret
    */
    xp2::unimplemented(0x26dc9c0);
}

// XP2 pending 0x26dcb20
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26dcb20: push   r14
    0x26dcb22: push   rbx
    0x26dcb23: push   rax
    0x26dcb24: mov    rbx,rdi
    0x26dcb27: mov    rdi,QWORD PTR [rbx]
    0x26dcb2a: test   rdi,rdi
    0x26dcb2d: je     26dcb54
    0x26dcb2f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dcb33: mov    eax,0xffffffff
    0x26dcb38: cmp    r14,rax
    0x26dcb3b: je     26dcb54
    0x26dcb3d: call   1f9e4a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26dcb42: cmp    rax,r14
    0x26dcb45: jbe    26dcb54
    0x26dcb47: mov    rdi,QWORD PTR [rbx]
    0x26dcb4a: mov    esi,DWORD PTR [rbx+0xc]
    0x26dcb4d: call   1ea5170 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26dcb52: jmp    26dcb56
    0x26dcb54: xor    eax,eax
    0x26dcb56: add    rsp,0x8
    0x26dcb5a: pop    rbx
    0x26dcb5b: pop    r14
    0x26dcb5d: ret
    */
    xp2::unimplemented(0x26dcb20);
}

// XP2 pending 0x26e29b0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e29b0: mov    QWORD PTR [rdi],rsi
    0x26e29b3: mov    DWORD PTR [rdi+0x8],edx
    0x26e29b6: mov    DWORD PTR [rdi+0xc],ecx
    0x26e29b9: ret
    */
    xp2::unimplemented(0x26e29b0);
}

// XP2 pending 0x26ee670
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee670: push   rbx
    0x26ee671: mov    rbx,rdi
    0x26ee674: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee677: cmp    eax,0xffffffff
    0x26ee67a: je     26ee688
    0x26ee67c: mov    rdi,rsi
    0x26ee67f: mov    esi,eax
    0x26ee681: call   1e19460 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee686: jmp    26ee68a
    0x26ee688: xor    eax,eax
    0x26ee68a: mov    QWORD PTR [rbx],rax
    0x26ee68d: pop    rbx
    0x26ee68e: ret
    */
    xp2::unimplemented(0x26ee670);
}

// XP2 pending 0x26eed80
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eed80: mov    rax,rdi
    0x26eed83: mov    rdi,QWORD PTR [rax]
    0x26eed86: test   rdi,rdi
    0x26eed89: je     26eed93
    0x26eed8b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed8e: jmp    1f99200 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eed93: ret
    */
    xp2::unimplemented(0x26eed80);
}

// XP2 pending 0x26ef430
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef430: push   r14
    0x26ef432: push   rbx
    0x26ef433: push   rax
    0x26ef434: mov    r14,rsi
    0x26ef437: mov    rbx,rdi
    0x26ef43a: lea    rsi,[rbx+0x8]
    0x26ef43e: mov    rdi,r14
    0x26ef441: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef446: lea    rsi,[rbx+0xc]
    0x26ef44a: mov    rdi,r14
    0x26ef44d: add    rsp,0x8
    0x26ef451: pop    rbx
    0x26ef452: pop    r14
    0x26ef454: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef430);
}

// XP2 pending 0x26efdf0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efdf0: push   r14
    0x26efdf2: push   rbx
    0x26efdf3: push   rax
    0x26efdf4: mov    r14,rsi
    0x26efdf7: mov    rbx,rdi
    0x26efdfa: lea    rsi,[rbx+0x8]
    0x26efdfe: mov    rdi,r14
    0x26efe01: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efe06: mov    rdi,rbx
    0x26efe09: call   1fa61c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26efe0e: test   rax,rax
    0x26efe11: je     26efe18
    0x26efe13: mov    eax,DWORD PTR [rbx+0xc]
    0x26efe16: jmp    26efe1d
    0x26efe18: mov    eax,0xffffffff
    0x26efe1d: mov    DWORD PTR [rsp+0x4],eax
    0x26efe21: lea    rsi,[rsp+0x4]
    0x26efe26: mov    rdi,r14
    0x26efe29: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efe2e: add    rsp,0x8
    0x26efe32: pop    rbx
    0x26efe33: pop    r14
    0x26efe35: ret
    */
    xp2::unimplemented(0x26efdf0);
}

// XP2 pending 0x26dca40
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26dca40: push   r14
    0x26dca42: push   rbx
    0x26dca43: push   rax
    0x26dca44: mov    rbx,rdi
    0x26dca47: mov    rdi,QWORD PTR [rbx]
    0x26dca4a: test   rdi,rdi
    0x26dca4d: je     26dca74
    0x26dca4f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dca53: mov    eax,0xffffffff
    0x26dca58: cmp    r14,rax
    0x26dca5b: je     26dca74
    0x26dca5d: call   1e94a10 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26dca62: cmp    rax,r14
    0x26dca65: jbe    26dca74
    0x26dca67: mov    rdi,QWORD PTR [rbx]
    0x26dca6a: mov    esi,DWORD PTR [rbx+0xc]
    0x26dca6d: call   1f141c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26dca72: jmp    26dca76
    0x26dca74: xor    eax,eax
    0x26dca76: add    rsp,0x8
    0x26dca7a: pop    rbx
    0x26dca7b: pop    r14
    0x26dca7d: ret
    */
    xp2::unimplemented(0x26dca40);
}

// XP2 pending 0x26e2470
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2470: mov    QWORD PTR [rdi],rsi
    0x26e2473: mov    DWORD PTR [rdi+0x8],edx
    0x26e2476: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2479: ret
    */
    xp2::unimplemented(0x26e2470);
}

// XP2 pending 0x26ee6d0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee6d0: push   rbx
    0x26ee6d1: mov    rbx,rdi
    0x26ee6d4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee6d7: cmp    eax,0xffffffff
    0x26ee6da: je     26ee6e8
    0x26ee6dc: mov    rdi,rsi
    0x26ee6df: mov    esi,eax
    0x26ee6e1: call   1e1c5b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee6e6: jmp    26ee6ea
    0x26ee6e8: xor    eax,eax
    0x26ee6ea: mov    QWORD PTR [rbx],rax
    0x26ee6ed: pop    rbx
    0x26ee6ee: ret
    */
    xp2::unimplemented(0x26ee6d0);
}

// XP2 pending 0x26eede0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eede0: mov    rax,rdi
    0x26eede3: mov    rdi,QWORD PTR [rax]
    0x26eede6: test   rdi,rdi
    0x26eede9: je     26eedf3
    0x26eedeb: mov    esi,DWORD PTR [rax+0xc]
    0x26eedee: jmp    1ead830 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eedf3: ret
    */
    xp2::unimplemented(0x26eede0);
}

// XP2 pending 0x26ef4c0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef4c0: push   r14
    0x26ef4c2: push   rbx
    0x26ef4c3: push   rax
    0x26ef4c4: mov    r14,rsi
    0x26ef4c7: mov    rbx,rdi
    0x26ef4ca: lea    rsi,[rbx+0x8]
    0x26ef4ce: mov    rdi,r14
    0x26ef4d1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef4d6: lea    rsi,[rbx+0xc]
    0x26ef4da: mov    rdi,r14
    0x26ef4dd: add    rsp,0x8
    0x26ef4e1: pop    rbx
    0x26ef4e2: pop    r14
    0x26ef4e4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef4c0);
}

// XP2 pending 0x26eff20
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26eff20: push   r14
    0x26eff22: push   rbx
    0x26eff23: push   rax
    0x26eff24: mov    r14,rsi
    0x26eff27: mov    rbx,rdi
    0x26eff2a: lea    rsi,[rbx+0x8]
    0x26eff2e: mov    rdi,r14
    0x26eff31: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26eff36: mov    rdi,rbx
    0x26eff39: call   1f5ab50 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26eff3e: test   rax,rax
    0x26eff41: je     26eff48
    0x26eff43: mov    eax,DWORD PTR [rbx+0xc]
    0x26eff46: jmp    26eff4d
    0x26eff48: mov    eax,0xffffffff
    0x26eff4d: mov    DWORD PTR [rsp+0x4],eax
    0x26eff51: lea    rsi,[rsp+0x4]
    0x26eff56: mov    rdi,r14
    0x26eff59: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26eff5e: add    rsp,0x8
    0x26eff62: pop    rbx
    0x26eff63: pop    r14
    0x26eff65: ret
    */
    xp2::unimplemented(0x26eff20);
}

// XP2 pending 0x26eff70
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26eff70: push   r14
    0x26eff72: push   rbx
    0x26eff73: push   rax
    0x26eff74: mov    rbx,rdi
    0x26eff77: mov    rdi,QWORD PTR [rbx]
    0x26eff7a: test   rdi,rdi
    0x26eff7d: je     26effa4
    0x26eff7f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26eff83: mov    eax,0xffffffff
    0x26eff88: cmp    r14,rax
    0x26eff8b: je     26effa4
    0x26eff8d: call   1e94a10 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26eff92: cmp    rax,r14
    0x26eff95: jbe    26effa4
    0x26eff97: mov    rdi,QWORD PTR [rbx]
    0x26eff9a: mov    esi,DWORD PTR [rbx+0xc]
    0x26eff9d: call   1f141c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26effa2: jmp    26effa6
    0x26effa4: xor    eax,eax
    0x26effa6: add    rsp,0x8
    0x26effaa: pop    rbx
    0x26effab: pop    r14
    0x26effad: ret
    */
    xp2::unimplemented(0x26eff70);
}

// XP2 pending 0x26d7180
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d7180: push   r14
    0x26d7182: push   rbx
    0x26d7183: push   rax
    0x26d7184: mov    rbx,rdi
    0x26d7187: mov    rdi,QWORD PTR [rbx]
    0x26d718a: test   rdi,rdi
    0x26d718d: je     26d71b4
    0x26d718f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d7193: mov    eax,0xffffffff
    0x26d7198: cmp    r14,rax
    0x26d719b: je     26d71b4
    0x26d719d: call   1f1a1e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26d71a2: cmp    rax,r14
    0x26d71a5: jbe    26d71b4
    0x26d71a7: mov    rdi,QWORD PTR [rbx]
    0x26d71aa: mov    esi,DWORD PTR [rbx+0xc]
    0x26d71ad: call   1ebe640 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26d71b2: jmp    26d71b6
    0x26d71b4: xor    eax,eax
    0x26d71b6: add    rsp,0x8
    0x26d71ba: pop    rbx
    0x26d71bb: pop    r14
    0x26d71bd: ret
    */
    xp2::unimplemented(0x26d7180);
}

// XP2 pending 0x26d72e0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26d72e0: push   r14
    0x26d72e2: push   rbx
    0x26d72e3: push   rax
    0x26d72e4: mov    rbx,rdi
    0x26d72e7: mov    rdi,QWORD PTR [rbx]
    0x26d72ea: test   rdi,rdi
    0x26d72ed: je     26d7314
    0x26d72ef: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d72f3: mov    eax,0xffffffff
    0x26d72f8: cmp    r14,rax
    0x26d72fb: je     26d7314
    0x26d72fd: call   1f1a1e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26d7302: cmp    rax,r14
    0x26d7305: jbe    26d7314
    0x26d7307: mov    rdi,QWORD PTR [rbx]
    0x26d730a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d730d: call   1ebe640 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26d7312: jmp    26d7316
    0x26d7314: xor    eax,eax
    0x26d7316: add    rsp,0x8
    0x26d731a: pop    rbx
    0x26d731b: pop    r14
    0x26d731d: ret
    */
    xp2::unimplemented(0x26d72e0);
}

// XP2 pending 0x26e2390
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2390: mov    QWORD PTR [rdi],rsi
    0x26e2393: mov    DWORD PTR [rdi+0x8],edx
    0x26e2396: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2399: ret
    */
    xp2::unimplemented(0x26e2390);
}

// XP2 pending 0x26ee630
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee630: push   rbx
    0x26ee631: mov    rbx,rdi
    0x26ee634: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee637: cmp    eax,0xffffffff
    0x26ee63a: je     26ee648
    0x26ee63c: mov    rdi,rsi
    0x26ee63f: mov    esi,eax
    0x26ee641: call   1dfe710 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee646: jmp    26ee64a
    0x26ee648: xor    eax,eax
    0x26ee64a: mov    QWORD PTR [rbx],rax
    0x26ee64d: pop    rbx
    0x26ee64e: ret
    */
    xp2::unimplemented(0x26ee630);
}

// XP2 pending 0x26eed40
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eed40: mov    rax,rdi
    0x26eed43: mov    rdi,QWORD PTR [rax]
    0x26eed46: test   rdi,rdi
    0x26eed49: je     26eed53
    0x26eed4b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed4e: jmp    1f07430 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eed53: ret
    */
    xp2::unimplemented(0x26eed40);
}

// XP2 pending 0x26ef3d0
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef3d0: push   r14
    0x26ef3d2: push   rbx
    0x26ef3d3: push   rax
    0x26ef3d4: mov    r14,rsi
    0x26ef3d7: mov    rbx,rdi
    0x26ef3da: lea    rsi,[rbx+0x8]
    0x26ef3de: mov    rdi,r14
    0x26ef3e1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef3e6: lea    rsi,[rbx+0xc]
    0x26ef3ea: mov    rdi,r14
    0x26ef3ed: add    rsp,0x8
    0x26ef3f1: pop    rbx
    0x26ef3f2: pop    r14
    0x26ef3f4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef3d0);
}

// XP2 pending 0x26efd50
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efd50: push   r14
    0x26efd52: push   rbx
    0x26efd53: push   rax
    0x26efd54: mov    r14,rsi
    0x26efd57: mov    rbx,rdi
    0x26efd5a: lea    rsi,[rbx+0x8]
    0x26efd5e: mov    rdi,r14
    0x26efd61: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efd66: mov    rdi,rbx
    0x26efd69: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26efd6e: test   rax,rax
    0x26efd71: je     26efd78
    0x26efd73: mov    eax,DWORD PTR [rbx+0xc]
    0x26efd76: jmp    26efd7d
    0x26efd78: mov    eax,0xffffffff
    0x26efd7d: mov    DWORD PTR [rsp+0x4],eax
    0x26efd81: lea    rsi,[rsp+0x4]
    0x26efd86: mov    rdi,r14
    0x26efd89: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efd8e: add    rsp,0x8
    0x26efd92: pop    rbx
    0x26efd93: pop    r14
    0x26efd95: ret
    */
    xp2::unimplemented(0x26efd50);
}

// XP2 pending 0x26d16c0
xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d16c0: push   r14
    0x26d16c2: push   rbx
    0x26d16c3: push   rax
    0x26d16c4: mov    rbx,rdi
    0x26d16c7: mov    rdi,QWORD PTR [rbx]
    0x26d16ca: test   rdi,rdi
    0x26d16cd: je     26d16f4
    0x26d16cf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d16d3: mov    eax,0xffffffff
    0x26d16d8: cmp    r14,rax
    0x26d16db: je     26d16f4
    0x26d16dd: call   1fa5010 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26d16e2: cmp    rax,r14
    0x26d16e5: jbe    26d16f4
    0x26d16e7: mov    rdi,QWORD PTR [rbx]
    0x26d16ea: mov    esi,DWORD PTR [rbx+0xc]
    0x26d16ed: call   1f31eb0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26d16f2: jmp    26d16f6
    0x26d16f4: xor    eax,eax
    0x26d16f6: add    rsp,0x8
    0x26d16fa: pop    rbx
    0x26d16fb: pop    r14
    0x26d16fd: ret
    */
    xp2::unimplemented(0x26d16c0);
}

// XP2 pending 0x26db290
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26db290: push   r14
    0x26db292: push   rbx
    0x26db293: push   rax
    0x26db294: mov    rbx,rdi
    0x26db297: mov    rdi,QWORD PTR [rbx]
    0x26db29a: test   rdi,rdi
    0x26db29d: je     26db2c4
    0x26db29f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26db2a3: mov    eax,0xffffffff
    0x26db2a8: cmp    r14,rax
    0x26db2ab: je     26db2c4
    0x26db2ad: call   1fa5010 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::size() const@plt>
    0x26db2b2: cmp    rax,r14
    0x26db2b5: jbe    26db2c4
    0x26db2b7: mov    rdi,QWORD PTR [rbx]
    0x26db2ba: mov    esi,DWORD PTR [rbx+0xc]
    0x26db2bd: call   1f31eb0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::at(int)@plt>
    0x26db2c2: jmp    26db2c6
    0x26db2c4: xor    eax,eax
    0x26db2c6: add    rsp,0x8
    0x26db2ca: pop    rbx
    0x26db2cb: pop    r14
    0x26db2cd: ret
    */
    xp2::unimplemented(0x26db290);
}

// XP2 pending 0x26e2a90
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2a90: mov    QWORD PTR [rdi],rsi
    0x26e2a93: mov    DWORD PTR [rdi+0x8],edx
    0x26e2a96: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2a99: ret
    */
    xp2::unimplemented(0x26e2a90);
}

// XP2 pending 0x26ee550
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee550: push   rbx
    0x26ee551: mov    rbx,rdi
    0x26ee554: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee557: cmp    eax,0xffffffff
    0x26ee55a: je     26ee568
    0x26ee55c: mov    rdi,rsi
    0x26ee55f: mov    esi,eax
    0x26ee561: call   1e472e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee566: jmp    26ee56a
    0x26ee568: xor    eax,eax
    0x26ee56a: mov    QWORD PTR [rbx],rax
    0x26ee56d: pop    rbx
    0x26ee56e: ret
    */
    xp2::unimplemented(0x26ee550);
}

// XP2 pending 0x26eec60
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eec60: mov    rax,rdi
    0x26eec63: mov    rdi,QWORD PTR [rax]
    0x26eec66: test   rdi,rdi
    0x26eec69: je     26eec73
    0x26eec6b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec6e: jmp    1ec2000 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eec73: ret
    */
    xp2::unimplemented(0x26eec60);
}

// XP2 pending 0x26ef250
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef250: push   r14
    0x26ef252: push   rbx
    0x26ef253: push   rax
    0x26ef254: mov    r14,rsi
    0x26ef257: mov    rbx,rdi
    0x26ef25a: lea    rsi,[rbx+0x8]
    0x26ef25e: mov    rdi,r14
    0x26ef261: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef266: lea    rsi,[rbx+0xc]
    0x26ef26a: mov    rdi,r14
    0x26ef26d: add    rsp,0x8
    0x26ef271: pop    rbx
    0x26ef272: pop    r14
    0x26ef274: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef250);
}

// XP2 pending 0x26efa00
void SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efa00: push   r14
    0x26efa02: push   rbx
    0x26efa03: push   rax
    0x26efa04: mov    r14,rsi
    0x26efa07: mov    rbx,rdi
    0x26efa0a: lea    rsi,[rbx+0x8]
    0x26efa0e: mov    rdi,r14
    0x26efa11: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efa16: mov    rdi,rbx
    0x26efa19: call   1fb1740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26efa1e: test   rax,rax
    0x26efa21: je     26efa28
    0x26efa23: mov    eax,DWORD PTR [rbx+0xc]
    0x26efa26: jmp    26efa2d
    0x26efa28: mov    eax,0xffffffff
    0x26efa2d: mov    DWORD PTR [rsp+0x4],eax
    0x26efa31: lea    rsi,[rsp+0x4]
    0x26efa36: mov    rdi,r14
    0x26efa39: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efa3e: add    rsp,0x8
    0x26efa42: pop    rbx
    0x26efa43: pop    r14
    0x26efa45: ret
    */
    xp2::unimplemented(0x26efa00);
}

// XP2 pending 0x26d71c0
bool * SharedData<xp2::Type<"bool">>::Get() {
    /* XP2 assembly
    0x26d71c0: push   r14
    0x26d71c2: push   rbx
    0x26d71c3: push   rax
    0x26d71c4: mov    rbx,rdi
    0x26d71c7: mov    rdi,QWORD PTR [rbx]
    0x26d71ca: test   rdi,rdi
    0x26d71cd: je     26d71f4
    0x26d71cf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d71d3: mov    eax,0xffffffff
    0x26d71d8: cmp    r14,rax
    0x26d71db: je     26d71f4
    0x26d71dd: call   1eeda80 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::size() const@plt>
    0x26d71e2: cmp    rax,r14
    0x26d71e5: jbe    26d71f4
    0x26d71e7: mov    rdi,QWORD PTR [rbx]
    0x26d71ea: mov    esi,DWORD PTR [rbx+0xc]
    0x26d71ed: call   1e583e0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::at(int)@plt>
    0x26d71f2: jmp    26d71f6
    0x26d71f4: xor    eax,eax
    0x26d71f6: add    rsp,0x8
    0x26d71fa: pop    rbx
    0x26d71fb: pop    r14
    0x26d71fd: ret
    */
    xp2::unimplemented(0x26d71c0);
}

// XP2 pending 0x26e2710
void SharedData<xp2::Type<"bool">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<bool>"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2710: mov    QWORD PTR [rdi],rsi
    0x26e2713: mov    DWORD PTR [rdi+0x8],edx
    0x26e2716: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2719: ret
    */
    xp2::unimplemented(0x26e2710);
}

// XP2 pending 0x26ee470
void SharedData<xp2::Type<"bool">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee470: push   rbx
    0x26ee471: mov    rbx,rdi
    0x26ee474: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee477: cmp    eax,0xffffffff
    0x26ee47a: je     26ee488
    0x26ee47c: mov    rdi,rsi
    0x26ee47f: mov    esi,eax
    0x26ee481: call   1ef0af0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>* GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee486: jmp    26ee48a
    0x26ee488: xor    eax,eax
    0x26ee48a: mov    QWORD PTR [rbx],rax
    0x26ee48d: pop    rbx
    0x26ee48e: ret
    */
    xp2::unimplemented(0x26ee470);
}

// XP2 pending 0x26eeb80
void SharedData<xp2::Type<"bool">>::Release() {
    /* XP2 assembly
    0x26eeb80: mov    rax,rdi
    0x26eeb83: mov    rdi,QWORD PTR [rax]
    0x26eeb86: test   rdi,rdi
    0x26eeb89: je     26eeb93
    0x26eeb8b: mov    esi,DWORD PTR [rax+0xc]
    0x26eeb8e: jmp    1ed6200 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::free(unsigned int)@plt>
    0x26eeb93: ret
    */
    xp2::unimplemented(0x26eeb80);
}

// XP2 pending 0x26ef0d0
void SharedData<xp2::Type<"bool">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef0d0: push   r14
    0x26ef0d2: push   rbx
    0x26ef0d3: push   rax
    0x26ef0d4: mov    r14,rsi
    0x26ef0d7: mov    rbx,rdi
    0x26ef0da: lea    rsi,[rbx+0x8]
    0x26ef0de: mov    rdi,r14
    0x26ef0e1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef0e6: lea    rsi,[rbx+0xc]
    0x26ef0ea: mov    rdi,r14
    0x26ef0ed: add    rsp,0x8
    0x26ef0f1: pop    rbx
    0x26ef0f2: pop    r14
    0x26ef0f4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef0d0);
}

// XP2 pending 0x26ef6d0
void SharedData<xp2::Type<"bool">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef6d0: push   r14
    0x26ef6d2: push   rbx
    0x26ef6d3: push   rax
    0x26ef6d4: mov    r14,rsi
    0x26ef6d7: mov    rbx,rdi
    0x26ef6da: lea    rsi,[rbx+0x8]
    0x26ef6de: mov    rdi,r14
    0x26ef6e1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef6e6: mov    rdi,rbx
    0x26ef6e9: call   1fabcf0 <GameCore::AI::BehaviorTree::SharedData<bool>::Get() const@plt>
    0x26ef6ee: test   rax,rax
    0x26ef6f1: je     26ef6f8
    0x26ef6f3: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef6f6: jmp    26ef6fd
    0x26ef6f8: mov    eax,0xffffffff
    0x26ef6fd: mov    DWORD PTR [rsp+0x4],eax
    0x26ef701: lea    rsi,[rsp+0x4]
    0x26ef706: mov    rdi,r14
    0x26ef709: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef70e: add    rsp,0x8
    0x26ef712: pop    rbx
    0x26ef713: pop    r14
    0x26ef715: ret
    */
    xp2::unimplemented(0x26ef6d0);
}

// XP2 pending 0x26ef720
const bool * SharedData<xp2::Type<"bool">>::Get() const {
    /* XP2 assembly
    0x26ef720: push   r14
    0x26ef722: push   rbx
    0x26ef723: push   rax
    0x26ef724: mov    rbx,rdi
    0x26ef727: mov    rdi,QWORD PTR [rbx]
    0x26ef72a: test   rdi,rdi
    0x26ef72d: je     26ef754
    0x26ef72f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26ef733: mov    eax,0xffffffff
    0x26ef738: cmp    r14,rax
    0x26ef73b: je     26ef754
    0x26ef73d: call   1eeda80 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::size() const@plt>
    0x26ef742: cmp    rax,r14
    0x26ef745: jbe    26ef754
    0x26ef747: mov    rdi,QWORD PTR [rbx]
    0x26ef74a: mov    esi,DWORD PTR [rbx+0xc]
    0x26ef74d: call   1e583e0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::at(int)@plt>
    0x26ef752: jmp    26ef756
    0x26ef754: xor    eax,eax
    0x26ef756: add    rsp,0x8
    0x26ef75a: pop    rbx
    0x26ef75b: pop    r14
    0x26ef75d: ret
    */
    xp2::unimplemented(0x26ef720);
}

// XP2 pending 0x26da230
const xp2::Type<"FixedPointT<8>"> * SharedData<xp2::Type<"const FixedPointT<8>">>::Get() {
    /* XP2 assembly
    0x26da230: push   r14
    0x26da232: push   rbx
    0x26da233: push   rax
    0x26da234: mov    rbx,rdi
    0x26da237: mov    rdi,QWORD PTR [rbx]
    0x26da23a: test   rdi,rdi
    0x26da23d: je     26da264
    0x26da23f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26da243: mov    eax,0xffffffff
    0x26da248: cmp    r14,rax
    0x26da24b: je     26da264
    0x26da24d: call   1eb0b10 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> const>::size() const@plt>
    0x26da252: cmp    rax,r14
    0x26da255: jbe    26da264
    0x26da257: mov    rdi,QWORD PTR [rbx]
    0x26da25a: mov    esi,DWORD PTR [rbx+0xc]
    0x26da25d: call   1e428b0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> const>::at(int)@plt>
    0x26da262: jmp    26da266
    0x26da264: xor    eax,eax
    0x26da266: add    rsp,0x8
    0x26da26a: pop    rbx
    0x26da26b: pop    r14
    0x26da26d: ret
    */
    xp2::unimplemented(0x26da230);
}

// XP2 pending 0x26ee610
void SharedData<xp2::Type<"const FixedPointT<8>">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee610: push   rbx
    0x26ee611: mov    rbx,rdi
    0x26ee614: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee617: cmp    eax,0xffffffff
    0x26ee61a: je     26ee628
    0x26ee61c: mov    rdi,rsi
    0x26ee61f: mov    esi,eax
    0x26ee621: call   1f01ff0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> const>* GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8u> const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee626: jmp    26ee62a
    0x26ee628: xor    eax,eax
    0x26ee62a: mov    QWORD PTR [rbx],rax
    0x26ee62d: pop    rbx
    0x26ee62e: ret
    */
    xp2::unimplemented(0x26ee610);
}

// XP2 pending 0x26eed20
void SharedData<xp2::Type<"const FixedPointT<8>">>::Release() {
    /* XP2 assembly
    0x26eed20: mov    rax,rdi
    0x26eed23: mov    rdi,QWORD PTR [rax]
    0x26eed26: test   rdi,rdi
    0x26eed29: je     26eed33
    0x26eed2b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed2e: jmp    1e58780 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> const>::free(unsigned int)@plt>
    0x26eed33: ret
    */
    xp2::unimplemented(0x26eed20);
}

// XP2 pending 0x26ef370
void SharedData<xp2::Type<"const FixedPointT<8>">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef370: push   r14
    0x26ef372: push   rbx
    0x26ef373: push   rax
    0x26ef374: mov    r14,rsi
    0x26ef377: mov    rbx,rdi
    0x26ef37a: lea    rsi,[rbx+0x8]
    0x26ef37e: mov    rdi,r14
    0x26ef381: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef386: lea    rsi,[rbx+0xc]
    0x26ef38a: mov    rdi,r14
    0x26ef38d: add    rsp,0x8
    0x26ef391: pop    rbx
    0x26ef392: pop    r14
    0x26ef394: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef370);
}

// XP2 pending 0x26efc60
void SharedData<xp2::Type<"const FixedPointT<8>">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efc60: push   r14
    0x26efc62: push   rbx
    0x26efc63: push   rax
    0x26efc64: mov    r14,rsi
    0x26efc67: mov    rbx,rdi
    0x26efc6a: lea    rsi,[rbx+0x8]
    0x26efc6e: mov    rdi,r14
    0x26efc71: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efc76: mov    rdi,rbx
    0x26efc79: call   1e2fe50 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get() const@plt>
    0x26efc7e: test   rax,rax
    0x26efc81: je     26efc88
    0x26efc83: mov    eax,DWORD PTR [rbx+0xc]
    0x26efc86: jmp    26efc8d
    0x26efc88: mov    eax,0xffffffff
    0x26efc8d: mov    DWORD PTR [rsp+0x4],eax
    0x26efc91: lea    rsi,[rsp+0x4]
    0x26efc96: mov    rdi,r14
    0x26efc99: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efc9e: add    rsp,0x8
    0x26efca2: pop    rbx
    0x26efca3: pop    r14
    0x26efca5: ret
    */
    xp2::unimplemented(0x26efc60);
}

// XP2 pending 0x26efcb0
const xp2::Type<"FixedPointT<8>"> * SharedData<xp2::Type<"const FixedPointT<8>">>::Get() const {
    /* XP2 assembly
    0x26efcb0: push   r14
    0x26efcb2: push   rbx
    0x26efcb3: push   rax
    0x26efcb4: mov    rbx,rdi
    0x26efcb7: mov    rdi,QWORD PTR [rbx]
    0x26efcba: test   rdi,rdi
    0x26efcbd: je     26efce4
    0x26efcbf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26efcc3: mov    eax,0xffffffff
    0x26efcc8: cmp    r14,rax
    0x26efccb: je     26efce4
    0x26efccd: call   1eb0b10 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> const>::size() const@plt>
    0x26efcd2: cmp    rax,r14
    0x26efcd5: jbe    26efce4
    0x26efcd7: mov    rdi,QWORD PTR [rbx]
    0x26efcda: mov    esi,DWORD PTR [rbx+0xc]
    0x26efcdd: call   1e428b0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> const>::at(int)@plt>
    0x26efce2: jmp    26efce6
    0x26efce4: xor    eax,eax
    0x26efce6: add    rsp,0x8
    0x26efcea: pop    rbx
    0x26efceb: pop    r14
    0x26efced: ret
    */
    xp2::unimplemented(0x26efcb0);
}

// XP2 pending 0x26b2270
const GameCore::PlotCoord * SharedData<xp2::Type<"const GameCore::PlotCoord">>::Get() {
    /* XP2 assembly
    0x26b2270: push   r14
    0x26b2272: push   rbx
    0x26b2273: push   rax
    0x26b2274: mov    rbx,rdi
    0x26b2277: mov    rdi,QWORD PTR [rbx]
    0x26b227a: test   rdi,rdi
    0x26b227d: je     26b22a4
    0x26b227f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26b2283: mov    eax,0xffffffff
    0x26b2288: cmp    r14,rax
    0x26b228b: je     26b22a4
    0x26b228d: call   1e86a00 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord const>::size() const@plt>
    0x26b2292: cmp    rax,r14
    0x26b2295: jbe    26b22a4
    0x26b2297: mov    rdi,QWORD PTR [rbx]
    0x26b229a: mov    esi,DWORD PTR [rbx+0xc]
    0x26b229d: call   1ed85c0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord const>::at(int)@plt>
    0x26b22a2: jmp    26b22a6
    0x26b22a4: xor    eax,eax
    0x26b22a6: add    rsp,0x8
    0x26b22aa: pop    rbx
    0x26b22ab: pop    r14
    0x26b22ad: ret
    */
    xp2::unimplemented(0x26b2270);
}

// XP2 pending 0x26b22b0
const GameCore::PlotCoord * SharedData<xp2::Type<"const GameCore::PlotCoord">>::Get() const {
    /* XP2 assembly
    0x26b22b0: push   r14
    0x26b22b2: push   rbx
    0x26b22b3: push   rax
    0x26b22b4: mov    rbx,rdi
    0x26b22b7: mov    rdi,QWORD PTR [rbx]
    0x26b22ba: test   rdi,rdi
    0x26b22bd: je     26b22e4
    0x26b22bf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26b22c3: mov    eax,0xffffffff
    0x26b22c8: cmp    r14,rax
    0x26b22cb: je     26b22e4
    0x26b22cd: call   1e86a00 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord const>::size() const@plt>
    0x26b22d2: cmp    rax,r14
    0x26b22d5: jbe    26b22e4
    0x26b22d7: mov    rdi,QWORD PTR [rbx]
    0x26b22da: mov    esi,DWORD PTR [rbx+0xc]
    0x26b22dd: call   1ed85c0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord const>::at(int)@plt>
    0x26b22e2: jmp    26b22e6
    0x26b22e4: xor    eax,eax
    0x26b22e6: add    rsp,0x8
    0x26b22ea: pop    rbx
    0x26b22eb: pop    r14
    0x26b22ed: ret
    */
    xp2::unimplemented(0x26b22b0);
}

// XP2 pending 0x26ee2b0
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>"> SharedData<xp2::Type<"const GameCore::PlotCoord">>::Zero() {
    /* XP2 assembly
    0x26ee2b0: xor    eax,eax
    0x26ee2b2: mov    rdx,0xffffffffffffffff
    0x26ee2b9: ret
    */
    xp2::unimplemented(0x26ee2b0);
}

// XP2 pending 0x26ee4f0
void SharedData<xp2::Type<"const GameCore::PlotCoord">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee4f0: push   rbx
    0x26ee4f1: mov    rbx,rdi
    0x26ee4f4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee4f7: cmp    eax,0xffffffff
    0x26ee4fa: je     26ee508
    0x26ee4fc: mov    rdi,rsi
    0x26ee4ff: mov    esi,eax
    0x26ee501: call   1f822d0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord const>* GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee506: jmp    26ee50a
    0x26ee508: xor    eax,eax
    0x26ee50a: mov    QWORD PTR [rbx],rax
    0x26ee50d: pop    rbx
    0x26ee50e: ret
    */
    xp2::unimplemented(0x26ee4f0);
}

// XP2 pending 0x26eec00
void SharedData<xp2::Type<"const GameCore::PlotCoord">>::Release() {
    /* XP2 assembly
    0x26eec00: mov    rax,rdi
    0x26eec03: mov    rdi,QWORD PTR [rax]
    0x26eec06: test   rdi,rdi
    0x26eec09: je     26eec13
    0x26eec0b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec0e: jmp    1e2f700 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord const>::free(unsigned int)@plt>
    0x26eec13: ret
    */
    xp2::unimplemented(0x26eec00);
}

// XP2 pending 0x26ef190
void SharedData<xp2::Type<"const GameCore::PlotCoord">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef190: push   r14
    0x26ef192: push   rbx
    0x26ef193: push   rax
    0x26ef194: mov    r14,rsi
    0x26ef197: mov    rbx,rdi
    0x26ef19a: lea    rsi,[rbx+0x8]
    0x26ef19e: mov    rdi,r14
    0x26ef1a1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef1a6: lea    rsi,[rbx+0xc]
    0x26ef1aa: mov    rdi,r14
    0x26ef1ad: add    rsp,0x8
    0x26ef1b1: pop    rbx
    0x26ef1b2: pop    r14
    0x26ef1b4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef190);
}

// XP2 pending 0x26ef890
void SharedData<xp2::Type<"const GameCore::PlotCoord">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef890: push   r14
    0x26ef892: push   rbx
    0x26ef893: push   rax
    0x26ef894: mov    r14,rsi
    0x26ef897: mov    rbx,rdi
    0x26ef89a: lea    rsi,[rbx+0x8]
    0x26ef89e: mov    rdi,r14
    0x26ef8a1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef8a6: mov    rdi,rbx
    0x26ef8a9: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26ef8ae: test   rax,rax
    0x26ef8b1: je     26ef8b8
    0x26ef8b3: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef8b6: jmp    26ef8bd
    0x26ef8b8: mov    eax,0xffffffff
    0x26ef8bd: mov    DWORD PTR [rsp+0x4],eax
    0x26ef8c1: lea    rsi,[rsp+0x4]
    0x26ef8c6: mov    rdi,r14
    0x26ef8c9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef8ce: add    rsp,0x8
    0x26ef8d2: pop    rbx
    0x26ef8d3: pop    r14
    0x26ef8d5: ret
    */
    xp2::unimplemented(0x26ef890);
}

// XP2 pending 0x26d4450
const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> * SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Get() {
    /* XP2 assembly
    0x26d4450: push   r14
    0x26d4452: push   rbx
    0x26d4453: push   rax
    0x26d4454: mov    rbx,rdi
    0x26d4457: mov    rdi,QWORD PTR [rbx]
    0x26d445a: test   rdi,rdi
    0x26d445d: je     26d4484
    0x26d445f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d4463: mov    eax,0xffffffff
    0x26d4468: cmp    r14,rax
    0x26d446b: je     26d4484
    0x26d446d: call   1ec6180 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::size() const@plt>
    0x26d4472: cmp    rax,r14
    0x26d4475: jbe    26d4484
    0x26d4477: mov    rdi,QWORD PTR [rbx]
    0x26d447a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d447d: call   1e6ced0 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::at(int)@plt>
    0x26d4482: jmp    26d4486
    0x26d4484: xor    eax,eax
    0x26d4486: add    rsp,0x8
    0x26d448a: pop    rbx
    0x26d448b: pop    r14
    0x26d448d: ret
    */
    xp2::unimplemented(0x26d4450);
}

// XP2 pending 0x26d7680
const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> * SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Get() const {
    /* XP2 assembly
    0x26d7680: push   r14
    0x26d7682: push   rbx
    0x26d7683: push   rax
    0x26d7684: mov    rbx,rdi
    0x26d7687: mov    rdi,QWORD PTR [rbx]
    0x26d768a: test   rdi,rdi
    0x26d768d: je     26d76b4
    0x26d768f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d7693: mov    eax,0xffffffff
    0x26d7698: cmp    r14,rax
    0x26d769b: je     26d76b4
    0x26d769d: call   1ec6180 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::size() const@plt>
    0x26d76a2: cmp    rax,r14
    0x26d76a5: jbe    26d76b4
    0x26d76a7: mov    rdi,QWORD PTR [rbx]
    0x26d76aa: mov    esi,DWORD PTR [rbx+0xc]
    0x26d76ad: call   1e6ced0 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::at(int)@plt>
    0x26d76b2: jmp    26d76b6
    0x26d76b4: xor    eax,eax
    0x26d76b6: add    rsp,0x8
    0x26d76ba: pop    rbx
    0x26d76bb: pop    r14
    0x26d76bd: ret
    */
    xp2::unimplemented(0x26d7680);
}

// XP2 pending 0x26ee120
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >"> SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Zero() {
    /* XP2 assembly
    0x26ee120: xor    eax,eax
    0x26ee122: mov    rdx,0xffffffffffffffff
    0x26ee129: ret
    */
    xp2::unimplemented(0x26ee120);
}

// XP2 pending 0x26ee5f0
void SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee5f0: push   rbx
    0x26ee5f1: mov    rbx,rdi
    0x26ee5f4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee5f7: cmp    eax,0xffffffff
    0x26ee5fa: je     26ee608
    0x26ee5fc: mov    rdi,rsi
    0x26ee5ff: mov    esi,eax
    0x26ee601: call   1f580f0 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>* GameCore::AI::BehaviorTree::Blackboard::GetList<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee606: jmp    26ee60a
    0x26ee608: xor    eax,eax
    0x26ee60a: mov    QWORD PTR [rbx],rax
    0x26ee60d: pop    rbx
    0x26ee60e: ret
    */
    xp2::unimplemented(0x26ee5f0);
}

// XP2 pending 0x26eed00
void SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Release() {
    /* XP2 assembly
    0x26eed00: mov    rax,rdi
    0x26eed03: mov    rdi,QWORD PTR [rax]
    0x26eed06: test   rdi,rdi
    0x26eed09: je     26eed13
    0x26eed0b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed0e: jmp    1ecac20 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::free(unsigned int)@plt>
    0x26eed13: ret
    */
    xp2::unimplemented(0x26eed00);
}

// XP2 pending 0x26ef340
void SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef340: push   r14
    0x26ef342: push   rbx
    0x26ef343: push   rax
    0x26ef344: mov    r14,rsi
    0x26ef347: mov    rbx,rdi
    0x26ef34a: lea    rsi,[rbx+0x8]
    0x26ef34e: mov    rdi,r14
    0x26ef351: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef356: lea    rsi,[rbx+0xc]
    0x26ef35a: mov    rdi,r14
    0x26ef35d: add    rsp,0x8
    0x26ef361: pop    rbx
    0x26ef362: pop    r14
    0x26ef364: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef340);
}

// XP2 pending 0x26efc10
void SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efc10: push   r14
    0x26efc12: push   rbx
    0x26efc13: push   rax
    0x26efc14: mov    r14,rsi
    0x26efc17: mov    rbx,rdi
    0x26efc1a: lea    rsi,[rbx+0x8]
    0x26efc1e: mov    rdi,r14
    0x26efc21: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efc26: mov    rdi,rbx
    0x26efc29: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26efc2e: test   rax,rax
    0x26efc31: je     26efc38
    0x26efc33: mov    eax,DWORD PTR [rbx+0xc]
    0x26efc36: jmp    26efc3d
    0x26efc38: mov    eax,0xffffffff
    0x26efc3d: mov    DWORD PTR [rsp+0x4],eax
    0x26efc41: lea    rsi,[rsp+0x4]
    0x26efc46: mov    rdi,r14
    0x26efc49: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efc4e: add    rsp,0x8
    0x26efc52: pop    rbx
    0x26efc53: pop    r14
    0x26efc55: ret
    */
    xp2::unimplemented(0x26efc10);
}

// XP2 pending 0x26d12b0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d12b0: push   r14
    0x26d12b2: push   rbx
    0x26d12b3: push   rax
    0x26d12b4: mov    rbx,rdi
    0x26d12b7: mov    rdi,QWORD PTR [rbx]
    0x26d12ba: test   rdi,rdi
    0x26d12bd: je     26d12e4
    0x26d12bf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d12c3: mov    eax,0xffffffff
    0x26d12c8: cmp    r14,rax
    0x26d12cb: je     26d12e4
    0x26d12cd: call   1e6c720 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26d12d2: cmp    rax,r14
    0x26d12d5: jbe    26d12e4
    0x26d12d7: mov    rdi,QWORD PTR [rbx]
    0x26d12da: mov    esi,DWORD PTR [rbx+0xc]
    0x26d12dd: call   1eaace0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26d12e2: jmp    26d12e6
    0x26d12e4: xor    eax,eax
    0x26d12e6: add    rsp,0x8
    0x26d12ea: pop    rbx
    0x26d12eb: pop    r14
    0x26d12ed: ret
    */
    xp2::unimplemented(0x26d12b0);
}

// XP2 pending 0x26d4fe0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26d4fe0: push   r14
    0x26d4fe2: push   rbx
    0x26d4fe3: push   rax
    0x26d4fe4: mov    rbx,rdi
    0x26d4fe7: mov    rdi,QWORD PTR [rbx]
    0x26d4fea: test   rdi,rdi
    0x26d4fed: je     26d5014
    0x26d4fef: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d4ff3: mov    eax,0xffffffff
    0x26d4ff8: cmp    r14,rax
    0x26d4ffb: je     26d5014
    0x26d4ffd: call   1e6c720 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26d5002: cmp    rax,r14
    0x26d5005: jbe    26d5014
    0x26d5007: mov    rdi,QWORD PTR [rbx]
    0x26d500a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d500d: call   1eaace0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26d5012: jmp    26d5016
    0x26d5014: xor    eax,eax
    0x26d5016: add    rsp,0x8
    0x26d501a: pop    rbx
    0x26d501b: pop    r14
    0x26d501d: ret
    */
    xp2::unimplemented(0x26d4fe0);
}

// XP2 pending 0x26ee4b0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee4b0: push   rbx
    0x26ee4b1: mov    rbx,rdi
    0x26ee4b4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee4b7: cmp    eax,0xffffffff
    0x26ee4ba: je     26ee4c8
    0x26ee4bc: mov    rdi,rsi
    0x26ee4bf: mov    esi,eax
    0x26ee4c1: call   1ee5640 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee4c6: jmp    26ee4ca
    0x26ee4c8: xor    eax,eax
    0x26ee4ca: mov    QWORD PTR [rbx],rax
    0x26ee4cd: pop    rbx
    0x26ee4ce: ret
    */
    xp2::unimplemented(0x26ee4b0);
}

// XP2 pending 0x26eebc0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eebc0: mov    rax,rdi
    0x26eebc3: mov    rdi,QWORD PTR [rax]
    0x26eebc6: test   rdi,rdi
    0x26eebc9: je     26eebd3
    0x26eebcb: mov    esi,DWORD PTR [rax+0xc]
    0x26eebce: jmp    1f58fe0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eebd3: ret
    */
    xp2::unimplemented(0x26eebc0);
}

// XP2 pending 0x26ef130
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef130: push   r14
    0x26ef132: push   rbx
    0x26ef133: push   rax
    0x26ef134: mov    r14,rsi
    0x26ef137: mov    rbx,rdi
    0x26ef13a: lea    rsi,[rbx+0x8]
    0x26ef13e: mov    rdi,r14
    0x26ef141: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef146: lea    rsi,[rbx+0xc]
    0x26ef14a: mov    rdi,r14
    0x26ef14d: add    rsp,0x8
    0x26ef151: pop    rbx
    0x26ef152: pop    r14
    0x26ef154: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef130);
}

// XP2 pending 0x26ef7f0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef7f0: push   r14
    0x26ef7f2: push   rbx
    0x26ef7f3: push   rax
    0x26ef7f4: mov    r14,rsi
    0x26ef7f7: mov    rbx,rdi
    0x26ef7fa: lea    rsi,[rbx+0x8]
    0x26ef7fe: mov    rdi,r14
    0x26ef801: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef806: mov    rdi,rbx
    0x26ef809: call   1e12c40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26ef80e: test   rax,rax
    0x26ef811: je     26ef818
    0x26ef813: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef816: jmp    26ef81d
    0x26ef818: mov    eax,0xffffffff
    0x26ef81d: mov    DWORD PTR [rsp+0x4],eax
    0x26ef821: lea    rsi,[rsp+0x4]
    0x26ef826: mov    rdi,r14
    0x26ef829: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef82e: add    rsp,0x8
    0x26ef832: pop    rbx
    0x26ef833: pop    r14
    0x26ef835: ret
    */
    xp2::unimplemented(0x26ef7f0);
}

// XP2 pending 0x26d1370
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d1370: push   r14
    0x26d1372: push   rbx
    0x26d1373: push   rax
    0x26d1374: mov    rbx,rdi
    0x26d1377: mov    rdi,QWORD PTR [rbx]
    0x26d137a: test   rdi,rdi
    0x26d137d: je     26d13a4
    0x26d137f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d1383: mov    eax,0xffffffff
    0x26d1388: cmp    r14,rax
    0x26d138b: je     26d13a4
    0x26d138d: call   1f40d80 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26d1392: cmp    rax,r14
    0x26d1395: jbe    26d13a4
    0x26d1397: mov    rdi,QWORD PTR [rbx]
    0x26d139a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d139d: call   1ea0c20 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26d13a2: jmp    26d13a6
    0x26d13a4: xor    eax,eax
    0x26d13a6: add    rsp,0x8
    0x26d13aa: pop    rbx
    0x26d13ab: pop    r14
    0x26d13ad: ret
    */
    xp2::unimplemented(0x26d1370);
}

// XP2 pending 0x26ee530
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee530: push   rbx
    0x26ee531: mov    rbx,rdi
    0x26ee534: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee537: cmp    eax,0xffffffff
    0x26ee53a: je     26ee548
    0x26ee53c: mov    rdi,rsi
    0x26ee53f: mov    esi,eax
    0x26ee541: call   1e82cb0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee546: jmp    26ee54a
    0x26ee548: xor    eax,eax
    0x26ee54a: mov    QWORD PTR [rbx],rax
    0x26ee54d: pop    rbx
    0x26ee54e: ret
    */
    xp2::unimplemented(0x26ee530);
}

// XP2 pending 0x26eec40
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eec40: mov    rax,rdi
    0x26eec43: mov    rdi,QWORD PTR [rax]
    0x26eec46: test   rdi,rdi
    0x26eec49: je     26eec53
    0x26eec4b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec4e: jmp    1ec37f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eec53: ret
    */
    xp2::unimplemented(0x26eec40);
}

// XP2 pending 0x26ef220
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef220: push   r14
    0x26ef222: push   rbx
    0x26ef223: push   rax
    0x26ef224: mov    r14,rsi
    0x26ef227: mov    rbx,rdi
    0x26ef22a: lea    rsi,[rbx+0x8]
    0x26ef22e: mov    rdi,r14
    0x26ef231: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef236: lea    rsi,[rbx+0xc]
    0x26ef23a: mov    rdi,r14
    0x26ef23d: add    rsp,0x8
    0x26ef241: pop    rbx
    0x26ef242: pop    r14
    0x26ef244: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef220);
}

// XP2 pending 0x26ef970
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef970: push   r14
    0x26ef972: push   rbx
    0x26ef973: push   rax
    0x26ef974: mov    r14,rsi
    0x26ef977: mov    rbx,rdi
    0x26ef97a: lea    rsi,[rbx+0x8]
    0x26ef97e: mov    rdi,r14
    0x26ef981: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef986: mov    rdi,rbx
    0x26ef989: call   1ef9540 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26ef98e: test   rax,rax
    0x26ef991: je     26ef998
    0x26ef993: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef996: jmp    26ef99d
    0x26ef998: mov    eax,0xffffffff
    0x26ef99d: mov    DWORD PTR [rsp+0x4],eax
    0x26ef9a1: lea    rsi,[rsp+0x4]
    0x26ef9a6: mov    rdi,r14
    0x26ef9a9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef9ae: add    rsp,0x8
    0x26ef9b2: pop    rbx
    0x26ef9b3: pop    r14
    0x26ef9b5: ret
    */
    xp2::unimplemented(0x26ef970);
}

// XP2 pending 0x26ef9c0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26ef9c0: push   r14
    0x26ef9c2: push   rbx
    0x26ef9c3: push   rax
    0x26ef9c4: mov    rbx,rdi
    0x26ef9c7: mov    rdi,QWORD PTR [rbx]
    0x26ef9ca: test   rdi,rdi
    0x26ef9cd: je     26ef9f4
    0x26ef9cf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26ef9d3: mov    eax,0xffffffff
    0x26ef9d8: cmp    r14,rax
    0x26ef9db: je     26ef9f4
    0x26ef9dd: call   1f40d80 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26ef9e2: cmp    rax,r14
    0x26ef9e5: jbe    26ef9f4
    0x26ef9e7: mov    rdi,QWORD PTR [rbx]
    0x26ef9ea: mov    esi,DWORD PTR [rbx+0xc]
    0x26ef9ed: call   1ea0c20 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26ef9f2: jmp    26ef9f6
    0x26ef9f4: xor    eax,eax
    0x26ef9f6: add    rsp,0x8
    0x26ef9fa: pop    rbx
    0x26ef9fb: pop    r14
    0x26ef9fd: ret
    */
    xp2::unimplemented(0x26ef9c0);
}

// XP2 pending 0x26dda40
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26dda40: push   r14
    0x26dda42: push   rbx
    0x26dda43: push   rax
    0x26dda44: mov    rbx,rdi
    0x26dda47: mov    rdi,QWORD PTR [rbx]
    0x26dda4a: test   rdi,rdi
    0x26dda4d: je     26dda74
    0x26dda4f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dda53: mov    eax,0xffffffff
    0x26dda58: cmp    r14,rax
    0x26dda5b: je     26dda74
    0x26dda5d: call   1e1d510 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26dda62: cmp    rax,r14
    0x26dda65: jbe    26dda74
    0x26dda67: mov    rdi,QWORD PTR [rbx]
    0x26dda6a: mov    esi,DWORD PTR [rbx+0xc]
    0x26dda6d: call   1f80530 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26dda72: jmp    26dda76
    0x26dda74: xor    eax,eax
    0x26dda76: add    rsp,0x8
    0x26dda7a: pop    rbx
    0x26dda7b: pop    r14
    0x26dda7d: ret
    */
    xp2::unimplemented(0x26dda40);
}

// XP2 pending 0x26ee590
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee590: push   rbx
    0x26ee591: mov    rbx,rdi
    0x26ee594: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee597: cmp    eax,0xffffffff
    0x26ee59a: je     26ee5a8
    0x26ee59c: mov    rdi,rsi
    0x26ee59f: mov    esi,eax
    0x26ee5a1: call   1e90310 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee5a6: jmp    26ee5aa
    0x26ee5a8: xor    eax,eax
    0x26ee5aa: mov    QWORD PTR [rbx],rax
    0x26ee5ad: pop    rbx
    0x26ee5ae: ret
    */
    xp2::unimplemented(0x26ee590);
}

// XP2 pending 0x26eeca0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eeca0: mov    rax,rdi
    0x26eeca3: mov    rdi,QWORD PTR [rax]
    0x26eeca6: test   rdi,rdi
    0x26eeca9: je     26eecb3
    0x26eecab: mov    esi,DWORD PTR [rax+0xc]
    0x26eecae: jmp    1f7de80 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eecb3: ret
    */
    xp2::unimplemented(0x26eeca0);
}

// XP2 pending 0x26ef2b0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef2b0: push   r14
    0x26ef2b2: push   rbx
    0x26ef2b3: push   rax
    0x26ef2b4: mov    r14,rsi
    0x26ef2b7: mov    rbx,rdi
    0x26ef2ba: lea    rsi,[rbx+0x8]
    0x26ef2be: mov    rdi,r14
    0x26ef2c1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef2c6: lea    rsi,[rbx+0xc]
    0x26ef2ca: mov    rdi,r14
    0x26ef2cd: add    rsp,0x8
    0x26ef2d1: pop    rbx
    0x26ef2d2: pop    r14
    0x26ef2d4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef2b0);
}

// XP2 pending 0x26efaa0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efaa0: push   r14
    0x26efaa2: push   rbx
    0x26efaa3: push   rax
    0x26efaa4: mov    r14,rsi
    0x26efaa7: mov    rbx,rdi
    0x26efaaa: lea    rsi,[rbx+0x8]
    0x26efaae: mov    rdi,r14
    0x26efab1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efab6: mov    rdi,rbx
    0x26efab9: call   1ece710 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26efabe: test   rax,rax
    0x26efac1: je     26efac8
    0x26efac3: mov    eax,DWORD PTR [rbx+0xc]
    0x26efac6: jmp    26efacd
    0x26efac8: mov    eax,0xffffffff
    0x26efacd: mov    DWORD PTR [rsp+0x4],eax
    0x26efad1: lea    rsi,[rsp+0x4]
    0x26efad6: mov    rdi,r14
    0x26efad9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efade: add    rsp,0x8
    0x26efae2: pop    rbx
    0x26efae3: pop    r14
    0x26efae5: ret
    */
    xp2::unimplemented(0x26efaa0);
}

// XP2 pending 0x26efaf0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26efaf0: push   r14
    0x26efaf2: push   rbx
    0x26efaf3: push   rax
    0x26efaf4: mov    rbx,rdi
    0x26efaf7: mov    rdi,QWORD PTR [rbx]
    0x26efafa: test   rdi,rdi
    0x26efafd: je     26efb24
    0x26efaff: mov    r14d,DWORD PTR [rbx+0xc]
    0x26efb03: mov    eax,0xffffffff
    0x26efb08: cmp    r14,rax
    0x26efb0b: je     26efb24
    0x26efb0d: call   1e1d510 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26efb12: cmp    rax,r14
    0x26efb15: jbe    26efb24
    0x26efb17: mov    rdi,QWORD PTR [rbx]
    0x26efb1a: mov    esi,DWORD PTR [rbx+0xc]
    0x26efb1d: call   1f80530 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26efb22: jmp    26efb26
    0x26efb24: xor    eax,eax
    0x26efb26: add    rsp,0x8
    0x26efb2a: pop    rbx
    0x26efb2b: pop    r14
    0x26efb2d: ret
    */
    xp2::unimplemented(0x26efaf0);
}

// XP2 pending 0x26d12f0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d12f0: push   r14
    0x26d12f2: push   rbx
    0x26d12f3: push   rax
    0x26d12f4: mov    rbx,rdi
    0x26d12f7: mov    rdi,QWORD PTR [rbx]
    0x26d12fa: test   rdi,rdi
    0x26d12fd: je     26d1324
    0x26d12ff: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d1303: mov    eax,0xffffffff
    0x26d1308: cmp    r14,rax
    0x26d130b: je     26d1324
    0x26d130d: call   1ee2e10 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26d1312: cmp    rax,r14
    0x26d1315: jbe    26d1324
    0x26d1317: mov    rdi,QWORD PTR [rbx]
    0x26d131a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d131d: call   1e3cf60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26d1322: jmp    26d1326
    0x26d1324: xor    eax,eax
    0x26d1326: add    rsp,0x8
    0x26d132a: pop    rbx
    0x26d132b: pop    r14
    0x26d132d: ret
    */
    xp2::unimplemented(0x26d12f0);
}

// XP2 pending 0x26deb80
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26deb80: push   r14
    0x26deb82: push   rbx
    0x26deb83: push   rax
    0x26deb84: mov    rbx,rdi
    0x26deb87: mov    rdi,QWORD PTR [rbx]
    0x26deb8a: test   rdi,rdi
    0x26deb8d: je     26debb4
    0x26deb8f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26deb93: mov    eax,0xffffffff
    0x26deb98: cmp    r14,rax
    0x26deb9b: je     26debb4
    0x26deb9d: call   1ee2e10 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26deba2: cmp    rax,r14
    0x26deba5: jbe    26debb4
    0x26deba7: mov    rdi,QWORD PTR [rbx]
    0x26debaa: mov    esi,DWORD PTR [rbx+0xc]
    0x26debad: call   1e3cf60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26debb2: jmp    26debb6
    0x26debb4: xor    eax,eax
    0x26debb6: add    rsp,0x8
    0x26debba: pop    rbx
    0x26debbb: pop    r14
    0x26debbd: ret
    */
    xp2::unimplemented(0x26deb80);
}

// XP2 pending 0x26ee4d0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee4d0: push   rbx
    0x26ee4d1: mov    rbx,rdi
    0x26ee4d4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee4d7: cmp    eax,0xffffffff
    0x26ee4da: je     26ee4e8
    0x26ee4dc: mov    rdi,rsi
    0x26ee4df: mov    esi,eax
    0x26ee4e1: call   1ea2180 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee4e6: jmp    26ee4ea
    0x26ee4e8: xor    eax,eax
    0x26ee4ea: mov    QWORD PTR [rbx],rax
    0x26ee4ed: pop    rbx
    0x26ee4ee: ret
    */
    xp2::unimplemented(0x26ee4d0);
}

// XP2 pending 0x26eebe0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eebe0: mov    rax,rdi
    0x26eebe3: mov    rdi,QWORD PTR [rax]
    0x26eebe6: test   rdi,rdi
    0x26eebe9: je     26eebf3
    0x26eebeb: mov    esi,DWORD PTR [rax+0xc]
    0x26eebee: jmp    1f4dcc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eebf3: ret
    */
    xp2::unimplemented(0x26eebe0);
}

// XP2 pending 0x26ef160
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef160: push   r14
    0x26ef162: push   rbx
    0x26ef163: push   rax
    0x26ef164: mov    r14,rsi
    0x26ef167: mov    rbx,rdi
    0x26ef16a: lea    rsi,[rbx+0x8]
    0x26ef16e: mov    rdi,r14
    0x26ef171: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef176: lea    rsi,[rbx+0xc]
    0x26ef17a: mov    rdi,r14
    0x26ef17d: add    rsp,0x8
    0x26ef181: pop    rbx
    0x26ef182: pop    r14
    0x26ef184: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef160);
}

// XP2 pending 0x26ef840
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef840: push   r14
    0x26ef842: push   rbx
    0x26ef843: push   rax
    0x26ef844: mov    r14,rsi
    0x26ef847: mov    rbx,rdi
    0x26ef84a: lea    rsi,[rbx+0x8]
    0x26ef84e: mov    rdi,r14
    0x26ef851: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef856: mov    rdi,rbx
    0x26ef859: call   1e43bd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26ef85e: test   rax,rax
    0x26ef861: je     26ef868
    0x26ef863: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef866: jmp    26ef86d
    0x26ef868: mov    eax,0xffffffff
    0x26ef86d: mov    DWORD PTR [rsp+0x4],eax
    0x26ef871: lea    rsi,[rsp+0x4]
    0x26ef876: mov    rdi,r14
    0x26ef879: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef87e: add    rsp,0x8
    0x26ef882: pop    rbx
    0x26ef883: pop    r14
    0x26ef885: ret
    */
    xp2::unimplemented(0x26ef840);
}

// XP2 pending 0x26d1330
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d1330: push   r14
    0x26d1332: push   rbx
    0x26d1333: push   rax
    0x26d1334: mov    rbx,rdi
    0x26d1337: mov    rdi,QWORD PTR [rbx]
    0x26d133a: test   rdi,rdi
    0x26d133d: je     26d1364
    0x26d133f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d1343: mov    eax,0xffffffff
    0x26d1348: cmp    r14,rax
    0x26d134b: je     26d1364
    0x26d134d: call   1fa8b20 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26d1352: cmp    rax,r14
    0x26d1355: jbe    26d1364
    0x26d1357: mov    rdi,QWORD PTR [rbx]
    0x26d135a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d135d: call   1e72dc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26d1362: jmp    26d1366
    0x26d1364: xor    eax,eax
    0x26d1366: add    rsp,0x8
    0x26d136a: pop    rbx
    0x26d136b: pop    r14
    0x26d136d: ret
    */
    xp2::unimplemented(0x26d1330);
}

// XP2 pending 0x26ee510
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee510: push   rbx
    0x26ee511: mov    rbx,rdi
    0x26ee514: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee517: cmp    eax,0xffffffff
    0x26ee51a: je     26ee528
    0x26ee51c: mov    rdi,rsi
    0x26ee51f: mov    esi,eax
    0x26ee521: call   1ed69a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee526: jmp    26ee52a
    0x26ee528: xor    eax,eax
    0x26ee52a: mov    QWORD PTR [rbx],rax
    0x26ee52d: pop    rbx
    0x26ee52e: ret
    */
    xp2::unimplemented(0x26ee510);
}

// XP2 pending 0x26eec20
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eec20: mov    rax,rdi
    0x26eec23: mov    rdi,QWORD PTR [rax]
    0x26eec26: test   rdi,rdi
    0x26eec29: je     26eec33
    0x26eec2b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec2e: jmp    1fa9110 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eec33: ret
    */
    xp2::unimplemented(0x26eec20);
}

// XP2 pending 0x26ef1c0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef1c0: push   r14
    0x26ef1c2: push   rbx
    0x26ef1c3: push   rax
    0x26ef1c4: mov    r14,rsi
    0x26ef1c7: mov    rbx,rdi
    0x26ef1ca: lea    rsi,[rbx+0x8]
    0x26ef1ce: mov    rdi,r14
    0x26ef1d1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef1d6: lea    rsi,[rbx+0xc]
    0x26ef1da: mov    rdi,r14
    0x26ef1dd: add    rsp,0x8
    0x26ef1e1: pop    rbx
    0x26ef1e2: pop    r14
    0x26ef1e4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef1c0);
}

// XP2 pending 0x26ef8e0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef8e0: push   r14
    0x26ef8e2: push   rbx
    0x26ef8e3: push   rax
    0x26ef8e4: mov    r14,rsi
    0x26ef8e7: mov    rbx,rdi
    0x26ef8ea: lea    rsi,[rbx+0x8]
    0x26ef8ee: mov    rdi,r14
    0x26ef8f1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef8f6: mov    rdi,rbx
    0x26ef8f9: call   1ece190 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26ef8fe: test   rax,rax
    0x26ef901: je     26ef908
    0x26ef903: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef906: jmp    26ef90d
    0x26ef908: mov    eax,0xffffffff
    0x26ef90d: mov    DWORD PTR [rsp+0x4],eax
    0x26ef911: lea    rsi,[rsp+0x4]
    0x26ef916: mov    rdi,r14
    0x26ef919: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef91e: add    rsp,0x8
    0x26ef922: pop    rbx
    0x26ef923: pop    r14
    0x26ef925: ret
    */
    xp2::unimplemented(0x26ef8e0);
}

// XP2 pending 0x26ef930
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26ef930: push   r14
    0x26ef932: push   rbx
    0x26ef933: push   rax
    0x26ef934: mov    rbx,rdi
    0x26ef937: mov    rdi,QWORD PTR [rbx]
    0x26ef93a: test   rdi,rdi
    0x26ef93d: je     26ef964
    0x26ef93f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26ef943: mov    eax,0xffffffff
    0x26ef948: cmp    r14,rax
    0x26ef94b: je     26ef964
    0x26ef94d: call   1fa8b20 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26ef952: cmp    rax,r14
    0x26ef955: jbe    26ef964
    0x26ef957: mov    rdi,QWORD PTR [rbx]
    0x26ef95a: mov    esi,DWORD PTR [rbx+0xc]
    0x26ef95d: call   1e72dc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26ef962: jmp    26ef966
    0x26ef964: xor    eax,eax
    0x26ef966: add    rsp,0x8
    0x26ef96a: pop    rbx
    0x26ef96b: pop    r14
    0x26ef96d: ret
    */
    xp2::unimplemented(0x26ef930);
}

// XP2 pending 0x26d1270
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d1270: push   r14
    0x26d1272: push   rbx
    0x26d1273: push   rax
    0x26d1274: mov    rbx,rdi
    0x26d1277: mov    rdi,QWORD PTR [rbx]
    0x26d127a: test   rdi,rdi
    0x26d127d: je     26d12a4
    0x26d127f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d1283: mov    eax,0xffffffff
    0x26d1288: cmp    r14,rax
    0x26d128b: je     26d12a4
    0x26d128d: call   1e93c50 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26d1292: cmp    rax,r14
    0x26d1295: jbe    26d12a4
    0x26d1297: mov    rdi,QWORD PTR [rbx]
    0x26d129a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d129d: call   1f548b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26d12a2: jmp    26d12a6
    0x26d12a4: xor    eax,eax
    0x26d12a6: add    rsp,0x8
    0x26d12aa: pop    rbx
    0x26d12ab: pop    r14
    0x26d12ad: ret
    */
    xp2::unimplemented(0x26d1270);
}

// XP2 pending 0x26ee490
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee490: push   rbx
    0x26ee491: mov    rbx,rdi
    0x26ee494: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee497: cmp    eax,0xffffffff
    0x26ee49a: je     26ee4a8
    0x26ee49c: mov    rdi,rsi
    0x26ee49f: mov    esi,eax
    0x26ee4a1: call   1e62700 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee4a6: jmp    26ee4aa
    0x26ee4a8: xor    eax,eax
    0x26ee4aa: mov    QWORD PTR [rbx],rax
    0x26ee4ad: pop    rbx
    0x26ee4ae: ret
    */
    xp2::unimplemented(0x26ee490);
}

// XP2 pending 0x26eeba0
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eeba0: mov    rax,rdi
    0x26eeba3: mov    rdi,QWORD PTR [rax]
    0x26eeba6: test   rdi,rdi
    0x26eeba9: je     26eebb3
    0x26eebab: mov    esi,DWORD PTR [rax+0xc]
    0x26eebae: jmp    1e872c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eebb3: ret
    */
    xp2::unimplemented(0x26eeba0);
}

// XP2 pending 0x26ef100
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef100: push   r14
    0x26ef102: push   rbx
    0x26ef103: push   rax
    0x26ef104: mov    r14,rsi
    0x26ef107: mov    rbx,rdi
    0x26ef10a: lea    rsi,[rbx+0x8]
    0x26ef10e: mov    rdi,r14
    0x26ef111: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef116: lea    rsi,[rbx+0xc]
    0x26ef11a: mov    rdi,r14
    0x26ef11d: add    rsp,0x8
    0x26ef121: pop    rbx
    0x26ef122: pop    r14
    0x26ef124: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef100);
}

// XP2 pending 0x26ef760
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef760: push   r14
    0x26ef762: push   rbx
    0x26ef763: push   rax
    0x26ef764: mov    r14,rsi
    0x26ef767: mov    rbx,rdi
    0x26ef76a: lea    rsi,[rbx+0x8]
    0x26ef76e: mov    rdi,r14
    0x26ef771: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef776: mov    rdi,rbx
    0x26ef779: call   1f6f560 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26ef77e: test   rax,rax
    0x26ef781: je     26ef788
    0x26ef783: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef786: jmp    26ef78d
    0x26ef788: mov    eax,0xffffffff
    0x26ef78d: mov    DWORD PTR [rsp+0x4],eax
    0x26ef791: lea    rsi,[rsp+0x4]
    0x26ef796: mov    rdi,r14
    0x26ef799: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef79e: add    rsp,0x8
    0x26ef7a2: pop    rbx
    0x26ef7a3: pop    r14
    0x26ef7a5: ret
    */
    xp2::unimplemented(0x26ef760);
}

// XP2 pending 0x26ef7b0
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26ef7b0: push   r14
    0x26ef7b2: push   rbx
    0x26ef7b3: push   rax
    0x26ef7b4: mov    rbx,rdi
    0x26ef7b7: mov    rdi,QWORD PTR [rbx]
    0x26ef7ba: test   rdi,rdi
    0x26ef7bd: je     26ef7e4
    0x26ef7bf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26ef7c3: mov    eax,0xffffffff
    0x26ef7c8: cmp    r14,rax
    0x26ef7cb: je     26ef7e4
    0x26ef7cd: call   1e93c50 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26ef7d2: cmp    rax,r14
    0x26ef7d5: jbe    26ef7e4
    0x26ef7d7: mov    rdi,QWORD PTR [rbx]
    0x26ef7da: mov    esi,DWORD PTR [rbx+0xc]
    0x26ef7dd: call   1f548b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26ef7e2: jmp    26ef7e6
    0x26ef7e4: xor    eax,eax
    0x26ef7e6: add    rsp,0x8
    0x26ef7ea: pop    rbx
    0x26ef7eb: pop    r14
    0x26ef7ed: ret
    */
    xp2::unimplemented(0x26ef7b0);
}

// XP2 pending 0x26d4410
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Get() {
    /* XP2 assembly
    0x26d4410: push   r14
    0x26d4412: push   rbx
    0x26d4413: push   rax
    0x26d4414: mov    rbx,rdi
    0x26d4417: mov    rdi,QWORD PTR [rbx]
    0x26d441a: test   rdi,rdi
    0x26d441d: je     26d4444
    0x26d441f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d4423: mov    eax,0xffffffff
    0x26d4428: cmp    r14,rax
    0x26d442b: je     26d4444
    0x26d442d: call   1f838c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26d4432: cmp    rax,r14
    0x26d4435: jbe    26d4444
    0x26d4437: mov    rdi,QWORD PTR [rbx]
    0x26d443a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d443d: call   1ea8750 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26d4442: jmp    26d4446
    0x26d4444: xor    eax,eax
    0x26d4446: add    rsp,0x8
    0x26d444a: pop    rbx
    0x26d444b: pop    r14
    0x26d444d: ret
    */
    xp2::unimplemented(0x26d4410);
}

// XP2 pending 0x26ee710
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee710: push   rbx
    0x26ee711: mov    rbx,rdi
    0x26ee714: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee717: cmp    eax,0xffffffff
    0x26ee71a: je     26ee728
    0x26ee71c: mov    rdi,rsi
    0x26ee71f: mov    esi,eax
    0x26ee721: call   1ebcce0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee726: jmp    26ee72a
    0x26ee728: xor    eax,eax
    0x26ee72a: mov    QWORD PTR [rbx],rax
    0x26ee72d: pop    rbx
    0x26ee72e: ret
    */
    xp2::unimplemented(0x26ee710);
}

// XP2 pending 0x26eee20
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Release() {
    /* XP2 assembly
    0x26eee20: mov    rax,rdi
    0x26eee23: mov    rdi,QWORD PTR [rax]
    0x26eee26: test   rdi,rdi
    0x26eee29: je     26eee33
    0x26eee2b: mov    esi,DWORD PTR [rax+0xc]
    0x26eee2e: jmp    1e208a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eee33: ret
    */
    xp2::unimplemented(0x26eee20);
}

// XP2 pending 0x26ef520
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef520: push   r14
    0x26ef522: push   rbx
    0x26ef523: push   rax
    0x26ef524: mov    r14,rsi
    0x26ef527: mov    rbx,rdi
    0x26ef52a: lea    rsi,[rbx+0x8]
    0x26ef52e: mov    rdi,r14
    0x26ef531: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef536: lea    rsi,[rbx+0xc]
    0x26ef53a: mov    rdi,r14
    0x26ef53d: add    rsp,0x8
    0x26ef541: pop    rbx
    0x26ef542: pop    r14
    0x26ef544: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef520);
}

// XP2 pending 0x26f0040
void SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26f0040: push   r14
    0x26f0042: push   rbx
    0x26f0043: push   rax
    0x26f0044: mov    r14,rsi
    0x26f0047: mov    rbx,rdi
    0x26f004a: lea    rsi,[rbx+0x8]
    0x26f004e: mov    rdi,r14
    0x26f0051: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26f0056: mov    rdi,rbx
    0x26f0059: call   1f108b0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26f005e: test   rax,rax
    0x26f0061: je     26f0068
    0x26f0063: mov    eax,DWORD PTR [rbx+0xc]
    0x26f0066: jmp    26f006d
    0x26f0068: mov    eax,0xffffffff
    0x26f006d: mov    DWORD PTR [rsp+0x4],eax
    0x26f0071: lea    rsi,[rsp+0x4]
    0x26f0076: mov    rdi,r14
    0x26f0079: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26f007e: add    rsp,0x8
    0x26f0082: pop    rbx
    0x26f0083: pop    r14
    0x26f0085: ret
    */
    xp2::unimplemented(0x26f0040);
}

// XP2 pending 0x26f0090
const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">>::Get() const {
    /* XP2 assembly
    0x26f0090: push   r14
    0x26f0092: push   rbx
    0x26f0093: push   rax
    0x26f0094: mov    rbx,rdi
    0x26f0097: mov    rdi,QWORD PTR [rbx]
    0x26f009a: test   rdi,rdi
    0x26f009d: je     26f00c4
    0x26f009f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26f00a3: mov    eax,0xffffffff
    0x26f00a8: cmp    r14,rax
    0x26f00ab: je     26f00c4
    0x26f00ad: call   1f838c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::size() const@plt>
    0x26f00b2: cmp    rax,r14
    0x26f00b5: jbe    26f00c4
    0x26f00b7: mov    rdi,QWORD PTR [rbx]
    0x26f00ba: mov    esi,DWORD PTR [rbx+0xc]
    0x26f00bd: call   1ea8750 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::at(int)@plt>
    0x26f00c2: jmp    26f00c6
    0x26f00c4: xor    eax,eax
    0x26f00c6: add    rsp,0x8
    0x26f00ca: pop    rbx
    0x26f00cb: pop    r14
    0x26f00cd: ret
    */
    xp2::unimplemented(0x26f0090);
}

// XP2 pending 0x26b3420
const bool * SharedData<xp2::Type<"const bool">>::Get() {
    /* XP2 assembly
    0x26b3420: push   r14
    0x26b3422: push   rbx
    0x26b3423: push   rax
    0x26b3424: mov    rbx,rdi
    0x26b3427: mov    rdi,QWORD PTR [rbx]
    0x26b342a: test   rdi,rdi
    0x26b342d: je     26b3454
    0x26b342f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26b3433: mov    eax,0xffffffff
    0x26b3438: cmp    r14,rax
    0x26b343b: je     26b3454
    0x26b343d: call   1f22300 <GameCore::AI::BehaviorTree::BlackboardVector<bool const>::size() const@plt>
    0x26b3442: cmp    rax,r14
    0x26b3445: jbe    26b3454
    0x26b3447: mov    rdi,QWORD PTR [rbx]
    0x26b344a: mov    esi,DWORD PTR [rbx+0xc]
    0x26b344d: call   1f17250 <GameCore::AI::BehaviorTree::BlackboardVector<bool const>::at(int)@plt>
    0x26b3452: jmp    26b3456
    0x26b3454: xor    eax,eax
    0x26b3456: add    rsp,0x8
    0x26b345a: pop    rbx
    0x26b345b: pop    r14
    0x26b345d: ret
    */
    xp2::unimplemented(0x26b3420);
}

// XP2 pending 0x26b35a0
const bool * SharedData<xp2::Type<"const bool">>::Get() const {
    /* XP2 assembly
    0x26b35a0: push   r14
    0x26b35a2: push   rbx
    0x26b35a3: push   rax
    0x26b35a4: mov    rbx,rdi
    0x26b35a7: mov    rdi,QWORD PTR [rbx]
    0x26b35aa: test   rdi,rdi
    0x26b35ad: je     26b35d4
    0x26b35af: mov    r14d,DWORD PTR [rbx+0xc]
    0x26b35b3: mov    eax,0xffffffff
    0x26b35b8: cmp    r14,rax
    0x26b35bb: je     26b35d4
    0x26b35bd: call   1f22300 <GameCore::AI::BehaviorTree::BlackboardVector<bool const>::size() const@plt>
    0x26b35c2: cmp    rax,r14
    0x26b35c5: jbe    26b35d4
    0x26b35c7: mov    rdi,QWORD PTR [rbx]
    0x26b35ca: mov    esi,DWORD PTR [rbx+0xc]
    0x26b35cd: call   1f17250 <GameCore::AI::BehaviorTree::BlackboardVector<bool const>::at(int)@plt>
    0x26b35d2: jmp    26b35d6
    0x26b35d4: xor    eax,eax
    0x26b35d6: add    rsp,0x8
    0x26b35da: pop    rbx
    0x26b35db: pop    r14
    0x26b35dd: ret
    */
    xp2::unimplemented(0x26b35a0);
}

// XP2 pending 0x26eded0
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const bool>"> SharedData<xp2::Type<"const bool">>::Zero() {
    /* XP2 assembly
    0x26eded0: xor    eax,eax
    0x26eded2: mov    rdx,0xffffffffffffffff
    0x26eded9: ret
    */
    xp2::unimplemented(0x26eded0);
}

// XP2 pending 0x26ee450
void SharedData<xp2::Type<"const bool">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee450: push   rbx
    0x26ee451: mov    rbx,rdi
    0x26ee454: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee457: cmp    eax,0xffffffff
    0x26ee45a: je     26ee468
    0x26ee45c: mov    rdi,rsi
    0x26ee45f: mov    esi,eax
    0x26ee461: call   1e4b620 <GameCore::AI::BehaviorTree::BlackboardVector<bool const>* GameCore::AI::BehaviorTree::Blackboard::GetList<bool const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee466: jmp    26ee46a
    0x26ee468: xor    eax,eax
    0x26ee46a: mov    QWORD PTR [rbx],rax
    0x26ee46d: pop    rbx
    0x26ee46e: ret
    */
    xp2::unimplemented(0x26ee450);
}

// XP2 pending 0x26eeb60
void SharedData<xp2::Type<"const bool">>::Release() {
    /* XP2 assembly
    0x26eeb60: mov    rax,rdi
    0x26eeb63: mov    rdi,QWORD PTR [rax]
    0x26eeb66: test   rdi,rdi
    0x26eeb69: je     26eeb73
    0x26eeb6b: mov    esi,DWORD PTR [rax+0xc]
    0x26eeb6e: jmp    1e98830 <GameCore::AI::BehaviorTree::BlackboardVector<bool const>::free(unsigned int)@plt>
    0x26eeb73: ret
    */
    xp2::unimplemented(0x26eeb60);
}

// XP2 pending 0x26ef1f0
void SharedData<xp2::Type<"const bool">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef1f0: push   r14
    0x26ef1f2: push   rbx
    0x26ef1f3: push   rax
    0x26ef1f4: mov    r14,rsi
    0x26ef1f7: mov    rbx,rdi
    0x26ef1fa: lea    rsi,[rbx+0x8]
    0x26ef1fe: mov    rdi,r14
    0x26ef201: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef206: lea    rsi,[rbx+0xc]
    0x26ef20a: mov    rdi,r14
    0x26ef20d: add    rsp,0x8
    0x26ef211: pop    rbx
    0x26ef212: pop    r14
    0x26ef214: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef1f0);
}

// XP2 pending 0x26ef680
void SharedData<xp2::Type<"const bool">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef680: push   r14
    0x26ef682: push   rbx
    0x26ef683: push   rax
    0x26ef684: mov    r14,rsi
    0x26ef687: mov    rbx,rdi
    0x26ef68a: lea    rsi,[rbx+0x8]
    0x26ef68e: mov    rdi,r14
    0x26ef691: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef696: mov    rdi,rbx
    0x26ef699: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26ef69e: test   rax,rax
    0x26ef6a1: je     26ef6a8
    0x26ef6a3: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef6a6: jmp    26ef6ad
    0x26ef6a8: mov    eax,0xffffffff
    0x26ef6ad: mov    DWORD PTR [rsp+0x4],eax
    0x26ef6b1: lea    rsi,[rsp+0x4]
    0x26ef6b6: mov    rdi,r14
    0x26ef6b9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef6be: add    rsp,0x8
    0x26ef6c2: pop    rbx
    0x26ef6c3: pop    r14
    0x26ef6c5: ret
    */
    xp2::unimplemented(0x26ef680);
}

// XP2 pending 0x26b3190
const int * SharedData<xp2::Type<"const int">>::Get() const {
    /* XP2 assembly
    0x26b3190: push   r14
    0x26b3192: push   rbx
    0x26b3193: push   rax
    0x26b3194: mov    rbx,rdi
    0x26b3197: mov    rdi,QWORD PTR [rbx]
    0x26b319a: test   rdi,rdi
    0x26b319d: je     26b31c4
    0x26b319f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26b31a3: mov    eax,0xffffffff
    0x26b31a8: cmp    r14,rax
    0x26b31ab: je     26b31c4
    0x26b31ad: call   1eda7e0 <GameCore::AI::BehaviorTree::BlackboardVector<int const>::size() const@plt>
    0x26b31b2: cmp    rax,r14
    0x26b31b5: jbe    26b31c4
    0x26b31b7: mov    rdi,QWORD PTR [rbx]
    0x26b31ba: mov    esi,DWORD PTR [rbx+0xc]
    0x26b31bd: call   1f85dc0 <GameCore::AI::BehaviorTree::BlackboardVector<int const>::at(int)@plt>
    0x26b31c2: jmp    26b31c6
    0x26b31c4: xor    eax,eax
    0x26b31c6: add    rsp,0x8
    0x26b31ca: pop    rbx
    0x26b31cb: pop    r14
    0x26b31cd: ret
    */
    xp2::unimplemented(0x26b3190);
}

// XP2 pending 0x26b33e0
const int * SharedData<xp2::Type<"const int">>::Get() {
    /* XP2 assembly
    0x26b33e0: push   r14
    0x26b33e2: push   rbx
    0x26b33e3: push   rax
    0x26b33e4: mov    rbx,rdi
    0x26b33e7: mov    rdi,QWORD PTR [rbx]
    0x26b33ea: test   rdi,rdi
    0x26b33ed: je     26b3414
    0x26b33ef: mov    r14d,DWORD PTR [rbx+0xc]
    0x26b33f3: mov    eax,0xffffffff
    0x26b33f8: cmp    r14,rax
    0x26b33fb: je     26b3414
    0x26b33fd: call   1eda7e0 <GameCore::AI::BehaviorTree::BlackboardVector<int const>::size() const@plt>
    0x26b3402: cmp    rax,r14
    0x26b3405: jbe    26b3414
    0x26b3407: mov    rdi,QWORD PTR [rbx]
    0x26b340a: mov    esi,DWORD PTR [rbx+0xc]
    0x26b340d: call   1f85dc0 <GameCore::AI::BehaviorTree::BlackboardVector<int const>::at(int)@plt>
    0x26b3412: jmp    26b3416
    0x26b3414: xor    eax,eax
    0x26b3416: add    rsp,0x8
    0x26b341a: pop    rbx
    0x26b341b: pop    r14
    0x26b341d: ret
    */
    xp2::unimplemented(0x26b33e0);
}

// XP2 pending 0x26ee150
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const int>"> SharedData<xp2::Type<"const int">>::Zero() {
    /* XP2 assembly
    0x26ee150: xor    eax,eax
    0x26ee152: mov    rdx,0xffffffffffffffff
    0x26ee159: ret
    */
    xp2::unimplemented(0x26ee150);
}

// XP2 pending 0x26ee570
void SharedData<xp2::Type<"const int">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee570: push   rbx
    0x26ee571: mov    rbx,rdi
    0x26ee574: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee577: cmp    eax,0xffffffff
    0x26ee57a: je     26ee588
    0x26ee57c: mov    rdi,rsi
    0x26ee57f: mov    esi,eax
    0x26ee581: call   1fa72b0 <GameCore::AI::BehaviorTree::BlackboardVector<int const>* GameCore::AI::BehaviorTree::Blackboard::GetList<int const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee586: jmp    26ee58a
    0x26ee588: xor    eax,eax
    0x26ee58a: mov    QWORD PTR [rbx],rax
    0x26ee58d: pop    rbx
    0x26ee58e: ret
    */
    xp2::unimplemented(0x26ee570);
}

// XP2 pending 0x26eec80
void SharedData<xp2::Type<"const int">>::Release() {
    /* XP2 assembly
    0x26eec80: mov    rax,rdi
    0x26eec83: mov    rdi,QWORD PTR [rax]
    0x26eec86: test   rdi,rdi
    0x26eec89: je     26eec93
    0x26eec8b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec8e: jmp    1e36fb0 <GameCore::AI::BehaviorTree::BlackboardVector<int const>::free(unsigned int)@plt>
    0x26eec93: ret
    */
    xp2::unimplemented(0x26eec80);
}

// XP2 pending 0x26ef280
void SharedData<xp2::Type<"const int">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef280: push   r14
    0x26ef282: push   rbx
    0x26ef283: push   rax
    0x26ef284: mov    r14,rsi
    0x26ef287: mov    rbx,rdi
    0x26ef28a: lea    rsi,[rbx+0x8]
    0x26ef28e: mov    rdi,r14
    0x26ef291: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef296: lea    rsi,[rbx+0xc]
    0x26ef29a: mov    rdi,r14
    0x26ef29d: add    rsp,0x8
    0x26ef2a1: pop    rbx
    0x26ef2a2: pop    r14
    0x26ef2a4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef280);
}

// XP2 pending 0x26efa50
void SharedData<xp2::Type<"const int">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efa50: push   r14
    0x26efa52: push   rbx
    0x26efa53: push   rax
    0x26efa54: mov    r14,rsi
    0x26efa57: mov    rbx,rdi
    0x26efa5a: lea    rsi,[rbx+0x8]
    0x26efa5e: mov    rdi,r14
    0x26efa61: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efa66: mov    rdi,rbx
    0x26efa69: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26efa6e: test   rax,rax
    0x26efa71: je     26efa78
    0x26efa73: mov    eax,DWORD PTR [rbx+0xc]
    0x26efa76: jmp    26efa7d
    0x26efa78: mov    eax,0xffffffff
    0x26efa7d: mov    DWORD PTR [rsp+0x4],eax
    0x26efa81: lea    rsi,[rsp+0x4]
    0x26efa86: mov    rdi,r14
    0x26efa89: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efa8e: add    rsp,0x8
    0x26efa92: pop    rbx
    0x26efa93: pop    r14
    0x26efa95: ret
    */
    xp2::unimplemented(0x26efa50);
}

// XP2 pending 0x26dda80
const unsigned int * SharedData<xp2::Type<"const unsigned int">>::Get() {
    /* XP2 assembly
    0x26dda80: push   r14
    0x26dda82: push   rbx
    0x26dda83: push   rax
    0x26dda84: mov    rbx,rdi
    0x26dda87: mov    rdi,QWORD PTR [rbx]
    0x26dda8a: test   rdi,rdi
    0x26dda8d: je     26ddab4
    0x26dda8f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dda93: mov    eax,0xffffffff
    0x26dda98: cmp    r14,rax
    0x26dda9b: je     26ddab4
    0x26dda9d: call   1f5af60 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int const>::size() const@plt>
    0x26ddaa2: cmp    rax,r14
    0x26ddaa5: jbe    26ddab4
    0x26ddaa7: mov    rdi,QWORD PTR [rbx]
    0x26ddaaa: mov    esi,DWORD PTR [rbx+0xc]
    0x26ddaad: call   1f7dfc0 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int const>::at(int)@plt>
    0x26ddab2: jmp    26ddab6
    0x26ddab4: xor    eax,eax
    0x26ddab6: add    rsp,0x8
    0x26ddaba: pop    rbx
    0x26ddabb: pop    r14
    0x26ddabd: ret
    */
    xp2::unimplemented(0x26dda80);
}

// XP2 pending 0x26ee5b0
void SharedData<xp2::Type<"const unsigned int">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee5b0: push   rbx
    0x26ee5b1: mov    rbx,rdi
    0x26ee5b4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee5b7: cmp    eax,0xffffffff
    0x26ee5ba: je     26ee5c8
    0x26ee5bc: mov    rdi,rsi
    0x26ee5bf: mov    esi,eax
    0x26ee5c1: call   1e21420 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int const>* GameCore::AI::BehaviorTree::Blackboard::GetList<unsigned int const>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee5c6: jmp    26ee5ca
    0x26ee5c8: xor    eax,eax
    0x26ee5ca: mov    QWORD PTR [rbx],rax
    0x26ee5cd: pop    rbx
    0x26ee5ce: ret
    */
    xp2::unimplemented(0x26ee5b0);
}

// XP2 pending 0x26eecc0
void SharedData<xp2::Type<"const unsigned int">>::Release() {
    /* XP2 assembly
    0x26eecc0: mov    rax,rdi
    0x26eecc3: mov    rdi,QWORD PTR [rax]
    0x26eecc6: test   rdi,rdi
    0x26eecc9: je     26eecd3
    0x26eeccb: mov    esi,DWORD PTR [rax+0xc]
    0x26eecce: jmp    1ed9190 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int const>::free(unsigned int)@plt>
    0x26eecd3: ret
    */
    xp2::unimplemented(0x26eecc0);
}

// XP2 pending 0x26ef2e0
void SharedData<xp2::Type<"const unsigned int">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef2e0: push   r14
    0x26ef2e2: push   rbx
    0x26ef2e3: push   rax
    0x26ef2e4: mov    r14,rsi
    0x26ef2e7: mov    rbx,rdi
    0x26ef2ea: lea    rsi,[rbx+0x8]
    0x26ef2ee: mov    rdi,r14
    0x26ef2f1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef2f6: lea    rsi,[rbx+0xc]
    0x26ef2fa: mov    rdi,r14
    0x26ef2fd: add    rsp,0x8
    0x26ef301: pop    rbx
    0x26ef302: pop    r14
    0x26ef304: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef2e0);
}

// XP2 pending 0x26efb30
void SharedData<xp2::Type<"const unsigned int">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efb30: push   r14
    0x26efb32: push   rbx
    0x26efb33: push   rax
    0x26efb34: mov    r14,rsi
    0x26efb37: mov    rbx,rdi
    0x26efb3a: lea    rsi,[rbx+0x8]
    0x26efb3e: mov    rdi,r14
    0x26efb41: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efb46: mov    rdi,rbx
    0x26efb49: call   1eb4370 <GameCore::AI::BehaviorTree::SharedData<unsigned int const>::Get() const@plt>
    0x26efb4e: test   rax,rax
    0x26efb51: je     26efb58
    0x26efb53: mov    eax,DWORD PTR [rbx+0xc]
    0x26efb56: jmp    26efb5d
    0x26efb58: mov    eax,0xffffffff
    0x26efb5d: mov    DWORD PTR [rsp+0x4],eax
    0x26efb61: lea    rsi,[rsp+0x4]
    0x26efb66: mov    rdi,r14
    0x26efb69: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efb6e: add    rsp,0x8
    0x26efb72: pop    rbx
    0x26efb73: pop    r14
    0x26efb75: ret
    */
    xp2::unimplemented(0x26efb30);
}

// XP2 pending 0x26efb80
const unsigned int * SharedData<xp2::Type<"const unsigned int">>::Get() const {
    /* XP2 assembly
    0x26efb80: push   r14
    0x26efb82: push   rbx
    0x26efb83: push   rax
    0x26efb84: mov    rbx,rdi
    0x26efb87: mov    rdi,QWORD PTR [rbx]
    0x26efb8a: test   rdi,rdi
    0x26efb8d: je     26efbb4
    0x26efb8f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26efb93: mov    eax,0xffffffff
    0x26efb98: cmp    r14,rax
    0x26efb9b: je     26efbb4
    0x26efb9d: call   1f5af60 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int const>::size() const@plt>
    0x26efba2: cmp    rax,r14
    0x26efba5: jbe    26efbb4
    0x26efba7: mov    rdi,QWORD PTR [rbx]
    0x26efbaa: mov    esi,DWORD PTR [rbx+0xc]
    0x26efbad: call   1f7dfc0 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int const>::at(int)@plt>
    0x26efbb2: jmp    26efbb6
    0x26efbb4: xor    eax,eax
    0x26efbb6: add    rsp,0x8
    0x26efbba: pop    rbx
    0x26efbbb: pop    r14
    0x26efbbd: ret
    */
    xp2::unimplemented(0x26efb80);
}

// XP2 pending 0x26d4ea0
int * SharedData<xp2::Type<"int">>::Get() {
    /* XP2 assembly
    0x26d4ea0: push   r14
    0x26d4ea2: push   rbx
    0x26d4ea3: push   rax
    0x26d4ea4: mov    rbx,rdi
    0x26d4ea7: mov    rdi,QWORD PTR [rbx]
    0x26d4eaa: test   rdi,rdi
    0x26d4ead: je     26d4ed4
    0x26d4eaf: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d4eb3: mov    eax,0xffffffff
    0x26d4eb8: cmp    r14,rax
    0x26d4ebb: je     26d4ed4
    0x26d4ebd: call   1f44f50 <GameCore::AI::BehaviorTree::BlackboardVector<int>::size() const@plt>
    0x26d4ec2: cmp    rax,r14
    0x26d4ec5: jbe    26d4ed4
    0x26d4ec7: mov    rdi,QWORD PTR [rbx]
    0x26d4eca: mov    esi,DWORD PTR [rbx+0xc]
    0x26d4ecd: call   1f05e00 <GameCore::AI::BehaviorTree::BlackboardVector<int>::at(int)@plt>
    0x26d4ed2: jmp    26d4ed6
    0x26d4ed4: xor    eax,eax
    0x26d4ed6: add    rsp,0x8
    0x26d4eda: pop    rbx
    0x26d4edb: pop    r14
    0x26d4edd: ret
    */
    xp2::unimplemented(0x26d4ea0);
}

// XP2 pending 0x26d75e0
const int * SharedData<xp2::Type<"int">>::Get() const {
    /* XP2 assembly
    0x26d75e0: push   r14
    0x26d75e2: push   rbx
    0x26d75e3: push   rax
    0x26d75e4: mov    rbx,rdi
    0x26d75e7: mov    rdi,QWORD PTR [rbx]
    0x26d75ea: test   rdi,rdi
    0x26d75ed: je     26d7614
    0x26d75ef: mov    r14d,DWORD PTR [rbx+0xc]
    0x26d75f3: mov    eax,0xffffffff
    0x26d75f8: cmp    r14,rax
    0x26d75fb: je     26d7614
    0x26d75fd: call   1f44f50 <GameCore::AI::BehaviorTree::BlackboardVector<int>::size() const@plt>
    0x26d7602: cmp    rax,r14
    0x26d7605: jbe    26d7614
    0x26d7607: mov    rdi,QWORD PTR [rbx]
    0x26d760a: mov    esi,DWORD PTR [rbx+0xc]
    0x26d760d: call   1f05e00 <GameCore::AI::BehaviorTree::BlackboardVector<int>::at(int)@plt>
    0x26d7612: jmp    26d7616
    0x26d7614: xor    eax,eax
    0x26d7616: add    rsp,0x8
    0x26d761a: pop    rbx
    0x26d761b: pop    r14
    0x26d761d: ret
    */
    xp2::unimplemented(0x26d75e0);
}

// XP2 pending 0x26e2630
void SharedData<xp2::Type<"int">>::Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<int>"> * vec, int dataType, unsigned int index) {
    /* XP2 assembly
    0x26e2630: mov    QWORD PTR [rdi],rsi
    0x26e2633: mov    DWORD PTR [rdi+0x8],edx
    0x26e2636: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2639: ret
    */
    xp2::unimplemented(0x26e2630);
}

// XP2 pending 0x26ee420
xp2::Type<"GameCore::AI::BehaviorTree::SharedData<int>"> SharedData<xp2::Type<"int">>::Zero() {
    /* XP2 assembly
    0x26ee420: xor    eax,eax
    0x26ee422: mov    rdx,0xffffffffffffffff
    0x26ee429: ret
    */
    xp2::unimplemented(0x26ee420);
}

// XP2 pending 0x26ee430
void SharedData<xp2::Type<"int">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee430: push   rbx
    0x26ee431: mov    rbx,rdi
    0x26ee434: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee437: cmp    eax,0xffffffff
    0x26ee43a: je     26ee448
    0x26ee43c: mov    rdi,rsi
    0x26ee43f: mov    esi,eax
    0x26ee441: call   1e6b8f0 <GameCore::AI::BehaviorTree::BlackboardVector<int>* GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee446: jmp    26ee44a
    0x26ee448: xor    eax,eax
    0x26ee44a: mov    QWORD PTR [rbx],rax
    0x26ee44d: pop    rbx
    0x26ee44e: ret
    */
    xp2::unimplemented(0x26ee430);
}

// XP2 pending 0x26eeb40
void SharedData<xp2::Type<"int">>::Release() {
    /* XP2 assembly
    0x26eeb40: mov    rax,rdi
    0x26eeb43: mov    rdi,QWORD PTR [rax]
    0x26eeb46: test   rdi,rdi
    0x26eeb49: je     26eeb53
    0x26eeb4b: mov    esi,DWORD PTR [rax+0xc]
    0x26eeb4e: jmp    1edb390 <GameCore::AI::BehaviorTree::BlackboardVector<int>::free(unsigned int)@plt>
    0x26eeb53: ret
    */
    xp2::unimplemented(0x26eeb40);
}

// XP2 pending 0x26ef0a0
void SharedData<xp2::Type<"int">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef0a0: push   r14
    0x26ef0a2: push   rbx
    0x26ef0a3: push   rax
    0x26ef0a4: mov    r14,rsi
    0x26ef0a7: mov    rbx,rdi
    0x26ef0aa: lea    rsi,[rbx+0x8]
    0x26ef0ae: mov    rdi,r14
    0x26ef0b1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef0b6: lea    rsi,[rbx+0xc]
    0x26ef0ba: mov    rdi,r14
    0x26ef0bd: add    rsp,0x8
    0x26ef0c1: pop    rbx
    0x26ef0c2: pop    r14
    0x26ef0c4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef0a0);
}

// XP2 pending 0x26ef630
void SharedData<xp2::Type<"int">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26ef630: push   r14
    0x26ef632: push   rbx
    0x26ef633: push   rax
    0x26ef634: mov    r14,rsi
    0x26ef637: mov    rbx,rdi
    0x26ef63a: lea    rsi,[rbx+0x8]
    0x26ef63e: mov    rdi,r14
    0x26ef641: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ef646: mov    rdi,rbx
    0x26ef649: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26ef64e: test   rax,rax
    0x26ef651: je     26ef658
    0x26ef653: mov    eax,DWORD PTR [rbx+0xc]
    0x26ef656: jmp    26ef65d
    0x26ef658: mov    eax,0xffffffff
    0x26ef65d: mov    DWORD PTR [rsp+0x4],eax
    0x26ef661: lea    rsi,[rsp+0x4]
    0x26ef666: mov    rdi,r14
    0x26ef669: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ef66e: add    rsp,0x8
    0x26ef672: pop    rbx
    0x26ef673: pop    r14
    0x26ef675: ret
    */
    xp2::unimplemented(0x26ef630);
}

// XP2 pending 0x26dca00
unsigned int * SharedData<xp2::Type<"unsigned int">>::Get() {
    /* XP2 assembly
    0x26dca00: push   r14
    0x26dca02: push   rbx
    0x26dca03: push   rax
    0x26dca04: mov    rbx,rdi
    0x26dca07: mov    rdi,QWORD PTR [rbx]
    0x26dca0a: test   rdi,rdi
    0x26dca0d: je     26dca34
    0x26dca0f: mov    r14d,DWORD PTR [rbx+0xc]
    0x26dca13: mov    eax,0xffffffff
    0x26dca18: cmp    r14,rax
    0x26dca1b: je     26dca34
    0x26dca1d: call   1e05f30 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::size() const@plt>
    0x26dca22: cmp    rax,r14
    0x26dca25: jbe    26dca34
    0x26dca27: mov    rdi,QWORD PTR [rbx]
    0x26dca2a: mov    esi,DWORD PTR [rbx+0xc]
    0x26dca2d: call   1f49f00 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::at(int)@plt>
    0x26dca32: jmp    26dca36
    0x26dca34: xor    eax,eax
    0x26dca36: add    rsp,0x8
    0x26dca3a: pop    rbx
    0x26dca3b: pop    r14
    0x26dca3d: ret
    */
    xp2::unimplemented(0x26dca00);
}

// XP2 pending 0x26ee6b0
void SharedData<xp2::Type<"unsigned int">>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ee6b0: push   rbx
    0x26ee6b1: mov    rbx,rdi
    0x26ee6b4: mov    eax,DWORD PTR [rbx+0x8]
    0x26ee6b7: cmp    eax,0xffffffff
    0x26ee6ba: je     26ee6c8
    0x26ee6bc: mov    rdi,rsi
    0x26ee6bf: mov    esi,eax
    0x26ee6c1: call   1f2e370 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>* GameCore::AI::BehaviorTree::Blackboard::GetList<unsigned int>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26ee6c6: jmp    26ee6ca
    0x26ee6c8: xor    eax,eax
    0x26ee6ca: mov    QWORD PTR [rbx],rax
    0x26ee6cd: pop    rbx
    0x26ee6ce: ret
    */
    xp2::unimplemented(0x26ee6b0);
}

// XP2 pending 0x26eedc0
void SharedData<xp2::Type<"unsigned int">>::Release() {
    /* XP2 assembly
    0x26eedc0: mov    rax,rdi
    0x26eedc3: mov    rdi,QWORD PTR [rax]
    0x26eedc6: test   rdi,rdi
    0x26eedc9: je     26eedd3
    0x26eedcb: mov    esi,DWORD PTR [rax+0xc]
    0x26eedce: jmp    1f01430 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::free(unsigned int)@plt>
    0x26eedd3: ret
    */
    xp2::unimplemented(0x26eedc0);
}

// XP2 pending 0x26ef490
void SharedData<xp2::Type<"unsigned int">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26ef490: push   r14
    0x26ef492: push   rbx
    0x26ef493: push   rax
    0x26ef494: mov    r14,rsi
    0x26ef497: mov    rbx,rdi
    0x26ef49a: lea    rsi,[rbx+0x8]
    0x26ef49e: mov    rdi,r14
    0x26ef4a1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ef4a6: lea    rsi,[rbx+0xc]
    0x26ef4aa: mov    rdi,r14
    0x26ef4ad: add    rsp,0x8
    0x26ef4b1: pop    rbx
    0x26ef4b2: pop    r14
    0x26ef4b4: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x26ef490);
}

// XP2 pending 0x26efe90
void SharedData<xp2::Type<"unsigned int">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26efe90: push   r14
    0x26efe92: push   rbx
    0x26efe93: push   rax
    0x26efe94: mov    r14,rsi
    0x26efe97: mov    rbx,rdi
    0x26efe9a: lea    rsi,[rbx+0x8]
    0x26efe9e: mov    rdi,r14
    0x26efea1: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26efea6: mov    rdi,rbx
    0x26efea9: call   1e87f90 <GameCore::AI::BehaviorTree::SharedData<unsigned int>::Get() const@plt>
    0x26efeae: test   rax,rax
    0x26efeb1: je     26efeb8
    0x26efeb3: mov    eax,DWORD PTR [rbx+0xc]
    0x26efeb6: jmp    26efebd
    0x26efeb8: mov    eax,0xffffffff
    0x26efebd: mov    DWORD PTR [rsp+0x4],eax
    0x26efec1: lea    rsi,[rsp+0x4]
    0x26efec6: mov    rdi,r14
    0x26efec9: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26efece: add    rsp,0x8
    0x26efed2: pop    rbx
    0x26efed3: pop    r14
    0x26efed5: ret
    */
    xp2::unimplemented(0x26efe90);
}

// XP2 pending 0x26efee0
const unsigned int * SharedData<xp2::Type<"unsigned int">>::Get() const {
    /* XP2 assembly
    0x26efee0: push   r14
    0x26efee2: push   rbx
    0x26efee3: push   rax
    0x26efee4: mov    rbx,rdi
    0x26efee7: mov    rdi,QWORD PTR [rbx]
    0x26efeea: test   rdi,rdi
    0x26efeed: je     26eff14
    0x26efeef: mov    r14d,DWORD PTR [rbx+0xc]
    0x26efef3: mov    eax,0xffffffff
    0x26efef8: cmp    r14,rax
    0x26efefb: je     26eff14
    0x26efefd: call   1e05f30 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::size() const@plt>
    0x26eff02: cmp    rax,r14
    0x26eff05: jbe    26eff14
    0x26eff07: mov    rdi,QWORD PTR [rbx]
    0x26eff0a: mov    esi,DWORD PTR [rbx+0xc]
    0x26eff0d: call   1f49f00 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::at(int)@plt>
    0x26eff12: jmp    26eff16
    0x26eff14: xor    eax,eax
    0x26eff16: add    rsp,0x8
    0x26eff1a: pop    rbx
    0x26eff1b: pop    r14
    0x26eff1d: ret
    */
    xp2::unimplemented(0x26efee0);
}

// XP2 pending 0x26eeb20
int SharedData<xp2::Type<"void *">>::DataType() const {
    /* XP2 assembly
    0x26eeb20: mov    eax,DWORD PTR [rdi+0x8]
    0x26eeb23: ret
    */
    xp2::unimplemented(0x26eeb20);
}

// XP2 pending 0x26eeb30
unsigned int SharedData<xp2::Type<"void *">>::Index() const {
    /* XP2 assembly
    0x26eeb30: mov    eax,DWORD PTR [rdi+0xc]
    0x26eeb33: ret
    */
    xp2::unimplemented(0x26eeb30);
}

} // namespace xp2::GameCore::AI::BehaviorTree
