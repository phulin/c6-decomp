#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x278a440
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return Begin();
}

// Linux XP2 RVA 0x278a450
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return End();
}

// Linux XP2 RVA 0x278b050
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}

// Linux XP2 RVA 0x278b090
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}

// Linux XP2 RVA 0x27a9e80
const Units::UnitList& Units::GetList() const {
    return m_kUnits;
}

// Linux XP2 RVA 0x27a9f10
const GameCore::Cache::Player::Instance * Units::GetParent() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x27f31e0
Units::Units(GameCore::Cache::Player::Instance* pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27f31f0
Units::~Units() = default;

// XP2 pending 0x27f3200
void Units::Initialize(const GameCore::Player::Units * pkPlayerUnits, bool bInitailizeChildObjects) {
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
    xp2::unimplemented(0x27f3200);
}

// Linux XP2 RVA 0x27f32a0
void Units::Uninitialize() {
    m_kUnits.Clear();
}

// XP2 pending 0x27f32b0
void Units::Update(const GameCore::Player::Units * pkPlayerUnits, bool bUpdateChildObjects, bool bSyncCheck) {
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
    xp2::unimplemented(0x27f32b0);
}

// XP2 pending 0x27f3500
void Units::Update(const GameCore::Cache::Unit::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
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
    xp2::unimplemented(0x27f3500);
}

// Linux XP2 RVA 0x27f3740
void Units::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry& kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3780
void Units::Update(const GameCore::Cache::UnitExperience::EventStream::Entry& kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f37c0
void Units::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry& kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3800
void Units::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry& kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3840
void Units::Update(const GameCore::Cache::UnitTrade::EventStream::Entry& kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3880
void Units::Update(const GameCore::Cache::UnitAbility::EventStream::Entry& kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// XP2 pending 0x27f38c0
void Units::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects) {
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
    xp2::unimplemented(0x27f38c0);
}

// Linux XP2 RVA 0x27f3960
GameCore::Cache::Unit::Instance* Units::Find(unsigned int id) const {
    return m_kUnits.Find(id);
}

// Linux XP2 RVA 0x27f3970
unsigned int Units::GetUnitIDs(Units::UnitIDArray& kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
            kIDs.push_back((*it)->GetID());
    }
    return kIDs.size();
}

// Linux XP2 RVA 0x27f3a30
GameCore::Cache::Unit::Instance * Units::GetFirstReadyUnit() const {
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
        if ((*it)->IsReadyToSelect()) return const_cast<GameCore::Cache::Unit::Instance*>(*it);
    return nullptr;
}

// XP2 pending 0x27f3ad0
GameCore::Cache::Unit::Instance * Units::GetNextExtractingArchaeologist() const {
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
    xp2::unimplemented(0x27f3ad0);
}

// Linux XP2 RVA 0x27f3b00
void Units::Remove(unsigned int uiID) {
    m_kUnits.Remove(uiID);
}

} // namespace GameCore::Cache::Player
