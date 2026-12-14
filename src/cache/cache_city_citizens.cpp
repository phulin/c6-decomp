
#if 0 // XP2 scaffold
// GameCore::Cache::City::Citizens
// XP2 pending 0x271b270
GameCore::Cache::City::Citizens::~Citizens() {
    /* XP2 assembly
    0x271b270: add    rdi,0x8
    0x271b274: jmp    1ea05a0 <GameCore::Cache::City::Citizens::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x271b270";
}
// XP2 pending 0x2710380
GameCore::Cache::City::Citizens::Citizens(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x2710380: mov    QWORD PTR [rdi],rsi
    0x2710383: add    rdi,0x8
    0x2710387: jmp    1f9fe10 <GameCore::Cache::City::Citizens::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2710380";
}
// XP2 pending 0x2710390
void GameCore::Cache::City::Citizens::Initialize(const GameCore::City::Citizens * pkCityCitizens, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2710390: xor    edx,edx
    0x2710392: xor    ecx,ecx
    0x2710394: jmp    1e5e200 <GameCore::Cache::City::Citizens::Update(GameCore::City::Citizens const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2710390";
}
// XP2 pending 0x27103a0
void GameCore::Cache::City::Citizens::Update(const GameCore::City::Citizens * pkCityCitizens, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27103a0: push   r14
    0x27103a2: push   rbx
    0x27103a3: push   rax
    0x27103a4: mov    r14,rsi
    0x27103a7: mov    rbx,rdi
    0x27103aa: test   ecx,ecx
    0x27103ac: je     27103b6
    0x27103ae: mov    rdi,r14
    0x27103b1: call   1ea9960 <GameCore::Cache::City::Citizens::Check(GameCore::City::Citizens const*, GameCore::Cache::City::Citizens::Values const&)@plt>
    0x27103b6: add    rbx,0x8
    0x27103ba: mov    rdi,r14
    0x27103bd: mov    rsi,rbx
    0x27103c0: add    rsp,0x8
    0x27103c4: pop    rbx
    0x27103c5: pop    r14
    0x27103c7: jmp    1f87410 <GameCore::Cache::City::Citizens::Fill(GameCore::City::Citizens const*, GameCore::Cache::City::Citizens::Values&)@plt>
    */
    throw "TODO: reconstruct 0x27103a0";
}
// XP2 pending 0x2710550
void GameCore::Cache::City::Citizens::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2710550: push   r14
    0x2710552: push   rbx
    0x2710553: push   rax
    0x2710554: mov    r14,rsi
    0x2710557: mov    rbx,rdi
    0x271055a: lea    rsi,[r14+0x8]
    0x271055e: lea    rdi,[rbx+0x8]
    0x2710562: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2710567: lea    rsi,[r14+0x20]
    0x271056b: lea    rdi,[rbx+0x20]
    0x271056f: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2710574: lea    rsi,[r14+0x38]
    0x2710578: lea    rdi,[rbx+0x38]
    0x271057c: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2710581: add    r14,0x50
    0x2710585: add    rbx,0x50
    0x2710589: mov    rdi,rbx
    0x271058c: mov    rsi,r14
    0x271058f: add    rsp,0x8
    0x2710593: pop    rbx
    0x2710594: pop    r14
    0x2710596: jmp    1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x2710550";
}
// XP2 pending 0x27105a0
bool GameCore::Cache::City::Citizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27105a0: push   rax
    0x27105a1: call   1e410a0 <GameCore::Cache::City::Citizens::GetPlotWorkers(GameCore::PlotCoord const&) const@plt>
    0x27105a6: test   eax,eax
    0x27105a8: setg   al
    0x27105ab: pop    rcx
    0x27105ac: ret
    */
    throw "TODO: reconstruct 0x27105a0";
}
// XP2 pending 0x27105b0
int GameCore::Cache::City::Citizens::GetPlotWorkers(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27105b0: push   r15
    0x27105b2: push   r14
    0x27105b4: push   rbx
    0x27105b5: sub    rsp,0x10
    0x27105b9: mov    r14,rsi
    0x27105bc: mov    rbx,rdi
    0x27105bf: mov    rsi,QWORD PTR [rbx]
    0x27105c2: test   rsi,rsi
    0x27105c5: je     27105eb
    0x27105c7: lea    r15,[rsp+0x8]
    0x27105cc: mov    rdi,r15
    0x27105cf: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27105d4: mov    rdi,r15
    0x27105d7: mov    rsi,r14
    0x27105da: call   1fafcc0 <GameCore::Cache::City::Manager::GetCityIndexFromPlot(GameCore::Player::ComponentID const&, GameCore::PlotCoord const&)@plt>
    0x27105df: mov    rdi,rbx
    0x27105e2: mov    esi,eax
    0x27105e4: call   1fa7f80 <GameCore::Cache::City::Citizens::GetPlotIndexWorkers(int) const@plt>
    0x27105e9: jmp    27105ed
    0x27105eb: xor    eax,eax
    0x27105ed: add    rsp,0x10
    0x27105f1: pop    rbx
    0x27105f2: pop    r14
    0x27105f4: pop    r15
    0x27105f6: ret
    */
    throw "TODO: reconstruct 0x27105b0";
}
// XP2 pending 0x2710650
bool GameCore::Cache::City::Citizens::IsFavoredYield(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2710650: push   rbp
    0x2710651: push   rbx
    0x2710652: push   rax
    0x2710653: mov    ebp,esi
    0x2710655: mov    rbx,rdi
    0x2710658: add    rbx,0x38
    0x271065c: mov    rdi,rbx
    0x271065f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2710664: cmp    eax,ebp
    0x2710666: jle    271067b
    0x2710668: movsxd rsi,ebp
    0x271066b: mov    rdi,rbx
    0x271066e: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2710673: cmp    BYTE PTR [rax],0x0
    0x2710676: setne  al
    0x2710679: jmp    271067d
    0x271067b: xor    eax,eax
    0x271067d: add    rsp,0x8
    0x2710681: pop    rbx
    0x2710682: pop    rbp
    0x2710683: ret
    */
    throw "TODO: reconstruct 0x2710650";
}
// XP2 pending 0x2710690
bool GameCore::Cache::City::Citizens::IsDisfavoredYield(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2710690: push   rbp
    0x2710691: push   rbx
    0x2710692: push   rax
    0x2710693: mov    ebp,esi
    0x2710695: mov    rbx,rdi
    0x2710698: add    rbx,0x50
    0x271069c: mov    rdi,rbx
    0x271069f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27106a4: cmp    eax,ebp
    0x27106a6: jle    27106bb
    0x27106a8: movsxd rsi,ebp
    0x27106ab: mov    rdi,rbx
    0x27106ae: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27106b3: cmp    BYTE PTR [rax],0x0
    0x27106b6: setne  al
    0x27106b9: jmp    27106bd
    0x27106bb: xor    eax,eax
    0x27106bd: add    rsp,0x8
    0x27106c1: pop    rbx
    0x27106c2: pop    rbp
    0x27106c3: ret
    */
    throw "TODO: reconstruct 0x2710690";
}
// XP2 pending 0x2710600
int GameCore::Cache::City::Citizens::GetPlotIndexWorkers(int iCityPlotIndex) const {
    /* XP2 assembly
    0x2710600: push   rbp
    0x2710601: push   r15
    0x2710603: push   r14
    0x2710605: push   rbx
    0x2710606: push   rax
    0x2710607: mov    ebp,esi
    0x2710609: mov    r14,rdi
    0x271060c: xor    ebx,ebx
    0x271060e: test   ebp,ebp
    0x2710610: js     2710643
    0x2710612: lea    r15,[r14+0x8]
    0x2710616: mov    rdi,r15
    0x2710619: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x271061e: cmp    eax,ebp
    0x2710620: jle    2710643
    0x2710622: movsxd rbp,ebp
    0x2710625: mov    rdi,r15
    0x2710628: mov    rsi,rbp
    0x271062b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2710630: mov    ebx,DWORD PTR [rax]
    0x2710632: add    r14,0x20
    0x2710636: mov    rdi,r14
    0x2710639: mov    rsi,rbp
    0x271063c: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2710641: add    ebx,DWORD PTR [rax]
    0x2710643: mov    eax,ebx
    0x2710645: add    rsp,0x8
    0x2710649: pop    rbx
    0x271064a: pop    r14
    0x271064c: pop    r15
    0x271064e: pop    rbp
    0x271064f: ret
    */
    throw "TODO: reconstruct 0x2710600";
}
// XP2 pending 0x2710420
void GameCore::Cache::City::Citizens::Fill(const GameCore::City::Citizens * pkCityCitizens, GameCore::Cache::City::Citizens::Values & kValues) {
    /* XP2 assembly
    0x2710420: push   rbp
    0x2710421: push   r15
    0x2710423: push   r14
    0x2710425: push   r13
    0x2710427: push   r12
    0x2710429: push   rbx
    0x271042a: sub    rsp,0x18
    0x271042e: mov    r12,rsi
    0x2710431: mov    r14,rdi
    0x2710434: lea    rdi,[r14+0x8]
    0x2710438: mov    QWORD PTR [rsp+0x8],rdi
    0x271043d: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2710442: mov    ebx,eax
    0x2710444: lea    rdi,[r14+0x20]
    0x2710448: mov    QWORD PTR [rsp+0x10],rdi
    0x271044d: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2710452: mov    ebp,eax
    0x2710454: mov    r15d,ebx
    0x2710457: mov    rdi,r12
    0x271045a: mov    rsi,r15
    0x271045d: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2710462: lea    r13,[r12+0x18]
    0x2710467: mov    ebx,ebp
    0x2710469: mov    rdi,r13
    0x271046c: mov    rsi,rbx
    0x271046f: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2710474: mov    rdi,r12
    0x2710477: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x271047c: mov    rbp,rax
    0x271047f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2710484: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2710489: shl    r15,0x2
    0x271048d: mov    rdi,rbp
    0x2710490: mov    rsi,rax
    0x2710493: mov    rdx,r15
    0x2710496: call   1e25e30 <memcpy@plt>
    0x271049b: mov    rdi,r13
    0x271049e: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27104a3: mov    rbp,rax
    0x27104a6: mov    rdi,QWORD PTR [rsp+0x10]
    0x27104ab: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27104b0: shl    rbx,0x2
    0x27104b4: mov    rdi,rbp
    0x27104b7: mov    rsi,rax
    0x27104ba: mov    rdx,rbx
    0x27104bd: call   1e25e30 <memcpy@plt>
    0x27104c2: lea    r15,[r14+0x38]
    0x27104c6: mov    rdi,r15
    0x27104c9: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27104ce: lea    rbp,[r12+0x30]
    0x27104d3: mov    ebx,eax
    0x27104d5: mov    rdi,rbp
    0x27104d8: mov    rsi,rbx
    0x27104db: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27104e0: add    r12,0x48
    0x27104e4: mov    rdi,r12
    0x27104e7: mov    rsi,rbx
    0x27104ea: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27104ef: mov    rdi,rbp
    0x27104f2: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27104f7: mov    rbp,rax
    0x27104fa: mov    rdi,r15
    0x27104fd: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2710502: mov    rdi,rbp
    0x2710505: mov    rsi,rax
    0x2710508: mov    rdx,rbx
    0x271050b: call   1e25e30 <memcpy@plt>
    0x2710510: mov    rdi,r12
    0x2710513: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2710518: mov    rbp,rax
    0x271051b: add    r14,0x50
    0x271051f: mov    rdi,r14
    0x2710522: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2710527: mov    rdi,rbp
    0x271052a: mov    rsi,rax
    0x271052d: mov    rdx,rbx
    0x2710530: add    rsp,0x18
    0x2710534: pop    rbx
    0x2710535: pop    r12
    0x2710537: pop    r13
    0x2710539: pop    r14
    0x271053b: pop    r15
    0x271053d: pop    rbp
    0x271053e: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x2710420";
}
// XP2 pending 0x27103d0
void GameCore::Cache::City::Citizens::Check(const GameCore::City::Citizens * pkCityCitizens, const GameCore::Cache::City::Citizens::Values & kValues) {
    /* XP2 assembly
    0x27103d0: push   r14
    0x27103d2: push   rbx
    0x27103d3: sub    rsp,0x68
    0x27103d7: mov    rbx,rdi
    0x27103da: lea    r14,[rsp+0x8]
    0x27103df: mov    rdi,r14
    0x27103e2: call   1f9fe10 <GameCore::Cache::City::Citizens::Values::Values()@plt>
    0x27103e7: mov    rdi,rbx
    0x27103ea: mov    rsi,r14
    0x27103ed: call   1f87410 <GameCore::Cache::City::Citizens::Fill(GameCore::City::Citizens const*, GameCore::Cache::City::Citizens::Values&)@plt>
    0x27103f2: lea    rdi,[rsp+0x8]
    0x27103f7: call   1ea05a0 <GameCore::Cache::City::Citizens::Values::~Values()@plt>
    0x27103fc: add    rsp,0x68
    0x2710400: pop    rbx
    0x2710401: pop    r14
    0x2710403: ret
    0x2710404: mov    rbx,rax
    0x2710407: lea    rdi,[rsp+0x8]
    0x271040c: call   1ea05a0 <GameCore::Cache::City::Citizens::Values::~Values()@plt>
    0x2710411: mov    rdi,rbx
    0x2710414: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27103d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Citizens::Values
// XP2 pending 0x27106d0
GameCore::Cache::City::Citizens::Values::Values() {
    /* XP2 assembly
    0x27106d0: push   r15
    0x27106d2: push   r14
    0x27106d4: push   r12
    0x27106d6: push   rbx
    0x27106d7: push   rax
    0x27106d8: mov    rbx,rdi
    0x27106db: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27106e0: lea    r14,[rbx+0x18]
    0x27106e4: mov    rdi,r14
    0x27106e7: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27106ec: lea    r12,[rbx+0x30]
    0x27106f0: mov    rdi,r12
    0x27106f3: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27106f8: lea    rdi,[rbx+0x48]
    0x27106fc: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2710701: add    rsp,0x8
    0x2710705: pop    rbx
    0x2710706: pop    r12
    0x2710708: pop    r14
    0x271070a: pop    r15
    0x271070c: ret
    0x271070d: mov    r15,rax
    0x2710710: mov    rdi,r12
    0x2710713: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2710718: jmp    271071d
    0x271071a: mov    r15,rax
    0x271071d: mov    rdi,r14
    0x2710720: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2710725: jmp    271072a
    0x2710727: mov    r15,rax
    0x271072a: mov    rdi,rbx
    0x271072d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2710732: mov    rdi,r15
    0x2710735: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27106d0";
}
// XP2 pending 0x2710740
GameCore::Cache::City::Citizens::Values::~Values() {
    /* XP2 assembly
    0x2710740: push   rbx
    0x2710741: mov    rbx,rdi
    0x2710744: lea    rdi,[rbx+0x48]
    0x2710748: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x271074d: lea    rdi,[rbx+0x30]
    0x2710751: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2710756: lea    rdi,[rbx+0x18]
    0x271075a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x271075f: mov    rdi,rbx
    0x2710762: pop    rbx
    0x2710763: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2710740";
}
#endif // XP2 scaffold
