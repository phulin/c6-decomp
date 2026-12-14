#include "GameCore/Exports/PlayerUnits.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c910f0
void PlayerUnits::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91100
void* PlayerUnits::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c91110
PlayerUnits::PlayerUnits(GameCore::Player::Units * pkPlayerUnits)
    : m_pkPlayerUnits(pkPlayerUnits), m_pkCachePlayerUnits(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91150
PlayerUnits::PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits)
    : m_pkPlayerUnits(nullptr), m_pkCachePlayerUnits(pkPlayerUnits), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91190
PlayerUnits::~PlayerUnits() = default;

// Linux XP2 RVA 0x2c911a0
void * PlayerUnits::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerUnits1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerUnits1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c91200
void PlayerUnits::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c91210
GameCore::Interfaces::IUnit1 * PlayerUnits::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x2c91210: push   r15
    0x2c91212: push   r14
    0x2c91214: push   rbx
    0x2c91215: mov    rax,rdi
    0x2c91218: mov    rdi,QWORD PTR [rax+0x8]
    0x2c9121c: test   rdi,rdi
    0x2c9121f: je     2c91248
    0x2c91221: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2c91226: mov    rbx,rax
    0x2c91229: test   rbx,rbx
    0x2c9122c: je     2c91273
    0x2c9122e: mov    edi,0x28
    0x2c91233: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c91238: mov    r15,rax
    0x2c9123b: mov    rdi,r15
    0x2c9123e: mov    rsi,rbx
    0x2c91241: call   1efef30 <GameCore::Exports::Unit::Unit(GameCore::Unit::Instance*)@plt>
    0x2c91246: jmp    2c91276
    0x2c91248: mov    rdi,QWORD PTR [rax+0x10]
    0x2c9124c: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2c91251: mov    rbx,rax
    0x2c91254: test   rbx,rbx
    0x2c91257: je     2c91273
    0x2c91259: mov    edi,0x28
    0x2c9125e: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c91263: mov    r15,rax
    0x2c91266: mov    rdi,r15
    0x2c91269: mov    rsi,rbx
    0x2c9126c: call   1e5a220 <GameCore::Exports::Unit::Unit(GameCore::Cache::Unit::Instance const*)@plt>
    0x2c91271: jmp    2c91276
    0x2c91273: xor    r15d,r15d
    0x2c91276: mov    rax,r15
    0x2c91279: pop    rbx
    0x2c9127a: pop    r14
    0x2c9127c: pop    r15
    0x2c9127e: ret
    0x2c9127f: jmp    2c91281
    0x2c91281: mov    r14,rax
    0x2c91284: mov    rdi,r15
    0x2c91287: call   1ec3980 <GameCore::Exports::Unit::operator delete(void*)@plt>
    0x2c9128c: mov    rdi,r14
    0x2c9128f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c91210);
}

// XP2 pending 0x2c912a0
unsigned int PlayerUnits::GetSize() const {
    /* XP2 assembly
    0x2c912a0: push   rax
    0x2c912a1: mov    rax,rdi
    0x2c912a4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c912a8: test   rdi,rdi
    0x2c912ab: je     2c912bb
    0x2c912ad: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x2c912b2: mov    rdi,rax
    0x2c912b5: pop    rax
    0x2c912b6: jmp    1e72c70 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x2c912bb: mov    rdi,QWORD PTR [rax+0x10]
    0x2c912bf: call   1eee880 <GameCore::Cache::Player::Units::GetList() const@plt>
    0x2c912c4: mov    rdi,rax
    0x2c912c7: pop    rax
    0x2c912c8: jmp    1ed8f90 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Size() const@plt>
    */
    xp2::unimplemented(0x2c912a0);
}

// XP2 pending 0x2c912d0
xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> PlayerUnits::Begin() const {
    /* XP2 assembly
    0x2c912d0: push   rax
    0x2c912d1: mov    rax,rdi
    0x2c912d4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c912d8: test   rdi,rdi
    0x2c912db: je     2c912f0
    0x2c912dd: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2c912e2: mov    QWORD PTR [rsp],rax
    0x2c912e6: mov    rdi,rsp
    0x2c912e9: call   1f4e840 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c912ee: pop    rcx
    0x2c912ef: ret
    0x2c912f0: mov    rdi,QWORD PTR [rax+0x10]
    0x2c912f4: call   1f4f1d0 <GameCore::Cache::Player::Units::Begin() const@plt>
    0x2c912f9: mov    QWORD PTR [rsp],rax
    0x2c912fd: mov    rdi,rsp
    0x2c91300: call   1ea97f0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91305: pop    rcx
    0x2c91306: ret
    */
    xp2::unimplemented(0x2c912d0);
}

// XP2 pending 0x2c91310
xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> PlayerUnits::End() const {
    /* XP2 assembly
    0x2c91310: push   rax
    0x2c91311: mov    rax,rdi
    0x2c91314: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91318: test   rdi,rdi
    0x2c9131b: je     2c91330
    0x2c9131d: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2c91322: mov    QWORD PTR [rsp],rax
    0x2c91326: mov    rdi,rsp
    0x2c91329: call   1f4e840 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c9132e: pop    rcx
    0x2c9132f: ret
    0x2c91330: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91334: call   1e1d150 <GameCore::Cache::Player::Units::End() const@plt>
    0x2c91339: mov    QWORD PTR [rsp],rax
    0x2c9133d: mov    rdi,rsp
    0x2c91340: call   1ea97f0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91345: pop    rcx
    0x2c91346: ret
    */
    xp2::unimplemented(0x2c91310);
}

// XP2 pending 0x2c91350
xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> PlayerUnits::Next(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const {
    /* XP2 assembly
    0x2c91350: push   rbx
    0x2c91351: sub    rsp,0x10
    0x2c91355: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c9135a: je     2c9137b
    0x2c9135c: lea    rbx,[rsp+0x8]
    0x2c91361: mov    rdi,rbx
    0x2c91364: call   1eb7350 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::const_iterator(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c91369: mov    rdi,rbx
    0x2c9136c: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c91371: mov    rdi,rbx
    0x2c91374: call   1f35ef0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91379: jmp    2c91398
    0x2c9137b: lea    rbx,[rsp+0x8]
    0x2c91380: mov    rdi,rbx
    0x2c91383: call   1ee2380 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::const_iterator(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c91388: mov    rdi,rbx
    0x2c9138b: call   1f77590 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c91390: mov    rdi,rbx
    0x2c91393: call   1ea97f0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91398: add    rsp,0x10
    0x2c9139c: pop    rbx
    0x2c9139d: ret
    */
    xp2::unimplemented(0x2c91350);
}

// XP2 pending 0x2c913a0
GameCore::Interfaces::IUnit1 * PlayerUnits::Get(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const {
    /* XP2 assembly
    0x2c913a0: push   r14
    0x2c913a2: push   rbx
    0x2c913a3: push   rax
    0x2c913a4: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c913a9: je     2c913db
    0x2c913ab: mov    rbx,rsp
    0x2c913ae: mov    rdi,rbx
    0x2c913b1: call   1f84b50 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::iterator(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c913b6: mov    rdi,rbx
    0x2c913b9: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c913be: mov    r14,rax
    0x2c913c1: mov    edi,0x28
    0x2c913c6: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c913cb: mov    rbx,rax
    0x2c913ce: mov    rdi,rbx
    0x2c913d1: mov    rsi,r14
    0x2c913d4: call   1efef30 <GameCore::Exports::Unit::Unit(GameCore::Unit::Instance*)@plt>
    0x2c913d9: jmp    2c91409
    0x2c913db: mov    rbx,rsp
    0x2c913de: mov    rdi,rbx
    0x2c913e1: call   1f9ab20 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::iterator(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c913e6: mov    rdi,rbx
    0x2c913e9: call   1fa37a0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c913ee: mov    r14,rax
    0x2c913f1: mov    edi,0x28
    0x2c913f6: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c913fb: mov    rbx,rax
    0x2c913fe: mov    rdi,rbx
    0x2c91401: mov    rsi,r14
    0x2c91404: call   1e5a220 <GameCore::Exports::Unit::Unit(GameCore::Cache::Unit::Instance const*)@plt>
    0x2c91409: mov    rax,rbx
    0x2c9140c: add    rsp,0x8
    0x2c91410: pop    rbx
    0x2c91411: pop    r14
    0x2c91413: ret
    0x2c91414: jmp    2c91416
    0x2c91416: mov    r14,rax
    0x2c91419: mov    rdi,rbx
    0x2c9141c: call   1ec3980 <GameCore::Exports::Unit::operator delete(void*)@plt>
    0x2c91421: mov    rdi,r14
    0x2c91424: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c913a0);
}

// Linux XP2 RVA 0x2c91470
unsigned int PlayerUnits::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91480
unsigned int PlayerUnits::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
