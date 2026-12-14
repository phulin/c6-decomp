
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Units
// XP2 pending 0x27f31e0
GameCore::Cache::Player::Units::Units(GameCore::Cache::Player::Instance * pkParent) {
    /* XP2 assembly
    0x27f31e0: mov    QWORD PTR [rdi],rsi
    0x27f31e3: add    rdi,0x8
    0x27f31e7: jmp    1f26220 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::ReflectedIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x27f31e0";
}
// XP2 pending 0x27f31f0
GameCore::Cache::Player::Units::~Units() {
    /* XP2 assembly
    0x27f31f0: add    rdi,0x8
    0x27f31f4: jmp    1f10260 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::~ReflectedIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x27f31f0";
}
// XP2 pending 0x27f3200
void GameCore::Cache::Player::Units::Initialize(const GameCore::Player::Units * pkPlayerUnits, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f3200: push   rbp
    0x27f3201: push   r15
    0x27f3203: push   r14
    0x27f3205: push   r12
    0x27f3207: push   rbx
    0x27f3208: sub    rsp,0x10
    0x27f320c: mov    ebp,edx
    0x27f320e: mov    rbx,rsi
    0x27f3211: mov    r14,rdi
    0x27f3214: mov    rdi,rbx
    0x27f3217: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x27f321c: mov    QWORD PTR [rsp+0x8],rax
    0x27f3221: mov    rdi,rbx
    0x27f3224: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x27f3229: mov    QWORD PTR [rsp],rax
    0x27f322d: mov    rdi,rsp
    0x27f3230: lea    rsi,[rsp+0x8]
    0x27f3235: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f323a: test   al,al
    0x27f323c: je     27f3292
    0x27f323e: add    r14,0x8
    0x27f3242: mov    rbx,rsp
    0x27f3245: movzx  r12d,bpl
    0x27f3249: lea    r15,[rsp+0x8]
    0x27f324e: xchg   ax,ax
    0x27f3250: mov    rdi,rbx
    0x27f3253: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27f3258: mov    rbp,rax
    0x27f325b: mov    rdi,rbp
    0x27f325e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x27f3263: mov    rdi,r14
    0x27f3266: mov    esi,eax
    0x27f3268: call   1e8a860 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27f326d: mov    rdi,rax
    0x27f3270: mov    rsi,rbp
    0x27f3273: mov    edx,r12d
    0x27f3276: call   1ea0740 <GameCore::Cache::Unit::Instance::Initialize(GameCore::Unit::Instance const*, bool)@plt>
    0x27f327b: mov    rdi,rbx
    0x27f327e: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27f3283: mov    rdi,rbx
    0x27f3286: mov    rsi,r15
    0x27f3289: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f328e: test   al,al
    0x27f3290: jne    27f3250
    0x27f3292: add    rsp,0x10
    0x27f3296: pop    rbx
    0x27f3297: pop    r12
    0x27f3299: pop    r14
    0x27f329b: pop    r15
    0x27f329d: pop    rbp
    0x27f329e: ret
    */
    throw "TODO: reconstruct 0x27f3200";
}
// XP2 pending 0x27f32a0
void GameCore::Cache::Player::Units::Uninitialize() {
    /* XP2 assembly
    0x27f32a0: add    rdi,0x8
    0x27f32a4: jmp    1f40b70 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Clear()@plt>
    */
    throw "TODO: reconstruct 0x27f32a0";
}
// XP2 pending 0x27f32b0
void GameCore::Cache::Player::Units::Update(const GameCore::Player::Units * pkPlayerUnits, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27f32b0: push   rbp
    0x27f32b1: push   r15
    0x27f32b3: push   r14
    0x27f32b5: push   r13
    0x27f32b7: push   r12
    0x27f32b9: push   rbx
    0x27f32ba: sub    rsp,0x878
    0x27f32c1: mov    r12d,ecx
    0x27f32c4: mov    ebp,edx
    0x27f32c6: mov    rbx,rsi
    0x27f32c9: mov    r14,rdi
    0x27f32cc: lea    rdi,[rsp+0x450]
    0x27f32d4: call   1f26dc0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::Vector()@plt>
    0x27f32d9: mov    rdi,rbx
    0x27f32dc: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x27f32e1: mov    QWORD PTR [rsp+0x18],rax
    0x27f32e6: mov    rdi,rbx
    0x27f32e9: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x27f32ee: mov    QWORD PTR [rsp+0x10],rax
    0x27f32f3: lea    rdi,[rsp+0x10]
    0x27f32f8: lea    rsi,[rsp+0x18]
    0x27f32fd: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f3302: test   al,al
    0x27f3304: je     27f3390
    0x27f330a: lea    r15,[r14+0x8]
    0x27f330e: lea    rbx,[rsp+0x10]
    0x27f3313: movzx  r13d,bpl
    0x27f3317: movzx  ebp,r12b
    0x27f331b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f3320: mov    rdi,rbx
    0x27f3323: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27f3328: mov    r12,rax
    0x27f332b: mov    rdi,r12
    0x27f332e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x27f3333: test   al,al
    0x27f3335: jne    27f3377
    0x27f3337: mov    rdi,r12
    0x27f333a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x27f333f: mov    DWORD PTR [rsp+0x28],eax
    0x27f3343: lea    rdi,[rsp+0x450]
    0x27f334b: lea    rsi,[rsp+0x28]
    0x27f3350: call   1f107d0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::push_back(unsigned int&&)@plt>
    0x27f3355: mov    rdi,r12
    0x27f3358: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x27f335d: mov    rdi,r15
    0x27f3360: mov    esi,eax
    0x27f3362: call   1e8a860 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27f3367: mov    rdi,rax
    0x27f336a: mov    rsi,r12
    0x27f336d: mov    edx,r13d
    0x27f3370: mov    ecx,ebp
    0x27f3372: call   1e08ce0 <GameCore::Cache::Unit::Instance::Update(GameCore::Unit::Instance const*, bool, bool)@plt>
    0x27f3377: mov    rdi,rbx
    0x27f337a: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27f337f: mov    rdi,rbx
    0x27f3382: lea    rsi,[rsp+0x18]
    0x27f3387: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f338c: test   al,al
    0x27f338e: jne    27f3320
    0x27f3390: lea    rdi,[rsp+0x28]
    0x27f3395: call   1f26dc0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::Vector()@plt>
    0x27f339a: add    r14,0x8
    0x27f339e: mov    rdi,r14
    0x27f33a1: call   1f1f030 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Begin()@plt>
    0x27f33a6: mov    QWORD PTR [rsp+0x20],rax
    0x27f33ab: lea    r12,[rsp+0x20]
    0x27f33b0: lea    r15,[rsp+0x8]
    0x27f33b5: lea    rbx,[rsp+0x450]
    0x27f33bd: lea    r13,[rsp+0x28]
    0x27f33c2: jmp    27f33d8
    0x27f33c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27f33d0: mov    rdi,r12
    0x27f33d3: call   1f1c1c0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x27f33d8: mov    rdi,r14
    0x27f33db: call   1eb10e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End()@plt>
    0x27f33e0: mov    QWORD PTR [rsp+0x8],rax
    0x27f33e5: mov    rdi,r12
    0x27f33e8: mov    rsi,r15
    0x27f33eb: call   1ed17a0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x27f33f0: test   al,al
    0x27f33f2: je     27f3457
    0x27f33f4: mov    rdi,r12
    0x27f33f7: call   1fa37a0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x27f33fc: mov    rdi,rax
    0x27f33ff: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x27f3404: mov    DWORD PTR [rsp+0x8],eax
    0x27f3408: mov    rdi,rbx
    0x27f340b: call   1f09290 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::begin()@plt>
    0x27f3410: mov    rbp,rax
    0x27f3413: jmp    27f3424
    0x27f3415: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27f3420: add    rbp,0x4
    0x27f3424: mov    rdi,rbx
    0x27f3427: call   1e12620 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::end()@plt>
    0x27f342c: cmp    rbp,rax
    0x27f342f: je     27f343a
    0x27f3431: mov    eax,DWORD PTR [rbp+0x0]
    0x27f3434: cmp    eax,DWORD PTR [rsp+0x8]
    0x27f3438: jne    27f3420
    0x27f343a: mov    rdi,rbx
    0x27f343d: call   1e12620 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::end()@plt>
    0x27f3442: cmp    rbp,rax
    0x27f3445: jne    27f33d0
    0x27f3447: mov    rdi,r13
    0x27f344a: mov    rsi,r15
    0x27f344d: call   1f514e0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::push_back(unsigned int const&)@plt>
    0x27f3452: jmp    27f33d0
    0x27f3457: lea    rbp,[rsp+0x28]
    0x27f345c: mov    rdi,rbp
    0x27f345f: call   1f09290 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::begin()@plt>
    0x27f3464: mov    rbx,rax
    0x27f3467: mov    rdi,rbp
    0x27f346a: call   1e12620 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::end()@plt>
    0x27f346f: cmp    rbx,rax
    0x27f3472: je     27f349b
    0x27f3474: lea    rbp,[rsp+0x28]
    0x27f3479: nop    DWORD PTR [rax+0x0]
    0x27f3480: mov    esi,DWORD PTR [rbx]
    0x27f3482: mov    rdi,r14
    0x27f3485: call   1ef4b30 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x27f348a: add    rbx,0x4
    0x27f348e: mov    rdi,rbp
    0x27f3491: call   1e12620 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::end()@plt>
    0x27f3496: cmp    rbx,rax
    0x27f3499: jne    27f3480
    0x27f349b: lea    rdi,[rsp+0x28]
    0x27f34a0: call   1e10fe0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::~Vector()@plt>
    0x27f34a5: lea    rdi,[rsp+0x450]
    0x27f34ad: call   1e10fe0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::~Vector()@plt>
    0x27f34b2: add    rsp,0x878
    0x27f34b9: pop    rbx
    0x27f34ba: pop    r12
    0x27f34bc: pop    r13
    0x27f34be: pop    r14
    0x27f34c0: pop    r15
    0x27f34c2: pop    rbp
    0x27f34c3: ret
    0x27f34c4: jmp    27f34d7
    0x27f34c6: jmp    27f34d2
    0x27f34c8: jmp    27f34d2
    0x27f34ca: jmp    27f34d2
    0x27f34cc: jmp    27f34d7
    0x27f34ce: jmp    27f34d2
    0x27f34d0: jmp    27f34d2
    0x27f34d2: mov    rbx,rax
    0x27f34d5: jmp    27f34e4
    0x27f34d7: mov    rbx,rax
    0x27f34da: lea    rdi,[rsp+0x28]
    0x27f34df: call   1e10fe0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::~Vector()@plt>
    0x27f34e4: lea    rdi,[rsp+0x450]
    0x27f34ec: call   1e10fe0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 256u, 1u, 0u> >::~Vector()@plt>
    0x27f34f1: mov    rdi,rbx
    0x27f34f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f32b0";
}
// XP2 pending 0x27f3500
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::Unit::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f3500: push   rbp
    0x27f3501: push   r15
    0x27f3503: push   r14
    0x27f3505: push   r13
    0x27f3507: push   r12
    0x27f3509: push   rbx
    0x27f350a: sub    rsp,0x18
    0x27f350e: mov    ebp,edx
    0x27f3510: mov    r14,rsi
    0x27f3513: mov    rbx,rdi
    0x27f3516: mov    eax,DWORD PTR [r14]
    0x27f3519: cmp    eax,0x2
    0x27f351c: je     27f35cd
    0x27f3522: cmp    eax,0x1
    0x27f3525: je     27f36a0
    0x27f352b: test   eax,eax
    0x27f352d: jne    27f3723
    0x27f3533: add    rbx,0x8
    0x27f3537: mov    esi,DWORD PTR [r14+0x4]
    0x27f353b: mov    rdi,rbx
    0x27f353e: call   1e8a860 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27f3543: mov    rbx,rax
    0x27f3546: movzx  edx,bpl
    0x27f354a: mov    rdi,rbx
    0x27f354d: mov    rsi,r14
    0x27f3550: call   1f6ca00 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::Unit::EventStream::Entry const&, bool)@plt>
    0x27f3555: mov    rbp,rsp
    0x27f3558: mov    rdi,rbp
    0x27f355b: mov    rsi,rbx
    0x27f355e: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f3563: mov    rdi,rbp
    0x27f3566: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27f356b: test   al,al
    0x27f356d: je     27f3723
    0x27f3573: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27f3578: mov    rcx,QWORD PTR [rax]
    0x27f357b: mov    rdi,rax
    0x27f357e: call   QWORD PTR [rcx+0xc8]
    0x27f3584: mov    rbp,rax
    0x27f3587: cmp    DWORD PTR [r14+0x120],0xffffffff
    0x27f358f: je     27f3723
    0x27f3595: mov    r15,rsp
    0x27f3598: mov    rdi,r15
    0x27f359b: mov    rsi,rbx
    0x27f359e: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27f35a3: lea    r12,[rsp+0x8]
    0x27f35a8: mov    rdi,r12
    0x27f35ab: mov    rsi,rbx
    0x27f35ae: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f35b3: mov    ecx,DWORD PTR [r14+0x120]
    0x27f35ba: mov    rdi,rbp
    0x27f35bd: mov    rsi,r15
    0x27f35c0: mov    rdx,r12
    0x27f35c3: call   1f83800 <GameCore::Map::UnitContainer::AddUnit(GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, unsigned int)@plt>
    0x27f35c8: jmp    27f3723
    0x27f35cd: add    rbx,0x8
    0x27f35d1: mov    esi,DWORD PTR [r14+0x4]
    0x27f35d5: mov    rdi,rbx
    0x27f35d8: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f35dd: mov    rbx,rax
    0x27f35e0: test   rbx,rbx
    0x27f35e3: je     27f3723
    0x27f35e9: mov    r15,rsp
    0x27f35ec: mov    rdi,r15
    0x27f35ef: mov    rsi,rbx
    0x27f35f2: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f35f7: movzx  edx,bpl
    0x27f35fb: mov    rdi,rbx
    0x27f35fe: mov    rsi,r14
    0x27f3601: call   1f6ca00 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::Unit::EventStream::Entry const&, bool)@plt>
    0x27f3606: lea    rbp,[rsp+0x8]
    0x27f360b: mov    rdi,rbp
    0x27f360e: mov    rsi,rbx
    0x27f3611: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f3616: mov    rdi,r15
    0x27f3619: mov    rsi,rbp
    0x27f361c: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x27f3621: test   al,al
    0x27f3623: je     27f3723
    0x27f3629: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27f362e: mov    rcx,QWORD PTR [rax]
    0x27f3631: mov    rdi,rax
    0x27f3634: call   QWORD PTR [rcx+0xc8]
    0x27f363a: mov    r14,rax
    0x27f363d: lea    rbp,[rsp+0x8]
    0x27f3642: mov    rdi,rbp
    0x27f3645: mov    rsi,rbx
    0x27f3648: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27f364d: mov    rdx,rsp
    0x27f3650: mov    ecx,0xffffffff
    0x27f3655: mov    rdi,r14
    0x27f3658: mov    rsi,rbp
    0x27f365b: call   1f85120 <GameCore::Map::UnitContainer::RemoveUnit(GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, unsigned int)@plt>
    0x27f3660: mov    ebp,eax
    0x27f3662: cmp    ebp,0xffffffff
    0x27f3665: je     27f3723
    0x27f366b: lea    r15,[rsp+0x8]
    0x27f3670: mov    rdi,r15
    0x27f3673: mov    rsi,rbx
    0x27f3676: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27f367b: lea    r12,[rsp+0x10]
    0x27f3680: mov    rdi,r12
    0x27f3683: mov    rsi,rbx
    0x27f3686: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f368b: mov    rdi,r14
    0x27f368e: mov    rsi,r15
    0x27f3691: mov    rdx,r12
    0x27f3694: mov    ecx,ebp
    0x27f3696: call   1f83800 <GameCore::Map::UnitContainer::AddUnit(GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, unsigned int)@plt>
    0x27f369b: jmp    27f3723
    0x27f36a0: add    rbx,0x8
    0x27f36a4: mov    esi,DWORD PTR [r14+0x4]
    0x27f36a8: mov    rdi,rbx
    0x27f36ab: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f36b0: mov    rbp,rax
    0x27f36b3: test   rbp,rbp
    0x27f36b6: je     27f3717
    0x27f36b8: mov    r15,rsp
    0x27f36bb: mov    rdi,r15
    0x27f36be: mov    rsi,rbp
    0x27f36c1: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f36c6: mov    rdi,r15
    0x27f36c9: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27f36ce: test   al,al
    0x27f36d0: je     27f3717
    0x27f36d2: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27f36d7: mov    rcx,QWORD PTR [rax]
    0x27f36da: mov    rdi,rax
    0x27f36dd: call   QWORD PTR [rcx+0xc8]
    0x27f36e3: mov    r15,rax
    0x27f36e6: mov    r12,rsp
    0x27f36e9: mov    rdi,r12
    0x27f36ec: mov    rsi,rbp
    0x27f36ef: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27f36f4: lea    r13,[rsp+0x8]
    0x27f36f9: mov    rdi,r13
    0x27f36fc: mov    rsi,rbp
    0x27f36ff: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f3704: mov    ecx,0xffffffff
    0x27f3709: mov    rdi,r15
    0x27f370c: mov    rsi,r12
    0x27f370f: mov    rdx,r13
    0x27f3712: call   1f85120 <GameCore::Map::UnitContainer::RemoveUnit(GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, unsigned int)@plt>
    0x27f3717: mov    esi,DWORD PTR [r14+0x4]
    0x27f371b: mov    rdi,rbx
    0x27f371e: call   1ef4b30 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x27f3723: add    rsp,0x18
    0x27f3727: pop    rbx
    0x27f3728: pop    r12
    0x27f372a: pop    r13
    0x27f372c: pop    r14
    0x27f372e: pop    r15
    0x27f3730: pop    rbp
    0x27f3731: ret
    */
    throw "TODO: reconstruct 0x27f3500";
}
// XP2 pending 0x27f3740
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f3740: push   rbp
    0x27f3741: push   rbx
    0x27f3742: push   rax
    0x27f3743: mov    ebp,edx
    0x27f3745: mov    rbx,rsi
    0x27f3748: add    rdi,0x8
    0x27f374c: mov    esi,DWORD PTR [rbx+0x4]
    0x27f374f: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f3754: test   rax,rax
    0x27f3757: je     27f376e
    0x27f3759: movzx  edx,bpl
    0x27f375d: mov    rdi,rax
    0x27f3760: mov    rsi,rbx
    0x27f3763: add    rsp,0x8
    0x27f3767: pop    rbx
    0x27f3768: pop    rbp
    0x27f3769: jmp    1e5c970 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::UnitArchaeology::EventStream::Entry const&, bool)@plt>
    0x27f376e: add    rsp,0x8
    0x27f3772: pop    rbx
    0x27f3773: pop    rbp
    0x27f3774: ret
    */
    throw "TODO: reconstruct 0x27f3740";
}
// XP2 pending 0x27f3780
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f3780: push   rbp
    0x27f3781: push   rbx
    0x27f3782: push   rax
    0x27f3783: mov    ebp,edx
    0x27f3785: mov    rbx,rsi
    0x27f3788: add    rdi,0x8
    0x27f378c: mov    esi,DWORD PTR [rbx+0x4]
    0x27f378f: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f3794: test   rax,rax
    0x27f3797: je     27f37ae
    0x27f3799: movzx  edx,bpl
    0x27f379d: mov    rdi,rax
    0x27f37a0: mov    rsi,rbx
    0x27f37a3: add    rsp,0x8
    0x27f37a7: pop    rbx
    0x27f37a8: pop    rbp
    0x27f37a9: jmp    1e59780 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::UnitExperience::EventStream::Entry const&, bool)@plt>
    0x27f37ae: add    rsp,0x8
    0x27f37b2: pop    rbx
    0x27f37b3: pop    rbp
    0x27f37b4: ret
    */
    throw "TODO: reconstruct 0x27f3780";
}
// XP2 pending 0x27f37c0
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f37c0: push   rbp
    0x27f37c1: push   rbx
    0x27f37c2: push   rax
    0x27f37c3: mov    ebp,edx
    0x27f37c5: mov    rbx,rsi
    0x27f37c8: add    rdi,0x8
    0x27f37cc: mov    esi,DWORD PTR [rbx+0x4]
    0x27f37cf: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f37d4: test   rax,rax
    0x27f37d7: je     27f37ee
    0x27f37d9: movzx  edx,bpl
    0x27f37dd: mov    rdi,rax
    0x27f37e0: mov    rsi,rbx
    0x27f37e3: add    rsp,0x8
    0x27f37e7: pop    rbx
    0x27f37e8: pop    rbp
    0x27f37e9: jmp    1efdbc0 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::UnitGreatPerson::EventStream::Entry const&, bool)@plt>
    0x27f37ee: add    rsp,0x8
    0x27f37f2: pop    rbx
    0x27f37f3: pop    rbp
    0x27f37f4: ret
    */
    throw "TODO: reconstruct 0x27f37c0";
}
// XP2 pending 0x27f3800
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f3800: push   rbp
    0x27f3801: push   rbx
    0x27f3802: push   rax
    0x27f3803: mov    ebp,edx
    0x27f3805: mov    rbx,rsi
    0x27f3808: add    rdi,0x8
    0x27f380c: mov    esi,DWORD PTR [rbx+0x4]
    0x27f380f: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f3814: test   rax,rax
    0x27f3817: je     27f382e
    0x27f3819: movzx  edx,bpl
    0x27f381d: mov    rdi,rax
    0x27f3820: mov    rsi,rbx
    0x27f3823: add    rsp,0x8
    0x27f3827: pop    rbx
    0x27f3828: pop    rbp
    0x27f3829: jmp    1e7ea00 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::UnitRockBand::EventStream::Entry const&, bool)@plt>
    0x27f382e: add    rsp,0x8
    0x27f3832: pop    rbx
    0x27f3833: pop    rbp
    0x27f3834: ret
    */
    throw "TODO: reconstruct 0x27f3800";
}
// XP2 pending 0x27f3840
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f3840: push   rbp
    0x27f3841: push   rbx
    0x27f3842: push   rax
    0x27f3843: mov    ebp,edx
    0x27f3845: mov    rbx,rsi
    0x27f3848: add    rdi,0x8
    0x27f384c: mov    esi,DWORD PTR [rbx+0x4]
    0x27f384f: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f3854: test   rax,rax
    0x27f3857: je     27f386e
    0x27f3859: movzx  edx,bpl
    0x27f385d: mov    rdi,rax
    0x27f3860: mov    rsi,rbx
    0x27f3863: add    rsp,0x8
    0x27f3867: pop    rbx
    0x27f3868: pop    rbp
    0x27f3869: jmp    1f6f640 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::UnitTrade::EventStream::Entry const&, bool)@plt>
    0x27f386e: add    rsp,0x8
    0x27f3872: pop    rbx
    0x27f3873: pop    rbp
    0x27f3874: ret
    */
    throw "TODO: reconstruct 0x27f3840";
}
// XP2 pending 0x27f3880
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f3880: push   rbp
    0x27f3881: push   rbx
    0x27f3882: push   rax
    0x27f3883: mov    ebp,edx
    0x27f3885: mov    rbx,rsi
    0x27f3888: add    rdi,0x8
    0x27f388c: mov    esi,DWORD PTR [rbx+0x4]
    0x27f388f: call   1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27f3894: test   rax,rax
    0x27f3897: je     27f38ae
    0x27f3899: movzx  edx,bpl
    0x27f389d: mov    rdi,rax
    0x27f38a0: mov    rsi,rbx
    0x27f38a3: add    rsp,0x8
    0x27f38a7: pop    rbx
    0x27f38a8: pop    rbp
    0x27f38a9: jmp    1e09900 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::UnitAbility::EventStream::Entry const&, bool)@plt>
    0x27f38ae: add    rsp,0x8
    0x27f38b2: pop    rbx
    0x27f38b3: pop    rbp
    0x27f38b4: ret
    */
    throw "TODO: reconstruct 0x27f3880";
}
// XP2 pending 0x27f38c0
void GameCore::Cache::Player::Units::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f38c0: push   rbp
    0x27f38c1: push   r15
    0x27f38c3: push   r14
    0x27f38c5: push   r12
    0x27f38c7: push   rbx
    0x27f38c8: sub    rsp,0x10
    0x27f38cc: mov    ebp,edx
    0x27f38ce: mov    r14,rsi
    0x27f38d1: mov    r15,rdi
    0x27f38d4: add    r15,0x8
    0x27f38d8: mov    rdi,r15
    0x27f38db: call   1f1f030 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Begin()@plt>
    0x27f38e0: mov    QWORD PTR [rsp+0x8],rax
    0x27f38e5: mov    rdi,r15
    0x27f38e8: call   1eb10e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End()@plt>
    0x27f38ed: mov    QWORD PTR [rsp],rax
    0x27f38f1: lea    rdi,[rsp+0x8]
    0x27f38f6: mov    rsi,rsp
    0x27f38f9: call   1ed17a0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x27f38fe: test   al,al
    0x27f3900: je     27f3948
    0x27f3902: lea    rbx,[rsp+0x8]
    0x27f3907: movzx  ebp,bpl
    0x27f390b: mov    r12,rsp
    0x27f390e: xchg   ax,ax
    0x27f3910: mov    rdi,rbx
    0x27f3913: call   1fa37a0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x27f3918: mov    rdi,rax
    0x27f391b: mov    rsi,r14
    0x27f391e: mov    edx,ebp
    0x27f3920: call   1e712f0 <GameCore::Cache::Unit::Instance::Update(GameCore::Cache::Game::EventStream::GamePauseEntry const&, bool)@plt>
    0x27f3925: mov    rdi,rbx
    0x27f3928: call   1f1c1c0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x27f392d: mov    rdi,r15
    0x27f3930: call   1eb10e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End()@plt>
    0x27f3935: mov    QWORD PTR [rsp],rax
    0x27f3939: mov    rdi,rbx
    0x27f393c: mov    rsi,r12
    0x27f393f: call   1ed17a0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x27f3944: test   al,al
    0x27f3946: jne    27f3910
    0x27f3948: add    rsp,0x10
    0x27f394c: pop    rbx
    0x27f394d: pop    r12
    0x27f394f: pop    r14
    0x27f3951: pop    r15
    0x27f3953: pop    rbp
    0x27f3954: ret
    */
    throw "TODO: reconstruct 0x27f38c0";
}
// XP2 pending 0x27a9f10
const GameCore::Cache::Player::Instance * GameCore::Cache::Player::Units::GetParent() const {
    /* XP2 assembly
    0x27a9f10: mov    rax,QWORD PTR [rdi]
    0x27a9f13: ret
    */
    throw "TODO: reconstruct 0x27a9f10";
}
// XP2 pending 0x27f3960
GameCore::Cache::Unit::Instance * GameCore::Cache::Player::Units::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x27f3960: add    rdi,0x8
    0x27f3964: jmp    1e9b310 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27f3960";
}
// XP2 pending 0x278b050
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Units::Begin() const {
    /* XP2 assembly
    0x278b050: add    rdi,0x8
    0x278b054: jmp    1f4d130 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Begin() const@plt>
    */
    throw "TODO: reconstruct 0x278b050";
}
// XP2 pending 0x278b090
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Units::End() const {
    /* XP2 assembly
    0x278b090: add    rdi,0x8
    0x278b094: jmp    1ef07e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End() const@plt>
    */
    throw "TODO: reconstruct 0x278b090";
}
// XP2 pending 0x278a440
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Units::begin() const {
    /* XP2 assembly
    0x278a440: jmp    1f4f1d0 <GameCore::Cache::Player::Units::Begin() const@plt>
    */
    throw "TODO: reconstruct 0x278a440";
}
// XP2 pending 0x278a450
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Units::end() const {
    /* XP2 assembly
    0x278a450: jmp    1e1d150 <GameCore::Cache::Player::Units::End() const@plt>
    */
    throw "TODO: reconstruct 0x278a450";
}
// XP2 pending 0x27a9e80
const GameCore::Cache::Player::Units::UnitList & GameCore::Cache::Player::Units::GetList() const {
    /* XP2 assembly
    0x27a9e80: lea    rax,[rdi+0x8]
    0x27a9e84: ret
    */
    throw "TODO: reconstruct 0x27a9e80";
}
// XP2 pending 0x27f3970
uint GameCore::Cache::Player::Units::GetUnitIDs(GameCore::Cache::Player::Units::UnitIDArray & kIDs) const {
    /* XP2 assembly
    0x27f3970: push   r15
    0x27f3972: push   r14
    0x27f3974: push   r12
    0x27f3976: push   rbx
    0x27f3977: sub    rsp,0x18
    0x27f397b: mov    r14,rsi
    0x27f397e: mov    r15,rdi
    0x27f3981: mov    rdi,r14
    0x27f3984: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27f3989: add    r15,0x8
    0x27f398d: mov    rdi,r15
    0x27f3990: call   1ed8f90 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x27f3995: test   eax,eax
    0x27f3997: je     27f3a13
    0x27f3999: mov    rdi,r15
    0x27f399c: call   1f4d130 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Begin() const@plt>
    0x27f39a1: mov    QWORD PTR [rsp+0x10],rax
    0x27f39a6: mov    rdi,r15
    0x27f39a9: call   1ef07e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End() const@plt>
    0x27f39ae: mov    QWORD PTR [rsp+0x8],rax
    0x27f39b3: lea    rdi,[rsp+0x10]
    0x27f39b8: lea    rsi,[rsp+0x8]
    0x27f39bd: call   1e65140 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f39c2: test   al,al
    0x27f39c4: je     27f3a13
    0x27f39c6: lea    rbx,[rsp+0x10]
    0x27f39cb: lea    r12,[rsp+0x8]
    0x27f39d0: mov    rdi,rbx
    0x27f39d3: call   1ed6ef0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator*()@plt>
    0x27f39d8: mov    rdi,rax
    0x27f39db: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x27f39e0: mov    DWORD PTR [rsp+0x8],eax
    0x27f39e4: mov    rdi,r14
    0x27f39e7: mov    rsi,r12
    0x27f39ea: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x27f39ef: mov    rdi,rbx
    0x27f39f2: call   1f77590 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27f39f7: mov    rdi,r15
    0x27f39fa: call   1ef07e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End() const@plt>
    0x27f39ff: mov    QWORD PTR [rsp+0x8],rax
    0x27f3a04: mov    rdi,rbx
    0x27f3a07: mov    rsi,r12
    0x27f3a0a: call   1e65140 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f3a0f: test   al,al
    0x27f3a11: jne    27f39d0
    0x27f3a13: mov    rdi,r14
    0x27f3a16: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27f3a1b: add    rsp,0x18
    0x27f3a1f: pop    rbx
    0x27f3a20: pop    r12
    0x27f3a22: pop    r14
    0x27f3a24: pop    r15
    0x27f3a26: ret
    */
    throw "TODO: reconstruct 0x27f3970";
}
// XP2 pending 0x27f3a30
GameCore::Cache::Unit::Instance * GameCore::Cache::Player::Units::GetFirstReadyUnit() const {
    /* XP2 assembly
    0x27f3a30: push   r15
    0x27f3a32: push   r14
    0x27f3a34: push   rbx
    0x27f3a35: sub    rsp,0x10
    0x27f3a39: mov    r14,rdi
    0x27f3a3c: add    r14,0x8
    0x27f3a40: mov    rdi,r14
    0x27f3a43: call   1f4d130 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Begin() const@plt>
    0x27f3a48: mov    QWORD PTR [rsp+0x8],rax
    0x27f3a4d: mov    rdi,r14
    0x27f3a50: call   1ef07e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End() const@plt>
    0x27f3a55: mov    QWORD PTR [rsp],rax
    0x27f3a59: lea    rdi,[rsp+0x8]
    0x27f3a5e: mov    rsi,rsp
    0x27f3a61: call   1e65140 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f3a66: test   al,al
    0x27f3a68: je     27f3ab7
    0x27f3a6a: lea    rbx,[rsp+0x8]
    0x27f3a6f: mov    r15,rsp
    0x27f3a72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27f3a80: mov    rdi,rbx
    0x27f3a83: call   1ed6ef0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator*()@plt>
    0x27f3a88: mov    rdi,rax
    0x27f3a8b: call   1fb92e8 <GameCore::Cache::Unit::Instance::IsReadyToSelect() const@plt>
    0x27f3a90: test   al,al
    0x27f3a92: jne    27f3abb
    0x27f3a94: mov    rdi,rbx
    0x27f3a97: call   1f77590 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27f3a9c: mov    rdi,r14
    0x27f3a9f: call   1ef07e0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::End() const@plt>
    0x27f3aa4: mov    QWORD PTR [rsp],rax
    0x27f3aa8: mov    rdi,rbx
    0x27f3aab: mov    rsi,r15
    0x27f3aae: call   1e65140 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27f3ab3: test   al,al
    0x27f3ab5: jne    27f3a80
    0x27f3ab7: xor    eax,eax
    0x27f3ab9: jmp    27f3ac5
    0x27f3abb: lea    rdi,[rsp+0x8]
    0x27f3ac0: call   1ed6ef0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator*()@plt>
    0x27f3ac5: add    rsp,0x10
    0x27f3ac9: pop    rbx
    0x27f3aca: pop    r14
    0x27f3acc: pop    r15
    0x27f3ace: ret
    */
    throw "TODO: reconstruct 0x27f3a30";
}
// XP2 pending 0x27f3ad0
GameCore::Cache::Unit::Instance * GameCore::Cache::Player::Units::GetNextExtractingArchaeologist() const {
    /* XP2 assembly
    0x27f3ad0: push   rbx
    0x27f3ad1: mov    rbx,rdi
    0x27f3ad4: mov    rdi,QWORD PTR [rbx]
    0x27f3ad7: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f3adc: mov    edi,eax
    0x27f3ade: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27f3ae3: mov    rdi,rax
    0x27f3ae6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27f3aeb: mov    rdi,rax
    0x27f3aee: call   1e6b340 <GameCore::Player::Units::GetNextExtractingArchaeologistID() const@plt>
    0x27f3af3: mov    rdi,rbx
    0x27f3af6: mov    esi,eax
    0x27f3af8: pop    rbx
    0x27f3af9: jmp    1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27f3ad0";
}
// XP2 pending 0x27f3b00
void GameCore::Cache::Player::Units::Remove(uint uiID) {
    /* XP2 assembly
    0x27f3b00: add    rdi,0x8
    0x27f3b04: jmp    1ef4b30 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27f3b00";
}
#endif // XP2 scaffold
