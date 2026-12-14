
#if 0 // XP2 scaffold
// GameCore::Optional<FixedPointT<8> >
// XP2 pending 0x2128a60
GameCore::Optional<FixedPointT<8> >::Optional() {
    /* XP2 assembly
    0x2128a60: mov    BYTE PTR [rdi],0x0
    0x2128a63: add    rdi,0x4
    0x2128a67: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2128a60";
}
// XP2 pending 0x2129470
GameCore::Optional<FixedPointT<8> >::Optional(const GameCore::Optional<FixedPointT<8> > & other) {
    /* XP2 assembly
    0x2129470: mov    al,BYTE PTR [rsi]
    0x2129472: mov    BYTE PTR [rdi],al
    0x2129474: add    rdi,0x4
    0x2129478: add    rsi,0x4
    0x212947c: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2129470";
}
// XP2 pending 0x21297b0
GameCore::Optional<FixedPointT<8> >::Optional(GameCore::Optional<FixedPointT<8> > && t) {
    /* XP2 assembly
    0x21297b0: push   r15
    0x21297b2: push   r14
    0x21297b4: push   rbx
    0x21297b5: mov    r14,rsi
    0x21297b8: mov    rbx,rdi
    0x21297bb: mov    BYTE PTR [rbx],0x0
    0x21297be: lea    r15,[rbx+0x4]
    0x21297c2: mov    rdi,r15
    0x21297c5: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x21297ca: mov    al,BYTE PTR [r14]
    0x21297cd: mov    BYTE PTR [rbx],al
    0x21297cf: lea    rsi,[r14+0x4]
    0x21297d3: mov    rdi,r15
    0x21297d6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21297db: mov    rdi,r14
    0x21297de: pop    rbx
    0x21297df: pop    r14
    0x21297e1: pop    r15
    0x21297e3: jmp    1e34480 <GameCore::Optional<FixedPointT<8u> >::Clear()@plt>
    */
    throw "TODO: reconstruct 0x21297b0";
}
// XP2 pending 0x2d51530
void GameCore::Optional<FixedPointT<8> >::Assign(const FixedPointT<8> & t) {
    /* XP2 assembly
    0x2d51530: mov    BYTE PTR [rdi],0x1
    0x2d51533: add    rdi,0x4
    0x2d51537: jmp    1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2d51530";
}
// XP2 pending 0x21297f0
void GameCore::Optional<FixedPointT<8> >::Clear() {
    /* XP2 assembly
    0x21297f0: push   r14
    0x21297f2: push   rbx
    0x21297f3: push   rax
    0x21297f4: mov    rbx,rdi
    0x21297f7: mov    BYTE PTR [rbx],0x0
    0x21297fa: mov    r14,rsp
    0x21297fd: mov    rdi,r14
    0x2129800: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2129805: add    rbx,0x4
    0x2129809: mov    rdi,rbx
    0x212980c: mov    rsi,r14
    0x212980f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2129814: add    rsp,0x8
    0x2129818: pop    rbx
    0x2129819: pop    r14
    0x212981b: ret
    */
    throw "TODO: reconstruct 0x21297f0";
}
// XP2 pending 0x1fe73e0
GameCore::Optional<FixedPointT<8> > & GameCore::Optional<FixedPointT<8> >::operator=(const FixedPointT<8> & v) {
    /* XP2 assembly
    0x1fe73e0: push   rbx
    0x1fe73e1: mov    rbx,rdi
    0x1fe73e4: mov    BYTE PTR [rbx],0x1
    0x1fe73e7: lea    rdi,[rbx+0x4]
    0x1fe73eb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fe73f0: mov    rax,rbx
    0x1fe73f3: pop    rbx
    0x1fe73f4: ret
    */
    throw "TODO: reconstruct 0x1fe73e0";
}
// XP2 pending 0x271b7a0
GameCore::Optional<FixedPointT<8> > & GameCore::Optional<FixedPointT<8> >::operator=(const GameCore::Optional<FixedPointT<8> > & rhs) {
    /* XP2 assembly
    0x271b7a0: push   rbx
    0x271b7a1: mov    rbx,rdi
    0x271b7a4: mov    al,BYTE PTR [rsi]
    0x271b7a6: mov    BYTE PTR [rbx],al
    0x271b7a8: add    rsi,0x4
    0x271b7ac: lea    rdi,[rbx+0x4]
    0x271b7b0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271b7b5: mov    rax,rbx
    0x271b7b8: pop    rbx
    0x271b7b9: ret
    */
    throw "TODO: reconstruct 0x271b7a0";
}
// XP2 pending 0x2129870
GameCore::Optional<FixedPointT<8> > & GameCore::Optional<FixedPointT<8> >::operator=(GameCore::Optional<FixedPointT<8> > && other) {
    /* XP2 assembly
    0x2129870: push   r14
    0x2129872: push   rbx
    0x2129873: push   rax
    0x2129874: mov    r14,rsi
    0x2129877: mov    rbx,rdi
    0x212987a: cmp    rbx,r14
    0x212987d: je     2129899
    0x212987f: mov    al,BYTE PTR [r14]
    0x2129882: mov    BYTE PTR [rbx],al
    0x2129884: lea    rsi,[r14+0x4]
    0x2129888: lea    rdi,[rbx+0x4]
    0x212988c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2129891: mov    rdi,r14
    0x2129894: call   1e34480 <GameCore::Optional<FixedPointT<8u> >::Clear()@plt>
    0x2129899: mov    rax,rbx
    0x212989c: add    rsp,0x8
    0x21298a0: pop    rbx
    0x21298a1: pop    r14
    0x21298a3: ret
    */
    throw "TODO: reconstruct 0x2129870";
}
// XP2 pending 0x1fe73b0
const FixedPointT<8> & GameCore::Optional<FixedPointT<8> >::Get() const {
    /* XP2 assembly
    0x1fe73b0: lea    rax,[rdi+0x4]
    0x1fe73b4: ret
    */
    throw "TODO: reconstruct 0x1fe73b0";
}
// XP2 pending 0x1fe7380
bool GameCore::Optional<FixedPointT<8> >::IsValid() const {
    /* XP2 assembly
    0x1fe7380: mov    al,BYTE PTR [rdi]
    0x1fe7382: ret
    */
    throw "TODO: reconstruct 0x1fe7380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<GameCore::GameSummary::DataPoint>
// XP2 pending 0x2d373c0
GameCore::Optional<GameCore::GameSummary::DataPoint>::Optional(const GameCore::GameSummary::DataPoint & t) {
    /* XP2 assembly
    0x2d373c0: mov    BYTE PTR [rdi],0x1
    0x2d373c3: add    rdi,0x8
    0x2d373c7: jmp    1f55470 <GameCore::GameSummary::DataPoint::DataPoint(GameCore::GameSummary::DataPoint const&)@plt>
    */
    throw "TODO: reconstruct 0x2d373c0";
}
// XP2 pending 0x2a29e90
GameCore::Optional<GameCore::GameSummary::DataPoint>::Optional(const GameCore::Optional<GameCore::GameSummary::DataPoint> & other) {
    /* XP2 assembly
    0x2a29e90: mov    al,BYTE PTR [rsi]
    0x2a29e92: mov    BYTE PTR [rdi],al
    0x2a29e94: add    rdi,0x8
    0x2a29e98: add    rsi,0x8
    0x2a29e9c: jmp    1f55470 <GameCore::GameSummary::DataPoint::DataPoint(GameCore::GameSummary::DataPoint const&)@plt>
    */
    throw "TODO: reconstruct 0x2a29e90";
}
// XP2 pending 0x2d387f0
GameCore::Optional<GameCore::GameSummary::DataPoint>::Optional(GameCore::Optional<GameCore::GameSummary::DataPoint> && t) {
    /* XP2 assembly
    0x2d387f0: push   r15
    0x2d387f2: push   r14
    0x2d387f4: push   rbx
    0x2d387f5: mov    r14,rsi
    0x2d387f8: mov    rbx,rdi
    0x2d387fb: mov    BYTE PTR [rbx],0x0
    0x2d387fe: lea    r15,[rbx+0x8]
    0x2d38802: mov    rdi,r15
    0x2d38805: call   1f1e240 <GameCore::GameSummary::DataPoint::DataPoint()@plt>
    0x2d3880a: mov    al,BYTE PTR [r14]
    0x2d3880d: mov    BYTE PTR [rbx],al
    0x2d3880f: lea    rsi,[r14+0x8]
    0x2d38813: mov    rdi,r15
    0x2d38816: call   1f5c9d0 <GameCore::GameSummary::DataPoint::operator=(GameCore::GameSummary::DataPoint&&)@plt>
    0x2d3881b: mov    rdi,r14
    0x2d3881e: pop    rbx
    0x2d3881f: pop    r14
    0x2d38821: pop    r15
    0x2d38823: jmp    1f081f0 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Clear()@plt>
    */
    throw "TODO: reconstruct 0x2d387f0";
}
// XP2 pending 0x2d38870
void GameCore::Optional<GameCore::GameSummary::DataPoint>::Clear() {
    /* XP2 assembly
    0x2d38870: push   r14
    0x2d38872: push   rbx
    0x2d38873: sub    rsp,0x28
    0x2d38877: mov    rbx,rdi
    0x2d3887a: mov    BYTE PTR [rbx],0x0
    0x2d3887d: xorps  xmm0,xmm0
    0x2d38880: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d38885: movaps XMMWORD PTR [rsp],xmm0
    0x2d38889: mov    QWORD PTR [rsp+0x20],0x0
    0x2d38892: mov    r14,rsp
    0x2d38895: mov    rdi,r14
    0x2d38898: call   1f1e240 <GameCore::GameSummary::DataPoint::DataPoint()@plt>
    0x2d3889d: add    rbx,0x8
    0x2d388a1: mov    rdi,rbx
    0x2d388a4: mov    rsi,r14
    0x2d388a7: call   1f5c9d0 <GameCore::GameSummary::DataPoint::operator=(GameCore::GameSummary::DataPoint&&)@plt>
    0x2d388ac: add    rsp,0x28
    0x2d388b0: pop    rbx
    0x2d388b1: pop    r14
    0x2d388b3: ret
    */
    throw "TODO: reconstruct 0x2d38870";
}
// XP2 pending 0x2a25d00
const GameCore::GameSummary::DataPoint & GameCore::Optional<GameCore::GameSummary::DataPoint>::Get() const {
    /* XP2 assembly
    0x2a25d00: lea    rax,[rdi+0x8]
    0x2a25d04: ret
    */
    throw "TODO: reconstruct 0x2a25d00";
}
// XP2 pending 0x2d37e40
GameCore::GameSummary::DataPoint & GameCore::Optional<GameCore::GameSummary::DataPoint>::Get() {
    /* XP2 assembly
    0x2d37e40: lea    rax,[rdi+0x8]
    0x2d37e44: ret
    */
    throw "TODO: reconstruct 0x2d37e40";
}
// XP2 pending 0x2a25cf0
bool GameCore::Optional<GameCore::GameSummary::DataPoint>::IsValid() const {
    /* XP2 assembly
    0x2a25cf0: mov    al,BYTE PTR [rdi]
    0x2a25cf2: ret
    */
    throw "TODO: reconstruct 0x2a25cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<GameCore::GameSummary::DataSet>
// XP2 pending 0x2a26690
GameCore::Optional<GameCore::GameSummary::DataSet>::~Optional() {
    /* XP2 assembly
    0x2a26690: add    rdi,0x8
    0x2a26694: jmp    1f1bc70 <GameCore::GameSummary::DataSet::~DataSet()@plt>
    */
    throw "TODO: reconstruct 0x2a26690";
}
// XP2 pending 0x2d37460
GameCore::Optional<GameCore::GameSummary::DataSet>::Optional(const GameCore::GameSummary::DataSet & t) {
    /* XP2 assembly
    0x2d37460: mov    BYTE PTR [rdi],0x1
    0x2d37463: add    rdi,0x8
    0x2d37467: jmp    1f25a90 <GameCore::GameSummary::DataSet::DataSet(GameCore::GameSummary::DataSet const&)@plt>
    */
    throw "TODO: reconstruct 0x2d37460";
}
// XP2 pending 0x2a2ad60
GameCore::Optional<GameCore::GameSummary::DataSet>::Optional(const GameCore::Optional<GameCore::GameSummary::DataSet> & other) {
    /* XP2 assembly
    0x2a2ad60: mov    al,BYTE PTR [rsi]
    0x2a2ad62: mov    BYTE PTR [rdi],al
    0x2a2ad64: add    rdi,0x8
    0x2a2ad68: add    rsi,0x8
    0x2a2ad6c: jmp    1f25a90 <GameCore::GameSummary::DataSet::DataSet(GameCore::GameSummary::DataSet const&)@plt>
    */
    throw "TODO: reconstruct 0x2a2ad60";
}
// XP2 pending 0x2d38bf0
GameCore::Optional<GameCore::GameSummary::DataSet>::Optional(GameCore::Optional<GameCore::GameSummary::DataSet> && t) {
    /* XP2 assembly
    0x2d38bf0: push   r15
    0x2d38bf2: push   r14
    0x2d38bf4: push   rbx
    0x2d38bf5: mov    r15,rsi
    0x2d38bf8: mov    rbx,rdi
    0x2d38bfb: mov    BYTE PTR [rbx],0x0
    0x2d38bfe: lea    r14,[rbx+0x8]
    0x2d38c02: mov    rdi,r14
    0x2d38c05: call   1f50b70 <GameCore::GameSummary::DataSet::DataSet()@plt>
    0x2d38c0a: mov    al,BYTE PTR [r15]
    0x2d38c0d: mov    BYTE PTR [rbx],al
    0x2d38c0f: lea    rsi,[r15+0x8]
    0x2d38c13: mov    rdi,r14
    0x2d38c16: call   1e1ec10 <GameCore::GameSummary::DataSet::operator=(GameCore::GameSummary::DataSet&&)@plt>
    0x2d38c1b: mov    rdi,r15
    0x2d38c1e: call   1ebe8a0 <GameCore::Optional<GameCore::GameSummary::DataSet>::Clear()@plt>
    0x2d38c23: pop    rbx
    0x2d38c24: pop    r14
    0x2d38c26: pop    r15
    0x2d38c28: ret
    0x2d38c29: mov    rbx,rax
    0x2d38c2c: mov    rdi,r14
    0x2d38c2f: call   1f1bc70 <GameCore::GameSummary::DataSet::~DataSet()@plt>
    0x2d38c34: mov    rdi,rbx
    0x2d38c37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d38bf0";
}
// XP2 pending 0x2d38c70
void GameCore::Optional<GameCore::GameSummary::DataSet>::Clear() {
    /* XP2 assembly
    0x2d38c70: push   r14
    0x2d38c72: push   rbx
    0x2d38c73: sub    rsp,0x48
    0x2d38c77: mov    rbx,rdi
    0x2d38c7a: mov    BYTE PTR [rbx],0x0
    0x2d38c7d: xorps  xmm0,xmm0
    0x2d38c80: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d38c85: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d38c8a: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d38c8f: movaps XMMWORD PTR [rsp],xmm0
    0x2d38c93: mov    QWORD PTR [rsp+0x40],0x0
    0x2d38c9c: mov    r14,rsp
    0x2d38c9f: mov    rdi,r14
    0x2d38ca2: call   1f50b70 <GameCore::GameSummary::DataSet::DataSet()@plt>
    0x2d38ca7: add    rbx,0x8
    0x2d38cab: mov    rdi,rbx
    0x2d38cae: mov    rsi,r14
    0x2d38cb1: call   1e1ec10 <GameCore::GameSummary::DataSet::operator=(GameCore::GameSummary::DataSet&&)@plt>
    0x2d38cb6: mov    rdi,r14
    0x2d38cb9: call   1f1bc70 <GameCore::GameSummary::DataSet::~DataSet()@plt>
    0x2d38cbe: add    rsp,0x48
    0x2d38cc2: pop    rbx
    0x2d38cc3: pop    r14
    0x2d38cc5: ret
    */
    throw "TODO: reconstruct 0x2d38c70";
}
// XP2 pending 0x2a25de0
const GameCore::GameSummary::DataSet & GameCore::Optional<GameCore::GameSummary::DataSet>::Get() const {
    /* XP2 assembly
    0x2a25de0: lea    rax,[rdi+0x8]
    0x2a25de4: ret
    */
    throw "TODO: reconstruct 0x2a25de0";
}
// XP2 pending 0x2d37e80
GameCore::GameSummary::DataSet & GameCore::Optional<GameCore::GameSummary::DataSet>::Get() {
    /* XP2 assembly
    0x2d37e80: lea    rax,[rdi+0x8]
    0x2d37e84: ret
    */
    throw "TODO: reconstruct 0x2d37e80";
}
// XP2 pending 0x2a25dd0
bool GameCore::Optional<GameCore::GameSummary::DataSet>::IsValid() const {
    /* XP2 assembly
    0x2a25dd0: mov    al,BYTE PTR [rdi]
    0x2a25dd2: ret
    */
    throw "TODO: reconstruct 0x2a25dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x2278020
GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >::~Optional() {
    /* XP2 assembly
    0x2278020: add    rdi,0x8
    0x2278024: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2278020";
}
// XP2 pending 0x2278010
GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >::Optional() {
    /* XP2 assembly
    0x2278010: mov    BYTE PTR [rdi],0x0
    0x2278013: add    rdi,0x8
    0x2278017: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2278010";
}
// XP2 pending 0x221f9a0
void GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >::Clear() {
    /* XP2 assembly
    0x221f9a0: push   r14
    0x221f9a2: push   rbx
    0x221f9a3: push   rax
    0x221f9a4: mov    rbx,rdi
    0x221f9a7: mov    BYTE PTR [rbx],0x0
    0x221f9aa: mov    r14,rsp
    0x221f9ad: mov    rdi,r14
    0x221f9b0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221f9b5: add    rbx,0x8
    0x221f9b9: mov    rdi,rbx
    0x221f9bc: mov    rsi,r14
    0x221f9bf: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x221f9c4: mov    rdi,rsp
    0x221f9c7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f9cc: add    rsp,0x8
    0x221f9d0: pop    rbx
    0x221f9d1: pop    r14
    0x221f9d3: ret
    0x221f9d4: mov    rbx,rax
    0x221f9d7: mov    rdi,rsp
    0x221f9da: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f9df: mov    rdi,rbx
    0x221f9e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f9a0";
}
// XP2 pending 0x221f980
GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > & GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >::operator=(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & v) {
    /* XP2 assembly
    0x221f980: push   rbx
    0x221f981: mov    rbx,rdi
    0x221f984: mov    BYTE PTR [rbx],0x1
    0x221f987: lea    rdi,[rbx+0x8]
    0x221f98b: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221f990: mov    rax,rbx
    0x221f993: pop    rbx
    0x221f994: ret
    */
    throw "TODO: reconstruct 0x221f980";
}
// XP2 pending 0x231abf0
GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >::operator bool() const {
    /* XP2 assembly
    0x231abf0: mov    al,BYTE PTR [rdi]
    0x231abf2: ret
    */
    throw "TODO: reconstruct 0x231abf0";
}
// XP2 pending 0x1fe7280
const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >::Get() const {
    /* XP2 assembly
    0x1fe7280: lea    rax,[rdi+0x8]
    0x1fe7284: ret
    */
    throw "TODO: reconstruct 0x1fe7280";
}
// XP2 pending 0x1fe7270
bool GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >::IsValid() const {
    /* XP2 assembly
    0x1fe7270: mov    al,BYTE PTR [rdi]
    0x1fe7272: ret
    */
    throw "TODO: reconstruct 0x1fe7270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<bool>
// XP2 pending 0x2278e90
GameCore::Optional<bool>::Optional() {
    /* XP2 assembly
    0x2278e90: mov    BYTE PTR [rdi],0x0
    0x2278e93: ret
    */
    throw "TODO: reconstruct 0x2278e90";
}
// XP2 pending 0x2224a40
GameCore::Optional<bool>::Optional(const bool & t) {
    /* XP2 assembly
    0x2224a40: mov    BYTE PTR [rdi],0x1
    0x2224a43: mov    al,BYTE PTR [rsi]
    0x2224a45: mov    BYTE PTR [rdi+0x1],al
    0x2224a48: ret
    */
    throw "TODO: reconstruct 0x2224a40";
}
// XP2 pending 0x2224a30
GameCore::Optional<bool>::Optional(const std::nullptr_t & t) {
    /* XP2 assembly
    0x2224a30: mov    BYTE PTR [rdi],0x0
    0x2224a33: ret
    */
    throw "TODO: reconstruct 0x2224a30";
}
// XP2 pending 0x21c14c0
GameCore::Optional<bool>::Optional(const GameCore::Optional<bool> & other) {
    /* XP2 assembly
    0x21c14c0: mov    al,BYTE PTR [rsi]
    0x21c14c2: mov    BYTE PTR [rdi],al
    0x21c14c4: mov    al,BYTE PTR [rsi+0x1]
    0x21c14c7: mov    BYTE PTR [rdi+0x1],al
    0x21c14ca: ret
    */
    throw "TODO: reconstruct 0x21c14c0";
}
// XP2 pending 0x22793a0
GameCore::Optional<bool> & GameCore::Optional<bool>::operator=(const GameCore::Optional<bool> & rhs) {
    /* XP2 assembly
    0x22793a0: mov    al,BYTE PTR [rsi]
    0x22793a2: mov    BYTE PTR [rdi],al
    0x22793a4: mov    al,BYTE PTR [rsi+0x1]
    0x22793a7: mov    BYTE PTR [rdi+0x1],al
    0x22793aa: mov    rax,rdi
    0x22793ad: ret
    */
    throw "TODO: reconstruct 0x22793a0";
}
// XP2 pending 0x2a3e360
GameCore::Optional<bool>::operator bool() const {
    /* XP2 assembly
    0x2a3e360: mov    al,BYTE PTR [rdi]
    0x2a3e362: ret
    */
    throw "TODO: reconstruct 0x2a3e360";
}
// XP2 pending 0x26f91c0
bool GameCore::Optional<bool>::operator!() const {
    /* XP2 assembly
    0x26f91c0: cmp    BYTE PTR [rdi],0x0
    0x26f91c3: sete   al
    0x26f91c6: ret
    */
    throw "TODO: reconstruct 0x26f91c0";
}
// XP2 pending 0x21c1440
bool & GameCore::Optional<bool>::Get() {
    /* XP2 assembly
    0x21c1440: lea    rax,[rdi+0x1]
    0x21c1444: ret
    */
    throw "TODO: reconstruct 0x21c1440";
}
// XP2 pending 0x21c1430
bool GameCore::Optional<bool>::IsValid() const {
    /* XP2 assembly
    0x21c1430: mov    al,BYTE PTR [rdi]
    0x21c1432: ret
    */
    throw "TODO: reconstruct 0x21c1430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<float>
// XP2 pending 0x227d0e0
GameCore::Optional<float>::Optional() {
    /* XP2 assembly
    0x227d0e0: mov    BYTE PTR [rdi],0x0
    0x227d0e3: ret
    */
    throw "TODO: reconstruct 0x227d0e0";
}
// XP2 pending 0x2239870
GameCore::Optional<float>::Optional(const float & t) {
    /* XP2 assembly
    0x2239870: mov    BYTE PTR [rdi],0x1
    0x2239873: mov    eax,DWORD PTR [rsi]
    0x2239875: mov    DWORD PTR [rdi+0x4],eax
    0x2239878: ret
    */
    throw "TODO: reconstruct 0x2239870";
}
// XP2 pending 0x2239860
GameCore::Optional<float>::Optional(const std::nullptr_t & t) {
    /* XP2 assembly
    0x2239860: mov    BYTE PTR [rdi],0x0
    0x2239863: ret
    */
    throw "TODO: reconstruct 0x2239860";
}
// XP2 pending 0x243d0a0
GameCore::Optional<float>::Optional(const GameCore::Optional<float> & other) {
    /* XP2 assembly
    0x243d0a0: mov    al,BYTE PTR [rsi]
    0x243d0a2: mov    BYTE PTR [rdi],al
    0x243d0a4: mov    eax,DWORD PTR [rsi+0x4]
    0x243d0a7: mov    DWORD PTR [rdi+0x4],eax
    0x243d0aa: ret
    */
    throw "TODO: reconstruct 0x243d0a0";
}
// XP2 pending 0x227d140
GameCore::Optional<float> & GameCore::Optional<float>::operator=(const GameCore::Optional<float> & rhs) {
    /* XP2 assembly
    0x227d140: mov    al,BYTE PTR [rsi]
    0x227d142: mov    BYTE PTR [rdi],al
    0x227d144: mov    eax,DWORD PTR [rsi+0x4]
    0x227d147: mov    DWORD PTR [rdi+0x4],eax
    0x227d14a: mov    rax,rdi
    0x227d14d: ret
    */
    throw "TODO: reconstruct 0x227d140";
}
// XP2 pending 0x242d360
float & GameCore::Optional<float>::Get() {
    /* XP2 assembly
    0x242d360: lea    rax,[rdi+0x4]
    0x242d364: ret
    */
    throw "TODO: reconstruct 0x242d360";
}
// XP2 pending 0x242d350
bool GameCore::Optional<float>::IsValid() const {
    /* XP2 assembly
    0x242d350: mov    al,BYTE PTR [rdi]
    0x242d352: ret
    */
    throw "TODO: reconstruct 0x242d350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<int>
// XP2 pending 0x2278920
GameCore::Optional<int>::Optional() {
    /* XP2 assembly
    0x2278920: mov    BYTE PTR [rdi],0x0
    0x2278923: ret
    */
    throw "TODO: reconstruct 0x2278920";
}
// XP2 pending 0x2222690
GameCore::Optional<int>::Optional(const int & t) {
    /* XP2 assembly
    0x2222690: mov    BYTE PTR [rdi],0x1
    0x2222693: mov    eax,DWORD PTR [rsi]
    0x2222695: mov    DWORD PTR [rdi+0x4],eax
    0x2222698: ret
    */
    throw "TODO: reconstruct 0x2222690";
}
// XP2 pending 0x2222680
GameCore::Optional<int>::Optional(const std::nullptr_t & t) {
    /* XP2 assembly
    0x2222680: mov    BYTE PTR [rdi],0x0
    0x2222683: ret
    */
    throw "TODO: reconstruct 0x2222680";
}
// XP2 pending 0x1fe6cb0
GameCore::Optional<int>::Optional(const GameCore::Optional<int> & other) {
    /* XP2 assembly
    0x1fe6cb0: mov    al,BYTE PTR [rsi]
    0x1fe6cb2: mov    BYTE PTR [rdi],al
    0x1fe6cb4: mov    eax,DWORD PTR [rsi+0x4]
    0x1fe6cb7: mov    DWORD PTR [rdi+0x4],eax
    0x1fe6cba: ret
    */
    throw "TODO: reconstruct 0x1fe6cb0";
}
// XP2 pending 0x2d37350
void GameCore::Optional<int>::Assign(const int & t) {
    /* XP2 assembly
    0x2d37350: mov    BYTE PTR [rdi],0x1
    0x2d37353: mov    eax,DWORD PTR [rsi]
    0x2d37355: mov    DWORD PTR [rdi+0x4],eax
    0x2d37358: ret
    */
    throw "TODO: reconstruct 0x2d37350";
}
// XP2 pending 0x2d388e0
void GameCore::Optional<int>::Clear() {
    /* XP2 assembly
    0x2d388e0: mov    BYTE PTR [rdi],0x0
    0x2d388e3: mov    DWORD PTR [rdi+0x4],0x0
    0x2d388ea: ret
    */
    throw "TODO: reconstruct 0x2d388e0";
}
// XP2 pending 0x2cc3250
GameCore::Optional<int> & GameCore::Optional<int>::operator=(const int & v) {
    /* XP2 assembly
    0x2cc3250: mov    BYTE PTR [rdi],0x1
    0x2cc3253: mov    eax,DWORD PTR [rsi]
    0x2cc3255: mov    DWORD PTR [rdi+0x4],eax
    0x2cc3258: mov    rax,rdi
    0x2cc325b: ret
    */
    throw "TODO: reconstruct 0x2cc3250";
}
// XP2 pending 0x22789b0
GameCore::Optional<int> & GameCore::Optional<int>::operator=(const GameCore::Optional<int> & rhs) {
    /* XP2 assembly
    0x22789b0: mov    al,BYTE PTR [rsi]
    0x22789b2: mov    BYTE PTR [rdi],al
    0x22789b4: mov    eax,DWORD PTR [rsi+0x4]
    0x22789b7: mov    DWORD PTR [rdi+0x4],eax
    0x22789ba: mov    rax,rdi
    0x22789bd: ret
    */
    throw "TODO: reconstruct 0x22789b0";
}
// XP2 pending 0x2d388c0
GameCore::Optional<int> & GameCore::Optional<int>::operator=(GameCore::Optional<int> && other) {
    /* XP2 assembly
    0x2d388c0: push   rbx
    0x2d388c1: mov    rbx,rdi
    0x2d388c4: cmp    rbx,rsi
    0x2d388c7: je     2d388db
    0x2d388c9: mov    al,BYTE PTR [rsi]
    0x2d388cb: mov    BYTE PTR [rbx],al
    0x2d388cd: mov    eax,DWORD PTR [rsi+0x4]
    0x2d388d0: mov    DWORD PTR [rbx+0x4],eax
    0x2d388d3: mov    rdi,rsi
    0x2d388d6: call   1ed9960 <GameCore::Optional<int>::Clear()@plt>
    0x2d388db: mov    rax,rbx
    0x2d388de: pop    rbx
    0x2d388df: ret
    */
    throw "TODO: reconstruct 0x2d388c0";
}
// XP2 pending 0x29d3f90
GameCore::Optional<int>::operator bool() const {
    /* XP2 assembly
    0x29d3f90: mov    al,BYTE PTR [rdi]
    0x29d3f92: ret
    */
    throw "TODO: reconstruct 0x29d3f90";
}
// XP2 pending 0x2a25d10
const int & GameCore::Optional<int>::Get() const {
    /* XP2 assembly
    0x2a25d10: lea    rax,[rdi+0x4]
    0x2a25d14: ret
    */
    throw "TODO: reconstruct 0x2a25d10";
}
// XP2 pending 0x1fe27c0
int & GameCore::Optional<int>::Get() {
    /* XP2 assembly
    0x1fe27c0: lea    rax,[rdi+0x4]
    0x1fe27c4: ret
    */
    throw "TODO: reconstruct 0x1fe27c0";
}
// XP2 pending 0x1fe27a0
bool GameCore::Optional<int>::IsValid() const {
    /* XP2 assembly
    0x1fe27a0: mov    al,BYTE PTR [rdi]
    0x1fe27a2: ret
    */
    throw "TODO: reconstruct 0x1fe27a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >
// XP2 pending 0x2d37e50
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >::Optional(const std::__1::pair<int, GameCore::GameSummary::DataPoint *> & t) {
    /* XP2 assembly
    0x2d37e50: mov    BYTE PTR [rdi],0x1
    0x2d37e53: movups xmm0,XMMWORD PTR [rsi]
    0x2d37e56: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2d37e5a: ret
    */
    throw "TODO: reconstruct 0x2d37e50";
}
// XP2 pending 0x2d37e60
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >::Optional(const std::nullptr_t & t) {
    /* XP2 assembly
    0x2d37e60: mov    BYTE PTR [rdi],0x0
    0x2d37e63: mov    DWORD PTR [rdi+0x8],0x0
    0x2d37e6a: mov    QWORD PTR [rdi+0x10],0x0
    0x2d37e72: ret
    */
    throw "TODO: reconstruct 0x2d37e60";
}
// XP2 pending 0x2cc3240
std::__1::pair<int, GameCore::GameSummary::DataPoint *> & GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >::Get() {
    /* XP2 assembly
    0x2cc3240: lea    rax,[rdi+0x8]
    0x2cc3244: ret
    */
    throw "TODO: reconstruct 0x2cc3240";
}
// XP2 pending 0x2cc3230
bool GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >::IsValid() const {
    /* XP2 assembly
    0x2cc3230: mov    al,BYTE PTR [rdi]
    0x2cc3232: ret
    */
    throw "TODO: reconstruct 0x2cc3230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> >
// XP2 pending 0x2d37e90
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> >::Optional(const std::__1::pair<int, GameCore::GameSummary::DataSet *> & t) {
    /* XP2 assembly
    0x2d37e90: mov    BYTE PTR [rdi],0x1
    0x2d37e93: movups xmm0,XMMWORD PTR [rsi]
    0x2d37e96: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2d37e9a: ret
    */
    throw "TODO: reconstruct 0x2d37e90";
}
// XP2 pending 0x2d37ea0
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> >::Optional(const std::nullptr_t & t) {
    /* XP2 assembly
    0x2d37ea0: mov    BYTE PTR [rdi],0x0
    0x2d37ea3: mov    DWORD PTR [rdi+0x8],0x0
    0x2d37eaa: mov    QWORD PTR [rdi+0x10],0x0
    0x2d37eb2: ret
    */
    throw "TODO: reconstruct 0x2d37ea0";
}
// XP2 pending 0x2cc3270
std::__1::pair<int, GameCore::GameSummary::DataSet *> & GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> >::Get() {
    /* XP2 assembly
    0x2cc3270: lea    rax,[rdi+0x8]
    0x2cc3274: ret
    */
    throw "TODO: reconstruct 0x2cc3270";
}
// XP2 pending 0x2cc3260
bool GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> >::IsValid() const {
    /* XP2 assembly
    0x2cc3260: mov    al,BYTE PTR [rdi]
    0x2cc3262: ret
    */
    throw "TODO: reconstruct 0x2cc3260";
}
#endif // XP2 scaffold
