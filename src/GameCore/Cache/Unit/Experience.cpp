#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27b09d0
bool Experience::HasPromotion(GameCore::UnitPromotionTypes ePromotion) const {
    const auto index = static_cast<unsigned int>(ePromotion);
    return index < m_kValues.m_abHasPromotion.size() && m_kValues.m_abHasPromotion[index];
}

// Linux XP2 RVA 0x2801430
Experience::Experience(GameCore::Cache::Unit::Instance* pkParent)
    : m_pkParent(pkParent) {}

// XP2 pending 0x2801440
void Experience::Initialize(const GameCore::Unit::Experience * pkUnitExperience, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2801440: xor    edx,edx
    0x2801442: xor    ecx,ecx
    0x2801444: jmp    1eecd00 <GameCore::Cache::Unit::Experience::Update(GameCore::Unit::Experience const*, bool, bool)@plt>
    */
    xp2::unimplemented(0x2801440);
}

// XP2 pending 0x2801450
void Experience::Update(const GameCore::Unit::Experience * pkUnitExperience, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2801450: push   r14
    0x2801452: push   rbx
    0x2801453: push   rax
    0x2801454: mov    r14,rsi
    0x2801457: mov    rbx,rdi
    0x280145a: test   ecx,ecx
    0x280145c: je     2801466
    0x280145e: mov    rdi,r14
    0x2801461: call   1eb51c0 <GameCore::Cache::Unit::Experience::Check(GameCore::Unit::Experience const*, GameCore::Cache::Unit::Experience::Values const&)@plt>
    0x2801466: add    rbx,0x8
    0x280146a: mov    rdi,r14
    0x280146d: mov    rsi,rbx
    0x2801470: add    rsp,0x8
    0x2801474: pop    rbx
    0x2801475: pop    r14
    0x2801477: jmp    1e40570 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::Cache::Unit::Experience::Values&)@plt>
    */
    xp2::unimplemented(0x2801450);
}

// XP2 pending 0x2801480
void Experience::Check(const GameCore::Unit::Experience * pkUnitExperience, const GameCore::Cache::Unit::Experience::Values & kValues) {
    /* XP2 assembly
    0x2801480: push   r14
    0x2801482: push   rbx
    0x2801483: sub    rsp,0x38
    0x2801487: mov    rbx,rdi
    0x280148a: lea    r14,[rsp+0x8]
    0x280148f: mov    rdi,r14
    0x2801492: call   1e99110 <GameCore::Cache::Unit::Experience::Values::Values()@plt>
    0x2801497: mov    rdi,rbx
    0x280149a: mov    rsi,r14
    0x280149d: call   1e40570 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::Cache::Unit::Experience::Values&)@plt>
    0x28014a2: lea    rdi,[rsp+0x8]
    0x28014a7: call   1e16c60 <GameCore::Cache::Unit::Experience::Values::~Values()@plt>
    0x28014ac: add    rsp,0x38
    0x28014b0: pop    rbx
    0x28014b1: pop    r14
    0x28014b3: ret
    0x28014b4: mov    rbx,rax
    0x28014b7: lea    rdi,[rsp+0x8]
    0x28014bc: call   1e16c60 <GameCore::Cache::Unit::Experience::Values::~Values()@plt>
    0x28014c1: mov    rdi,rbx
    0x28014c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2801480);
}

// XP2 pending 0x28014d0
void Experience::Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::Cache::Unit::Experience::Values & kValues) {
    /* XP2 assembly
    0x28014d0: push   r15
    0x28014d2: push   r14
    0x28014d4: push   rbx
    0x28014d5: mov    r14,rsi
    0x28014d8: mov    rbx,rdi
    0x28014db: lea    rsi,[r14+0x18]
    0x28014df: call   1f377b0 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::UnitExperience::Reflection::Variants1*)@plt>
    0x28014e4: mov    r15d,DWORD PTR [rbx+0x48]
    0x28014e8: mov    rdi,r14
    0x28014eb: mov    rsi,r15
    0x28014ee: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x28014f3: mov    rdi,r14
    0x28014f6: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x28014fb: mov    r14,rax
    0x28014fe: add    rbx,0x30
    0x2801502: mov    rdi,rbx
    0x2801505: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x280150a: mov    rdi,r14
    0x280150d: mov    rsi,rax
    0x2801510: mov    rdx,r15
    0x2801513: pop    rbx
    0x2801514: pop    r14
    0x2801516: pop    r15
    0x2801518: jmp    1e25e30 <memcpy@plt>
    */
    xp2::unimplemented(0x28014d0);
}

// Linux XP2 RVA 0x2801520
void Experience::Update(const GameCore::Cache::UnitExperience::EventStream::Entry& kEntry, bool) {
    m_kValues.m_kVariants = kEntry.m_kValues.m_kVariants;
    m_kValues.m_abHasPromotion = kEntry.m_kValues.m_abHasPromotion;
}

// XP2 pending 0x2801550
void Experience::Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2801550: push   r14
    0x2801552: push   rbx
    0x2801553: push   rax
    0x2801554: mov    r14,rsi
    0x2801557: mov    rbx,rdi
    0x280155a: call   1fb95f8 <GameCore::Unit::Experience::GetExperiencePoints() const@plt>
    0x280155f: mov    DWORD PTR [r14],eax
    0x2801562: mov    rdi,rbx
    0x2801565: call   1fb9348 <GameCore::Unit::Experience::GetExperienceForNextLevel() const@plt>
    0x280156a: mov    DWORD PTR [r14+0x4],eax
    0x280156e: mov    rdi,rbx
    0x2801571: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2801576: mov    DWORD PTR [r14+0x8],eax
    0x280157a: mov    rdi,rbx
    0x280157d: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2801582: lea    rdi,[r14+0x10]
    0x2801586: mov    rsi,rax
    0x2801589: add    rsp,0x8
    0x280158d: pop    rbx
    0x280158e: pop    r14
    0x2801590: jmp    1e67f40 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    */
    xp2::unimplemented(0x2801550);
}

// XP2 pending 0x28015a0
void Experience::Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Constants1 * pkBuffer) {
    /* XP2 assembly
    0x28015a0: ret
    */
    xp2::unimplemented(0x28015a0);
}

// Linux XP2 RVA 0x28015b0
int Experience::GetExperiencePoints() const {
    return m_kValues.m_kVariants.m_iExperience;
}

// Linux XP2 RVA 0x28015c0
int Experience::GetExperienceForNextLevel() const {
    return m_kValues.m_kVariants.m_iExperienceForNextLevel;
}

// Linux XP2 RVA 0x28015d0
int Experience::GetLevel() const {
    return m_kValues.m_kVariants.m_iLevel;
}

// Linux XP2 RVA 0x28015e0
void Experience::GetPromotions(Experience::PromotionTypeArray& kPromotions) const {
    for (unsigned int i = 0; i < m_kValues.m_abHasPromotion.size(); ++i)
        if (m_kValues.m_abHasPromotion[i])
            kPromotions.push_back(static_cast<GameCore::UnitPromotionTypes>(i));
}

// Linux XP2 RVA 0x2801650
GameCore::Cache::Unit::Instance * Experience::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2801660
const char * Experience::GetVeteranName() const {
    return m_kValues.m_kVariants.m_sVeteranName.c_str();
}

} // namespace GameCore::Cache::Unit
