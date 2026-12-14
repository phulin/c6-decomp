
#if 0 // XP2 scaffold
// GameCore::Cache::Trade::Manager
// XP2 pending 0x27f9320
GameCore::Cache::Trade::Manager::Manager() {
    /* XP2 assembly
    0x27f9320: ret
    */
    throw "TODO: reconstruct 0x27f9320";
}
// XP2 pending 0x27f9330
GameCore::Cache::Trade::Manager::~Manager() {
    /* XP2 assembly
    0x27f9330: ret
    */
    throw "TODO: reconstruct 0x27f9330";
}
// XP2 pending 0x27f9340
void GameCore::Cache::Trade::Manager::Initialize(const GameCore::Trade::Manager * pkTradeManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f9340: ret
    */
    throw "TODO: reconstruct 0x27f9340";
}
// XP2 pending 0x27f9370
void GameCore::Cache::Trade::Manager::Uninitialize() {
    /* XP2 assembly
    0x27f9370: ret
    */
    throw "TODO: reconstruct 0x27f9370";
}
// XP2 pending 0x27f9380
void GameCore::Cache::Trade::Manager::Update(const GameCore::Trade::Manager * pkTradeManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27f9380: ret
    */
    throw "TODO: reconstruct 0x27f9380";
}
// XP2 pending 0x27f9390
bool GameCore::Cache::Trade::Manager::CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    /* XP2 assembly
    0x27f9390: sub    rsp,0x48
    0x27f9394: mov    BYTE PTR [rsp+0x27],0x0
    0x27f9399: lea    rax,[rsp+0x27]
    0x27f939e: mov    QWORD PTR [rsp+0x28],rax
    0x27f93a3: mov    DWORD PTR [rsp+0x30],esi
    0x27f93a7: mov    DWORD PTR [rsp+0x34],edx
    0x27f93ab: mov    DWORD PTR [rsp+0x38],ecx
    0x27f93af: mov    DWORD PTR [rsp+0x3c],r8d
    0x27f93b4: mov    BYTE PTR [rsp+0x40],r9b
    0x27f93b9: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f93be: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f93c3: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f93c8: movups XMMWORD PTR [rsp],xmm0
    0x27f93cc: call   27f93e0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CanStartRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, bool) const::$_0>(GameCore::Cache::Trade::Manager::CanStartRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, bool) const::$_0)>
    0x27f93d1: mov    al,BYTE PTR [rsp+0x27]
    0x27f93d5: add    rsp,0x48
    0x27f93d9: ret
    */
    throw "TODO: reconstruct 0x27f9390";
}
// XP2 pending 0x27f9410
bool GameCore::Cache::Trade::Manager::CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x27f9410: sub    rsp,0x48
    0x27f9414: mov    BYTE PTR [rsp+0x27],0x0
    0x27f9419: lea    rax,[rsp+0x27]
    0x27f941e: mov    QWORD PTR [rsp+0x28],rax
    0x27f9423: mov    DWORD PTR [rsp+0x30],esi
    0x27f9427: mov    DWORD PTR [rsp+0x34],edx
    0x27f942b: mov    DWORD PTR [rsp+0x38],ecx
    0x27f942f: mov    DWORD PTR [rsp+0x3c],r8d
    0x27f9434: mov    DWORD PTR [rsp+0x40],r9d
    0x27f9439: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f943e: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9443: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9448: movups XMMWORD PTR [rsp],xmm0
    0x27f944c: call   27f9460 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CanStartRouteWithResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const::$_1>(GameCore::Cache::Trade::Manager::CanStartRouteWithResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const::$_1)>
    0x27f9451: mov    al,BYTE PTR [rsp+0x27]
    0x27f9455: add    rsp,0x48
    0x27f9459: ret
    */
    throw "TODO: reconstruct 0x27f9410";
}
// XP2 pending 0x27f9490
bool GameCore::Cache::Trade::Manager::IsRouteAllowed(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    /* XP2 assembly
    0x27f9490: sub    rsp,0x48
    0x27f9494: mov    BYTE PTR [rsp+0x27],0x0
    0x27f9499: lea    rax,[rsp+0x27]
    0x27f949e: mov    QWORD PTR [rsp+0x28],rax
    0x27f94a3: mov    DWORD PTR [rsp+0x30],esi
    0x27f94a7: mov    DWORD PTR [rsp+0x34],edx
    0x27f94ab: mov    DWORD PTR [rsp+0x38],ecx
    0x27f94af: mov    DWORD PTR [rsp+0x3c],r8d
    0x27f94b4: mov    BYTE PTR [rsp+0x40],r9b
    0x27f94b9: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f94be: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f94c3: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f94c8: movups XMMWORD PTR [rsp],xmm0
    0x27f94cc: call   27f94e0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::IsRouteAllowed(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, bool) const::$_2>(GameCore::Cache::Trade::Manager::IsRouteAllowed(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, bool) const::$_2)>
    0x27f94d1: mov    al,BYTE PTR [rsp+0x27]
    0x27f94d5: add    rsp,0x48
    0x27f94d9: ret
    */
    throw "TODO: reconstruct 0x27f9490";
}
// XP2 pending 0x27f9510
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x27f9510: push   rbp
    0x27f9511: push   r15
    0x27f9513: push   r14
    0x27f9515: push   r13
    0x27f9517: push   r12
    0x27f9519: push   rbx
    0x27f951a: sub    rsp,0x48
    0x27f951e: mov    r14d,r9d
    0x27f9521: mov    r15d,r8d
    0x27f9524: mov    r12d,ecx
    0x27f9527: mov    ebp,edx
    0x27f9529: mov    rbx,rdi
    0x27f952c: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9534: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9539: mov    QWORD PTR [rsp+0x28],rbx
    0x27f953e: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9542: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9547: mov    DWORD PTR [rsp+0x38],r15d
    0x27f954c: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9551: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9556: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f955b: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9560: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9565: movups XMMWORD PTR [rsp],xmm0
    0x27f9569: call   27f9580 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_3>(GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_3)>
    0x27f956e: mov    rax,rbx
    0x27f9571: add    rsp,0x48
    0x27f9575: pop    rbx
    0x27f9576: pop    r12
    0x27f9578: pop    r13
    0x27f957a: pop    r14
    0x27f957c: pop    r15
    0x27f957e: pop    rbp
    0x27f957f: ret
    */
    throw "TODO: reconstruct 0x27f9510";
}
// XP2 pending 0x27f95b0
void GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const {
    /* XP2 assembly
    0x27f95b0: sub    rsp,0x38
    0x27f95b4: mov    DWORD PTR [rsp+0x20],esi
    0x27f95b8: mov    DWORD PTR [rsp+0x24],edx
    0x27f95bc: mov    DWORD PTR [rsp+0x28],ecx
    0x27f95c0: mov    DWORD PTR [rsp+0x2c],r8d
    0x27f95c5: mov    QWORD PTR [rsp+0x30],r9
    0x27f95ca: mov    rax,QWORD PTR [rsp+0x30]
    0x27f95cf: mov    QWORD PTR [rsp+0x10],rax
    0x27f95d4: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x27f95d9: movups XMMWORD PTR [rsp],xmm0
    0x27f95dd: call   27f95f0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_4>(GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_4)>
    0x27f95e2: add    rsp,0x38
    0x27f95e6: ret
    */
    throw "TODO: reconstruct 0x27f95b0";
}
// XP2 pending 0x27f9620
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x27f9620: push   rbp
    0x27f9621: push   r15
    0x27f9623: push   r14
    0x27f9625: push   r13
    0x27f9627: push   r12
    0x27f9629: push   rbx
    0x27f962a: sub    rsp,0x48
    0x27f962e: mov    r14d,r9d
    0x27f9631: mov    r15d,r8d
    0x27f9634: mov    r12d,ecx
    0x27f9637: mov    ebp,edx
    0x27f9639: mov    rbx,rdi
    0x27f963c: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9644: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9649: mov    QWORD PTR [rsp+0x28],rbx
    0x27f964e: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9652: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9657: mov    DWORD PTR [rsp+0x38],r15d
    0x27f965c: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9661: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9666: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f966b: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9670: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9675: movups XMMWORD PTR [rsp],xmm0
    0x27f9679: call   27f9690 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_5>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_5)>
    0x27f967e: mov    rax,rbx
    0x27f9681: add    rsp,0x48
    0x27f9685: pop    rbx
    0x27f9686: pop    r12
    0x27f9688: pop    r13
    0x27f968a: pop    r14
    0x27f968c: pop    r15
    0x27f968e: pop    rbp
    0x27f968f: ret
    */
    throw "TODO: reconstruct 0x27f9620";
}
// XP2 pending 0x27f96c0
void GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const {
    /* XP2 assembly
    0x27f96c0: push   rbp
    0x27f96c1: push   r15
    0x27f96c3: push   r14
    0x27f96c5: push   r12
    0x27f96c7: push   rbx
    0x27f96c8: sub    rsp,0x40
    0x27f96cc: mov    r14,r9
    0x27f96cf: mov    r15d,r8d
    0x27f96d2: mov    r12d,ecx
    0x27f96d5: mov    ebp,edx
    0x27f96d7: mov    ebx,esi
    0x27f96d9: lea    rdi,[rsp+0x38]
    0x27f96de: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f96e3: mov    DWORD PTR [rsp+0x20],ebx
    0x27f96e7: mov    DWORD PTR [rsp+0x24],ebp
    0x27f96eb: mov    DWORD PTR [rsp+0x28],r12d
    0x27f96f0: mov    DWORD PTR [rsp+0x2c],r15d
    0x27f96f5: mov    QWORD PTR [rsp+0x30],r14
    0x27f96fa: mov    rax,QWORD PTR [rsp+0x30]
    0x27f96ff: mov    QWORD PTR [rsp+0x10],rax
    0x27f9704: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x27f9709: movups XMMWORD PTR [rsp],xmm0
    0x27f970d: call   27f9720 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_6>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_6)>
    0x27f9712: add    rsp,0x40
    0x27f9716: pop    rbx
    0x27f9717: pop    r12
    0x27f9719: pop    r14
    0x27f971b: pop    r15
    0x27f971d: pop    rbp
    0x27f971e: ret
    */
    throw "TODO: reconstruct 0x27f96c0";
}
// XP2 pending 0x27f9750
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x27f9750: push   rbp
    0x27f9751: push   r15
    0x27f9753: push   r14
    0x27f9755: push   r13
    0x27f9757: push   r12
    0x27f9759: push   rbx
    0x27f975a: sub    rsp,0x48
    0x27f975e: mov    r14d,r9d
    0x27f9761: mov    r15d,r8d
    0x27f9764: mov    r12d,ecx
    0x27f9767: mov    ebp,edx
    0x27f9769: mov    rbx,rdi
    0x27f976c: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9774: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9779: mov    QWORD PTR [rsp+0x28],rbx
    0x27f977e: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9782: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9787: mov    DWORD PTR [rsp+0x38],r15d
    0x27f978c: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9791: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9796: mov    eax,DWORD PTR [rsp+0x88]
    0x27f979d: mov    DWORD PTR [rsp+0x44],eax
    0x27f97a1: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f97a6: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f97ab: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f97b0: movups XMMWORD PTR [rsp],xmm0
    0x27f97b4: call   27f97d0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_7>(GameCore::Cache::Trade::Manager::CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_7)>
    0x27f97b9: mov    rax,rbx
    0x27f97bc: add    rsp,0x48
    0x27f97c0: pop    rbx
    0x27f97c1: pop    r12
    0x27f97c3: pop    r13
    0x27f97c5: pop    r14
    0x27f97c7: pop    r15
    0x27f97c9: pop    rbp
    0x27f97ca: ret
    */
    throw "TODO: reconstruct 0x27f9750";
}
// XP2 pending 0x27f9800
void GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x27f9800: sub    rsp,0x48
    0x27f9804: mov    eax,DWORD PTR [rsp+0x50]
    0x27f9808: mov    DWORD PTR [rsp+0x28],esi
    0x27f980c: mov    DWORD PTR [rsp+0x2c],edx
    0x27f9810: mov    DWORD PTR [rsp+0x30],ecx
    0x27f9814: mov    DWORD PTR [rsp+0x34],r8d
    0x27f9819: mov    QWORD PTR [rsp+0x38],r9
    0x27f981e: mov    DWORD PTR [rsp+0x40],eax
    0x27f9822: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f9827: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f982c: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9831: movups XMMWORD PTR [rsp],xmm0
    0x27f9835: call   27f9840 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const::$_8>(GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const::$_8)>
    0x27f983a: add    rsp,0x48
    0x27f983e: ret
    */
    throw "TODO: reconstruct 0x27f9800";
}
// XP2 pending 0x27f9870
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x27f9870: push   rbp
    0x27f9871: push   r15
    0x27f9873: push   r14
    0x27f9875: push   r13
    0x27f9877: push   r12
    0x27f9879: push   rbx
    0x27f987a: sub    rsp,0x48
    0x27f987e: mov    r14d,r9d
    0x27f9881: mov    r15d,r8d
    0x27f9884: mov    r12d,ecx
    0x27f9887: mov    ebp,edx
    0x27f9889: mov    rbx,rdi
    0x27f988c: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9894: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9899: mov    QWORD PTR [rsp+0x28],rbx
    0x27f989e: mov    DWORD PTR [rsp+0x30],ebp
    0x27f98a2: mov    DWORD PTR [rsp+0x34],r12d
    0x27f98a7: mov    DWORD PTR [rsp+0x38],r15d
    0x27f98ac: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f98b1: mov    DWORD PTR [rsp+0x40],r13d
    0x27f98b6: mov    eax,DWORD PTR [rsp+0x88]
    0x27f98bd: mov    DWORD PTR [rsp+0x44],eax
    0x27f98c1: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f98c6: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f98cb: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f98d0: movups XMMWORD PTR [rsp],xmm0
    0x27f98d4: call   27f98f0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_9>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_9)>
    0x27f98d9: mov    rax,rbx
    0x27f98dc: add    rsp,0x48
    0x27f98e0: pop    rbx
    0x27f98e1: pop    r12
    0x27f98e3: pop    r13
    0x27f98e5: pop    r14
    0x27f98e7: pop    r15
    0x27f98e9: pop    rbp
    0x27f98ea: ret
    */
    throw "TODO: reconstruct 0x27f9870";
}
// XP2 pending 0x27f9920
void GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x27f9920: sub    rsp,0x48
    0x27f9924: mov    eax,DWORD PTR [rsp+0x50]
    0x27f9928: mov    DWORD PTR [rsp+0x28],esi
    0x27f992c: mov    DWORD PTR [rsp+0x2c],edx
    0x27f9930: mov    DWORD PTR [rsp+0x30],ecx
    0x27f9934: mov    DWORD PTR [rsp+0x34],r8d
    0x27f9939: mov    QWORD PTR [rsp+0x38],r9
    0x27f993e: mov    DWORD PTR [rsp+0x40],eax
    0x27f9942: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f9947: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f994c: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9951: movups XMMWORD PTR [rsp],xmm0
    0x27f9955: call   27f9960 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const::$_10>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const::$_10)>
    0x27f995a: add    rsp,0x48
    0x27f995e: ret
    */
    throw "TODO: reconstruct 0x27f9920";
}
// XP2 pending 0x27f9990
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x27f9990: push   rbp
    0x27f9991: push   r15
    0x27f9993: push   r14
    0x27f9995: push   r13
    0x27f9997: push   r12
    0x27f9999: push   rbx
    0x27f999a: sub    rsp,0x48
    0x27f999e: mov    r14d,r9d
    0x27f99a1: mov    r15d,r8d
    0x27f99a4: mov    r12d,ecx
    0x27f99a7: mov    ebp,edx
    0x27f99a9: mov    rbx,rdi
    0x27f99ac: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f99b4: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f99b9: mov    QWORD PTR [rsp+0x28],rbx
    0x27f99be: mov    DWORD PTR [rsp+0x30],ebp
    0x27f99c2: mov    DWORD PTR [rsp+0x34],r12d
    0x27f99c7: mov    DWORD PTR [rsp+0x38],r15d
    0x27f99cc: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f99d1: mov    DWORD PTR [rsp+0x40],r13d
    0x27f99d6: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f99db: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f99e0: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f99e5: movups XMMWORD PTR [rsp],xmm0
    0x27f99e9: call   27f9a00 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_11>(GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_11)>
    0x27f99ee: mov    rax,rbx
    0x27f99f1: add    rsp,0x48
    0x27f99f5: pop    rbx
    0x27f99f6: pop    r12
    0x27f99f8: pop    r13
    0x27f99fa: pop    r14
    0x27f99fc: pop    r15
    0x27f99fe: pop    rbp
    0x27f99ff: ret
    */
    throw "TODO: reconstruct 0x27f9990";
}
// XP2 pending 0x27f9a30
void GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const {
    /* XP2 assembly
    0x27f9a30: sub    rsp,0x38
    0x27f9a34: mov    DWORD PTR [rsp+0x20],esi
    0x27f9a38: mov    DWORD PTR [rsp+0x24],edx
    0x27f9a3c: mov    DWORD PTR [rsp+0x28],ecx
    0x27f9a40: mov    DWORD PTR [rsp+0x2c],r8d
    0x27f9a45: mov    QWORD PTR [rsp+0x30],r9
    0x27f9a4a: mov    rax,QWORD PTR [rsp+0x30]
    0x27f9a4f: mov    QWORD PTR [rsp+0x10],rax
    0x27f9a54: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x27f9a59: movups XMMWORD PTR [rsp],xmm0
    0x27f9a5d: call   27f9a70 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_12>(GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_12)>
    0x27f9a62: add    rsp,0x38
    0x27f9a66: ret
    */
    throw "TODO: reconstruct 0x27f9a30";
}
// XP2 pending 0x27f9aa0
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x27f9aa0: push   rbp
    0x27f9aa1: push   r15
    0x27f9aa3: push   r14
    0x27f9aa5: push   r13
    0x27f9aa7: push   r12
    0x27f9aa9: push   rbx
    0x27f9aaa: sub    rsp,0x48
    0x27f9aae: mov    r14d,r9d
    0x27f9ab1: mov    r15d,r8d
    0x27f9ab4: mov    r12d,ecx
    0x27f9ab7: mov    ebp,edx
    0x27f9ab9: mov    rbx,rdi
    0x27f9abc: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9ac4: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9ac9: mov    QWORD PTR [rsp+0x28],rbx
    0x27f9ace: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9ad2: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9ad7: mov    DWORD PTR [rsp+0x38],r15d
    0x27f9adc: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9ae1: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9ae6: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f9aeb: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9af0: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9af5: movups XMMWORD PTR [rsp],xmm0
    0x27f9af9: call   27f9b10 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_13>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_13)>
    0x27f9afe: mov    rax,rbx
    0x27f9b01: add    rsp,0x48
    0x27f9b05: pop    rbx
    0x27f9b06: pop    r12
    0x27f9b08: pop    r13
    0x27f9b0a: pop    r14
    0x27f9b0c: pop    r15
    0x27f9b0e: pop    rbp
    0x27f9b0f: ret
    */
    throw "TODO: reconstruct 0x27f9aa0";
}
// XP2 pending 0x27f9b40
void GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const {
    /* XP2 assembly
    0x27f9b40: sub    rsp,0x38
    0x27f9b44: mov    DWORD PTR [rsp+0x20],esi
    0x27f9b48: mov    DWORD PTR [rsp+0x24],edx
    0x27f9b4c: mov    DWORD PTR [rsp+0x28],ecx
    0x27f9b50: mov    DWORD PTR [rsp+0x2c],r8d
    0x27f9b55: mov    QWORD PTR [rsp+0x30],r9
    0x27f9b5a: mov    rax,QWORD PTR [rsp+0x30]
    0x27f9b5f: mov    QWORD PTR [rsp+0x10],rax
    0x27f9b64: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x27f9b69: movups XMMWORD PTR [rsp],xmm0
    0x27f9b6d: call   27f9b80 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_14>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const::$_14)>
    0x27f9b72: add    rsp,0x38
    0x27f9b76: ret
    */
    throw "TODO: reconstruct 0x27f9b40";
}
// XP2 pending 0x27f9bb0
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x27f9bb0: push   rbp
    0x27f9bb1: push   r15
    0x27f9bb3: push   r14
    0x27f9bb5: push   r13
    0x27f9bb7: push   r12
    0x27f9bb9: push   rbx
    0x27f9bba: sub    rsp,0x48
    0x27f9bbe: mov    r14d,r9d
    0x27f9bc1: mov    r15d,r8d
    0x27f9bc4: mov    r12d,ecx
    0x27f9bc7: mov    ebp,edx
    0x27f9bc9: mov    rbx,rdi
    0x27f9bcc: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9bd4: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9bd9: mov    QWORD PTR [rsp+0x28],rbx
    0x27f9bde: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9be2: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9be7: mov    DWORD PTR [rsp+0x38],r15d
    0x27f9bec: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9bf1: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9bf6: mov    eax,DWORD PTR [rsp+0x88]
    0x27f9bfd: mov    DWORD PTR [rsp+0x44],eax
    0x27f9c01: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f9c06: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9c0b: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9c10: movups XMMWORD PTR [rsp],xmm0
    0x27f9c14: call   27f9c30 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_15>(GameCore::Cache::Trade::Manager::CalculateOriginYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_15)>
    0x27f9c19: mov    rax,rbx
    0x27f9c1c: add    rsp,0x48
    0x27f9c20: pop    rbx
    0x27f9c21: pop    r12
    0x27f9c23: pop    r13
    0x27f9c25: pop    r14
    0x27f9c27: pop    r15
    0x27f9c29: pop    rbp
    0x27f9c2a: ret
    */
    throw "TODO: reconstruct 0x27f9bb0";
}
// XP2 pending 0x27f9c60
void GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType, bool includeTempRoute, GameCore::YieldTypes onlyYield) {
    /* XP2 assembly
    0x27f9c60: sub    rsp,0x58
    0x27f9c64: mov    r10d,DWORD PTR [rsp+0x70]
    0x27f9c69: mov    al,BYTE PTR [rsp+0x68]
    0x27f9c6d: mov    edi,DWORD PTR [rsp+0x60]
    0x27f9c71: mov    DWORD PTR [rsp+0x30],esi
    0x27f9c75: mov    DWORD PTR [rsp+0x34],edx
    0x27f9c79: mov    DWORD PTR [rsp+0x38],ecx
    0x27f9c7d: mov    DWORD PTR [rsp+0x3c],r8d
    0x27f9c82: mov    QWORD PTR [rsp+0x40],r9
    0x27f9c87: mov    DWORD PTR [rsp+0x48],edi
    0x27f9c8b: mov    BYTE PTR [rsp+0x4c],al
    0x27f9c8f: mov    DWORD PTR [rsp+0x50],r10d
    0x27f9c94: mov    rax,QWORD PTR [rsp+0x50]
    0x27f9c99: mov    QWORD PTR [rsp+0x20],rax
    0x27f9c9e: movups xmm0,XMMWORD PTR [rsp+0x30]
    0x27f9ca3: movups xmm1,XMMWORD PTR [rsp+0x40]
    0x27f9ca8: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9cad: movups XMMWORD PTR [rsp],xmm0
    0x27f9cb1: call   27f9cc0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_16>(GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_16)>
    0x27f9cb6: add    rsp,0x58
    0x27f9cba: ret
    */
    throw "TODO: reconstruct 0x27f9c60";
}
// XP2 pending 0x27f9cf0
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x27f9cf0: push   rbp
    0x27f9cf1: push   r15
    0x27f9cf3: push   r14
    0x27f9cf5: push   r13
    0x27f9cf7: push   r12
    0x27f9cf9: push   rbx
    0x27f9cfa: sub    rsp,0x48
    0x27f9cfe: mov    r14d,r9d
    0x27f9d01: mov    r15d,r8d
    0x27f9d04: mov    r12d,ecx
    0x27f9d07: mov    ebp,edx
    0x27f9d09: mov    rbx,rdi
    0x27f9d0c: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9d14: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9d19: mov    QWORD PTR [rsp+0x28],rbx
    0x27f9d1e: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9d22: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9d27: mov    DWORD PTR [rsp+0x38],r15d
    0x27f9d2c: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9d31: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9d36: mov    eax,DWORD PTR [rsp+0x88]
    0x27f9d3d: mov    DWORD PTR [rsp+0x44],eax
    0x27f9d41: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f9d46: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9d4b: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9d50: movups XMMWORD PTR [rsp],xmm0
    0x27f9d54: call   27f9d70 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_17>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const::$_17)>
    0x27f9d59: mov    rax,rbx
    0x27f9d5c: add    rsp,0x48
    0x27f9d60: pop    rbx
    0x27f9d61: pop    r12
    0x27f9d63: pop    r13
    0x27f9d65: pop    r14
    0x27f9d67: pop    r15
    0x27f9d69: pop    rbp
    0x27f9d6a: ret
    */
    throw "TODO: reconstruct 0x27f9cf0";
}
// XP2 pending 0x27f9da0
void GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType, bool includeTempRoute, GameCore::YieldTypes onlyYield) {
    /* XP2 assembly
    0x27f9da0: sub    rsp,0x58
    0x27f9da4: mov    r10d,DWORD PTR [rsp+0x70]
    0x27f9da9: mov    al,BYTE PTR [rsp+0x68]
    0x27f9dad: mov    edi,DWORD PTR [rsp+0x60]
    0x27f9db1: mov    DWORD PTR [rsp+0x30],esi
    0x27f9db5: mov    DWORD PTR [rsp+0x34],edx
    0x27f9db9: mov    DWORD PTR [rsp+0x38],ecx
    0x27f9dbd: mov    DWORD PTR [rsp+0x3c],r8d
    0x27f9dc2: mov    QWORD PTR [rsp+0x40],r9
    0x27f9dc7: mov    DWORD PTR [rsp+0x48],edi
    0x27f9dcb: mov    BYTE PTR [rsp+0x4c],al
    0x27f9dcf: mov    DWORD PTR [rsp+0x50],r10d
    0x27f9dd4: mov    rax,QWORD PTR [rsp+0x50]
    0x27f9dd9: mov    QWORD PTR [rsp+0x20],rax
    0x27f9dde: movups xmm0,XMMWORD PTR [rsp+0x30]
    0x27f9de3: movups xmm1,XMMWORD PTR [rsp+0x40]
    0x27f9de8: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9ded: movups XMMWORD PTR [rsp],xmm0
    0x27f9df1: call   27f9e00 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_18>(GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_18)>
    0x27f9df6: add    rsp,0x58
    0x27f9dfa: ret
    */
    throw "TODO: reconstruct 0x27f9da0";
}
// XP2 pending 0x27f9e30
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateOriginReligiousPressureFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ReligionTypes religion) const {
    /* XP2 assembly
    0x27f9e30: push   rbp
    0x27f9e31: push   r15
    0x27f9e33: push   r14
    0x27f9e35: push   r13
    0x27f9e37: push   r12
    0x27f9e39: push   rbx
    0x27f9e3a: sub    rsp,0x48
    0x27f9e3e: mov    r14d,r9d
    0x27f9e41: mov    r15d,r8d
    0x27f9e44: mov    r12d,ecx
    0x27f9e47: mov    ebp,edx
    0x27f9e49: mov    rbx,rdi
    0x27f9e4c: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9e54: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9e59: mov    QWORD PTR [rsp+0x28],rbx
    0x27f9e5e: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9e62: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9e67: mov    DWORD PTR [rsp+0x38],r15d
    0x27f9e6c: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9e71: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9e76: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f9e7b: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9e80: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9e85: movups XMMWORD PTR [rsp],xmm0
    0x27f9e89: call   27f9ea0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateOriginReligiousPressureFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const::$_19>(GameCore::Cache::Trade::Manager::CalculateOriginReligiousPressureFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const::$_19)>
    0x27f9e8e: mov    rax,rbx
    0x27f9e91: add    rsp,0x48
    0x27f9e95: pop    rbx
    0x27f9e96: pop    r12
    0x27f9e98: pop    r13
    0x27f9e9a: pop    r14
    0x27f9e9c: pop    r15
    0x27f9e9e: pop    rbp
    0x27f9e9f: ret
    */
    throw "TODO: reconstruct 0x27f9e30";
}
// XP2 pending 0x27f9ed0
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateDestinationReligiousPressureFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ReligionTypes religion) const {
    /* XP2 assembly
    0x27f9ed0: push   rbp
    0x27f9ed1: push   r15
    0x27f9ed3: push   r14
    0x27f9ed5: push   r13
    0x27f9ed7: push   r12
    0x27f9ed9: push   rbx
    0x27f9eda: sub    rsp,0x48
    0x27f9ede: mov    r14d,r9d
    0x27f9ee1: mov    r15d,r8d
    0x27f9ee4: mov    r12d,ecx
    0x27f9ee7: mov    ebp,edx
    0x27f9ee9: mov    rbx,rdi
    0x27f9eec: mov    r13d,DWORD PTR [rsp+0x80]
    0x27f9ef4: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9ef9: mov    QWORD PTR [rsp+0x28],rbx
    0x27f9efe: mov    DWORD PTR [rsp+0x30],ebp
    0x27f9f02: mov    DWORD PTR [rsp+0x34],r12d
    0x27f9f07: mov    DWORD PTR [rsp+0x38],r15d
    0x27f9f0c: mov    DWORD PTR [rsp+0x3c],r14d
    0x27f9f11: mov    DWORD PTR [rsp+0x40],r13d
    0x27f9f16: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x27f9f1b: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x27f9f20: movups XMMWORD PTR [rsp+0x10],xmm1
    0x27f9f25: movups XMMWORD PTR [rsp],xmm0
    0x27f9f29: call   27f9f40 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateDestinationReligiousPressureFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const::$_20>(GameCore::Cache::Trade::Manager::CalculateDestinationReligiousPressureFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const::$_20)>
    0x27f9f2e: mov    rax,rbx
    0x27f9f31: add    rsp,0x48
    0x27f9f35: pop    rbx
    0x27f9f36: pop    r12
    0x27f9f38: pop    r13
    0x27f9f3a: pop    r14
    0x27f9f3c: pop    r15
    0x27f9f3e: pop    rbp
    0x27f9f3f: ret
    */
    throw "TODO: reconstruct 0x27f9ed0";
}
// XP2 pending 0x27f9f70
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x27f9f70: push   rbp
    0x27f9f71: push   r15
    0x27f9f73: push   r14
    0x27f9f75: push   rbx
    0x27f9f76: sub    rsp,0x38
    0x27f9f7a: mov    r14d,r8d
    0x27f9f7d: mov    r15d,ecx
    0x27f9f80: mov    ebx,edx
    0x27f9f82: mov    rbp,rdi
    0x27f9f85: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27f9f8a: mov    QWORD PTR [rsp+0x20],rbp
    0x27f9f8f: mov    DWORD PTR [rsp+0x28],ebx
    0x27f9f93: mov    DWORD PTR [rsp+0x2c],r15d
    0x27f9f98: mov    DWORD PTR [rsp+0x30],r14d
    0x27f9f9d: mov    rax,QWORD PTR [rsp+0x30]
    0x27f9fa2: mov    QWORD PTR [rsp+0x10],rax
    0x27f9fa7: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x27f9fac: movups XMMWORD PTR [rsp],xmm0
    0x27f9fb0: call   27f9fd0 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_21>(GameCore::Cache::Trade::Manager::CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_21)>
    0x27f9fb5: mov    rax,rbp
    0x27f9fb8: add    rsp,0x38
    0x27f9fbc: pop    rbx
    0x27f9fbd: pop    r14
    0x27f9fbf: pop    r15
    0x27f9fc1: pop    rbp
    0x27f9fc2: ret
    */
    throw "TODO: reconstruct 0x27f9f70";
}
// XP2 pending 0x27fa000
GameCore::FixedPoint GameCore::Cache::Trade::Manager::CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x27fa000: push   rbp
    0x27fa001: push   r15
    0x27fa003: push   r14
    0x27fa005: push   rbx
    0x27fa006: sub    rsp,0x38
    0x27fa00a: mov    r14d,r8d
    0x27fa00d: mov    r15d,ecx
    0x27fa010: mov    ebx,edx
    0x27fa012: mov    rbp,rdi
    0x27fa015: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27fa01a: mov    QWORD PTR [rsp+0x20],rbp
    0x27fa01f: mov    DWORD PTR [rsp+0x28],ebx
    0x27fa023: mov    DWORD PTR [rsp+0x2c],r15d
    0x27fa028: mov    DWORD PTR [rsp+0x30],r14d
    0x27fa02d: mov    rax,QWORD PTR [rsp+0x30]
    0x27fa032: mov    QWORD PTR [rsp+0x10],rax
    0x27fa037: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x27fa03c: movups XMMWORD PTR [rsp],xmm0
    0x27fa040: call   27fa060 <void (anonymous namespace)::ExecuteGameCore<GameCore::Cache::Trade::Manager::CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_22>(GameCore::Cache::Trade::Manager::CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const::$_22)>
    0x27fa045: mov    rax,rbp
    0x27fa048: add    rsp,0x38
    0x27fa04c: pop    rbx
    0x27fa04d: pop    r14
    0x27fa04f: pop    r15
    0x27fa051: pop    rbp
    0x27fa052: ret
    */
    throw "TODO: reconstruct 0x27fa000";
}
// XP2 pending 0x27fa090
bool GameCore::Cache::Trade::Manager::GetTradeRoutePath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::Cache::Trade::MovementNodeArray & pathPlots) {
    /* XP2 assembly
    0x27fa090: push   rbp
    0x27fa091: push   r15
    0x27fa093: push   r14
    0x27fa095: push   r13
    0x27fa097: push   r12
    0x27fa099: push   rbx
    0x27fa09a: sub    rsp,0xc8
    0x27fa0a1: mov    r12d,r8d
    0x27fa0a4: mov    r13d,ecx
    0x27fa0a7: mov    ebp,edx
    0x27fa0a9: mov    r14d,esi
    0x27fa0ac: mov    QWORD PTR [rsp+0x48],r9
    0x27fa0b1: mov    rdi,r9
    0x27fa0b4: call   1f28860 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27fa0b9: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27fa0be: mov    rcx,QWORD PTR [rax]
    0x27fa0c1: mov    rdi,rax
    0x27fa0c4: call   QWORD PTR [rcx+0x40]
    0x27fa0c7: lea    rbx,[rsp+0xa8]
    0x27fa0cf: mov    rdi,rbx
    0x27fa0d2: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x27fa0d7: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x27fa0dc: mov    r15,rax
    0x27fa0df: lea    rdi,[rsp+0x28]
    0x27fa0e4: mov    esi,r14d
    0x27fa0e7: mov    edx,ebp
    0x27fa0e9: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x27fa0ee: lea    rdi,[rsp+0x20]
    0x27fa0f3: mov    esi,r13d
    0x27fa0f6: mov    edx,r12d
    0x27fa0f9: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x27fa0fe: lea    rdi,[rsp+0xa0]
    0x27fa106: lea    rsi,[rsp+0x28]
    0x27fa10b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa110: lea    rdi,[rsp+0x98]
    0x27fa118: lea    rsi,[rsp+0x20]
    0x27fa11d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa122: lea    rsi,[rsp+0xa0]
    0x27fa12a: lea    rdx,[rsp+0x98]
    0x27fa132: mov    rdi,r15
    0x27fa135: call   1f481b0 <GameCore::Trade::Manager::HasExistingPath(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x27fa13a: test   al,al
    0x27fa13c: je     27fa18b
    0x27fa13e: lea    rdi,[rsp+0x90]
    0x27fa146: lea    rsi,[rsp+0x28]
    0x27fa14b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa150: lea    rdi,[rsp+0x88]
    0x27fa158: lea    rsi,[rsp+0x20]
    0x27fa15d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa162: lea    rsi,[rsp+0x90]
    0x27fa16a: lea    rdx,[rsp+0x88]
    0x27fa172: mov    rdi,r15
    0x27fa175: call   1f6af50 <GameCore::Trade::Manager::GetExistingPath(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x27fa17a: mov    rbx,rax
    0x27fa17d: test   rbx,rbx
    0x27fa180: setne  r12b
    0x27fa184: jne    27fa1c7
    0x27fa186: jmp    27fa3ee
    0x27fa18b: lea    rdi,[rsp+0x80]
    0x27fa193: lea    rsi,[rsp+0x28]
    0x27fa198: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa19d: lea    rdi,[rsp+0x78]
    0x27fa1a2: lea    rsi,[rsp+0x20]
    0x27fa1a7: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa1ac: lea    rsi,[rsp+0x80]
    0x27fa1b4: lea    rdx,[rsp+0x78]
    0x27fa1b9: mov    rdi,r15
    0x27fa1bc: mov    rcx,rbx
    0x27fa1bf: call   1e39530 <GameCore::Trade::Manager::FindNewPath(GameCore::Player::CityID, GameCore::Player::CityID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x27fa1c4: mov    r12d,eax
    0x27fa1c7: mov    rdi,rbx
    0x27fa1ca: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x27fa1cf: test   eax,eax
    0x27fa1d1: je     27fa3ee
    0x27fa1d7: mov    rdi,rbx
    0x27fa1da: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x27fa1df: mov    r15d,eax
    0x27fa1e2: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27fa1e7: mov    QWORD PTR [rsp+0x18],rax
    0x27fa1ec: call   1f97670 <GameCore::Map::Route::Manager::Get()@plt>
    0x27fa1f1: mov    QWORD PTR [rsp+0x10],rax
    0x27fa1f6: mov    BYTE PTR [rsp+0xf],r12b
    0x27fa1fb: mov    QWORD PTR [rsp+0x50],rbx
    0x27fa200: mov    r12,QWORD PTR [rsp+0x18]
    0x27fa205: mov    rdi,r12
    0x27fa208: mov    esi,r14d
    0x27fa20b: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x27fa210: mov    QWORD PTR [rsp+0x68],rax
    0x27fa215: mov    rdi,r12
    0x27fa218: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x27fa21d: mov    DWORD PTR [rsp+0x3c],eax
    0x27fa221: mov    rdi,r12
    0x27fa224: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x27fa229: mov    DWORD PTR [rsp+0x38],eax
    0x27fa22d: mov    rdi,r12
    0x27fa230: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x27fa235: mov    r13d,eax
    0x27fa238: mov    rdi,r12
    0x27fa23b: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27fa240: mov    ebx,eax
    0x27fa242: mov    ebp,r15d
    0x27fa245: mov    rdi,QWORD PTR [rsp+0x48]
    0x27fa24a: mov    rsi,rbp
    0x27fa24d: call   1eed5d0 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27fa252: test   r15d,r15d
    0x27fa255: je     27fa3e9
    0x27fa25b: mov    r14d,0xffffffff
    0x27fa261: xor    r15d,r15d
    0x27fa264: movzx  eax,r13b
    0x27fa268: mov    DWORD PTR [rsp+0x34],eax
    0x27fa26c: movzx  eax,bl
    0x27fa26f: mov    DWORD PTR [rsp+0x30],eax
    0x27fa273: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27fa280: mov    rdi,QWORD PTR [rsp+0x50]
    0x27fa285: mov    esi,r15d
    0x27fa288: call   1ee5c40 <eastl::vector<int, eastl::allocator>::at(unsigned int) const@plt>
    0x27fa28d: mov    ebx,DWORD PTR [rax]
    0x27fa28f: lea    rdi,[rsp+0x58]
    0x27fa294: mov    rsi,r12
    0x27fa297: mov    edx,ebx
    0x27fa299: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x27fa29e: mov    rdi,QWORD PTR [rsp+0x48]
    0x27fa2a3: mov    rsi,r15
    0x27fa2a6: call   1eb2370 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27fa2ab: mov    r13,rax
    0x27fa2ae: mov    DWORD PTR [r13+0x0],ebx
    0x27fa2b2: mov    WORD PTR [r13+0x6],r14w
    0x27fa2b7: mov    WORD PTR [r13+0x4],0xffff
    0x27fa2be: mov    rdi,QWORD PTR [rsp+0x68]
    0x27fa2c3: mov    esi,ebx
    0x27fa2c5: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x27fa2ca: mov    r14d,0xffffffff
    0x27fa2d0: test   al,al
    0x27fa2d2: je     27fa340
    0x27fa2d4: lea    rax,[r15+0x1]
    0x27fa2d8: cmp    rax,rbp
    0x27fa2db: jae    27fa340
    0x27fa2dd: lea    esi,[r15+0x1]
    0x27fa2e1: mov    rdi,QWORD PTR [rsp+0x50]
    0x27fa2e6: call   1ee5c40 <eastl::vector<int, eastl::allocator>::at(unsigned int) const@plt>
    0x27fa2eb: mov    edx,DWORD PTR [rax]
    0x27fa2ed: mov    rsi,r12
    0x27fa2f0: lea    r12,[rsp+0x70]
    0x27fa2f5: mov    rdi,r12
    0x27fa2f8: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x27fa2fd: lea    rbx,[rsp+0x58]
    0x27fa302: mov    rdi,rbx
    0x27fa305: mov    rsi,r12
    0x27fa308: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x27fa30d: mov    r14d,0xffffffff
    0x27fa313: test   al,al
    0x27fa315: je     27fa338
    0x27fa317: mov    rdi,rbx
    0x27fa31a: mov    rsi,r12
    0x27fa31d: mov    edx,DWORD PTR [rsp+0x3c]
    0x27fa321: mov    ecx,DWORD PTR [rsp+0x38]
    0x27fa325: mov    r8d,DWORD PTR [rsp+0x34]
    0x27fa32a: mov    r9d,DWORD PTR [rsp+0x30]
    0x27fa32f: call   1f3e210 <GameCore::Map::IsAdjacentPlotCoord(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x27fa334: test   al,al
    0x27fa336: je     27fa352
    0x27fa338: mov    r12,QWORD PTR [rsp+0x18]
    0x27fa33d: nop    DWORD PTR [rax]
    0x27fa340: add    r15,0x1
    0x27fa344: cmp    r15,rbp
    0x27fa347: jb     27fa280
    0x27fa34d: jmp    27fa3e9
    0x27fa352: mov    rsi,rbx
    0x27fa355: mov    rbx,QWORD PTR [rsp+0x10]
    0x27fa35a: mov    rdi,rbx
    0x27fa35d: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x27fa362: mov    QWORD PTR [rsp+0x40],rax
    0x27fa367: mov    r12,QWORD PTR [rsp+0x18]
    0x27fa36c: mov    rdi,rbx
    0x27fa36f: lea    rbx,[rsp+0x70]
    0x27fa374: mov    rsi,rbx
    0x27fa377: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x27fa37c: cmp    QWORD PTR [rsp+0x40],0x0
    0x27fa382: je     27fa340
    0x27fa384: test   rax,rax
    0x27fa387: lea    rsi,[rsp+0x58]
    0x27fa38c: je     27fa340
    0x27fa38e: mov    QWORD PTR [rsp+0x60],rax
    0x27fa393: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fa398: mov    rdx,rbx
    0x27fa39b: call   1f84e80 <GameCore::Map::Route::Manager::GetSharedArea(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x27fa3a0: mov    rbx,rax
    0x27fa3a3: test   rbx,rbx
    0x27fa3a6: je     27fa340
    0x27fa3a8: mov    rdi,QWORD PTR [rsp+0x40]
    0x27fa3ad: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x27fa3b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fa3b7: mov    rsi,rbx
    0x27fa3ba: mov    rdx,rax
    0x27fa3bd: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x27fa3c2: mov    WORD PTR [r13+0x4],ax
    0x27fa3c7: mov    rdi,QWORD PTR [rsp+0x60]
    0x27fa3cc: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x27fa3d1: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fa3d6: mov    rsi,rbx
    0x27fa3d9: mov    rdx,rax
    0x27fa3dc: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x27fa3e1: mov    r14d,eax
    0x27fa3e4: jmp    27fa340
    0x27fa3e9: mov    r12b,BYTE PTR [rsp+0xf]
    0x27fa3ee: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27fa3f3: mov    rcx,QWORD PTR [rax]
    0x27fa3f6: mov    rdi,rax
    0x27fa3f9: call   QWORD PTR [rcx+0x38]
    0x27fa3fc: lea    rdi,[rsp+0xa8]
    0x27fa404: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x27fa409: mov    eax,r12d
    0x27fa40c: add    rsp,0xc8
    0x27fa413: pop    rbx
    0x27fa414: pop    r12
    0x27fa416: pop    r13
    0x27fa418: pop    r14
    0x27fa41a: pop    r15
    0x27fa41c: pop    rbp
    0x27fa41d: ret
    0x27fa41e: jmp    27fa436
    0x27fa420: jmp    27fa436
    0x27fa422: jmp    27fa436
    0x27fa424: jmp    27fa436
    0x27fa426: jmp    27fa436
    0x27fa428: jmp    27fa436
    0x27fa42a: jmp    27fa436
    0x27fa42c: jmp    27fa436
    0x27fa42e: jmp    27fa436
    0x27fa430: jmp    27fa436
    0x27fa432: jmp    27fa436
    0x27fa434: jmp    27fa436
    0x27fa436: mov    rbx,rax
    0x27fa439: lea    rdi,[rsp+0xa8]
    0x27fa441: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x27fa446: mov    rdi,rbx
    0x27fa449: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27fa090";
}
// XP2 pending 0x27f9350
void GameCore::Cache::Trade::Manager::Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x27f9350: ret
    */
    throw "TODO: reconstruct 0x27f9350";
}
// XP2 pending 0x27f9360
void GameCore::Cache::Trade::Manager::Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27f9360: ret
    */
    throw "TODO: reconstruct 0x27f9360";
}
#endif // XP2 scaffold
