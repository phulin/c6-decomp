#include "xp2/GameCore/AI/WarKnowledge.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1ffde30
xp2::Type<"AutoVariableString"> WarKnowledge::toString() const {
    /* XP2 assembly
    0x1ffde30: push   rbp
    0x1ffde31: push   r14
    0x1ffde33: push   rbx
    0x1ffde34: sub    rsp,0x10
    0x1ffde38: mov    rbx,rsi
    0x1ffde3b: mov    r14,rdi
    0x1ffde3e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffde43: mov    esi,0x40
    0x1ffde48: mov    rdi,r14
    0x1ffde4b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x1ffde50: mov    ebp,DWORD PTR [rbx]
    0x1ffde52: lea    rdi,[rbx+0xc]
    0x1ffde56: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffde5b: cvtss2sd xmm0,xmm0
    0x1ffde5f: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1ffde65: add    rbx,0x8
    0x1ffde69: mov    rdi,rbx
    0x1ffde6c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffde71: cvtss2sd xmm1,xmm0
    0x1ffde75: lea    rsi,[rip+0xdffef6]        # 2dfdd72 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x242>
    0x1ffde7c: mov    al,0x2
    0x1ffde7e: mov    rdi,r14
    0x1ffde81: mov    edx,ebp
    0x1ffde83: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1ffde89: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffde8e: mov    rax,r14
    0x1ffde91: add    rsp,0x10
    0x1ffde95: pop    rbx
    0x1ffde96: pop    r14
    0x1ffde98: pop    rbp
    0x1ffde99: ret
    0x1ffde9a: mov    rbx,rax
    0x1ffde9d: mov    rdi,r14
    0x1ffdea0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffdea5: mov    rdi,rbx
    0x1ffdea8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffde30);
}

// XP2 pending 0x1fff550
WarKnowledge::WarKnowledge() {
    /* XP2 assembly
    0x1fff550: push   rbx
    0x1fff551: mov    rbx,rdi
    0x1fff554: mov    DWORD PTR [rbx],0xffffffff
    0x1fff55a: mov    BYTE PTR [rbx+0x4],0x0
    0x1fff55e: lea    rdi,[rbx+0x8]
    0x1fff562: xor    esi,esi
    0x1fff564: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff569: add    rbx,0xc
    0x1fff56d: xor    esi,esi
    0x1fff56f: mov    rdi,rbx
    0x1fff572: pop    rbx
    0x1fff573: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    xp2::unimplemented(0x1fff550);
}

// XP2 pending 0x1fff580
void WarKnowledge::Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore) {
    /* XP2 assembly
    0x1fff580: push   rbx
    0x1fff581: mov    rbx,rdi
    0x1fff584: mov    DWORD PTR [rbx],esi
    0x1fff586: lea    rdi,[rbx+0x8]
    0x1fff58a: mov    rsi,rcx
    0x1fff58d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fff592: lea    rdi,[rbx+0xc]
    0x1fff596: xor    esi,esi
    0x1fff598: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fff59d: mov    BYTE PTR [rbx+0x4],0x1
    0x1fff5a1: pop    rbx
    0x1fff5a2: ret
    */
    xp2::unimplemented(0x1fff580);
}

// XP2 pending 0x1fff5b0
void WarKnowledge::DecayScore() {
    /* XP2 assembly
    0x1fff5b0: push   rbp
    0x1fff5b1: push   r15
    0x1fff5b3: push   r14
    0x1fff5b5: push   rbx
    0x1fff5b6: sub    rsp,0x28
    0x1fff5ba: mov    r14,rdi
    0x1fff5bd: add    r14,0xc
    0x1fff5c1: lea    rbp,[rsp+0x20]
    0x1fff5c6: mov    rdi,rbp
    0x1fff5c9: mov    rsi,r14
    0x1fff5cc: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x1fff5d1: lea    rbx,[rsp+0x18]
    0x1fff5d6: mov    esi,0x3e8
    0x1fff5db: mov    rdi,rbx
    0x1fff5de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff5e3: mov    rdi,rbp
    0x1fff5e6: mov    rsi,rbx
    0x1fff5e9: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fff5ee: test   al,al
    0x1fff5f0: mov    eax,0x64
    0x1fff5f5: mov    ebp,0xa
    0x1fff5fa: cmovne ebp,eax
    0x1fff5fd: mov    rdi,r14
    0x1fff600: call   1e1f440 <FixedPointT<8u>::IsPositive() const@plt>
    0x1fff605: lea    r15,[rsp+0x10]
    0x1fff60a: mov    rdi,r15
    0x1fff60d: mov    esi,ebp
    0x1fff60f: test   al,al
    0x1fff611: je     1fff63d
    0x1fff613: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff618: mov    rdi,rbx
    0x1fff61b: mov    rsi,r14
    0x1fff61e: mov    rdx,r15
    0x1fff621: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fff626: lea    rbp,[rsp+0x8]
    0x1fff62b: xor    esi,esi
    0x1fff62d: mov    rdi,rbp
    0x1fff630: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff635: mov    rdi,rbx
    0x1fff638: mov    rsi,rbp
    0x1fff63b: jmp    1fff665
    0x1fff63d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff642: mov    rdi,rbx
    0x1fff645: mov    rsi,r14
    0x1fff648: mov    rdx,r15
    0x1fff64b: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x1fff650: lea    rbp,[rsp+0x8]
    0x1fff655: xor    esi,esi
    0x1fff657: mov    rdi,rbp
    0x1fff65a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff65f: mov    rdi,rbp
    0x1fff662: mov    rsi,rbx
    0x1fff665: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fff66a: test   al,al
    0x1fff66c: cmovne rbx,rbp
    0x1fff670: mov    rdi,r14
    0x1fff673: mov    rsi,rbx
    0x1fff676: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fff67b: add    rsp,0x28
    0x1fff67f: pop    rbx
    0x1fff680: pop    r14
    0x1fff682: pop    r15
    0x1fff684: pop    rbp
    0x1fff685: ret
    */
    xp2::unimplemented(0x1fff5b0);
}

// XP2 pending 0x1fff690
void WarKnowledge::CaptureUnit(GameCore::UnitTypes capturedUnit, GameCore::FixedPoint unitValue) {
    /* XP2 assembly
    0x1fff690: add    rdi,0xc
    0x1fff694: mov    rsi,rdx
    0x1fff697: jmp    1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x1fff690);
}

// XP2 pending 0x1fff6a0
void WarKnowledge::CaptureCity(GameCore::Player::CityID city) {
    /* XP2 assembly
    0x1fff6a0: ret
    */
    xp2::unimplemented(0x1fff6a0);
}

// XP2 pending 0x1fff6b0
void WarKnowledge::EnemyKilledMyUnit(const GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x1fff6b0: push   rbp
    0x1fff6b1: push   r15
    0x1fff6b3: push   r14
    0x1fff6b5: push   rbx
    0x1fff6b6: push   rax
    0x1fff6b7: mov    r15,rsi
    0x1fff6ba: mov    r14,rdi
    0x1fff6bd: mov    rdi,r15
    0x1fff6c0: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x1fff6c5: mov    rdi,rax
    0x1fff6c8: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x1fff6cd: mov    ebp,eax
    0x1fff6cf: mov    ebx,ebp
    0x1fff6d1: sar    ebx,0x2
    0x1fff6d4: sar    ebp,0x4
    0x1fff6d7: mov    rdi,r15
    0x1fff6da: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x1fff6df: mov    rdi,rax
    0x1fff6e2: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x1fff6e7: lea    esi,[rax-0x1]
    0x1fff6ea: imul   esi,ebp
    0x1fff6ed: add    esi,ebx
    0x1fff6ef: mov    rbx,rsp
    0x1fff6f2: mov    rdi,rbx
    0x1fff6f5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff6fa: add    r14,0xc
    0x1fff6fe: mov    rdi,r14
    0x1fff701: mov    rsi,rbx
    0x1fff704: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x1fff709: add    rsp,0x8
    0x1fff70d: pop    rbx
    0x1fff70e: pop    r14
    0x1fff710: pop    r15
    0x1fff712: pop    rbp
    0x1fff713: ret
    */
    xp2::unimplemented(0x1fff6b0);
}

// XP2 pending 0x1fff720
void WarKnowledge::KilledEnemyUnit(const GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x1fff720: push   rbp
    0x1fff721: push   r15
    0x1fff723: push   r14
    0x1fff725: push   rbx
    0x1fff726: push   rax
    0x1fff727: mov    r15,rsi
    0x1fff72a: mov    r14,rdi
    0x1fff72d: mov    rdi,r15
    0x1fff730: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x1fff735: mov    rdi,rax
    0x1fff738: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x1fff73d: mov    ebp,eax
    0x1fff73f: mov    ebx,ebp
    0x1fff741: sar    ebx,0x2
    0x1fff744: sar    ebp,0x4
    0x1fff747: mov    rdi,r15
    0x1fff74a: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x1fff74f: mov    rdi,rax
    0x1fff752: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x1fff757: lea    esi,[rax-0x1]
    0x1fff75a: imul   esi,ebp
    0x1fff75d: add    esi,ebx
    0x1fff75f: mov    rbx,rsp
    0x1fff762: mov    rdi,rbx
    0x1fff765: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff76a: add    r14,0xc
    0x1fff76e: mov    rdi,r14
    0x1fff771: mov    rsi,rbx
    0x1fff774: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff779: add    rsp,0x8
    0x1fff77d: pop    rbx
    0x1fff77e: pop    r14
    0x1fff780: pop    r15
    0x1fff782: pop    rbp
    0x1fff783: ret
    */
    xp2::unimplemented(0x1fff720);
}

// XP2 pending 0x1fff790
void WarKnowledge::ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine) {
    /* XP2 assembly
    0x1fff790: push   r14
    0x1fff792: push   rbx
    0x1fff793: push   rax
    0x1fff794: mov    rbx,rdi
    0x1fff797: test   edx,edx
    0x1fff799: mov    eax,0xffffffe2
    0x1fff79e: mov    esi,0x1e
    0x1fff7a3: cmovne esi,eax
    0x1fff7a6: mov    r14,rsp
    0x1fff7a9: mov    rdi,r14
    0x1fff7ac: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff7b1: add    rbx,0xc
    0x1fff7b5: mov    rdi,rbx
    0x1fff7b8: mov    rsi,r14
    0x1fff7bb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff7c0: add    rsp,0x8
    0x1fff7c4: pop    rbx
    0x1fff7c5: pop    r14
    0x1fff7c7: ret
    */
    xp2::unimplemented(0x1fff790);
}

// XP2 pending 0x1fff7d0
void WarKnowledge::BuildingPillaged(GameCore::BuildingTypes building, bool mine) {
    /* XP2 assembly
    0x1fff7d0: push   rbp
    0x1fff7d1: push   r14
    0x1fff7d3: push   rbx
    0x1fff7d4: sub    rsp,0x10
    0x1fff7d8: mov    ebp,edx
    0x1fff7da: mov    r14d,esi
    0x1fff7dd: mov    rbx,rdi
    0x1fff7e0: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fff7e5: mov    rdi,rax
    0x1fff7e8: mov    esi,r14d
    0x1fff7eb: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x1fff7f0: mov    rdi,rax
    0x1fff7f3: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x1fff7f8: xor    bpl,0x1
    0x1fff7fc: movzx  ecx,bpl
    0x1fff800: lea    esi,[rcx+rcx*1]
    0x1fff803: add    esi,0xffffffff
    0x1fff806: sar    eax,0x2
    0x1fff809: imul   esi,eax
    0x1fff80c: lea    rbp,[rsp+0x8]
    0x1fff811: mov    rdi,rbp
    0x1fff814: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff819: add    rbx,0xc
    0x1fff81d: mov    rdi,rbx
    0x1fff820: mov    rsi,rbp
    0x1fff823: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff828: add    rsp,0x10
    0x1fff82c: pop    rbx
    0x1fff82d: pop    r14
    0x1fff82f: pop    rbp
    0x1fff830: ret
    */
    xp2::unimplemented(0x1fff7d0);
}

// XP2 pending 0x1fff840
void WarKnowledge::DistrictPillaged(GameCore::DistrictTypes district, bool mine) {
    /* XP2 assembly
    0x1fff840: push   rbp
    0x1fff841: push   r14
    0x1fff843: push   rbx
    0x1fff844: sub    rsp,0x10
    0x1fff848: mov    ebp,edx
    0x1fff84a: mov    r14d,esi
    0x1fff84d: mov    rbx,rdi
    0x1fff850: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fff855: mov    rdi,rax
    0x1fff858: mov    esi,r14d
    0x1fff85b: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x1fff860: mov    rdi,rax
    0x1fff863: call   1f61390 <GameCore::Definition::District::GetCost() const@plt>
    0x1fff868: xor    bpl,0x1
    0x1fff86c: movzx  ecx,bpl
    0x1fff870: lea    esi,[rcx+rcx*1]
    0x1fff873: add    esi,0xffffffff
    0x1fff876: sar    eax,0x2
    0x1fff879: imul   esi,eax
    0x1fff87c: lea    rbp,[rsp+0x8]
    0x1fff881: mov    rdi,rbp
    0x1fff884: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff889: add    rbx,0xc
    0x1fff88d: mov    rdi,rbx
    0x1fff890: mov    rsi,rbp
    0x1fff893: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff898: add    rsp,0x10
    0x1fff89c: pop    rbx
    0x1fff89d: pop    r14
    0x1fff89f: pop    rbp
    0x1fff8a0: ret
    */
    xp2::unimplemented(0x1fff840);
}

// XP2 pending 0x1fff8b0
void WarKnowledge::CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine) {
    /* XP2 assembly
    0x1fff8b0: push   rbp
    0x1fff8b1: push   r15
    0x1fff8b3: push   r14
    0x1fff8b5: push   rbx
    0x1fff8b6: sub    rsp,0x28
    0x1fff8ba: mov    ebp,ecx
    0x1fff8bc: mov    rax,rdx
    0x1fff8bf: mov    rbx,rdi
    0x1fff8c2: lea    r14,[rsp+0x20]
    0x1fff8c7: xor    edx,edx
    0x1fff8c9: mov    rdi,r14
    0x1fff8cc: mov    rsi,rax
    0x1fff8cf: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x1fff8d4: xor    bpl,0x1
    0x1fff8d8: movzx  eax,bpl
    0x1fff8dc: lea    esi,[rax+rax*1]
    0x1fff8df: add    esi,0xffffffff
    0x1fff8e2: lea    rbp,[rsp+0x10]
    0x1fff8e7: mov    rdi,rbp
    0x1fff8ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff8ef: lea    r15,[rsp+0x8]
    0x1fff8f4: mov    rdi,r15
    0x1fff8f7: mov    rsi,r14
    0x1fff8fa: mov    rdx,rbp
    0x1fff8fd: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff902: mov    rbp,rsp
    0x1fff905: movss  xmm0,DWORD PTR [rip+0xdfe26b]        # 2dfdb78 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x48>
    0x1fff90d: mov    rdi,rbp
    0x1fff910: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fff915: lea    r14,[rsp+0x18]
    0x1fff91a: mov    rdi,r14
    0x1fff91d: mov    rsi,r15
    0x1fff920: mov    rdx,rbp
    0x1fff923: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff928: add    rbx,0xc
    0x1fff92c: mov    rdi,rbx
    0x1fff92f: mov    rsi,r14
    0x1fff932: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff937: add    rsp,0x28
    0x1fff93b: pop    rbx
    0x1fff93c: pop    r14
    0x1fff93e: pop    r15
    0x1fff940: pop    rbp
    0x1fff941: ret
    */
    xp2::unimplemented(0x1fff8b0);
}

// XP2 pending 0x1fff950
void WarKnowledge::LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity) {
    /* XP2 assembly
    0x1fff950: push   rbp
    0x1fff951: push   r15
    0x1fff953: push   r14
    0x1fff955: push   r12
    0x1fff957: push   rbx
    0x1fff958: sub    rsp,0x30
    0x1fff95c: mov    ebp,ecx
    0x1fff95e: mov    rax,rdx
    0x1fff961: mov    rbx,rdi
    0x1fff964: lea    r14,[rsp+0x28]
    0x1fff969: xor    edx,edx
    0x1fff96b: mov    rdi,r14
    0x1fff96e: mov    rsi,rax
    0x1fff971: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x1fff976: lea    r15,[rsp+0x18]
    0x1fff97b: movss  xmm0,DWORD PTR [rip+0xdfe1f9]        # 2dfdb7c <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4c>
    0x1fff983: mov    rdi,r15
    0x1fff986: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fff98b: lea    r12,[rsp+0x10]
    0x1fff990: mov    rdi,r12
    0x1fff993: mov    rsi,r14
    0x1fff996: mov    rdx,r15
    0x1fff999: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff99e: xor    bpl,0x1
    0x1fff9a2: movzx  eax,bpl
    0x1fff9a6: lea    esi,[rax+rax*1]
    0x1fff9a9: add    esi,0xffffffff
    0x1fff9ac: lea    rbp,[rsp+0x8]
    0x1fff9b1: mov    rdi,rbp
    0x1fff9b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff9b9: lea    r14,[rsp+0x20]
    0x1fff9be: mov    rdi,r14
    0x1fff9c1: mov    rsi,r12
    0x1fff9c4: mov    rdx,rbp
    0x1fff9c7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff9cc: add    rbx,0xc
    0x1fff9d0: mov    rdi,rbx
    0x1fff9d3: mov    rsi,r14
    0x1fff9d6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff9db: add    rsp,0x30
    0x1fff9df: pop    rbx
    0x1fff9e0: pop    r12
    0x1fff9e2: pop    r14
    0x1fff9e4: pop    r15
    0x1fff9e6: pop    rbp
    0x1fff9e7: ret
    */
    xp2::unimplemented(0x1fff950);
}

// XP2 pending 0x1fff9f0
void WarKnowledge::LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff9f0: push   rbp
    0x1fff9f1: push   r15
    0x1fff9f3: push   r14
    0x1fff9f5: push   r13
    0x1fff9f7: push   r12
    0x1fff9f9: push   rbx
    0x1fff9fa: sub    rsp,0x18
    0x1fff9fe: mov    rbx,rcx
    0x1fffa01: mov    r14d,edx
    0x1fffa04: mov    r15d,esi
    0x1fffa07: mov    rbp,rdi
    0x1fffa0a: test   rbx,rbx
    0x1fffa0d: je     1fffa96
    0x1fffa13: mov    r12d,DWORD PTR [rbp+0x0]
    0x1fffa17: cmp    r12d,0xffffffff
    0x1fffa1b: je     1fffa96
    0x1fffa1d: mov    rax,QWORD PTR [rbx]
    0x1fffa20: mov    rax,QWORD PTR [rax+0x10]
    0x1fffa24: mov    QWORD PTR [rsp+0x10],rax
    0x1fffa29: cmp    BYTE PTR [rbp+0x4],0x0
    0x1fffa2d: lea    rax,[rip+0xdfe284]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x1fffa34: lea    r13,[rip+0xdfe1a5]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x1fffa3b: cmove  r13,rax
    0x1fffa3f: lea    rdi,[rbp+0xc]
    0x1fffa43: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fffa48: cvtss2sd xmm0,xmm0
    0x1fffa4c: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1fffa52: add    rbp,0x8
    0x1fffa56: mov    rdi,rbp
    0x1fffa59: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fffa5e: cvtss2sd xmm1,xmm0
    0x1fffa62: lea    rsi,[rip+0xdfe32b]        # 2dfdd94 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x264>
    0x1fffa69: mov    al,0x2
    0x1fffa6b: mov    rdi,rbx
    0x1fffa6e: mov    edx,r15d
    0x1fffa71: mov    ecx,r14d
    0x1fffa74: mov    r8d,r12d
    0x1fffa77: mov    r9,r13
    0x1fffa7a: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1fffa80: mov    r11,QWORD PTR [rsp+0x10]
    0x1fffa85: add    rsp,0x18
    0x1fffa89: pop    rbx
    0x1fffa8a: pop    r12
    0x1fffa8c: pop    r13
    0x1fffa8e: pop    r14
    0x1fffa90: pop    r15
    0x1fffa92: pop    rbp
    0x1fffa93: jmp    r11
    0x1fffa96: add    rsp,0x18
    0x1fffa9a: pop    rbx
    0x1fffa9b: pop    r12
    0x1fffa9d: pop    r13
    0x1fffa9f: pop    r14
    0x1fffaa1: pop    r15
    0x1fffaa3: pop    rbp
    0x1fffaa4: ret
    */
    xp2::unimplemented(0x1fff9f0);
}

// XP2 pending 0x2003ff0
GameCore::PlayerTypes WarKnowledge::Opponent() const {
    /* XP2 assembly
    0x2003ff0: mov    eax,DWORD PTR [rdi]
    0x2003ff2: ret
    */
    xp2::unimplemented(0x2003ff0);
}

// XP2 pending 0x2004700
GameCore::FixedPoint WarKnowledge::CurrentWarScore() const {
    /* XP2 assembly
    0x2004700: push   rbx
    0x2004701: mov    rbx,rdi
    0x2004704: add    rsi,0xc
    0x2004708: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200470d: mov    rax,rbx
    0x2004710: pop    rbx
    0x2004711: ret
    */
    xp2::unimplemented(0x2004700);
}

// XP2 pending 0x2004720
GameCore::FixedPoint WarKnowledge::Goal() const {
    /* XP2 assembly
    0x2004720: push   rbx
    0x2004721: mov    rbx,rdi
    0x2004724: add    rsi,0x8
    0x2004728: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200472d: mov    rax,rbx
    0x2004730: pop    rbx
    0x2004731: ret
    */
    xp2::unimplemented(0x2004720);
}

// XP2 pending 0x2008350
WarKnowledge::WarKnowledge(GameCore::AI::WarKnowledge &&) {
    /* XP2 assembly
    0x2008350: push   r14
    0x2008352: push   rbx
    0x2008353: push   rax
    0x2008354: mov    r14,rsi
    0x2008357: mov    rbx,rdi
    0x200835a: mov    al,BYTE PTR [r14+0x4]
    0x200835e: mov    BYTE PTR [rbx+0x4],al
    0x2008361: mov    eax,DWORD PTR [r14]
    0x2008364: mov    DWORD PTR [rbx],eax
    0x2008366: lea    rdi,[rbx+0x8]
    0x200836a: lea    rsi,[r14+0x8]
    0x200836e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2008373: add    rbx,0xc
    0x2008377: add    r14,0xc
    0x200837b: mov    rdi,rbx
    0x200837e: mov    rsi,r14
    0x2008381: add    rsp,0x8
    0x2008385: pop    rbx
    0x2008386: pop    r14
    0x2008388: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2008350);
}

// XP2 pending 0x2008fc0
WarKnowledge::WarKnowledge(const GameCore::AI::WarKnowledge &) {
    /* XP2 assembly
    0x2008fc0: push   r14
    0x2008fc2: push   rbx
    0x2008fc3: push   rax
    0x2008fc4: mov    r14,rsi
    0x2008fc7: mov    rbx,rdi
    0x2008fca: mov    al,BYTE PTR [r14+0x4]
    0x2008fce: mov    BYTE PTR [rbx+0x4],al
    0x2008fd1: mov    eax,DWORD PTR [r14]
    0x2008fd4: mov    DWORD PTR [rbx],eax
    0x2008fd6: lea    rdi,[rbx+0x8]
    0x2008fda: lea    rsi,[r14+0x8]
    0x2008fde: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2008fe3: add    rbx,0xc
    0x2008fe7: add    r14,0xc
    0x2008feb: mov    rdi,rbx
    0x2008fee: mov    rsi,r14
    0x2008ff1: add    rsp,0x8
    0x2008ff5: pop    rbx
    0x2008ff6: pop    r14
    0x2008ff8: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2008fc0);
}

} // namespace xp2::GameCore::AI
