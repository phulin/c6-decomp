#include "GameCore/Exports/Unit.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93670
void Unit::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c93680
void* Unit::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c93690
Unit::Unit(GameCore::Unit::Instance * pkUnit)
    : m_pkUnit(pkUnit), m_pkCacheUnit(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c936e0
Unit::Unit(const GameCore::Cache::Unit::Instance * pkUnit)
    : m_pkUnit(nullptr), m_pkCacheUnit(pkUnit), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c93730
// Linux XP2 RVA 0x2c93760
Unit::~Unit() = default;

// Linux XP2 RVA 0x2c93790
void * Unit::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnit1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnit1*>(this);
    }
    if (guidInterface == Interfaces::IUnit2::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnit2*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c93820
void Unit::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c93840
unsigned int Unit::GetID() const {
    /* XP2 assembly
    0x2c93840: mov    rax,QWORD PTR [rdi+0x10]
    0x2c93844: test   rax,rax
    0x2c93847: je     2c93851
    0x2c93849: mov    rdi,rax
    0x2c9384c: jmp    1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2c93851: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c93855: jmp    1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    */
    xp2::unimplemented(0x2c93840);
}

// XP2 pending 0x2c93860
GameCore::Player::UnitID Unit::GetComponentID() const {
    /* XP2 assembly
    0x2c93860: push   rbx
    0x2c93861: mov    rbx,rdi
    0x2c93864: mov    rax,QWORD PTR [rsi+0x10]
    0x2c93868: test   rax,rax
    0x2c9386b: je     2c9387a
    0x2c9386d: mov    rdi,rbx
    0x2c93870: mov    rsi,rax
    0x2c93873: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c93878: jmp    2c93886
    0x2c9387a: mov    rsi,QWORD PTR [rsi+0x18]
    0x2c9387e: mov    rdi,rbx
    0x2c93881: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x2c93886: mov    rax,rbx
    0x2c93889: pop    rbx
    0x2c9388a: ret
    */
    xp2::unimplemented(0x2c93860);
}

// XP2 pending 0x2c93890
GameCore::UnitTypes Unit::GetType() const {
    /* XP2 assembly
    0x2c93890: mov    rax,QWORD PTR [rdi+0x10]
    0x2c93894: test   rax,rax
    0x2c93897: je     2c938a1
    0x2c93899: mov    rdi,rax
    0x2c9389c: jmp    1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2c938a1: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c938a5: jmp    1f63750 <GameCore::Cache::Unit::Instance::GetType() const@plt>
    */
    xp2::unimplemented(0x2c93890);
}

// XP2 pending 0x2c938b0
GameCore::PlayerTypes Unit::GetOwner() const {
    /* XP2 assembly
    0x2c938b0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c938b4: test   rax,rax
    0x2c938b7: je     2c938c1
    0x2c938b9: mov    rdi,rax
    0x2c938bc: jmp    1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c938c1: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c938c5: jmp    1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    */
    xp2::unimplemented(0x2c938b0);
}

// XP2 pending 0x2c938d0
GameCore::PlotCoord Unit::GetLocation() const {
    /* XP2 assembly
    0x2c938d0: push   rbx
    0x2c938d1: mov    rbx,rdi
    0x2c938d4: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c938d8: test   rdi,rdi
    0x2c938db: je     2c938ef
    0x2c938dd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2c938e2: mov    rdi,rbx
    0x2c938e5: mov    rsi,rax
    0x2c938e8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c938ed: jmp    2c938fb
    0x2c938ef: mov    rsi,QWORD PTR [rsi+0x18]
    0x2c938f3: mov    rdi,rbx
    0x2c938f6: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x2c938fb: mov    rax,rbx
    0x2c938fe: pop    rbx
    0x2c938ff: ret
    */
    xp2::unimplemented(0x2c938d0);
}

// XP2 pending 0x2c93900
GameCore::GenderTypes Unit::GetGender() const {
    /* XP2 assembly
    0x2c93900: mov    eax,0xffffffff
    0x2c93905: ret
    */
    xp2::unimplemented(0x2c93900);
}

// XP2 pending 0x2c93910
GameCore::CultureTypes Unit::GetCulture() const {
    /* XP2 assembly
    0x2c93910: mov    eax,0xffffffff
    0x2c93915: ret
    */
    xp2::unimplemented(0x2c93910);
}

// XP2 pending 0x2c93920
GameCore::GreatPersonIndividualTypes Unit::GetGreatPersonIndividualType() const {
    /* XP2 assembly
    0x2c93920: push   rax
    0x2c93921: mov    rax,rdi
    0x2c93924: mov    rdi,QWORD PTR [rax+0x10]
    0x2c93928: test   rdi,rdi
    0x2c9392b: je     2c9393b
    0x2c9392d: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2c93932: mov    rdi,rax
    0x2c93935: pop    rax
    0x2c93936: jmp    1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x2c9393b: mov    rdi,QWORD PTR [rax+0x18]
    0x2c9393f: call   1ed4330 <GameCore::Cache::Unit::Instance::GetGreatPerson() const@plt>
    0x2c93944: mov    rdi,rax
    0x2c93947: pop    rax
    0x2c93948: jmp    1fb8e08 <GameCore::Cache::Unit::GreatPerson::GetIndividual() const@plt>
    */
    xp2::unimplemented(0x2c93920);
}

// XP2 pending 0x2c93950
int Unit::GetDamage() const {
    /* XP2 assembly
    0x2c93950: mov    rax,QWORD PTR [rdi+0x10]
    0x2c93954: test   rax,rax
    0x2c93957: je     2c93961
    0x2c93959: mov    rdi,rax
    0x2c9395c: jmp    1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2c93961: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c93965: jmp    1fb8d10 <GameCore::Cache::Unit::Instance::GetDamage() const@plt>
    */
    xp2::unimplemented(0x2c93950);
}

// XP2 pending 0x2c93970
int Unit::GetCombat() const {
    /* XP2 assembly
    0x2c93970: mov    rax,rdi
    0x2c93973: mov    rdi,QWORD PTR [rax+0x10]
    0x2c93977: test   rdi,rdi
    0x2c9397a: je     2c93983
    0x2c9397c: xor    esi,esi
    0x2c9397e: jmp    1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2c93983: mov    rdi,QWORD PTR [rax+0x18]
    0x2c93987: jmp    1fb95b8 <GameCore::Cache::Unit::Instance::GetCombat() const@plt>
    */
    xp2::unimplemented(0x2c93970);
}

// XP2 pending 0x2c93990
bool Unit::IsCombat() const {
    /* XP2 assembly
    0x2c93990: mov    rax,QWORD PTR [rdi+0x10]
    0x2c93994: test   rax,rax
    0x2c93997: je     2c939a1
    0x2c93999: mov    rdi,rax
    0x2c9399c: jmp    1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2c939a1: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c939a5: jmp    1f8baa0 <GameCore::Cache::Unit::Instance::IsCombat() const@plt>
    */
    xp2::unimplemented(0x2c93990);
}

// XP2 pending 0x2c939b0
bool Unit::IsDead() const {
    /* XP2 assembly
    0x2c939b0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c939b4: test   rax,rax
    0x2c939b7: je     2c939c1
    0x2c939b9: mov    rdi,rax
    0x2c939bc: jmp    1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2c939c1: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c939c5: jmp    1fb8ff0 <GameCore::Cache::Unit::Instance::IsDead() const@plt>
    */
    xp2::unimplemented(0x2c939b0);
}

// XP2 pending 0x2c939d0
bool Unit::IsDelayedDeath() const {
    /* XP2 assembly
    0x2c939d0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c939d4: test   rax,rax
    0x2c939d7: je     2c939e1
    0x2c939d9: mov    rdi,rax
    0x2c939dc: jmp    1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2c939e1: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c939e5: jmp    1fb9138 <GameCore::Cache::Unit::Instance::IsDelayedDeath() const@plt>
    */
    xp2::unimplemented(0x2c939d0);
}

// XP2 pending 0x2c939f0
bool Unit::IsReadyToSelect() const {
    /* XP2 assembly
    0x2c939f0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c939f4: test   rax,rax
    0x2c939f7: je     2c93a01
    0x2c939f9: mov    rdi,rax
    0x2c939fc: jmp    1f6aeb0 <GameCore::Unit::Instance::IsReadyToSelect() const@plt>
    0x2c93a01: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c93a05: jmp    1fb92e8 <GameCore::Cache::Unit::Instance::IsReadyToSelect() const@plt>
    */
    xp2::unimplemented(0x2c939f0);
}

// XP2 pending 0x2c93a10
bool Unit::IsEmbarked() const {
    /* XP2 assembly
    0x2c93a10: mov    rax,QWORD PTR [rdi+0x10]
    0x2c93a14: test   rax,rax
    0x2c93a17: je     2c93a21
    0x2c93a19: mov    rdi,rax
    0x2c93a1c: jmp    1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2c93a21: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c93a25: jmp    1fb91c8 <GameCore::Cache::Unit::Instance::IsEmbarked() const@plt>
    */
    xp2::unimplemented(0x2c93a10);
}

// XP2 pending 0x2c93a30
GameCore::Interfaces::IUnitExperience1 * Unit::GetExperience() {
    /* XP2 assembly
    0x2c93a30: push   r14
    0x2c93a32: push   rbx
    0x2c93a33: push   rax
    0x2c93a34: mov    rbx,rdi
    0x2c93a37: cmp    QWORD PTR [rbx+0x10],0x0
    0x2c93a3c: je     2c93a66
    0x2c93a3e: mov    edi,0x18
    0x2c93a43: call   1dff600 <GameCore::Exports::UnitExperience::operator new(unsigned long)@plt>
    0x2c93a48: mov    r14,rax
    0x2c93a4b: mov    edi,0x968
    0x2c93a50: add    rdi,QWORD PTR [rbx+0x10]
    0x2c93a54: call   1e12d40 <FAutoVariable<GameCore::Unit::Experience, GameCore::Unit::Instance>::edit()@plt>
    0x2c93a59: mov    rdi,r14
    0x2c93a5c: mov    rsi,rax
    0x2c93a5f: call   1e5e460 <GameCore::Exports::UnitExperience::UnitExperience(GameCore::Unit::Experience*)@plt>
    0x2c93a64: jmp    2c93a69
    0x2c93a66: xor    r14d,r14d
    0x2c93a69: mov    rax,r14
    0x2c93a6c: add    rsp,0x8
    0x2c93a70: pop    rbx
    0x2c93a71: pop    r14
    0x2c93a73: ret
    0x2c93a74: mov    rbx,rax
    0x2c93a77: mov    rdi,r14
    0x2c93a7a: call   1e671f0 <GameCore::Exports::UnitExperience::operator delete(void*)@plt>
    0x2c93a7f: mov    rdi,rbx
    0x2c93a82: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c93a30);
}

// XP2 pending 0x2c93a90
void Unit::GetPromotions(std::vector<GameCore::UnitPromotionTypes> & aPromotions) const {
    /* XP2 assembly
    0x2c93a90: push   r14
    0x2c93a92: push   rbx
    0x2c93a93: sub    rsp,0x18
    0x2c93a97: mov    rbx,rsi
    0x2c93a9a: mov    rax,rdi
    0x2c93a9d: mov    rdi,QWORD PTR [rax+0x10]
    0x2c93aa1: test   rdi,rdi
    0x2c93aa4: je     2c93ad4
    0x2c93aa6: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2c93aab: mov    r14,rsp
    0x2c93aae: mov    rdi,r14
    0x2c93ab1: mov    rsi,rax
    0x2c93ab4: call   1e6a980 <GameCore::Unit::Experience::GetPromotions() const@plt>
    0x2c93ab9: mov    rdi,rbx
    0x2c93abc: mov    rsi,r14
    0x2c93abf: call   1f055d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c93ac4: mov    rdi,rsp
    0x2c93ac7: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c93acc: add    rsp,0x18
    0x2c93ad0: pop    rbx
    0x2c93ad1: pop    r14
    0x2c93ad3: ret
    0x2c93ad4: mov    rdi,QWORD PTR [rax+0x18]
    0x2c93ad8: call   1e8baa0 <GameCore::Cache::Unit::Instance::GetExperience() const@plt>
    0x2c93add: mov    rdi,rax
    0x2c93ae0: mov    rsi,rbx
    0x2c93ae3: add    rsp,0x18
    0x2c93ae7: pop    rbx
    0x2c93ae8: pop    r14
    0x2c93aea: jmp    1faeb30 <GameCore::Cache::Unit::Experience::GetPromotions(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2c93aef: mov    rbx,rax
    0x2c93af2: mov    rdi,rsp
    0x2c93af5: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c93afa: mov    rdi,rbx
    0x2c93afd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c93a90);
}

// XP2 pending 0x2c93b20
int Unit::GetFormationUnitCount() const {
    /* XP2 assembly
    0x2c93b20: mov    rax,QWORD PTR [rdi+0x10]
    0x2c93b24: test   rax,rax
    0x2c93b27: je     2c93b31
    0x2c93b29: mov    rdi,rax
    0x2c93b2c: jmp    1e0af60 <GameCore::Unit::Instance::GetFormationUnitCount() const@plt>
    0x2c93b31: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c93b35: jmp    1fb9020 <GameCore::Cache::Unit::Instance::GetFormationUnitCount() const@plt>
    */
    xp2::unimplemented(0x2c93b20);
}

// XP2 pending 0x2c93b40
void Unit::GetAbilities(std::vector<GameCore::UnitAbilityTypes> & aAbilities) const {
    /* XP2 assembly
    0x2c93b40: push   r14
    0x2c93b42: push   rbx
    0x2c93b43: sub    rsp,0x18
    0x2c93b47: mov    rbx,rsi
    0x2c93b4a: mov    rsi,QWORD PTR [rdi+0x10]
    0x2c93b4e: test   rsi,rsi
    0x2c93b51: je     2c93b73
    0x2c93b53: mov    r14,rsp
    0x2c93b56: mov    rdi,r14
    0x2c93b59: call   1e17920 <GameCore::Unit::Instance::GetAbilities() const@plt>
    0x2c93b5e: mov    rdi,rbx
    0x2c93b61: mov    rsi,r14
    0x2c93b64: call   1e39100 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c93b69: mov    rdi,rsp
    0x2c93b6c: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c93b71: jmp    2c93b8f
    0x2c93b73: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c93b77: call   1e4a580 <GameCore::Cache::Unit::Instance::GetAbility() const@plt>
    0x2c93b7c: mov    rdi,rax
    0x2c93b7f: call   1e83fc0 <GameCore::Cache::Unit::Ability::GetAbilities() const@plt>
    0x2c93b84: mov    rdi,rbx
    0x2c93b87: mov    rsi,rax
    0x2c93b8a: call   1eb5f10 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c93b8f: add    rsp,0x18
    0x2c93b93: pop    rbx
    0x2c93b94: pop    r14
    0x2c93b96: ret
    0x2c93b97: mov    rbx,rax
    0x2c93b9a: mov    rdi,rsp
    0x2c93b9d: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c93ba2: mov    rdi,rbx
    0x2c93ba5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c93b40);
}

// XP2 pending 0x2c93bc0
int Unit::GetFuelStrengthReductionModifier() const {
    /* XP2 assembly
    0x2c93bc0: push   rax
    0x2c93bc1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c93bc5: test   rdi,rdi
    0x2c93bc8: je     2c93bd8
    0x2c93bca: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2c93bcf: mov    rdi,rax
    0x2c93bd2: pop    rax
    0x2c93bd3: jmp    1e8a310 <GameCore::Unit::CombatModifiers::GetFuelStrengthReductionModifier() const@plt>
    0x2c93bd8: xor    eax,eax
    0x2c93bda: pop    rcx
    0x2c93bdb: ret
    */
    xp2::unimplemented(0x2c93bc0);
}

// XP2 pending 0x2c93be0
GameCore::Unit::Operations::Types::TypeHash Unit::GetOperationType() const {
    /* XP2 assembly
    0x2c93be0: push   r15
    0x2c93be2: push   r14
    0x2c93be4: push   rbx
    0x2c93be5: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c93be9: test   rdi,rdi
    0x2c93bec: je     2c93c37
    0x2c93bee: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x2c93bf3: mov    rbx,rax
    0x2c93bf6: mov    rdi,rbx
    0x2c93bf9: call   1f22ec0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const@plt>
    0x2c93bfe: test   eax,eax
    0x2c93c00: je     2c93c37
    0x2c93c02: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2c93c07: mov    r14,rax
    0x2c93c0a: mov    rax,QWORD PTR [r14]
    0x2c93c0d: mov    r15,QWORD PTR [rax+0x88]
    0x2c93c14: mov    rdi,rbx
    0x2c93c17: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2c93c1c: mov    esi,DWORD PTR [rax]
    0x2c93c1e: mov    rdi,r14
    0x2c93c21: call   r15
    0x2c93c24: test   rax,rax
    0x2c93c27: je     2c93c37
    0x2c93c29: mov    rcx,QWORD PTR [rax]
    0x2c93c2c: mov    rdi,rax
    0x2c93c2f: pop    rbx
    0x2c93c30: pop    r14
    0x2c93c32: pop    r15
    0x2c93c34: jmp    QWORD PTR [rcx+0x10]
    0x2c93c37: xor    eax,eax
    0x2c93c39: pop    rbx
    0x2c93c3a: pop    r14
    0x2c93c3c: pop    r15
    0x2c93c3e: ret
    */
    xp2::unimplemented(0x2c93be0);
}

// XP2 pending 0x2c93c40
void Unit::GetOperationParams(::Data::TypedVariantMap & kParams) const {
    /* XP2 assembly
    0x2c93c40: push   r14
    0x2c93c42: push   rbx
    0x2c93c43: push   rax
    0x2c93c44: mov    r14,rsi
    0x2c93c47: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c93c4b: test   rdi,rdi
    0x2c93c4e: je     2c93c83
    0x2c93c50: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x2c93c55: mov    rbx,rax
    0x2c93c58: mov    rdi,rbx
    0x2c93c5b: call   1f22ec0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const@plt>
    0x2c93c60: test   eax,eax
    0x2c93c62: je     2c93c83
    0x2c93c64: mov    rdi,rbx
    0x2c93c67: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2c93c6c: test   rax,rax
    0x2c93c6f: je     2c93c83
    0x2c93c71: mov    rdi,QWORD PTR [rax+0x8]
    0x2c93c75: test   rdi,rdi
    0x2c93c78: je     2c93c83
    0x2c93c7a: mov    rax,QWORD PTR [rdi]
    0x2c93c7d: mov    rsi,r14
    0x2c93c80: call   QWORD PTR [rax+0x28]
    0x2c93c83: add    rsp,0x8
    0x2c93c87: pop    rbx
    0x2c93c88: pop    r14
    0x2c93c8a: ret
    */
    xp2::unimplemented(0x2c93c40);
}

// XP2 pending 0x2c93c90
void Unit::FillCache(GameCore::Unit::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x2c93c90: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c93c94: jmp    1eab2d0 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Constants1*)@plt>
    */
    xp2::unimplemented(0x2c93c90);
}

// XP2 pending 0x2c93ca0
void Unit::FillCache(GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c93ca0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c93ca4: xor    edx,edx
    0x2c93ca6: jmp    1f25530 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Variants1*, bool)@plt>
    */
    xp2::unimplemented(0x2c93ca0);
}

// XP2 pending 0x2c93cb0
void Unit::Push(lua_State * L) const {
    /* XP2 assembly
    0x2c93cb0: mov    rax,QWORD PTR [rdi+0x18]
    0x2c93cb4: mov    rdi,rsi
    0x2c93cb7: mov    rsi,rax
    0x2c93cba: jmp    1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    */
    xp2::unimplemented(0x2c93cb0);
}

// Linux XP2 RVA 0x2c93d20
unsigned int Unit::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c93d50
unsigned int Unit::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
