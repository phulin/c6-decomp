
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>
// XP2 pending 0x26cb1a0
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cb1a0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cb1a7: mov    DWORD PTR [rdi+0x8],0x0
    0x26cb1ae: ret
    */
    throw "TODO: reconstruct 0x26cb1a0";
}
// XP2 pending 0x26d7580
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>::BehaviorTreePriority(GameCore::BuildingTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d7580: mov    DWORD PTR [rdi],esi
    0x26d7582: mov    DWORD PTR [rdi+0x4],edx
    0x26d7585: mov    DWORD PTR [rdi+0x8],ecx
    0x26d7588: ret
    */
    throw "TODO: reconstruct 0x26d7580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>
// XP2 pending 0x26cd3a0
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cd3a0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cd3a7: mov    DWORD PTR [rdi+0x8],0x0
    0x26cd3ae: ret
    */
    throw "TODO: reconstruct 0x26cd3a0";
}
// XP2 pending 0x26d1520
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::BehaviorTreePriority(GameCore::CivicTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d1520: mov    DWORD PTR [rdi],esi
    0x26d1522: mov    DWORD PTR [rdi+0x4],edx
    0x26d1525: mov    DWORD PTR [rdi+0x8],ecx
    0x26d1528: ret
    */
    throw "TODO: reconstruct 0x26d1520";
}
// XP2 pending 0x26d2d90
bool GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes> & other) const {
    /* XP2 assembly
    0x26d2d90: mov    ecx,DWORD PTR [rdi+0x8]
    0x26d2d93: mov    edx,DWORD PTR [rsi+0x8]
    0x26d2d96: mov    al,0x1
    0x26d2d98: cmp    ecx,edx
    0x26d2d9a: jg     26d2da9
    0x26d2d9c: cmp    ecx,edx
    0x26d2d9e: jne    26d2daa
    0x26d2da0: mov    eax,DWORD PTR [rdi+0x4]
    0x26d2da3: cmp    eax,DWORD PTR [rsi+0x4]
    0x26d2da6: setl   al
    0x26d2da9: ret
    0x26d2daa: xor    eax,eax
    0x26d2dac: ret
    */
    throw "TODO: reconstruct 0x26d2d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>
// XP2 pending 0x26ccc60
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26ccc60: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26ccc67: mov    DWORD PTR [rdi+0x8],0x0
    0x26ccc6e: ret
    */
    throw "TODO: reconstruct 0x26ccc60";
}
// XP2 pending 0x26d4fd0
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>::BehaviorTreePriority(GameCore::DistrictTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d4fd0: mov    DWORD PTR [rdi],esi
    0x26d4fd2: mov    DWORD PTR [rdi+0x4],edx
    0x26d4fd5: mov    DWORD PTR [rdi+0x8],ecx
    0x26d4fd8: ret
    */
    throw "TODO: reconstruct 0x26d4fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>
// XP2 pending 0x26cbc20
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cbc20: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cbc27: mov    DWORD PTR [rdi+0x8],0x0
    0x26cbc2e: ret
    */
    throw "TODO: reconstruct 0x26cbc20";
}
// XP2 pending 0x26d44f0
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d44f0: mov    DWORD PTR [rdi],esi
    0x26d44f2: mov    DWORD PTR [rdi+0x4],edx
    0x26d44f5: mov    DWORD PTR [rdi+0x8],ecx
    0x26d44f8: ret
    */
    throw "TODO: reconstruct 0x26d44f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>
// XP2 pending 0x26caa60
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26caa60: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26caa67: mov    DWORD PTR [rdi+0x8],0x0
    0x26caa6e: ret
    */
    throw "TODO: reconstruct 0x26caa60";
}
// XP2 pending 0x26d14c0
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d14c0: mov    DWORD PTR [rdi],esi
    0x26d14c2: mov    DWORD PTR [rdi+0x4],edx
    0x26d14c5: mov    DWORD PTR [rdi+0x8],ecx
    0x26d14c8: ret
    */
    throw "TODO: reconstruct 0x26d14c0";
}
// XP2 pending 0x26d2220
bool GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes> & other) const {
    /* XP2 assembly
    0x26d2220: mov    ecx,DWORD PTR [rdi+0x8]
    0x26d2223: mov    edx,DWORD PTR [rsi+0x8]
    0x26d2226: mov    al,0x1
    0x26d2228: cmp    ecx,edx
    0x26d222a: jg     26d2239
    0x26d222c: cmp    ecx,edx
    0x26d222e: jne    26d223a
    0x26d2230: mov    eax,DWORD PTR [rdi+0x4]
    0x26d2233: cmp    eax,DWORD PTR [rsi+0x4]
    0x26d2236: setl   al
    0x26d2239: ret
    0x26d223a: xor    eax,eax
    0x26d223c: ret
    */
    throw "TODO: reconstruct 0x26d2220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>
// XP2 pending 0x26ca320
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26ca320: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26ca327: mov    DWORD PTR [rdi+0x8],0x0
    0x26ca32e: ret
    */
    throw "TODO: reconstruct 0x26ca320";
}
// XP2 pending 0x26d7250
GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority(GameCore::UnitTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d7250: mov    DWORD PTR [rdi],esi
    0x26d7252: mov    DWORD PTR [rdi+0x4],edx
    0x26d7255: mov    DWORD PTR [rdi+0x8],ecx
    0x26d7258: ret
    */
    throw "TODO: reconstruct 0x26d7250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>
// XP2 pending 0x26cc360
GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cc360: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cc367: mov    DWORD PTR [rdi+0x8],0x0
    0x26cc36e: ret
    */
    throw "TODO: reconstruct 0x26cc360";
}
// XP2 pending 0x26d1750
GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority(unsigned int item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d1750: mov    DWORD PTR [rdi],esi
    0x26d1752: mov    DWORD PTR [rdi+0x4],edx
    0x26d1755: mov    DWORD PTR [rdi+0x8],ecx
    0x26d1758: ret
    */
    throw "TODO: reconstruct 0x26d1750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >
// XP2 pending 0x26c9100
GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > &) {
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
    throw "TODO: reconstruct 0x26c9100";
}
// XP2 pending 0x26cc500
GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::BlackboardData() {
    /* XP2 assembly
    0x26cc500: push   rbx
    0x26cc501: mov    rbx,rdi
    0x26cc504: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x26cc509: mov    DWORD PTR [rbx+0x4],0xffffffff
    0x26cc510: pop    rbx
    0x26cc511: ret
    */
    throw "TODO: reconstruct 0x26cc500";
}
// XP2 pending 0x26c60d0
GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::~BlackboardData() {
    /* XP2 assembly
    0x26c60d0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26c60d7: ret
    */
    throw "TODO: reconstruct 0x26c60d0";
}
// XP2 pending 0x26cc4a0
int GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::NextUnused() const {
    /* XP2 assembly
    0x26cc4a0: mov    eax,DWORD PTR [rdi+0x4]
    0x26cc4a3: ret
    */
    throw "TODO: reconstruct 0x26cc4a0";
}
// XP2 pending 0x26cc480
FixedPointT<8> & GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::Data() {
    /* XP2 assembly
    0x26cc480: mov    rax,rdi
    0x26cc483: ret
    */
    throw "TODO: reconstruct 0x26cc480";
}
// XP2 pending 0x26e3e30
const FixedPointT<8> & GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::Data() const {
    /* XP2 assembly
    0x26e3e30: mov    rax,rdi
    0x26e3e33: ret
    */
    throw "TODO: reconstruct 0x26e3e30";
}
// XP2 pending 0x26cc4b0
void GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::Reset() {
    /* XP2 assembly
    0x26cc4b0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cc4b7: ret
    */
    throw "TODO: reconstruct 0x26cc4b0";
}
// XP2 pending 0x26cfa10
void GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > & readFrom) {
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
    throw "TODO: reconstruct 0x26cfa10";
}
// XP2 pending 0x26ce0d0
void GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > & writeTo) {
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
    throw "TODO: reconstruct 0x26ce0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>
// XP2 pending 0x26c8540
GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> &) {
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
    throw "TODO: reconstruct 0x26c8540";
}
// XP2 pending 0x26cb4d0
GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::BlackboardData() {
    /* XP2 assembly
    0x26cb4d0: push   rbx
    0x26cb4d1: mov    rbx,rdi
    0x26cb4d4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26cb4d9: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x26cb4e0: pop    rbx
    0x26cb4e1: ret
    */
    throw "TODO: reconstruct 0x26cb4d0";
}
// XP2 pending 0x26c6430
GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::~BlackboardData() {
    /* XP2 assembly
    0x26c6430: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26c6437: ret
    */
    throw "TODO: reconstruct 0x26c6430";
}
// XP2 pending 0x26f06a0
void GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f06a0: mov    DWORD PTR [rdi+0x8],esi
    0x26f06a3: ret
    */
    throw "TODO: reconstruct 0x26f06a0";
}
// XP2 pending 0x26cb470
int GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::NextUnused() const {
    /* XP2 assembly
    0x26cb470: mov    eax,DWORD PTR [rdi+0x8]
    0x26cb473: ret
    */
    throw "TODO: reconstruct 0x26cb470";
}
// XP2 pending 0x26cb440
GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data() {
    /* XP2 assembly
    0x26cb440: mov    rax,rdi
    0x26cb443: ret
    */
    throw "TODO: reconstruct 0x26cb440";
}
// XP2 pending 0x26e3d80
const GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data() const {
    /* XP2 assembly
    0x26e3d80: mov    rax,rdi
    0x26e3d83: ret
    */
    throw "TODO: reconstruct 0x26e3d80";
}
// XP2 pending 0x26cb480
void GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Reset() {
    /* XP2 assembly
    0x26cb480: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26cb487: ret
    */
    throw "TODO: reconstruct 0x26cb480";
}
// XP2 pending 0x26cf0f0
void GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> & readFrom) {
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
    throw "TODO: reconstruct 0x26cf0f0";
}
// XP2 pending 0x26cdbd0
void GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> & writeTo) {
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
    throw "TODO: reconstruct 0x26cdbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x26c86d0
GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > &) {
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
    throw "TODO: reconstruct 0x26c86d0";
}
// XP2 pending 0x26cb5b0
GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::BlackboardData() {
    /* XP2 assembly
    0x26cb5b0: push   rbx
    0x26cb5b1: mov    rbx,rdi
    0x26cb5b4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26cb5b9: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x26cb5c0: pop    rbx
    0x26cb5c1: ret
    */
    throw "TODO: reconstruct 0x26cb5b0";
}
// XP2 pending 0x26c6390
GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::~BlackboardData() {
    /* XP2 assembly
    0x26c6390: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26c6397: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x26c6390";
}
// XP2 pending 0x26cb550
int GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::NextUnused() const {
    /* XP2 assembly
    0x26cb550: mov    eax,DWORD PTR [rdi+0x8]
    0x26cb553: ret
    */
    throw "TODO: reconstruct 0x26cb550";
}
// XP2 pending 0x26cb520
String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::Data() {
    /* XP2 assembly
    0x26cb520: mov    rax,rdi
    0x26cb523: ret
    */
    throw "TODO: reconstruct 0x26cb520";
}
// XP2 pending 0x26e3db0
const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::Data() const {
    /* XP2 assembly
    0x26e3db0: mov    rax,rdi
    0x26e3db3: ret
    */
    throw "TODO: reconstruct 0x26e3db0";
}
// XP2 pending 0x26cb560
void GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::Reset() {
    /* XP2 assembly
    0x26cb560: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x26cb567: ret
    */
    throw "TODO: reconstruct 0x26cb560";
}
// XP2 pending 0x26cf2b0
void GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > & readFrom) {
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
    throw "TODO: reconstruct 0x26cf2b0";
}
// XP2 pending 0x26cdd10
void GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > & writeTo) {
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
    throw "TODO: reconstruct 0x26cdd10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c7e30
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26c7e30";
}
// XP2 pending 0x26cb270
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData() {
    /* XP2 assembly
    0x26cb270: push   rbx
    0x26cb271: mov    rbx,rdi
    0x26cb274: call   1ed1230 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cb279: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cb280: pop    rbx
    0x26cb281: ret
    */
    throw "TODO: reconstruct 0x26cb270";
}
// XP2 pending 0x26c6610
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardData() {
    /* XP2 assembly
    0x26c6610: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6617: jmp    1e331f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c6610";
}
// XP2 pending 0x26f0840
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0840: mov    DWORD PTR [rdi+0x18],esi
    0x26f0843: ret
    */
    throw "TODO: reconstruct 0x26f0840";
}
// XP2 pending 0x26cb210
int GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26cb210: mov    eax,DWORD PTR [rdi+0x18]
    0x26cb213: ret
    */
    throw "TODO: reconstruct 0x26cb210";
}
// XP2 pending 0x26cb1e0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26cb1e0: mov    rax,rdi
    0x26cb1e3: ret
    */
    throw "TODO: reconstruct 0x26cb1e0";
}
// XP2 pending 0x26e3d10
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() const {
    /* XP2 assembly
    0x26e3d10: mov    rax,rdi
    0x26e3d13: ret
    */
    throw "TODO: reconstruct 0x26e3d10";
}
// XP2 pending 0x26cb220
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Reset() {
    /* XP2 assembly
    0x26cb220: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cb227: ret
    */
    throw "TODO: reconstruct 0x26cb220";
}
// XP2 pending 0x26ceaa0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26ceaa0";
}
// XP2 pending 0x26cd810
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cd810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c96e0
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26c96e0";
}
// XP2 pending 0x26cd470
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData() {
    /* XP2 assembly
    0x26cd470: push   rbx
    0x26cd471: mov    rbx,rdi
    0x26cd474: call   1fb4bf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cd479: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cd480: pop    rbx
    0x26cd481: ret
    */
    throw "TODO: reconstruct 0x26cd470";
}
// XP2 pending 0x26c5eb0
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardData() {
    /* XP2 assembly
    0x26c5eb0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c5eb7: jmp    1f288c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c5eb0";
}
// XP2 pending 0x26f0a30
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0a30: mov    DWORD PTR [rdi+0x18],esi
    0x26f0a33: ret
    */
    throw "TODO: reconstruct 0x26f0a30";
}
// XP2 pending 0x26cd410
int GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26cd410: mov    eax,DWORD PTR [rdi+0x18]
    0x26cd413: ret
    */
    throw "TODO: reconstruct 0x26cd410";
}
// XP2 pending 0x26cd3e0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26cd3e0: mov    rax,rdi
    0x26cd3e3: ret
    */
    throw "TODO: reconstruct 0x26cd3e0";
}
// XP2 pending 0x26e3e90
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() const {
    /* XP2 assembly
    0x26e3e90: mov    rax,rdi
    0x26e3e93: ret
    */
    throw "TODO: reconstruct 0x26e3e90";
}
// XP2 pending 0x26cd420
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Reset() {
    /* XP2 assembly
    0x26cd420: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cd427: ret
    */
    throw "TODO: reconstruct 0x26cd420";
}
// XP2 pending 0x26cfea0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cfea0";
}
// XP2 pending 0x26ce350
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26ce350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c9290
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26c9290";
}
// XP2 pending 0x26ccd30
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData() {
    /* XP2 assembly
    0x26ccd30: push   rbx
    0x26ccd31: mov    rbx,rdi
    0x26ccd34: call   1ea1f90 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26ccd39: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26ccd40: pop    rbx
    0x26ccd41: ret
    */
    throw "TODO: reconstruct 0x26ccd30";
}
// XP2 pending 0x26c5fc0
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardData() {
    /* XP2 assembly
    0x26c5fc0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c5fc7: jmp    1f26ce0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c5fc0";
}
// XP2 pending 0x26f0900
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0900: mov    DWORD PTR [rdi+0x18],esi
    0x26f0903: ret
    */
    throw "TODO: reconstruct 0x26f0900";
}
// XP2 pending 0x26cccd0
int GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26cccd0: mov    eax,DWORD PTR [rdi+0x18]
    0x26cccd3: ret
    */
    throw "TODO: reconstruct 0x26cccd0";
}
// XP2 pending 0x26ccca0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26ccca0: mov    rax,rdi
    0x26ccca3: ret
    */
    throw "TODO: reconstruct 0x26ccca0";
}
// XP2 pending 0x26e3e60
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() const {
    /* XP2 assembly
    0x26e3e60: mov    rax,rdi
    0x26e3e63: ret
    */
    throw "TODO: reconstruct 0x26e3e60";
}
// XP2 pending 0x26ccce0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Reset() {
    /* XP2 assembly
    0x26ccce0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26ccce7: ret
    */
    throw "TODO: reconstruct 0x26ccce0";
}
// XP2 pending 0x26cfbd0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cfbd0";
}
// XP2 pending 0x26ce210
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26ce210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c8860
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26c8860";
}
// XP2 pending 0x26cbcf0
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData() {
    /* XP2 assembly
    0x26cbcf0: push   rbx
    0x26cbcf1: mov    rbx,rdi
    0x26cbcf4: call   1f0b500 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cbcf9: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cbd00: pop    rbx
    0x26cbd01: ret
    */
    throw "TODO: reconstruct 0x26cbcf0";
}
// XP2 pending 0x26c6280
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardData() {
    /* XP2 assembly
    0x26c6280: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6287: jmp    1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c6280";
}
// XP2 pending 0x26f08a0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f08a0: mov    DWORD PTR [rdi+0x18],esi
    0x26f08a3: ret
    */
    throw "TODO: reconstruct 0x26f08a0";
}
// XP2 pending 0x26cbc90
int GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26cbc90: mov    eax,DWORD PTR [rdi+0x18]
    0x26cbc93: ret
    */
    throw "TODO: reconstruct 0x26cbc90";
}
// XP2 pending 0x26cbc60
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26cbc60: mov    rax,rdi
    0x26cbc63: ret
    */
    throw "TODO: reconstruct 0x26cbc60";
}
// XP2 pending 0x26e3de0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() const {
    /* XP2 assembly
    0x26e3de0: mov    rax,rdi
    0x26e3de3: ret
    */
    throw "TODO: reconstruct 0x26e3de0";
}
// XP2 pending 0x26cbca0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Reset() {
    /* XP2 assembly
    0x26cbca0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cbca7: ret
    */
    throw "TODO: reconstruct 0x26cbca0";
}
// XP2 pending 0x26cf470
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cf470";
}
// XP2 pending 0x26cde50
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cde50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c79e0
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26c79e0";
}
// XP2 pending 0x26cab30
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData() {
    /* XP2 assembly
    0x26cab30: push   rbx
    0x26cab31: mov    rbx,rdi
    0x26cab34: call   1e77710 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cab39: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cab40: pop    rbx
    0x26cab41: ret
    */
    throw "TODO: reconstruct 0x26cab30";
}
// XP2 pending 0x26c6720
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardData() {
    /* XP2 assembly
    0x26c6720: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6727: jmp    1e1f3c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c6720";
}
// XP2 pending 0x26f09d0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f09d0: mov    DWORD PTR [rdi+0x18],esi
    0x26f09d3: ret
    */
    throw "TODO: reconstruct 0x26f09d0";
}
// XP2 pending 0x26caad0
int GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26caad0: mov    eax,DWORD PTR [rdi+0x18]
    0x26caad3: ret
    */
    throw "TODO: reconstruct 0x26caad0";
}
// XP2 pending 0x26caaa0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26caaa0: mov    rax,rdi
    0x26caaa3: ret
    */
    throw "TODO: reconstruct 0x26caaa0";
}
// XP2 pending 0x26e3ce0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() const {
    /* XP2 assembly
    0x26e3ce0: mov    rax,rdi
    0x26e3ce3: ret
    */
    throw "TODO: reconstruct 0x26e3ce0";
}
// XP2 pending 0x26caae0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Reset() {
    /* XP2 assembly
    0x26caae0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26caae7: ret
    */
    throw "TODO: reconstruct 0x26caae0";
}
// XP2 pending 0x26ce7d0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26ce7d0";
}
// XP2 pending 0x26cd6d0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cd6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c7590
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26c7590";
}
// XP2 pending 0x26ca3f0
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData() {
    /* XP2 assembly
    0x26ca3f0: push   rbx
    0x26ca3f1: mov    rbx,rdi
    0x26ca3f4: call   1e6f6f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26ca3f9: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26ca400: pop    rbx
    0x26ca401: ret
    */
    throw "TODO: reconstruct 0x26ca3f0";
}
// XP2 pending 0x26c6830
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardData() {
    /* XP2 assembly
    0x26c6830: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6837: jmp    1f5bf60 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c6830";
}
// XP2 pending 0x26f07e0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f07e0: mov    DWORD PTR [rdi+0x18],esi
    0x26f07e3: ret
    */
    throw "TODO: reconstruct 0x26f07e0";
}
// XP2 pending 0x26ca390
int GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26ca390: mov    eax,DWORD PTR [rdi+0x18]
    0x26ca393: ret
    */
    throw "TODO: reconstruct 0x26ca390";
}
// XP2 pending 0x26ca360
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26ca360: mov    rax,rdi
    0x26ca363: ret
    */
    throw "TODO: reconstruct 0x26ca360";
}
// XP2 pending 0x26e3cb0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() const {
    /* XP2 assembly
    0x26e3cb0: mov    rax,rdi
    0x26e3cb3: ret
    */
    throw "TODO: reconstruct 0x26e3cb0";
}
// XP2 pending 0x26ca3a0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Reset() {
    /* XP2 assembly
    0x26ca3a0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26ca3a7: ret
    */
    throw "TODO: reconstruct 0x26ca3a0";
}
// XP2 pending 0x26ce500
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26ce500";
}
// XP2 pending 0x26cd590
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cd590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c8cb0
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26c8cb0";
}
// XP2 pending 0x26cc430
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::BlackboardData() {
    /* XP2 assembly
    0x26cc430: push   rbx
    0x26cc431: mov    rbx,rdi
    0x26cc434: call   1eab7b0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26cc439: mov    DWORD PTR [rbx+0x18],0xffffffff
    0x26cc440: pop    rbx
    0x26cc441: ret
    */
    throw "TODO: reconstruct 0x26cc430";
}
// XP2 pending 0x26c6170
GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardData() {
    /* XP2 assembly
    0x26c6170: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26c6177: jmp    1e277f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c6170";
}
// XP2 pending 0x26f04f0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f04f0: mov    DWORD PTR [rdi+0x18],esi
    0x26f04f3: ret
    */
    throw "TODO: reconstruct 0x26f04f0";
}
// XP2 pending 0x26cc3d0
int GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26cc3d0: mov    eax,DWORD PTR [rdi+0x18]
    0x26cc3d3: ret
    */
    throw "TODO: reconstruct 0x26cc3d0";
}
// XP2 pending 0x26cc3a0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26cc3a0: mov    rax,rdi
    0x26cc3a3: ret
    */
    throw "TODO: reconstruct 0x26cc3a0";
}
// XP2 pending 0x26e3e10
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Data() const {
    /* XP2 assembly
    0x26e3e10: mov    rax,rdi
    0x26e3e13: ret
    */
    throw "TODO: reconstruct 0x26e3e10";
}
// XP2 pending 0x26cc3e0
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Reset() {
    /* XP2 assembly
    0x26cc3e0: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x26cc3e7: ret
    */
    throw "TODO: reconstruct 0x26cc3e0";
}
// XP2 pending 0x26cf740
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cf740";
}
// XP2 pending 0x26cdf90
void GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cdf90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<bool>
// XP2 pending 0x26cb400
GameCore::AI::BehaviorTree::BlackboardData<bool>::BlackboardData() {
    /* XP2 assembly
    0x26cb400: mov    BYTE PTR [rdi],0x0
    0x26cb403: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cb40a: ret
    */
    throw "TODO: reconstruct 0x26cb400";
}
// XP2 pending 0x26c64d0
GameCore::AI::BehaviorTree::BlackboardData<bool>::~BlackboardData() {
    /* XP2 assembly
    0x26c64d0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26c64d7: ret
    */
    throw "TODO: reconstruct 0x26c64d0";
}
// XP2 pending 0x26f01f0
void GameCore::AI::BehaviorTree::BlackboardData<bool>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f01f0: mov    DWORD PTR [rdi+0x4],esi
    0x26f01f3: ret
    */
    throw "TODO: reconstruct 0x26f01f0";
}
// XP2 pending 0x26cb3a0
int GameCore::AI::BehaviorTree::BlackboardData<bool>::NextUnused() const {
    /* XP2 assembly
    0x26cb3a0: mov    eax,DWORD PTR [rdi+0x4]
    0x26cb3a3: ret
    */
    throw "TODO: reconstruct 0x26cb3a0";
}
// XP2 pending 0x26cb380
bool & GameCore::AI::BehaviorTree::BlackboardData<bool>::Data() {
    /* XP2 assembly
    0x26cb380: mov    rax,rdi
    0x26cb383: ret
    */
    throw "TODO: reconstruct 0x26cb380";
}
// XP2 pending 0x26e3d50
const bool & GameCore::AI::BehaviorTree::BlackboardData<bool>::Data() const {
    /* XP2 assembly
    0x26e3d50: mov    rax,rdi
    0x26e3d53: ret
    */
    throw "TODO: reconstruct 0x26e3d50";
}
// XP2 pending 0x26cb3b0
void GameCore::AI::BehaviorTree::BlackboardData<bool>::Reset() {
    /* XP2 assembly
    0x26cb3b0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cb3b7: ret
    */
    throw "TODO: reconstruct 0x26cb3b0";
}
// XP2 pending 0x26cef30
void GameCore::AI::BehaviorTree::BlackboardData<bool>::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<bool> & readFrom) {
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
    throw "TODO: reconstruct 0x26cef30";
}
// XP2 pending 0x26cda90
void GameCore::AI::BehaviorTree::BlackboardData<bool>::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<bool> & writeTo) {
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
    throw "TODO: reconstruct 0x26cda90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> >
// XP2 pending 0x26f0780
void GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0780: mov    DWORD PTR [rdi+0x4],esi
    0x26f0783: ret
    */
    throw "TODO: reconstruct 0x26f0780";
}
// XP2 pending 0x26f0770
int GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> >::NextUnused() const {
    /* XP2 assembly
    0x26f0770: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0773: ret
    */
    throw "TODO: reconstruct 0x26f0770";
}
// XP2 pending 0x26da2d0
const FixedPointT<8> & GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> >::Data() {
    /* XP2 assembly
    0x26da2d0: mov    rax,rdi
    0x26da2d3: ret
    */
    throw "TODO: reconstruct 0x26da2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord>
// XP2 pending 0x26f03b0
void GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f03b0: mov    DWORD PTR [rdi+0x8],esi
    0x26f03b3: ret
    */
    throw "TODO: reconstruct 0x26f03b0";
}
// XP2 pending 0x26f03a0
int GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord>::NextUnused() const {
    /* XP2 assembly
    0x26f03a0: mov    eax,DWORD PTR [rdi+0x8]
    0x26f03a3: ret
    */
    throw "TODO: reconstruct 0x26f03a0";
}
// XP2 pending 0x26b2390
const GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord>::Data() {
    /* XP2 assembly
    0x26b2390: mov    rax,rdi
    0x26b2393: ret
    */
    throw "TODO: reconstruct 0x26b2390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x26f0710
void GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0710: mov    DWORD PTR [rdi+0x8],esi
    0x26f0713: ret
    */
    throw "TODO: reconstruct 0x26f0710";
}
// XP2 pending 0x26f0700
int GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> >::NextUnused() const {
    /* XP2 assembly
    0x26f0700: mov    eax,DWORD PTR [rdi+0x8]
    0x26f0703: ret
    */
    throw "TODO: reconstruct 0x26f0700";
}
// XP2 pending 0x26d4650
const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Data() {
    /* XP2 assembly
    0x26d4650: mov    rax,rdi
    0x26d4653: ret
    */
    throw "TODO: reconstruct 0x26d4650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26f02d0
void GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f02d0: mov    DWORD PTR [rdi+0x18],esi
    0x26f02d3: ret
    */
    throw "TODO: reconstruct 0x26f02d0";
}
// XP2 pending 0x26f02c0
int GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26f02c0: mov    eax,DWORD PTR [rdi+0x18]
    0x26f02c3: ret
    */
    throw "TODO: reconstruct 0x26f02c0";
}
// XP2 pending 0x26d1850
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26d1850: mov    rax,rdi
    0x26d1853: ret
    */
    throw "TODO: reconstruct 0x26d1850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26f0490
void GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0490: mov    DWORD PTR [rdi+0x18],esi
    0x26f0493: ret
    */
    throw "TODO: reconstruct 0x26f0490";
}
// XP2 pending 0x26f0480
int GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26f0480: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0483: ret
    */
    throw "TODO: reconstruct 0x26f0480";
}
// XP2 pending 0x26d19d0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26d19d0: mov    rax,rdi
    0x26d19d3: ret
    */
    throw "TODO: reconstruct 0x26d19d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26f05d0
void GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f05d0: mov    DWORD PTR [rdi+0x18],esi
    0x26f05d3: ret
    */
    throw "TODO: reconstruct 0x26f05d0";
}
// XP2 pending 0x26f05c0
int GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26f05c0: mov    eax,DWORD PTR [rdi+0x18]
    0x26f05c3: ret
    */
    throw "TODO: reconstruct 0x26f05c0";
}
// XP2 pending 0x26ddc30
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26ddc30: mov    rax,rdi
    0x26ddc33: ret
    */
    throw "TODO: reconstruct 0x26ddc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26f0340
void GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0340: mov    DWORD PTR [rdi+0x18],esi
    0x26f0343: ret
    */
    throw "TODO: reconstruct 0x26f0340";
}
// XP2 pending 0x26f0330
int GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26f0330: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0333: ret
    */
    throw "TODO: reconstruct 0x26f0330";
}
// XP2 pending 0x26d18d0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26d18d0: mov    rax,rdi
    0x26d18d3: ret
    */
    throw "TODO: reconstruct 0x26d18d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26f0420
void GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0420: mov    DWORD PTR [rdi+0x18],esi
    0x26f0423: ret
    */
    throw "TODO: reconstruct 0x26f0420";
}
// XP2 pending 0x26f0410
int GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26f0410: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0413: ret
    */
    throw "TODO: reconstruct 0x26f0410";
}
// XP2 pending 0x26d1950
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26d1950: mov    rax,rdi
    0x26d1953: ret
    */
    throw "TODO: reconstruct 0x26d1950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26f0260
void GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0260: mov    DWORD PTR [rdi+0x18],esi
    0x26f0263: ret
    */
    throw "TODO: reconstruct 0x26f0260";
}
// XP2 pending 0x26f0250
int GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26f0250: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0253: ret
    */
    throw "TODO: reconstruct 0x26f0250";
}
// XP2 pending 0x26d17d0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26d17d0: mov    rax,rdi
    0x26d17d3: ret
    */
    throw "TODO: reconstruct 0x26d17d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26f0aa0
void GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0aa0: mov    DWORD PTR [rdi+0x18],esi
    0x26f0aa3: ret
    */
    throw "TODO: reconstruct 0x26f0aa0";
}
// XP2 pending 0x26f0a90
int GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::NextUnused() const {
    /* XP2 assembly
    0x26f0a90: mov    eax,DWORD PTR [rdi+0x18]
    0x26f0a93: ret
    */
    throw "TODO: reconstruct 0x26f0a90";
}
// XP2 pending 0x26d45d0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Data() {
    /* XP2 assembly
    0x26d45d0: mov    rax,rdi
    0x26d45d3: ret
    */
    throw "TODO: reconstruct 0x26d45d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const bool>
// XP2 pending 0x26f0190
void GameCore::AI::BehaviorTree::BlackboardData<const bool>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0190: mov    DWORD PTR [rdi+0x4],esi
    0x26f0193: ret
    */
    throw "TODO: reconstruct 0x26f0190";
}
// XP2 pending 0x26f0180
int GameCore::AI::BehaviorTree::BlackboardData<const bool>::NextUnused() const {
    /* XP2 assembly
    0x26f0180: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0183: ret
    */
    throw "TODO: reconstruct 0x26f0180";
}
// XP2 pending 0x26b3810
const bool & GameCore::AI::BehaviorTree::BlackboardData<const bool>::Data() {
    /* XP2 assembly
    0x26b3810: mov    rax,rdi
    0x26b3813: ret
    */
    throw "TODO: reconstruct 0x26b3810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const int>
// XP2 pending 0x26f0560
void GameCore::AI::BehaviorTree::BlackboardData<const int>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0560: mov    DWORD PTR [rdi+0x4],esi
    0x26f0563: ret
    */
    throw "TODO: reconstruct 0x26f0560";
}
// XP2 pending 0x26f0550
int GameCore::AI::BehaviorTree::BlackboardData<const int>::NextUnused() const {
    /* XP2 assembly
    0x26f0550: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0553: ret
    */
    throw "TODO: reconstruct 0x26f0550";
}
// XP2 pending 0x26b3640
const int & GameCore::AI::BehaviorTree::BlackboardData<const int>::Data() {
    /* XP2 assembly
    0x26b3640: mov    rax,rdi
    0x26b3643: ret
    */
    throw "TODO: reconstruct 0x26b3640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const unsigned int>
// XP2 pending 0x26f0640
void GameCore::AI::BehaviorTree::BlackboardData<const unsigned int>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0640: mov    DWORD PTR [rdi+0x4],esi
    0x26f0643: ret
    */
    throw "TODO: reconstruct 0x26f0640";
}
// XP2 pending 0x26f0630
int GameCore::AI::BehaviorTree::BlackboardData<const unsigned int>::NextUnused() const {
    /* XP2 assembly
    0x26f0630: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0633: ret
    */
    throw "TODO: reconstruct 0x26f0630";
}
// XP2 pending 0x26ddca0
const unsigned int & GameCore::AI::BehaviorTree::BlackboardData<const unsigned int>::Data() {
    /* XP2 assembly
    0x26ddca0: mov    rax,rdi
    0x26ddca3: ret
    */
    throw "TODO: reconstruct 0x26ddca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<int>
// XP2 pending 0x26cb340
GameCore::AI::BehaviorTree::BlackboardData<int>::BlackboardData() {
    /* XP2 assembly
    0x26cb340: movabs rax,0xffffffff00000000
    0x26cb34a: mov    QWORD PTR [rdi],rax
    0x26cb34d: ret
    */
    throw "TODO: reconstruct 0x26cb340";
}
// XP2 pending 0x26c6570
GameCore::AI::BehaviorTree::BlackboardData<int>::~BlackboardData() {
    /* XP2 assembly
    0x26c6570: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26c6577: ret
    */
    throw "TODO: reconstruct 0x26c6570";
}
// XP2 pending 0x26f0120
void GameCore::AI::BehaviorTree::BlackboardData<int>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0120: mov    DWORD PTR [rdi+0x4],esi
    0x26f0123: ret
    */
    throw "TODO: reconstruct 0x26f0120";
}
// XP2 pending 0x26cb2e0
int GameCore::AI::BehaviorTree::BlackboardData<int>::NextUnused() const {
    /* XP2 assembly
    0x26cb2e0: mov    eax,DWORD PTR [rdi+0x4]
    0x26cb2e3: ret
    */
    throw "TODO: reconstruct 0x26cb2e0";
}
// XP2 pending 0x26cb2c0
int & GameCore::AI::BehaviorTree::BlackboardData<int>::Data() {
    /* XP2 assembly
    0x26cb2c0: mov    rax,rdi
    0x26cb2c3: ret
    */
    throw "TODO: reconstruct 0x26cb2c0";
}
// XP2 pending 0x26e3d30
const int & GameCore::AI::BehaviorTree::BlackboardData<int>::Data() const {
    /* XP2 assembly
    0x26e3d30: mov    rax,rdi
    0x26e3d33: ret
    */
    throw "TODO: reconstruct 0x26e3d30";
}
// XP2 pending 0x26cb2f0
void GameCore::AI::BehaviorTree::BlackboardData<int>::Reset() {
    /* XP2 assembly
    0x26cb2f0: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x26cb2f7: ret
    */
    throw "TODO: reconstruct 0x26cb2f0";
}
// XP2 pending 0x26ced70
void GameCore::AI::BehaviorTree::BlackboardData<int>::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<int> & readFrom) {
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
    throw "TODO: reconstruct 0x26ced70";
}
// XP2 pending 0x26cd950
void GameCore::AI::BehaviorTree::BlackboardData<int>::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<int> & writeTo) {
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
    throw "TODO: reconstruct 0x26cd950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<unsigned int>
// XP2 pending 0x26f0970
void GameCore::AI::BehaviorTree::BlackboardData<unsigned int>::Uninitialize(int nextUnused) {
    /* XP2 assembly
    0x26f0970: mov    DWORD PTR [rdi+0x4],esi
    0x26f0973: ret
    */
    throw "TODO: reconstruct 0x26f0970";
}
// XP2 pending 0x26f0960
int GameCore::AI::BehaviorTree::BlackboardData<unsigned int>::NextUnused() const {
    /* XP2 assembly
    0x26f0960: mov    eax,DWORD PTR [rdi+0x4]
    0x26f0963: ret
    */
    throw "TODO: reconstruct 0x26f0960";
}
// XP2 pending 0x26dcbe0
unsigned int & GameCore::AI::BehaviorTree::BlackboardData<unsigned int>::Data() {
    /* XP2 assembly
    0x26dcbe0: mov    rax,rdi
    0x26dcbe3: ret
    */
    throw "TODO: reconstruct 0x26dcbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >
// XP2 pending 0x26c4db0
GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4db0: jmp    1ef7200 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4db0";
}
// XP2 pending 0x26e7510
GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > &) {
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
    throw "TODO: reconstruct 0x26e7510";
}
// XP2 pending 0x26c4cd0
GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::BlackboardVector() {
    /* XP2 assembly
    0x26c4cd0: push   rbx
    0x26c4cd1: mov    rbx,rdi
    0x26c4cd4: call   1f96b10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4cd9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4ce0: pop    rbx
    0x26c4ce1: ret
    */
    throw "TODO: reconstruct 0x26c4cd0";
}
// XP2 pending 0x26e3f20
FixedPointT<8> & GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::operator[](int index) {
    /* XP2 assembly
    0x26e3f20: push   rax
    0x26e3f21: movsxd rsi,esi
    0x26e3f24: call   1f27750 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f29: mov    rdi,rax
    0x26e3f2c: pop    rax
    0x26e3f2d: jmp    1e9fea0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3f20";
}
// XP2 pending 0x26e2b40
const FixedPointT<8> & GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::operator[](int index) const {
    /* XP2 assembly
    0x26e2b40: push   rax
    0x26e2b41: movsxd rsi,esi
    0x26e2b44: call   1ecf830 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2b49: mov    rdi,rax
    0x26e2b4c: pop    rax
    0x26e2b4d: jmp    1e61d40 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >::Data() const@plt>
    */
    throw "TODO: reconstruct 0x26e2b40";
}
// XP2 pending 0x26c4ef0
void GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ef0: jmp    1f7b830 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4ef0";
}
// XP2 pending 0x26c5040
void GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::clear() {
    /* XP2 assembly
    0x26c5040: push   rbx
    0x26c5041: mov    rbx,rdi
    0x26c5044: call   1f68ee0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5049: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5050: pop    rbx
    0x26c5051: ret
    */
    throw "TODO: reconstruct 0x26c5040";
}
// XP2 pending 0x26c58a0
FixedPointT<8> & GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::emplace() {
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
    throw "TODO: reconstruct 0x26c58a0";
}
// XP2 pending 0x26e2ac0
int GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::emplace(const FixedPointT<8> & val) {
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
    throw "TODO: reconstruct 0x26e2ac0";
}
// XP2 pending 0x26cf8a0
void GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & readFrom) {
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
    throw "TODO: reconstruct 0x26cf8a0";
}
// XP2 pending 0x26cdfd0
void GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & writeTo) {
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
    throw "TODO: reconstruct 0x26cdfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>
// XP2 pending 0x26c4df0
GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4df0: jmp    1e95c30 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4df0";
}
// XP2 pending 0x26e7450
GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> &) {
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
    throw "TODO: reconstruct 0x26e7450";
}
// XP2 pending 0x26c4c50
GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c50: push   rbx
    0x26c4c51: mov    rbx,rdi
    0x26c4c54: call   1ee25e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c59: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c60: pop    rbx
    0x26c4c61: ret
    */
    throw "TODO: reconstruct 0x26c4c50";
}
// XP2 pending 0x26e3f60
GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::operator[](int index) {
    /* XP2 assembly
    0x26e3f60: push   rax
    0x26e3f61: movsxd rsi,esi
    0x26e3f64: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f69: mov    rdi,rax
    0x26e3f6c: pop    rax
    0x26e3f6d: jmp    1f9d5f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3f60";
}
// XP2 pending 0x26e27c0
const GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::operator[](int index) const {
    /* XP2 assembly
    0x26e27c0: push   rax
    0x26e27c1: movsxd rsi,esi
    0x26e27c4: call   1ef5520 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e27c9: mov    rdi,rax
    0x26e27cc: pop    rax
    0x26e27cd: jmp    1f8c1d0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data() const@plt>
    */
    throw "TODO: reconstruct 0x26e27c0";
}
// XP2 pending 0x26d5100
GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::at(int index) {
    /* XP2 assembly
    0x26d5100: push   rax
    0x26d5101: movsxd rsi,esi
    0x26d5104: call   1e9b6c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d5109: mov    rdi,rax
    0x26d510c: pop    rax
    0x26d510d: jmp    1f9d5f0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d5100";
}
// XP2 pending 0x26d50f0
size_t GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::size() const {
    /* XP2 assembly
    0x26d50f0: push   rax
    0x26d50f1: call   1e29ed0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d50f6: mov    eax,eax
    0x26d50f8: pop    rcx
    0x26d50f9: ret
    */
    throw "TODO: reconstruct 0x26d50f0";
}
// XP2 pending 0x26c4eb0
void GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4eb0: jmp    1fb0740 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4eb0";
}
// XP2 pending 0x26c4fc0
void GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::clear() {
    /* XP2 assembly
    0x26c4fc0: push   rbx
    0x26c4fc1: mov    rbx,rdi
    0x26c4fc4: call   1f36dc0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4fc9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4fd0: pop    rbx
    0x26c4fd1: ret
    */
    throw "TODO: reconstruct 0x26c4fc0";
}
// XP2 pending 0x26c55c0
GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::emplace() {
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
    throw "TODO: reconstruct 0x26c55c0";
}
// XP2 pending 0x26e2740
int GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::emplace(const GameCore::PlotCoord & val) {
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
    throw "TODO: reconstruct 0x26e2740";
}
// XP2 pending 0x26f0650
void GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0650";
}
// XP2 pending 0x26cef80
void GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & readFrom) {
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
    throw "TODO: reconstruct 0x26cef80";
}
// XP2 pending 0x26cdad0
void GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & writeTo) {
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
    throw "TODO: reconstruct 0x26cdad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x26c4de0
GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4de0: jmp    1ea66e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4de0";
}
// XP2 pending 0x26e7480
GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > &) {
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
    throw "TODO: reconstruct 0x26e7480";
}
// XP2 pending 0x26c4c70
GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::BlackboardVector() {
    /* XP2 assembly
    0x26c4c70: push   rbx
    0x26c4c71: mov    rbx,rdi
    0x26c4c74: call   1e89db0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c79: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c80: pop    rbx
    0x26c4c81: ret
    */
    throw "TODO: reconstruct 0x26c4c70";
}
// XP2 pending 0x26e3f80
String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::operator[](int index) {
    /* XP2 assembly
    0x26e3f80: push   rax
    0x26e3f81: movsxd rsi,esi
    0x26e3f84: call   1eea310 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f89: mov    rdi,rax
    0x26e3f8c: pop    rax
    0x26e3f8d: jmp    1ef5e30 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3f80";
}
// XP2 pending 0x26e28a0
const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::operator[](int index) const {
    /* XP2 assembly
    0x26e28a0: push   rax
    0x26e28a1: movsxd rsi,esi
    0x26e28a4: call   1f12550 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e28a9: mov    rdi,rax
    0x26e28ac: pop    rax
    0x26e28ad: jmp    1f46e80 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Data() const@plt>
    */
    throw "TODO: reconstruct 0x26e28a0";
}
// XP2 pending 0x26c4ec0
void GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ec0: jmp    1f28ad0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4ec0";
}
// XP2 pending 0x26c4fe0
void GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::clear() {
    /* XP2 assembly
    0x26c4fe0: push   rbx
    0x26c4fe1: mov    rbx,rdi
    0x26c4fe4: call   1e95f50 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4fe9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4ff0: pop    rbx
    0x26c4ff1: ret
    */
    throw "TODO: reconstruct 0x26c4fe0";
}
// XP2 pending 0x26c5630
String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::emplace() {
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
    throw "TODO: reconstruct 0x26c5630";
}
// XP2 pending 0x26e2820
int GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::emplace(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & val) {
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
    throw "TODO: reconstruct 0x26e2820";
}
// XP2 pending 0x26cf140
void GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & readFrom) {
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
    throw "TODO: reconstruct 0x26cf140";
}
// XP2 pending 0x26cdc10
void GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & writeTo) {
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
    throw "TODO: reconstruct 0x26cdc10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c4e20
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e20: jmp    1eb6d70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4e20";
}
// XP2 pending 0x26e73c0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26e73c0";
}
// XP2 pending 0x26c4bf0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardVector() {
    /* XP2 assembly
    0x26c4bf0: push   rbx
    0x26c4bf1: mov    rbx,rdi
    0x26c4bf4: call   1ed57c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4bf9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c00: pop    rbx
    0x26c4c01: ret
    */
    throw "TODO: reconstruct 0x26c4bf0";
}
// XP2 pending 0x26e3ee0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) {
    /* XP2 assembly
    0x26e3ee0: push   rax
    0x26e3ee1: movsxd rsi,esi
    0x26e3ee4: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3ee9: mov    rdi,rax
    0x26e3eec: pop    rax
    0x26e3eed: jmp    1fae110 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3ee0";
}
// XP2 pending 0x26e2520
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) const {
    /* XP2 assembly
    0x26e2520: push   rax
    0x26e2521: movsxd rsi,esi
    0x26e2524: call   1eaf9c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2529: mov    rdi,rax
    0x26e252c: call   1e753b0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2531: pop    rcx
    0x26e2532: ret
    */
    throw "TODO: reconstruct 0x26e2520";
}
// XP2 pending 0x26d7e60
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d7e60: push   rax
    0x26d7e61: movsxd rsi,esi
    0x26d7e64: call   1f1dcf0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d7e69: mov    rdi,rax
    0x26d7e6c: pop    rax
    0x26d7e6d: jmp    1fae110 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d7e60";
}
// XP2 pending 0x26d7e50
size_t GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d7e50: push   rax
    0x26d7e51: call   1f09820 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d7e56: mov    eax,eax
    0x26d7e58: pop    rcx
    0x26d7e59: ret
    */
    throw "TODO: reconstruct 0x26d7e50";
}
// XP2 pending 0x26c4e80
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e80: jmp    1eaf680 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4e80";
}
// XP2 pending 0x26c4f60
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::clear() {
    /* XP2 assembly
    0x26c4f60: push   rbx
    0x26c4f61: mov    rbx,rdi
    0x26c4f64: call   1f0bfc0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f69: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f70: pop    rbx
    0x26c4f71: ret
    */
    throw "TODO: reconstruct 0x26c4f60";
}
// XP2 pending 0x26c5480
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace() {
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
    throw "TODO: reconstruct 0x26c5480";
}
// XP2 pending 0x26e24a0
int GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & val) {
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
    throw "TODO: reconstruct 0x26e24a0";
}
// XP2 pending 0x26f07f0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f07f0";
}
// XP2 pending 0x26ce930
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26ce930";
}
// XP2 pending 0x26cd710
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cd710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c4d90
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4d90: jmp    1ef04f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4d90";
}
// XP2 pending 0x26e7570
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26e7570";
}
// XP2 pending 0x26c4d10
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardVector() {
    /* XP2 assembly
    0x26c4d10: push   rbx
    0x26c4d11: mov    rbx,rdi
    0x26c4d14: call   1e89be0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4d19: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4d20: pop    rbx
    0x26c4d21: ret
    */
    throw "TODO: reconstruct 0x26c4d10";
}
// XP2 pending 0x26e3fe0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) {
    /* XP2 assembly
    0x26e3fe0: push   rax
    0x26e3fe1: movsxd rsi,esi
    0x26e3fe4: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3fe9: mov    rdi,rax
    0x26e3fec: pop    rax
    0x26e3fed: jmp    1f36680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3fe0";
}
// XP2 pending 0x26e2d00
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) const {
    /* XP2 assembly
    0x26e2d00: push   rax
    0x26e2d01: movsxd rsi,esi
    0x26e2d04: call   1e17680 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2d09: mov    rdi,rax
    0x26e2d0c: call   1e67900 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2d11: pop    rcx
    0x26e2d12: ret
    */
    throw "TODO: reconstruct 0x26e2d00";
}
// XP2 pending 0x26dcc40
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26dcc40: push   rax
    0x26dcc41: movsxd rsi,esi
    0x26dcc44: call   1f90f70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcc49: mov    rdi,rax
    0x26dcc4c: pop    rax
    0x26dcc4d: jmp    1f36680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26dcc40";
}
// XP2 pending 0x26dcc30
size_t GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26dcc30: push   rax
    0x26dcc31: call   1e108e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcc36: mov    eax,eax
    0x26dcc38: pop    rcx
    0x26dcc39: ret
    */
    throw "TODO: reconstruct 0x26dcc30";
}
// XP2 pending 0x26c4f10
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4f10: jmp    1e898e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4f10";
}
// XP2 pending 0x26c5080
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::clear() {
    /* XP2 assembly
    0x26c5080: push   rbx
    0x26c5081: mov    rbx,rdi
    0x26c5084: call   1f13df0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5089: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5090: pop    rbx
    0x26c5091: ret
    */
    throw "TODO: reconstruct 0x26c5080";
}
// XP2 pending 0x26c5ab0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace() {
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
    throw "TODO: reconstruct 0x26c5ab0";
}
// XP2 pending 0x26e2c80
int GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & val) {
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
    throw "TODO: reconstruct 0x26e2c80";
}
// XP2 pending 0x26f09e0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f09e0";
}
// XP2 pending 0x26cfd30
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cfd30";
}
// XP2 pending 0x26ce250
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26ce250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c4da0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4da0: jmp    1f400a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4da0";
}
// XP2 pending 0x26e7540
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26e7540";
}
// XP2 pending 0x26c4cf0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardVector() {
    /* XP2 assembly
    0x26c4cf0: push   rbx
    0x26c4cf1: mov    rbx,rdi
    0x26c4cf4: call   1ed1c40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4cf9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4d00: pop    rbx
    0x26c4d01: ret
    */
    throw "TODO: reconstruct 0x26c4cf0";
}
// XP2 pending 0x26e3fc0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) {
    /* XP2 assembly
    0x26e3fc0: push   rax
    0x26e3fc1: movsxd rsi,esi
    0x26e3fc4: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3fc9: mov    rdi,rax
    0x26e3fcc: pop    rax
    0x26e3fcd: jmp    1f3fb30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3fc0";
}
// XP2 pending 0x26e2c20
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) const {
    /* XP2 assembly
    0x26e2c20: push   rax
    0x26e2c21: movsxd rsi,esi
    0x26e2c24: call   1ea9320 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2c29: mov    rdi,rax
    0x26e2c2c: call   1f59680 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2c31: pop    rcx
    0x26e2c32: ret
    */
    throw "TODO: reconstruct 0x26e2c20";
}
// XP2 pending 0x26d5130
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d5130: push   rax
    0x26d5131: movsxd rsi,esi
    0x26d5134: call   1f1fae0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d5139: mov    rdi,rax
    0x26d513c: pop    rax
    0x26d513d: jmp    1f3fb30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d5130";
}
// XP2 pending 0x26d5120
size_t GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d5120: push   rax
    0x26d5121: call   1e4e610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5126: mov    eax,eax
    0x26d5128: pop    rcx
    0x26d5129: ret
    */
    throw "TODO: reconstruct 0x26d5120";
}
// XP2 pending 0x26c4f00
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4f00: jmp    1e66b00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4f00";
}
// XP2 pending 0x26c5060
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::clear() {
    /* XP2 assembly
    0x26c5060: push   rbx
    0x26c5061: mov    rbx,rdi
    0x26c5064: call   1e86710 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5069: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5070: pop    rbx
    0x26c5071: ret
    */
    throw "TODO: reconstruct 0x26c5060";
}
// XP2 pending 0x26c59a0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace() {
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
    throw "TODO: reconstruct 0x26c59a0";
}
// XP2 pending 0x26e2ba0
int GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & val) {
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
    throw "TODO: reconstruct 0x26e2ba0";
}
// XP2 pending 0x26f08b0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f08b0";
}
// XP2 pending 0x26cfa60
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cfa60";
}
// XP2 pending 0x26ce110
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26ce110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c4dd0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4dd0: jmp    1ef7860 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4dd0";
}
// XP2 pending 0x26e74b0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26e74b0";
}
// XP2 pending 0x26c4c90
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardVector() {
    /* XP2 assembly
    0x26c4c90: push   rbx
    0x26c4c91: mov    rbx,rdi
    0x26c4c94: call   1ea74f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c99: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4ca0: pop    rbx
    0x26c4ca1: ret
    */
    throw "TODO: reconstruct 0x26c4c90";
}
// XP2 pending 0x26e3fa0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) {
    /* XP2 assembly
    0x26e3fa0: push   rax
    0x26e3fa1: movsxd rsi,esi
    0x26e3fa4: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3fa9: mov    rdi,rax
    0x26e3fac: pop    rax
    0x26e3fad: jmp    1e03b30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3fa0";
}
// XP2 pending 0x26e2980
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) const {
    /* XP2 assembly
    0x26e2980: push   rax
    0x26e2981: movsxd rsi,esi
    0x26e2984: call   1f47660 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2989: mov    rdi,rax
    0x26e298c: call   1e83390 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2991: pop    rcx
    0x26e2992: ret
    */
    throw "TODO: reconstruct 0x26e2980";
}
// XP2 pending 0x26dcb70
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26dcb70: push   rax
    0x26dcb71: movsxd rsi,esi
    0x26dcb74: call   1f0d9d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcb79: mov    rdi,rax
    0x26dcb7c: pop    rax
    0x26dcb7d: jmp    1e03b30 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26dcb70";
}
// XP2 pending 0x26dcb60
size_t GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26dcb60: push   rax
    0x26dcb61: call   1eea8f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcb66: mov    eax,eax
    0x26dcb68: pop    rcx
    0x26dcb69: ret
    */
    throw "TODO: reconstruct 0x26dcb60";
}
// XP2 pending 0x26c4ed0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ed0: jmp    1f8c020 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4ed0";
}
// XP2 pending 0x26c5000
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::clear() {
    /* XP2 assembly
    0x26c5000: push   rbx
    0x26c5001: mov    rbx,rdi
    0x26c5004: call   1e1eca0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5009: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5010: pop    rbx
    0x26c5011: ret
    */
    throw "TODO: reconstruct 0x26c5000";
}
// XP2 pending 0x26c56f0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace() {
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
    throw "TODO: reconstruct 0x26c56f0";
}
// XP2 pending 0x26e2900
int GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & val) {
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
    throw "TODO: reconstruct 0x26e2900";
}
// XP2 pending 0x26f0850
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0850";
}
// XP2 pending 0x26cf300
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cf300";
}
// XP2 pending 0x26cdd50
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cdd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c4e30
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e30: jmp    1f34210 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4e30";
}
// XP2 pending 0x26e7390
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26e7390";
}
// XP2 pending 0x26c4bd0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardVector() {
    /* XP2 assembly
    0x26c4bd0: push   rbx
    0x26c4bd1: mov    rbx,rdi
    0x26c4bd4: call   1f64220 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4bd9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4be0: pop    rbx
    0x26c4be1: ret
    */
    throw "TODO: reconstruct 0x26c4bd0";
}
// XP2 pending 0x26e3ec0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) {
    /* XP2 assembly
    0x26e3ec0: push   rax
    0x26e3ec1: movsxd rsi,esi
    0x26e3ec4: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3ec9: mov    rdi,rax
    0x26e3ecc: pop    rax
    0x26e3ecd: jmp    1ea1e20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3ec0";
}
// XP2 pending 0x26e2440
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) const {
    /* XP2 assembly
    0x26e2440: push   rax
    0x26e2441: movsxd rsi,esi
    0x26e2444: call   1f075c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2449: mov    rdi,rax
    0x26e244c: call   1f63a50 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2451: pop    rcx
    0x26e2452: ret
    */
    throw "TODO: reconstruct 0x26e2440";
}
// XP2 pending 0x26dcc10
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26dcc10: push   rax
    0x26dcc11: movsxd rsi,esi
    0x26dcc14: call   1f2de40 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcc19: mov    rdi,rax
    0x26dcc1c: pop    rax
    0x26dcc1d: jmp    1ea1e20 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26dcc10";
}
// XP2 pending 0x26dcc00
size_t GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26dcc00: push   rax
    0x26dcc01: call   1ecb1a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcc06: mov    eax,eax
    0x26dcc08: pop    rcx
    0x26dcc09: ret
    */
    throw "TODO: reconstruct 0x26dcc00";
}
// XP2 pending 0x26c4e70
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e70: jmp    1ec1f80 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4e70";
}
// XP2 pending 0x26c4f40
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::clear() {
    /* XP2 assembly
    0x26c4f40: push   rbx
    0x26c4f41: mov    rbx,rdi
    0x26c4f44: call   1e0e9c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f49: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f50: pop    rbx
    0x26c4f51: ret
    */
    throw "TODO: reconstruct 0x26c4f40";
}
// XP2 pending 0x26c5370
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace() {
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
    throw "TODO: reconstruct 0x26c5370";
}
// XP2 pending 0x26e23c0
int GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & val) {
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
    throw "TODO: reconstruct 0x26e23c0";
}
// XP2 pending 0x26f0980
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0980";
}
// XP2 pending 0x26ce660
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26ce660";
}
// XP2 pending 0x26cd5d0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cd5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c4e40
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e40: jmp    1f5cd30 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4e40";
}
// XP2 pending 0x26e7360
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26e7360";
}
// XP2 pending 0x26c4bb0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::BlackboardVector() {
    /* XP2 assembly
    0x26c4bb0: push   rbx
    0x26c4bb1: mov    rbx,rdi
    0x26c4bb4: call   1eb7d20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4bb9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4bc0: pop    rbx
    0x26c4bc1: ret
    */
    throw "TODO: reconstruct 0x26c4bb0";
}
// XP2 pending 0x26e3ea0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) {
    /* XP2 assembly
    0x26e3ea0: push   rax
    0x26e3ea1: movsxd rsi,esi
    0x26e3ea4: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3ea9: mov    rdi,rax
    0x26e3eac: pop    rax
    0x26e3ead: jmp    1ecb6d0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3ea0";
}
// XP2 pending 0x26e2360
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) const {
    /* XP2 assembly
    0x26e2360: push   rax
    0x26e2361: movsxd rsi,esi
    0x26e2364: call   1e40890 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2369: mov    rdi,rax
    0x26e236c: call   1ebbfb0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2371: pop    rcx
    0x26e2372: ret
    */
    throw "TODO: reconstruct 0x26e2360";
}
// XP2 pending 0x26d7e00
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d7e00: push   rax
    0x26d7e01: movsxd rsi,esi
    0x26d7e04: call   1eba610 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d7e09: mov    rdi,rax
    0x26d7e0c: pop    rax
    0x26d7e0d: jmp    1ecb6d0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d7e00";
}
// XP2 pending 0x26d7df0
size_t GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d7df0: push   rax
    0x26d7df1: call   1ea6e70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d7df6: mov    eax,eax
    0x26d7df8: pop    rcx
    0x26d7df9: ret
    */
    throw "TODO: reconstruct 0x26d7df0";
}
// XP2 pending 0x26c4e60
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e60: jmp    1f66990 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4e60";
}
// XP2 pending 0x26c4f20
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::clear() {
    /* XP2 assembly
    0x26c4f20: push   rbx
    0x26c4f21: mov    rbx,rdi
    0x26c4f24: call   1e32710 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f29: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f30: pop    rbx
    0x26c4f31: ret
    */
    throw "TODO: reconstruct 0x26c4f20";
}
// XP2 pending 0x26c5260
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace() {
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
    throw "TODO: reconstruct 0x26c5260";
}
// XP2 pending 0x26e22e0
int GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & val) {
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
    throw "TODO: reconstruct 0x26e22e0";
}
// XP2 pending 0x26f0790
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0790";
}
// XP2 pending 0x26ce390
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26ce390";
}
// XP2 pending 0x26cd490
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cd490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26c4dc0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::~BlackboardVector() {
    /* XP2 assembly
    0x26c4dc0: jmp    1ecfb10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4dc0";
}
// XP2 pending 0x26e74e0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &) {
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
    throw "TODO: reconstruct 0x26e74e0";
}
// XP2 pending 0x26c4cb0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::BlackboardVector() {
    /* XP2 assembly
    0x26c4cb0: push   rbx
    0x26c4cb1: mov    rbx,rdi
    0x26c4cb4: call   1e3dea0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4cb9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4cc0: pop    rbx
    0x26c4cc1: ret
    */
    throw "TODO: reconstruct 0x26c4cb0";
}
// XP2 pending 0x26e4000
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) {
    /* XP2 assembly
    0x26e4000: push   rax
    0x26e4001: movsxd rsi,esi
    0x26e4004: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e4009: mov    rdi,rax
    0x26e400c: pop    rax
    0x26e400d: jmp    1e613e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e4000";
}
// XP2 pending 0x26e2a60
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::operator[](int index) const {
    /* XP2 assembly
    0x26e2a60: push   rax
    0x26e2a61: movsxd rsi,esi
    0x26e2a64: call   1f30150 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2a69: mov    rdi,rax
    0x26e2a6c: call   1ebea40 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data() const@plt>
    0x26e2a71: pop    rcx
    0x26e2a72: ret
    */
    throw "TODO: reconstruct 0x26e2a60";
}
// XP2 pending 0x26d3320
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d3320: push   rax
    0x26d3321: movsxd rsi,esi
    0x26d3324: call   1ebc3c0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d3329: mov    rdi,rax
    0x26d332c: pop    rax
    0x26d332d: jmp    1e613e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d3320";
}
// XP2 pending 0x26d3310
size_t GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d3310: push   rax
    0x26d3311: call   1f90230 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3316: mov    eax,eax
    0x26d3318: pop    rcx
    0x26d3319: ret
    */
    throw "TODO: reconstruct 0x26d3310";
}
// XP2 pending 0x26c4ee0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ee0: jmp    1e98100 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4ee0";
}
// XP2 pending 0x26c5020
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::clear() {
    /* XP2 assembly
    0x26c5020: push   rbx
    0x26c5021: mov    rbx,rdi
    0x26c5024: call   1f86470 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c5029: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c5030: pop    rbx
    0x26c5031: ret
    */
    throw "TODO: reconstruct 0x26c5020";
}
// XP2 pending 0x26c5800
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::emplace() {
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
    throw "TODO: reconstruct 0x26c5800";
}
// XP2 pending 0x26e29e0
int GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & val) {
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
    throw "TODO: reconstruct 0x26e29e0";
}
// XP2 pending 0x26f04a0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f04a0";
}
// XP2 pending 0x26cf5d0
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & readFrom) {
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
    throw "TODO: reconstruct 0x26cf5d0";
}
// XP2 pending 0x26cde90
void GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & writeTo) {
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
    throw "TODO: reconstruct 0x26cde90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<bool>
// XP2 pending 0x26c4e00
GameCore::AI::BehaviorTree::BlackboardVector<bool>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e00: jmp    1f4bb10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4e00";
}
// XP2 pending 0x26e7420
GameCore::AI::BehaviorTree::BlackboardVector<bool> & GameCore::AI::BehaviorTree::BlackboardVector<bool>::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<bool> &) {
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
    throw "TODO: reconstruct 0x26e7420";
}
// XP2 pending 0x26c4c30
GameCore::AI::BehaviorTree::BlackboardVector<bool>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c30: push   rbx
    0x26c4c31: mov    rbx,rdi
    0x26c4c34: call   1f612f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c39: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c40: pop    rbx
    0x26c4c41: ret
    */
    throw "TODO: reconstruct 0x26c4c30";
}
// XP2 pending 0x26e3f40
bool & GameCore::AI::BehaviorTree::BlackboardVector<bool>::operator[](int index) {
    /* XP2 assembly
    0x26e3f40: push   rax
    0x26e3f41: movsxd rsi,esi
    0x26e3f44: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f49: mov    rdi,rax
    0x26e3f4c: pop    rax
    0x26e3f4d: jmp    1ed6d00 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3f40";
}
// XP2 pending 0x26e26e0
const bool & GameCore::AI::BehaviorTree::BlackboardVector<bool>::operator[](int index) const {
    /* XP2 assembly
    0x26e26e0: push   rax
    0x26e26e1: movsxd rsi,esi
    0x26e26e4: call   1e1da00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e26e9: mov    rdi,rax
    0x26e26ec: pop    rax
    0x26e26ed: jmp    1f6fe80 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data() const@plt>
    */
    throw "TODO: reconstruct 0x26e26e0";
}
// XP2 pending 0x26d7e30
bool & GameCore::AI::BehaviorTree::BlackboardVector<bool>::at(int index) {
    /* XP2 assembly
    0x26d7e30: push   rax
    0x26d7e31: movsxd rsi,esi
    0x26d7e34: call   1ede590 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d7e39: mov    rdi,rax
    0x26d7e3c: pop    rax
    0x26d7e3d: jmp    1ed6d00 <GameCore::AI::BehaviorTree::BlackboardData<bool>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d7e30";
}
// XP2 pending 0x26d7e20
size_t GameCore::AI::BehaviorTree::BlackboardVector<bool>::size() const {
    /* XP2 assembly
    0x26d7e20: push   rax
    0x26d7e21: call   1ef1d00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d7e26: mov    eax,eax
    0x26d7e28: pop    rcx
    0x26d7e29: ret
    */
    throw "TODO: reconstruct 0x26d7e20";
}
// XP2 pending 0x26c4ea0
void GameCore::AI::BehaviorTree::BlackboardVector<bool>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4ea0: jmp    1eb8320 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4ea0";
}
// XP2 pending 0x26c4fa0
void GameCore::AI::BehaviorTree::BlackboardVector<bool>::clear() {
    /* XP2 assembly
    0x26c4fa0: push   rbx
    0x26c4fa1: mov    rbx,rdi
    0x26c4fa4: call   1ef5190 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4fa9: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4fb0: pop    rbx
    0x26c4fb1: ret
    */
    throw "TODO: reconstruct 0x26c4fa0";
}
// XP2 pending 0x26c5570
bool & GameCore::AI::BehaviorTree::BlackboardVector<bool>::emplace() {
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
    throw "TODO: reconstruct 0x26c5570";
}
// XP2 pending 0x26e2660
int GameCore::AI::BehaviorTree::BlackboardVector<bool>::emplace(const bool & val) {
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
    throw "TODO: reconstruct 0x26e2660";
}
// XP2 pending 0x26f01a0
void GameCore::AI::BehaviorTree::BlackboardVector<bool>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f01a0";
}
// XP2 pending 0x26cedc0
void GameCore::AI::BehaviorTree::BlackboardVector<bool>::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<bool> & readFrom) {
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
    throw "TODO: reconstruct 0x26cedc0";
}
// XP2 pending 0x26cd990
void GameCore::AI::BehaviorTree::BlackboardVector<bool>::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<bool> & writeTo) {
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
    throw "TODO: reconstruct 0x26cd990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> >
// XP2 pending 0x26da290
const FixedPointT<8> & GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> >::at(int index) {
    /* XP2 assembly
    0x26da290: push   rax
    0x26da291: movsxd rsi,esi
    0x26da294: call   1e36a90 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26da299: mov    rdi,rax
    0x26da29c: pop    rax
    0x26da29d: jmp    1f5b6c0 <GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26da290";
}
// XP2 pending 0x26da280
size_t GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> >::size() const {
    /* XP2 assembly
    0x26da280: push   rax
    0x26da281: call   1e37e70 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8u> const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26da286: mov    eax,eax
    0x26da288: pop    rcx
    0x26da289: ret
    */
    throw "TODO: reconstruct 0x26da280";
}
// XP2 pending 0x26f0720
void GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord>
// XP2 pending 0x26b2340
const GameCore::PlotCoord & GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord>::at(int index) {
    /* XP2 assembly
    0x26b2340: push   rax
    0x26b2341: movsxd rsi,esi
    0x26b2344: call   1e44640 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b2349: mov    rdi,rax
    0x26b234c: pop    rax
    0x26b234d: jmp    1f5e3b0 <GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26b2340";
}
// XP2 pending 0x26b2330
size_t GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord>::size() const {
    /* XP2 assembly
    0x26b2330: push   rax
    0x26b2331: call   1f8f600 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2336: mov    eax,eax
    0x26b2338: pop    rcx
    0x26b2339: ret
    */
    throw "TODO: reconstruct 0x26b2330";
}
// XP2 pending 0x26f0350
void GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x26d4600
const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> >::at(int index) {
    /* XP2 assembly
    0x26d4600: push   rax
    0x26d4601: movsxd rsi,esi
    0x26d4604: call   1f9efb0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d4609: mov    rdi,rax
    0x26d460c: pop    rax
    0x26d460d: jmp    1e29f00 <GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d4600";
}
// XP2 pending 0x26d45f0
size_t GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> >::size() const {
    /* XP2 assembly
    0x26d45f0: push   rax
    0x26d45f1: call   1ebda00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d45f6: mov    eax,eax
    0x26d45f8: pop    rcx
    0x26d45f9: ret
    */
    throw "TODO: reconstruct 0x26d45f0";
}
// XP2 pending 0x26f06b0
void GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f06b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1800
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d1800: push   rax
    0x26d1801: movsxd rsi,esi
    0x26d1804: call   1e67620 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1809: mov    rdi,rax
    0x26d180c: pop    rax
    0x26d180d: jmp    1edc5a0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d1800";
}
// XP2 pending 0x26d17f0
size_t GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d17f0: push   rax
    0x26d17f1: call   1f812a0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d17f6: mov    eax,eax
    0x26d17f8: pop    rcx
    0x26d17f9: ret
    */
    throw "TODO: reconstruct 0x26d17f0";
}
// XP2 pending 0x26f0270
void GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1980
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d1980: push   rax
    0x26d1981: movsxd rsi,esi
    0x26d1984: call   1fae6d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1989: mov    rdi,rax
    0x26d198c: pop    rax
    0x26d198d: jmp    1ea36f0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d1980";
}
// XP2 pending 0x26d1970
size_t GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d1970: push   rax
    0x26d1971: call   1e540b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d1976: mov    eax,eax
    0x26d1978: pop    rcx
    0x26d1979: ret
    */
    throw "TODO: reconstruct 0x26d1970";
}
// XP2 pending 0x26f0430
void GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26ddbe0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26ddbe0: push   rax
    0x26ddbe1: movsxd rsi,esi
    0x26ddbe4: call   1f52d50 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26ddbe9: mov    rdi,rax
    0x26ddbec: pop    rax
    0x26ddbed: jmp    1f76db0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26ddbe0";
}
// XP2 pending 0x26ddbd0
size_t GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26ddbd0: push   rax
    0x26ddbd1: call   1f3fb20 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ddbd6: mov    eax,eax
    0x26ddbd8: pop    rcx
    0x26ddbd9: ret
    */
    throw "TODO: reconstruct 0x26ddbd0";
}
// XP2 pending 0x26f0570
void GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1880
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d1880: push   rax
    0x26d1881: movsxd rsi,esi
    0x26d1884: call   1e37ff0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1889: mov    rdi,rax
    0x26d188c: pop    rax
    0x26d188d: jmp    1ebda10 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d1880";
}
// XP2 pending 0x26d1870
size_t GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d1870: push   rax
    0x26d1871: call   1f82010 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d1876: mov    eax,eax
    0x26d1878: pop    rcx
    0x26d1879: ret
    */
    throw "TODO: reconstruct 0x26d1870";
}
// XP2 pending 0x26f02e0
void GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f02e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1900
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d1900: push   rax
    0x26d1901: movsxd rsi,esi
    0x26d1904: call   1fa4220 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1909: mov    rdi,rax
    0x26d190c: pop    rax
    0x26d190d: jmp    1e25ef0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d1900";
}
// XP2 pending 0x26d18f0
size_t GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d18f0: push   rax
    0x26d18f1: call   1ee0f10 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d18f6: mov    eax,eax
    0x26d18f8: pop    rcx
    0x26d18f9: ret
    */
    throw "TODO: reconstruct 0x26d18f0";
}
// XP2 pending 0x26f03c0
void GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f03c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1780
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d1780: push   rax
    0x26d1781: movsxd rsi,esi
    0x26d1784: call   1f8e420 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d1789: mov    rdi,rax
    0x26d178c: pop    rax
    0x26d178d: jmp    1f18dc0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d1780";
}
// XP2 pending 0x26d1770
size_t GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d1770: push   rax
    0x26d1771: call   1ee1510 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d1776: mov    eax,eax
    0x26d1778: pop    rcx
    0x26d1779: ret
    */
    throw "TODO: reconstruct 0x26d1770";
}
// XP2 pending 0x26f0200
void GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d4580
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::at(int index) {
    /* XP2 assembly
    0x26d4580: push   rax
    0x26d4581: movsxd rsi,esi
    0x26d4584: call   1e18850 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d4589: mov    rdi,rax
    0x26d458c: pop    rax
    0x26d458d: jmp    1eca5e0 <GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d4580";
}
// XP2 pending 0x26d4570
size_t GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::size() const {
    /* XP2 assembly
    0x26d4570: push   rax
    0x26d4571: call   1e89570 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d4576: mov    eax,eax
    0x26d4578: pop    rcx
    0x26d4579: ret
    */
    throw "TODO: reconstruct 0x26d4570";
}
// XP2 pending 0x26f0a40
void GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const bool>
// XP2 pending 0x26b37d0
const bool & GameCore::AI::BehaviorTree::BlackboardVector<const bool>::at(int index) {
    /* XP2 assembly
    0x26b37d0: push   rax
    0x26b37d1: movsxd rsi,esi
    0x26b37d4: call   1fae3f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b37d9: mov    rdi,rax
    0x26b37dc: pop    rax
    0x26b37dd: jmp    1ed4640 <GameCore::AI::BehaviorTree::BlackboardData<bool const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26b37d0";
}
// XP2 pending 0x26b37c0
size_t GameCore::AI::BehaviorTree::BlackboardVector<const bool>::size() const {
    /* XP2 assembly
    0x26b37c0: push   rax
    0x26b37c1: call   1e98990 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b37c6: mov    eax,eax
    0x26b37c8: pop    rcx
    0x26b37c9: ret
    */
    throw "TODO: reconstruct 0x26b37c0";
}
// XP2 pending 0x26f0130
void GameCore::AI::BehaviorTree::BlackboardVector<const bool>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const int>
// XP2 pending 0x26b3600
const int & GameCore::AI::BehaviorTree::BlackboardVector<const int>::at(int index) {
    /* XP2 assembly
    0x26b3600: push   rax
    0x26b3601: movsxd rsi,esi
    0x26b3604: call   1f233f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b3609: mov    rdi,rax
    0x26b360c: pop    rax
    0x26b360d: jmp    1ea4da0 <GameCore::AI::BehaviorTree::BlackboardData<int const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26b3600";
}
// XP2 pending 0x26b35f0
size_t GameCore::AI::BehaviorTree::BlackboardVector<const int>::size() const {
    /* XP2 assembly
    0x26b35f0: push   rax
    0x26b35f1: call   1ed3d00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b35f6: mov    eax,eax
    0x26b35f8: pop    rcx
    0x26b35f9: ret
    */
    throw "TODO: reconstruct 0x26b35f0";
}
// XP2 pending 0x26f0500
void GameCore::AI::BehaviorTree::BlackboardVector<const int>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int>
// XP2 pending 0x26ddc60
const unsigned int & GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int>::at(int index) {
    /* XP2 assembly
    0x26ddc60: push   rax
    0x26ddc61: movsxd rsi,esi
    0x26ddc64: call   1e0a4e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26ddc69: mov    rdi,rax
    0x26ddc6c: pop    rax
    0x26ddc6d: jmp    1e43930 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26ddc60";
}
// XP2 pending 0x26ddc50
size_t GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int>::size() const {
    /* XP2 assembly
    0x26ddc50: push   rax
    0x26ddc51: call   1f61c30 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int const>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ddc56: mov    eax,eax
    0x26ddc58: pop    rcx
    0x26ddc59: ret
    */
    throw "TODO: reconstruct 0x26ddc50";
}
// XP2 pending 0x26f05e0
void GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f05e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<int>
// XP2 pending 0x26c4e10
GameCore::AI::BehaviorTree::BlackboardVector<int>::~BlackboardVector() {
    /* XP2 assembly
    0x26c4e10: jmp    1e84570 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4e10";
}
// XP2 pending 0x26e73f0
GameCore::AI::BehaviorTree::BlackboardVector<int> & GameCore::AI::BehaviorTree::BlackboardVector<int>::operator=(const GameCore::AI::BehaviorTree::BlackboardVector<int> &) {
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
    throw "TODO: reconstruct 0x26e73f0";
}
// XP2 pending 0x26c4c10
GameCore::AI::BehaviorTree::BlackboardVector<int>::BlackboardVector() {
    /* XP2 assembly
    0x26c4c10: push   rbx
    0x26c4c11: mov    rbx,rdi
    0x26c4c14: call   1ea63d0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c4c19: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4c20: pop    rbx
    0x26c4c21: ret
    */
    throw "TODO: reconstruct 0x26c4c10";
}
// XP2 pending 0x26e3f00
int & GameCore::AI::BehaviorTree::BlackboardVector<int>::operator[](int index) {
    /* XP2 assembly
    0x26e3f00: push   rax
    0x26e3f01: movsxd rsi,esi
    0x26e3f04: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e3f09: mov    rdi,rax
    0x26e3f0c: pop    rax
    0x26e3f0d: jmp    1e91a00 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26e3f00";
}
// XP2 pending 0x26e2600
const int & GameCore::AI::BehaviorTree::BlackboardVector<int>::operator[](int index) const {
    /* XP2 assembly
    0x26e2600: push   rax
    0x26e2601: movsxd rsi,esi
    0x26e2604: call   1ee83f0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e2609: mov    rdi,rax
    0x26e260c: pop    rax
    0x26e260d: jmp    1e658e0 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data() const@plt>
    */
    throw "TODO: reconstruct 0x26e2600";
}
// XP2 pending 0x26d50d0
int & GameCore::AI::BehaviorTree::BlackboardVector<int>::at(int index) {
    /* XP2 assembly
    0x26d50d0: push   rax
    0x26d50d1: movsxd rsi,esi
    0x26d50d4: call   1e41f00 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26d50d9: mov    rdi,rax
    0x26d50dc: pop    rax
    0x26d50dd: jmp    1e91a00 <GameCore::AI::BehaviorTree::BlackboardData<int>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26d50d0";
}
// XP2 pending 0x26d50c0
size_t GameCore::AI::BehaviorTree::BlackboardVector<int>::size() const {
    /* XP2 assembly
    0x26d50c0: push   rax
    0x26d50c1: call   1f84740 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d50c6: mov    eax,eax
    0x26d50c8: pop    rcx
    0x26d50c9: ret
    */
    throw "TODO: reconstruct 0x26d50c0";
}
// XP2 pending 0x26c4e90
void GameCore::AI::BehaviorTree::BlackboardVector<int>::reserve(size_t num) {
    /* XP2 assembly
    0x26c4e90: jmp    1e1b2e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4e90";
}
// XP2 pending 0x26c4f80
void GameCore::AI::BehaviorTree::BlackboardVector<int>::clear() {
    /* XP2 assembly
    0x26c4f80: push   rbx
    0x26c4f81: mov    rbx,rdi
    0x26c4f84: call   1e69960 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26c4f89: mov    DWORD PTR [rbx+0x18],0xfffffffe
    0x26c4f90: pop    rbx
    0x26c4f91: ret
    */
    throw "TODO: reconstruct 0x26c4f80";
}
// XP2 pending 0x26c5520
int & GameCore::AI::BehaviorTree::BlackboardVector<int>::emplace() {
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
    throw "TODO: reconstruct 0x26c5520";
}
// XP2 pending 0x26e2580
int GameCore::AI::BehaviorTree::BlackboardVector<int>::emplace(const int & val) {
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
    throw "TODO: reconstruct 0x26e2580";
}
// XP2 pending 0x26f00d0
void GameCore::AI::BehaviorTree::BlackboardVector<int>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f00d0";
}
// XP2 pending 0x26cec00
void GameCore::AI::BehaviorTree::BlackboardVector<int>::Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<int> & readFrom) {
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
    throw "TODO: reconstruct 0x26cec00";
}
// XP2 pending 0x26cd850
void GameCore::AI::BehaviorTree::BlackboardVector<int>::Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<int> & writeTo) {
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
    throw "TODO: reconstruct 0x26cd850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>
// XP2 pending 0x26dcba0
unsigned int & GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::at(int index) {
    /* XP2 assembly
    0x26dcba0: push   rax
    0x26dcba1: movsxd rsi,esi
    0x26dcba4: call   1f4b7b0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dcba9: mov    rdi,rax
    0x26dcbac: pop    rax
    0x26dcbad: jmp    1efc5d0 <GameCore::AI::BehaviorTree::BlackboardData<unsigned int>::Data()@plt>
    */
    throw "TODO: reconstruct 0x26dcba0";
}
// XP2 pending 0x26dcb90
size_t GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::size() const {
    /* XP2 assembly
    0x26dcb90: push   rax
    0x26dcb91: call   1e579e0 <Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcb96: mov    eax,eax
    0x26dcb98: pop    rcx
    0x26dcb99: ret
    */
    throw "TODO: reconstruct 0x26dcb90";
}
// XP2 pending 0x26f0910
void GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::free(uint num) {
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
    throw "TODO: reconstruct 0x26f0910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<FixedPointT<8> >
// XP2 pending 0x26e2b70
void GameCore::AI::BehaviorTree::SharedData<FixedPointT<8> >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2b70: mov    QWORD PTR [rdi],rsi
    0x26e2b73: mov    DWORD PTR [rdi+0x8],edx
    0x26e2b76: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2b79: ret
    */
    throw "TODO: reconstruct 0x26e2b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>
// XP2 pending 0x26d4f00
GameCore::PlotCoord * GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get() {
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
    throw "TODO: reconstruct 0x26d4f00";
}
// XP2 pending 0x26d5080
const GameCore::PlotCoord * GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get() const {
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
    throw "TODO: reconstruct 0x26d5080";
}
// XP2 pending 0x26ef310
void GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef310";
}
// XP2 pending 0x26efbc0
void GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efbc0";
}
// XP2 pending 0x26ee5d0
void GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee5d0";
}
// XP2 pending 0x26eece0
void GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Release() {
    /* XP2 assembly
    0x26eece0: mov    rax,rdi
    0x26eece3: mov    rdi,QWORD PTR [rax]
    0x26eece6: test   rdi,rdi
    0x26eece9: je     26eecf3
    0x26eeceb: mov    esi,DWORD PTR [rax+0xc]
    0x26eecee: jmp    1e99410 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::free(unsigned int)@plt>
    0x26eecf3: ret
    */
    throw "TODO: reconstruct 0x26eece0";
}
// XP2 pending 0x26ee370
GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Zero() {
    /* XP2 assembly
    0x26ee370: xor    eax,eax
    0x26ee372: mov    rdx,0xffffffffffffffff
    0x26ee379: ret
    */
    throw "TODO: reconstruct 0x26ee370";
}
// XP2 pending 0x26e27f0
void GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e27f0: mov    QWORD PTR [rdi],rsi
    0x26e27f3: mov    DWORD PTR [rdi+0x8],edx
    0x26e27f6: mov    DWORD PTR [rdi+0xc],ecx
    0x26e27f9: ret
    */
    throw "TODO: reconstruct 0x26e27f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x26e28d0
void GameCore::AI::BehaviorTree::SharedData<String::BasicT<String::BasicStringAlloc, ASCII> >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e28d0: mov    QWORD PTR [rdi],rsi
    0x26e28d3: mov    DWORD PTR [rdi+0x8],edx
    0x26e28d6: mov    DWORD PTR [rdi+0xc],ecx
    0x26e28d9: ret
    */
    throw "TODO: reconstruct 0x26e28d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d7340
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d7340";
}
// XP2 pending 0x26dcae0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26dcae0";
}
// XP2 pending 0x26ef400
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef400";
}
// XP2 pending 0x26efda0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efda0";
}
// XP2 pending 0x26ee650
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee650";
}
// XP2 pending 0x26eed60
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eed60: mov    rax,rdi
    0x26eed63: mov    rdi,QWORD PTR [rax]
    0x26eed66: test   rdi,rdi
    0x26eed69: je     26eed73
    0x26eed6b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed6e: jmp    1f9acb0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eed73: ret
    */
    throw "TODO: reconstruct 0x26eed60";
}
// XP2 pending 0x26ee3f0
GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Zero() {
    /* XP2 assembly
    0x26ee3f0: xor    eax,eax
    0x26ee3f2: mov    rdx,0xffffffffffffffff
    0x26ee3f9: ret
    */
    throw "TODO: reconstruct 0x26ee3f0";
}
// XP2 pending 0x26e2550
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2550: mov    QWORD PTR [rdi],rsi
    0x26e2553: mov    DWORD PTR [rdi+0x8],edx
    0x26e2556: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2559: ret
    */
    throw "TODO: reconstruct 0x26e2550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26dca80
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26dca80";
}
// XP2 pending 0x26f0000
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26f0000";
}
// XP2 pending 0x26ef4f0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef4f0";
}
// XP2 pending 0x26effb0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26effb0";
}
// XP2 pending 0x26ee6f0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee6f0";
}
// XP2 pending 0x26eee00
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eee00: mov    rax,rdi
    0x26eee03: mov    rdi,QWORD PTR [rax]
    0x26eee06: test   rdi,rdi
    0x26eee09: je     26eee13
    0x26eee0b: mov    esi,DWORD PTR [rax+0xc]
    0x26eee0e: jmp    1f09980 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eee13: ret
    */
    throw "TODO: reconstruct 0x26eee00";
}
// XP2 pending 0x26e2d30
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2d30: mov    QWORD PTR [rdi],rsi
    0x26e2d33: mov    DWORD PTR [rdi+0x8],edx
    0x26e2d36: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2d39: ret
    */
    throw "TODO: reconstruct 0x26e2d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d4f40
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d4f40";
}
// XP2 pending 0x26d5020
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26d5020";
}
// XP2 pending 0x26ef460
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef460";
}
// XP2 pending 0x26efe40
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efe40";
}
// XP2 pending 0x26ee690
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee690";
}
// XP2 pending 0x26eeda0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eeda0: mov    rax,rdi
    0x26eeda3: mov    rdi,QWORD PTR [rax]
    0x26eeda6: test   rdi,rdi
    0x26eeda9: je     26eedb3
    0x26eedab: mov    esi,DWORD PTR [rax+0xc]
    0x26eedae: jmp    1ee3a90 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eedb3: ret
    */
    throw "TODO: reconstruct 0x26eeda0";
}
// XP2 pending 0x26ee3c0
GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Zero() {
    /* XP2 assembly
    0x26ee3c0: xor    eax,eax
    0x26ee3c2: mov    rdx,0xffffffffffffffff
    0x26ee3c9: ret
    */
    throw "TODO: reconstruct 0x26ee3c0";
}
// XP2 pending 0x26e2c50
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2c50: mov    QWORD PTR [rdi],rsi
    0x26e2c53: mov    DWORD PTR [rdi+0x8],edx
    0x26e2c56: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2c59: ret
    */
    throw "TODO: reconstruct 0x26e2c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26dc9c0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26dc9c0";
}
// XP2 pending 0x26dcb20
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26dcb20";
}
// XP2 pending 0x26ef430
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef430";
}
// XP2 pending 0x26efdf0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efdf0";
}
// XP2 pending 0x26ee670
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee670";
}
// XP2 pending 0x26eed80
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eed80: mov    rax,rdi
    0x26eed83: mov    rdi,QWORD PTR [rax]
    0x26eed86: test   rdi,rdi
    0x26eed89: je     26eed93
    0x26eed8b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed8e: jmp    1f99200 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eed93: ret
    */
    throw "TODO: reconstruct 0x26eed80";
}
// XP2 pending 0x26e29b0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e29b0: mov    QWORD PTR [rdi],rsi
    0x26e29b3: mov    DWORD PTR [rdi+0x8],edx
    0x26e29b6: mov    DWORD PTR [rdi+0xc],ecx
    0x26e29b9: ret
    */
    throw "TODO: reconstruct 0x26e29b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26dca40
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26dca40";
}
// XP2 pending 0x26eff70
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26eff70";
}
// XP2 pending 0x26ef4c0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef4c0";
}
// XP2 pending 0x26eff20
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26eff20";
}
// XP2 pending 0x26ee6d0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee6d0";
}
// XP2 pending 0x26eede0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eede0: mov    rax,rdi
    0x26eede3: mov    rdi,QWORD PTR [rax]
    0x26eede6: test   rdi,rdi
    0x26eede9: je     26eedf3
    0x26eedeb: mov    esi,DWORD PTR [rax+0xc]
    0x26eedee: jmp    1ead830 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eedf3: ret
    */
    throw "TODO: reconstruct 0x26eede0";
}
// XP2 pending 0x26e2470
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2470: mov    QWORD PTR [rdi],rsi
    0x26e2473: mov    DWORD PTR [rdi+0x8],edx
    0x26e2476: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2479: ret
    */
    throw "TODO: reconstruct 0x26e2470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d7180
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d7180";
}
// XP2 pending 0x26d72e0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26d72e0";
}
// XP2 pending 0x26ef3d0
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef3d0";
}
// XP2 pending 0x26efd50
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efd50";
}
// XP2 pending 0x26ee630
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee630";
}
// XP2 pending 0x26eed40
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eed40: mov    rax,rdi
    0x26eed43: mov    rdi,QWORD PTR [rax]
    0x26eed46: test   rdi,rdi
    0x26eed49: je     26eed53
    0x26eed4b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed4e: jmp    1f07430 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eed53: ret
    */
    throw "TODO: reconstruct 0x26eed40";
}
// XP2 pending 0x26e2390
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2390: mov    QWORD PTR [rdi],rsi
    0x26e2393: mov    DWORD PTR [rdi+0x8],edx
    0x26e2396: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2399: ret
    */
    throw "TODO: reconstruct 0x26e2390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d16c0
Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d16c0";
}
// XP2 pending 0x26db290
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26db290";
}
// XP2 pending 0x26ef250
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef250";
}
// XP2 pending 0x26efa00
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efa00";
}
// XP2 pending 0x26ee550
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee550";
}
// XP2 pending 0x26eec60
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eec60: mov    rax,rdi
    0x26eec63: mov    rdi,QWORD PTR [rax]
    0x26eec66: test   rdi,rdi
    0x26eec69: je     26eec73
    0x26eec6b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec6e: jmp    1ec2000 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::free(unsigned int)@plt>
    0x26eec73: ret
    */
    throw "TODO: reconstruct 0x26eec60";
}
// XP2 pending 0x26e2a90
void GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2a90: mov    QWORD PTR [rdi],rsi
    0x26e2a93: mov    DWORD PTR [rdi+0x8],edx
    0x26e2a96: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2a99: ret
    */
    throw "TODO: reconstruct 0x26e2a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<bool>
// XP2 pending 0x26d71c0
bool * GameCore::AI::BehaviorTree::SharedData<bool>::Get() {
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
    throw "TODO: reconstruct 0x26d71c0";
}
// XP2 pending 0x26ef720
const bool * GameCore::AI::BehaviorTree::SharedData<bool>::Get() const {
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
    throw "TODO: reconstruct 0x26ef720";
}
// XP2 pending 0x26ef0d0
void GameCore::AI::BehaviorTree::SharedData<bool>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef0d0";
}
// XP2 pending 0x26ef6d0
void GameCore::AI::BehaviorTree::SharedData<bool>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef6d0";
}
// XP2 pending 0x26ee470
void GameCore::AI::BehaviorTree::SharedData<bool>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee470";
}
// XP2 pending 0x26eeb80
void GameCore::AI::BehaviorTree::SharedData<bool>::Release() {
    /* XP2 assembly
    0x26eeb80: mov    rax,rdi
    0x26eeb83: mov    rdi,QWORD PTR [rax]
    0x26eeb86: test   rdi,rdi
    0x26eeb89: je     26eeb93
    0x26eeb8b: mov    esi,DWORD PTR [rax+0xc]
    0x26eeb8e: jmp    1ed6200 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::free(unsigned int)@plt>
    0x26eeb93: ret
    */
    throw "TODO: reconstruct 0x26eeb80";
}
// XP2 pending 0x26e2710
void GameCore::AI::BehaviorTree::SharedData<bool>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<bool> * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2710: mov    QWORD PTR [rdi],rsi
    0x26e2713: mov    DWORD PTR [rdi+0x8],edx
    0x26e2716: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2719: ret
    */
    throw "TODO: reconstruct 0x26e2710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >
// XP2 pending 0x26da230
const FixedPointT<8> * GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >::Get() {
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
    throw "TODO: reconstruct 0x26da230";
}
// XP2 pending 0x26efcb0
const FixedPointT<8> * GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >::Get() const {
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
    throw "TODO: reconstruct 0x26efcb0";
}
// XP2 pending 0x26ef370
void GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef370";
}
// XP2 pending 0x26efc60
void GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efc60";
}
// XP2 pending 0x26ee610
void GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee610";
}
// XP2 pending 0x26eed20
void GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >::Release() {
    /* XP2 assembly
    0x26eed20: mov    rax,rdi
    0x26eed23: mov    rdi,QWORD PTR [rax]
    0x26eed26: test   rdi,rdi
    0x26eed29: je     26eed33
    0x26eed2b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed2e: jmp    1e58780 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> const>::free(unsigned int)@plt>
    0x26eed33: ret
    */
    throw "TODO: reconstruct 0x26eed20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>
// XP2 pending 0x26b2270
const GameCore::PlotCoord * GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>::Get() {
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
    throw "TODO: reconstruct 0x26b2270";
}
// XP2 pending 0x26b22b0
const GameCore::PlotCoord * GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>::Get() const {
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
    throw "TODO: reconstruct 0x26b22b0";
}
// XP2 pending 0x26ef190
void GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef190";
}
// XP2 pending 0x26ef890
void GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef890";
}
// XP2 pending 0x26ee4f0
void GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee4f0";
}
// XP2 pending 0x26eec00
void GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>::Release() {
    /* XP2 assembly
    0x26eec00: mov    rax,rdi
    0x26eec03: mov    rdi,QWORD PTR [rax]
    0x26eec06: test   rdi,rdi
    0x26eec09: je     26eec13
    0x26eec0b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec0e: jmp    1e2f700 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord const>::free(unsigned int)@plt>
    0x26eec13: ret
    */
    throw "TODO: reconstruct 0x26eec00";
}
// XP2 pending 0x26ee2b0
GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>::Zero() {
    /* XP2 assembly
    0x26ee2b0: xor    eax,eax
    0x26ee2b2: mov    rdx,0xffffffffffffffff
    0x26ee2b9: ret
    */
    throw "TODO: reconstruct 0x26ee2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x26d4450
const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Get() {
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
    throw "TODO: reconstruct 0x26d4450";
}
// XP2 pending 0x26d7680
const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Get() const {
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
    throw "TODO: reconstruct 0x26d7680";
}
// XP2 pending 0x26ef340
void GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef340";
}
// XP2 pending 0x26efc10
void GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efc10";
}
// XP2 pending 0x26ee5f0
void GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee5f0";
}
// XP2 pending 0x26eed00
void GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Release() {
    /* XP2 assembly
    0x26eed00: mov    rax,rdi
    0x26eed03: mov    rdi,QWORD PTR [rax]
    0x26eed06: test   rdi,rdi
    0x26eed09: je     26eed13
    0x26eed0b: mov    esi,DWORD PTR [rax+0xc]
    0x26eed0e: jmp    1ecac20 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::free(unsigned int)@plt>
    0x26eed13: ret
    */
    throw "TODO: reconstruct 0x26eed00";
}
// XP2 pending 0x26ee120
GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >::Zero() {
    /* XP2 assembly
    0x26ee120: xor    eax,eax
    0x26ee122: mov    rdx,0xffffffffffffffff
    0x26ee129: ret
    */
    throw "TODO: reconstruct 0x26ee120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d12b0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d12b0";
}
// XP2 pending 0x26d4fe0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26d4fe0";
}
// XP2 pending 0x26ef130
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef130";
}
// XP2 pending 0x26ef7f0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef7f0";
}
// XP2 pending 0x26ee4b0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee4b0";
}
// XP2 pending 0x26eebc0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eebc0: mov    rax,rdi
    0x26eebc3: mov    rdi,QWORD PTR [rax]
    0x26eebc6: test   rdi,rdi
    0x26eebc9: je     26eebd3
    0x26eebcb: mov    esi,DWORD PTR [rax+0xc]
    0x26eebce: jmp    1f58fe0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eebd3: ret
    */
    throw "TODO: reconstruct 0x26eebc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1370
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d1370";
}
// XP2 pending 0x26ef9c0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26ef9c0";
}
// XP2 pending 0x26ef220
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef220";
}
// XP2 pending 0x26ef970
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef970";
}
// XP2 pending 0x26ee530
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee530";
}
// XP2 pending 0x26eec40
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eec40: mov    rax,rdi
    0x26eec43: mov    rdi,QWORD PTR [rax]
    0x26eec46: test   rdi,rdi
    0x26eec49: je     26eec53
    0x26eec4b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec4e: jmp    1ec37f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eec53: ret
    */
    throw "TODO: reconstruct 0x26eec40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26dda40
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26dda40";
}
// XP2 pending 0x26efaf0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26efaf0";
}
// XP2 pending 0x26ef2b0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef2b0";
}
// XP2 pending 0x26efaa0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efaa0";
}
// XP2 pending 0x26ee590
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee590";
}
// XP2 pending 0x26eeca0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eeca0: mov    rax,rdi
    0x26eeca3: mov    rdi,QWORD PTR [rax]
    0x26eeca6: test   rdi,rdi
    0x26eeca9: je     26eecb3
    0x26eecab: mov    esi,DWORD PTR [rax+0xc]
    0x26eecae: jmp    1f7de80 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eecb3: ret
    */
    throw "TODO: reconstruct 0x26eeca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d12f0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d12f0";
}
// XP2 pending 0x26deb80
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26deb80";
}
// XP2 pending 0x26ef160
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef160";
}
// XP2 pending 0x26ef840
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef840";
}
// XP2 pending 0x26ee4d0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee4d0";
}
// XP2 pending 0x26eebe0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eebe0: mov    rax,rdi
    0x26eebe3: mov    rdi,QWORD PTR [rax]
    0x26eebe6: test   rdi,rdi
    0x26eebe9: je     26eebf3
    0x26eebeb: mov    esi,DWORD PTR [rax+0xc]
    0x26eebee: jmp    1f4dcc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eebf3: ret
    */
    throw "TODO: reconstruct 0x26eebe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1330
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d1330";
}
// XP2 pending 0x26ef930
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26ef930";
}
// XP2 pending 0x26ef1c0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef1c0";
}
// XP2 pending 0x26ef8e0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef8e0";
}
// XP2 pending 0x26ee510
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee510";
}
// XP2 pending 0x26eec20
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eec20: mov    rax,rdi
    0x26eec23: mov    rdi,QWORD PTR [rax]
    0x26eec26: test   rdi,rdi
    0x26eec29: je     26eec33
    0x26eec2b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec2e: jmp    1fa9110 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eec33: ret
    */
    throw "TODO: reconstruct 0x26eec20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d1270
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d1270";
}
// XP2 pending 0x26ef7b0
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26ef7b0";
}
// XP2 pending 0x26ef100
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef100";
}
// XP2 pending 0x26ef760
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef760";
}
// XP2 pending 0x26ee490
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee490";
}
// XP2 pending 0x26eeba0
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eeba0: mov    rax,rdi
    0x26eeba3: mov    rdi,QWORD PTR [rax]
    0x26eeba6: test   rdi,rdi
    0x26eeba9: je     26eebb3
    0x26eebab: mov    esi,DWORD PTR [rax+0xc]
    0x26eebae: jmp    1e872c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eebb3: ret
    */
    throw "TODO: reconstruct 0x26eeba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
// XP2 pending 0x26d4410
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Get() {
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
    throw "TODO: reconstruct 0x26d4410";
}
// XP2 pending 0x26f0090
const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Get() const {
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
    throw "TODO: reconstruct 0x26f0090";
}
// XP2 pending 0x26ef520
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef520";
}
// XP2 pending 0x26f0040
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26f0040";
}
// XP2 pending 0x26ee710
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee710";
}
// XP2 pending 0x26eee20
void GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >::Release() {
    /* XP2 assembly
    0x26eee20: mov    rax,rdi
    0x26eee23: mov    rdi,QWORD PTR [rax]
    0x26eee26: test   rdi,rdi
    0x26eee29: je     26eee33
    0x26eee2b: mov    esi,DWORD PTR [rax+0xc]
    0x26eee2e: jmp    1e208a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::free(unsigned int)@plt>
    0x26eee33: ret
    */
    throw "TODO: reconstruct 0x26eee20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const bool>
// XP2 pending 0x26b3420
const bool * GameCore::AI::BehaviorTree::SharedData<const bool>::Get() {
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
    throw "TODO: reconstruct 0x26b3420";
}
// XP2 pending 0x26b35a0
const bool * GameCore::AI::BehaviorTree::SharedData<const bool>::Get() const {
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
    throw "TODO: reconstruct 0x26b35a0";
}
// XP2 pending 0x26ef1f0
void GameCore::AI::BehaviorTree::SharedData<const bool>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef1f0";
}
// XP2 pending 0x26ef680
void GameCore::AI::BehaviorTree::SharedData<const bool>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef680";
}
// XP2 pending 0x26ee450
void GameCore::AI::BehaviorTree::SharedData<const bool>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee450";
}
// XP2 pending 0x26eeb60
void GameCore::AI::BehaviorTree::SharedData<const bool>::Release() {
    /* XP2 assembly
    0x26eeb60: mov    rax,rdi
    0x26eeb63: mov    rdi,QWORD PTR [rax]
    0x26eeb66: test   rdi,rdi
    0x26eeb69: je     26eeb73
    0x26eeb6b: mov    esi,DWORD PTR [rax+0xc]
    0x26eeb6e: jmp    1e98830 <GameCore::AI::BehaviorTree::BlackboardVector<bool const>::free(unsigned int)@plt>
    0x26eeb73: ret
    */
    throw "TODO: reconstruct 0x26eeb60";
}
// XP2 pending 0x26eded0
GameCore::AI::BehaviorTree::SharedData<const bool> GameCore::AI::BehaviorTree::SharedData<const bool>::Zero() {
    /* XP2 assembly
    0x26eded0: xor    eax,eax
    0x26eded2: mov    rdx,0xffffffffffffffff
    0x26eded9: ret
    */
    throw "TODO: reconstruct 0x26eded0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const int>
// XP2 pending 0x26b33e0
const int * GameCore::AI::BehaviorTree::SharedData<const int>::Get() {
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
    throw "TODO: reconstruct 0x26b33e0";
}
// XP2 pending 0x26b3190
const int * GameCore::AI::BehaviorTree::SharedData<const int>::Get() const {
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
    throw "TODO: reconstruct 0x26b3190";
}
// XP2 pending 0x26ef280
void GameCore::AI::BehaviorTree::SharedData<const int>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef280";
}
// XP2 pending 0x26efa50
void GameCore::AI::BehaviorTree::SharedData<const int>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efa50";
}
// XP2 pending 0x26ee570
void GameCore::AI::BehaviorTree::SharedData<const int>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee570";
}
// XP2 pending 0x26eec80
void GameCore::AI::BehaviorTree::SharedData<const int>::Release() {
    /* XP2 assembly
    0x26eec80: mov    rax,rdi
    0x26eec83: mov    rdi,QWORD PTR [rax]
    0x26eec86: test   rdi,rdi
    0x26eec89: je     26eec93
    0x26eec8b: mov    esi,DWORD PTR [rax+0xc]
    0x26eec8e: jmp    1e36fb0 <GameCore::AI::BehaviorTree::BlackboardVector<int const>::free(unsigned int)@plt>
    0x26eec93: ret
    */
    throw "TODO: reconstruct 0x26eec80";
}
// XP2 pending 0x26ee150
GameCore::AI::BehaviorTree::SharedData<const int> GameCore::AI::BehaviorTree::SharedData<const int>::Zero() {
    /* XP2 assembly
    0x26ee150: xor    eax,eax
    0x26ee152: mov    rdx,0xffffffffffffffff
    0x26ee159: ret
    */
    throw "TODO: reconstruct 0x26ee150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const unsigned int>
// XP2 pending 0x26dda80
const unsigned int * GameCore::AI::BehaviorTree::SharedData<const unsigned int>::Get() {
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
    throw "TODO: reconstruct 0x26dda80";
}
// XP2 pending 0x26efb80
const unsigned int * GameCore::AI::BehaviorTree::SharedData<const unsigned int>::Get() const {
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
    throw "TODO: reconstruct 0x26efb80";
}
// XP2 pending 0x26ef2e0
void GameCore::AI::BehaviorTree::SharedData<const unsigned int>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef2e0";
}
// XP2 pending 0x26efb30
void GameCore::AI::BehaviorTree::SharedData<const unsigned int>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efb30";
}
// XP2 pending 0x26ee5b0
void GameCore::AI::BehaviorTree::SharedData<const unsigned int>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee5b0";
}
// XP2 pending 0x26eecc0
void GameCore::AI::BehaviorTree::SharedData<const unsigned int>::Release() {
    /* XP2 assembly
    0x26eecc0: mov    rax,rdi
    0x26eecc3: mov    rdi,QWORD PTR [rax]
    0x26eecc6: test   rdi,rdi
    0x26eecc9: je     26eecd3
    0x26eeccb: mov    esi,DWORD PTR [rax+0xc]
    0x26eecce: jmp    1ed9190 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int const>::free(unsigned int)@plt>
    0x26eecd3: ret
    */
    throw "TODO: reconstruct 0x26eecc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<int>
// XP2 pending 0x26d4ea0
int * GameCore::AI::BehaviorTree::SharedData<int>::Get() {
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
    throw "TODO: reconstruct 0x26d4ea0";
}
// XP2 pending 0x26d75e0
const int * GameCore::AI::BehaviorTree::SharedData<int>::Get() const {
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
    throw "TODO: reconstruct 0x26d75e0";
}
// XP2 pending 0x26ef0a0
void GameCore::AI::BehaviorTree::SharedData<int>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef0a0";
}
// XP2 pending 0x26ef630
void GameCore::AI::BehaviorTree::SharedData<int>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26ef630";
}
// XP2 pending 0x26ee430
void GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee430";
}
// XP2 pending 0x26eeb40
void GameCore::AI::BehaviorTree::SharedData<int>::Release() {
    /* XP2 assembly
    0x26eeb40: mov    rax,rdi
    0x26eeb43: mov    rdi,QWORD PTR [rax]
    0x26eeb46: test   rdi,rdi
    0x26eeb49: je     26eeb53
    0x26eeb4b: mov    esi,DWORD PTR [rax+0xc]
    0x26eeb4e: jmp    1edb390 <GameCore::AI::BehaviorTree::BlackboardVector<int>::free(unsigned int)@plt>
    0x26eeb53: ret
    */
    throw "TODO: reconstruct 0x26eeb40";
}
// XP2 pending 0x26ee420
GameCore::AI::BehaviorTree::SharedData<int> GameCore::AI::BehaviorTree::SharedData<int>::Zero() {
    /* XP2 assembly
    0x26ee420: xor    eax,eax
    0x26ee422: mov    rdx,0xffffffffffffffff
    0x26ee429: ret
    */
    throw "TODO: reconstruct 0x26ee420";
}
// XP2 pending 0x26e2630
void GameCore::AI::BehaviorTree::SharedData<int>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<int> * vec, int dataType, uint index) {
    /* XP2 assembly
    0x26e2630: mov    QWORD PTR [rdi],rsi
    0x26e2633: mov    DWORD PTR [rdi+0x8],edx
    0x26e2636: mov    DWORD PTR [rdi+0xc],ecx
    0x26e2639: ret
    */
    throw "TODO: reconstruct 0x26e2630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<unsigned int>
// XP2 pending 0x26dca00
unsigned int * GameCore::AI::BehaviorTree::SharedData<unsigned int>::Get() {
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
    throw "TODO: reconstruct 0x26dca00";
}
// XP2 pending 0x26efee0
const unsigned int * GameCore::AI::BehaviorTree::SharedData<unsigned int>::Get() const {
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
    throw "TODO: reconstruct 0x26efee0";
}
// XP2 pending 0x26ef490
void GameCore::AI::BehaviorTree::SharedData<unsigned int>::Read(Serialization::IStream & stream) {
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
    throw "TODO: reconstruct 0x26ef490";
}
// XP2 pending 0x26efe90
void GameCore::AI::BehaviorTree::SharedData<unsigned int>::Write(Serialization::OStream & stream) const {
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
    throw "TODO: reconstruct 0x26efe90";
}
// XP2 pending 0x26ee6b0
void GameCore::AI::BehaviorTree::SharedData<unsigned int>::Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard) {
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
    throw "TODO: reconstruct 0x26ee6b0";
}
// XP2 pending 0x26eedc0
void GameCore::AI::BehaviorTree::SharedData<unsigned int>::Release() {
    /* XP2 assembly
    0x26eedc0: mov    rax,rdi
    0x26eedc3: mov    rdi,QWORD PTR [rax]
    0x26eedc6: test   rdi,rdi
    0x26eedc9: je     26eedd3
    0x26eedcb: mov    esi,DWORD PTR [rax+0xc]
    0x26eedce: jmp    1f01430 <GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>::free(unsigned int)@plt>
    0x26eedd3: ret
    */
    throw "TODO: reconstruct 0x26eedc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<void *>
// XP2 pending 0x26eeb20
int GameCore::AI::BehaviorTree::SharedData<void *>::DataType() const {
    /* XP2 assembly
    0x26eeb20: mov    eax,DWORD PTR [rdi+0x8]
    0x26eeb23: ret
    */
    throw "TODO: reconstruct 0x26eeb20";
}
// XP2 pending 0x26eeb30
uint GameCore::AI::BehaviorTree::SharedData<void *>::Index() const {
    /* XP2 assembly
    0x26eeb30: mov    eax,DWORD PTR [rdi+0xc]
    0x26eeb33: ret
    */
    throw "TODO: reconstruct 0x26eeb30";
}
#endif // XP2 scaffold
