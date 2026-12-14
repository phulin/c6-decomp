#include "xp2/GameCore/Barbarian/Instance.hpp"

namespace xp2::GameCore::Barbarian {

// XP2 pending 0x2825470
xp2::Type<"AutoVariableString"> Instance::toString() const {
    /* XP2 assembly
    0x2825470: push   rbp
    0x2825471: push   r15
    0x2825473: push   r14
    0x2825475: push   r13
    0x2825477: push   r12
    0x2825479: push   rbx
    0x282547a: push   rax
    0x282547b: mov    rbx,rsi
    0x282547e: mov    r14,rdi
    0x2825481: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2825486: mov    esi,0x100
    0x282548b: mov    rdi,r14
    0x282548e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2825493: mov    eax,DWORD PTR [rbx+0xc]
    0x2825496: mov    DWORD PTR [rsp+0x4],eax
    0x282549a: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x282549f: mov    esi,DWORD PTR [rbx+0x8]
    0x28254a2: mov    rdi,rax
    0x28254a5: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x28254aa: mov    rdi,rax
    0x28254ad: call   1f485a0 <GameCore::Definition::BarbarianTribeName::GetTribeNameType() const@plt>
    0x28254b2: mov    rcx,rax
    0x28254b5: cmp    BYTE PTR [rbx+0x18],0x0
    0x28254b9: lea    rax,[rip+0x67539e]        # 2e9a85e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x512e>
    0x28254c0: lea    r8,[rip+0x6f41eb]        # 2f196b2 <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xa2>
    0x28254c7: cmove  r8,rax
    0x28254cb: mov    r9d,DWORD PTR [rbx+0x10]
    0x28254cf: mov    r10d,DWORD PTR [rbx+0x14]
    0x28254d3: mov    r11d,DWORD PTR [rbx+0x20]
    0x28254d7: mov    r12d,DWORD PTR [rbx+0x28]
    0x28254db: mov    r13d,DWORD PTR [rbx+0x24]
    0x28254df: mov    ebp,DWORD PTR [rbx+0x80]
    0x28254e5: mov    r15d,DWORD PTR [rbx+0x88]
    0x28254ec: lea    rsi,[rip+0x6f415e]        # 2f19651 <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0x41>
    0x28254f3: mov    eax,0x0
    0x28254f8: mov    rdi,r14
    0x28254fb: mov    edx,DWORD PTR [rsp+0x4]
    0x28254ff: push   r15
    0x2825501: push   rbp
    0x2825502: push   r13
    0x2825504: push   r12
    0x2825506: push   r11
    0x2825508: push   r10
    0x282550a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x282550f: add    rsp,0x30
    0x2825513: mov    ecx,DWORD PTR [rbx+0x30]
    0x2825516: mov    edx,DWORD PTR [rbx+0x34]
    0x2825519: lea    rsi,[rip+0x6f4199]        # 2f196b9 <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xa9>
    0x2825520: xor    eax,eax
    0x2825522: mov    rdi,r14
    0x2825525: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x282552a: mov    ecx,DWORD PTR [rbx+0x78]
    0x282552d: mov    r8d,DWORD PTR [rbx+0x7c]
    0x2825531: mov    edx,DWORD PTR [rbx+0x2c]
    0x2825534: mov    r9d,DWORD PTR [rbx+0x38]
    0x2825538: mov    ebp,DWORD PTR [rbx+0x3c]
    0x282553b: sub    rsp,0x8
    0x282553f: lea    rsi,[rip+0x6f4187]        # 2f196cd <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xbd>
    0x2825546: xor    eax,eax
    0x2825548: mov    rdi,r14
    0x282554b: push   rbp
    0x282554c: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2825551: add    rsp,0x10
    0x2825555: lea    rsi,[rbx+0x48]
    0x2825559: mov    rdi,r14
    0x282555c: call   1f1fa20 <AutoVariableString& operator<< <GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2825561: lea    rsi,[rbx+0x60]
    0x2825565: mov    rdi,r14
    0x2825568: call   1f1fa20 <AutoVariableString& operator<< <GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x282556d: mov    edx,DWORD PTR [rbx+0x130]
    0x2825573: mov    ecx,DWORD PTR [rbx+0x134]
    0x2825579: lea    rsi,[rip+0x6f418d]        # 2f1970d <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xfd>
    0x2825580: xor    eax,eax
    0x2825582: mov    rdi,r14
    0x2825585: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x282558a: add    rbx,0x110
    0x2825591: mov    rdi,r14
    0x2825594: mov    rsi,rbx
    0x2825597: call   1e7e370 <AutoVariableString& operator<< <GameCore::TechTypes, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x282559c: mov    rax,r14
    0x282559f: add    rsp,0x8
    0x28255a3: pop    rbx
    0x28255a4: pop    r12
    0x28255a6: pop    r13
    0x28255a8: pop    r14
    0x28255aa: pop    r15
    0x28255ac: pop    rbp
    0x28255ad: ret
    0x28255ae: mov    rbx,rax
    0x28255b1: mov    rdi,r14
    0x28255b4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28255b9: mov    rdi,rbx
    0x28255bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2825470);
}

// XP2 pending 0x2827590
void Instance::AdjustForceNeeded(unsigned int & numMelee, unsigned int & numRanged, unsigned int & numSiege, unsigned int & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const {
    /* XP2 assembly
    0x2827590: push   rbp
    0x2827591: push   r15
    0x2827593: push   r14
    0x2827595: push   r13
    0x2827597: push   r12
    0x2827599: push   rbx
    0x282759a: push   rax
    0x282759b: mov    r14,r8
    0x282759e: mov    r15,rcx
    0x28275a1: mov    r13,rdx
    0x28275a4: mov    rbp,rsi
    0x28275a7: mov    r12,rdi
    0x28275aa: movzx  edx,BYTE PTR [rsp+0x40]
    0x28275af: mov    esi,r9d
    0x28275b2: call   1f8be50 <GameCore::Barbarian::Instance::GetAttackForceForTribe(GameCore::HandicapTypes, bool) const@plt>
    0x28275b7: mov    rbx,rax
    0x28275ba: test   rbx,rbx
    0x28275bd: je     2827682
    0x28275c3: mov    rdi,rbx
    0x28275c6: call   1e05780 <GameCore::Definition::BarbarianAttackForce::GetNumMeleeUnits() const@plt>
    0x28275cb: mov    DWORD PTR [rbp+0x0],eax
    0x28275ce: mov    rdi,rbx
    0x28275d1: call   1faf880 <GameCore::Definition::BarbarianAttackForce::GetNumRangeUnits() const@plt>
    0x28275d6: mov    DWORD PTR [r13+0x0],eax
    0x28275da: mov    rdi,rbx
    0x28275dd: call   1e68de0 <GameCore::Definition::BarbarianAttackForce::GetNumSiegeUnits() const@plt>
    0x28275e2: mov    DWORD PTR [r15],eax
    0x28275e5: mov    rdi,rbx
    0x28275e8: call   1fb7f50 <GameCore::Definition::BarbarianAttackForce::GetNumSupportUnits() const@plt>
    0x28275ed: mov    DWORD PTR [r14],eax
    0x28275f0: cmp    DWORD PTR [rbp+0x0],0x0
    0x28275f4: je     2827614
    0x28275f6: mov    rdi,rbx
    0x28275f9: call   1f4fc10 <GameCore::Definition::BarbarianAttackForce::GetMeleeTag() const@plt>
    0x28275fe: mov    rdi,r12
    0x2827601: mov    rsi,rax
    0x2827604: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x2827609: test   al,al
    0x282760b: jne    2827614
    0x282760d: mov    DWORD PTR [rbp+0x0],0x0
    0x2827614: cmp    DWORD PTR [r13+0x0],0x0
    0x2827619: je     282763a
    0x282761b: mov    rdi,rbx
    0x282761e: call   1e30430 <GameCore::Definition::BarbarianAttackForce::GetRangeTag() const@plt>
    0x2827623: mov    rdi,r12
    0x2827626: mov    rsi,rax
    0x2827629: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x282762e: test   al,al
    0x2827630: jne    282763a
    0x2827632: mov    DWORD PTR [r13+0x0],0x0
    0x282763a: cmp    DWORD PTR [r15],0x0
    0x282763e: je     282765e
    0x2827640: mov    rdi,rbx
    0x2827643: call   1f74810 <GameCore::Definition::BarbarianAttackForce::GetSiegeTag() const@plt>
    0x2827648: mov    rdi,r12
    0x282764b: mov    rsi,rax
    0x282764e: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x2827653: test   al,al
    0x2827655: jne    282765e
    0x2827657: mov    DWORD PTR [r15],0x0
    0x282765e: cmp    DWORD PTR [r14],0x0
    0x2827662: je     2827682
    0x2827664: mov    rdi,rbx
    0x2827667: call   1e91a20 <GameCore::Definition::BarbarianAttackForce::GetSupportTag() const@plt>
    0x282766c: mov    rdi,r12
    0x282766f: mov    rsi,rax
    0x2827672: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x2827677: test   al,al
    0x2827679: jne    2827682
    0x282767b: mov    DWORD PTR [r14],0x0
    0x2827682: add    rsp,0x8
    0x2827686: pop    rbx
    0x2827687: pop    r12
    0x2827689: pop    r13
    0x282768b: pop    r14
    0x282768d: pop    r15
    0x282768f: pop    rbp
    0x2827690: ret
    */
    xp2::unimplemented(0x2827590);
}

// XP2 pending 0x28276a0
const GameCore::Definition::BarbarianAttackForce * Instance::GetAttackForceForTribe(GameCore::HandicapTypes targetHandicap, bool raidingForce) const {
    /* XP2 assembly
    0x28276a0: push   rbp
    0x28276a1: push   r15
    0x28276a3: push   r14
    0x28276a5: push   r12
    0x28276a7: push   rbx
    0x28276a8: mov    r15d,edx
    0x28276ab: mov    r12d,esi
    0x28276ae: mov    r14,rdi
    0x28276b1: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x28276b6: mov    esi,DWORD PTR [r14+0x8]
    0x28276ba: mov    rdi,rax
    0x28276bd: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x28276c2: mov    rdi,rax
    0x28276c5: call   1fb71e0 <GameCore::Definition::BarbarianTribeName::GetAttackCollection() const@plt>
    0x28276ca: mov    rbp,rax
    0x28276cd: mov    rdi,rbp
    0x28276d0: call   1f028b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::begin() const@plt>
    0x28276d5: mov    rbx,rax
    0x28276d8: mov    rdi,rbp
    0x28276db: call   1e767c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::end() const@plt>
    0x28276e0: mov    rbp,rax
    0x28276e3: cmp    rbx,rbp
    0x28276e6: je     2827769
    0x28276ec: nop    DWORD PTR [rax+0x0]
    0x28276f0: mov    rdi,QWORD PTR [rbx]
    0x28276f3: test   rdi,rdi
    0x28276f6: je     2827760
    0x28276f8: call   1e42ff0 <GameCore::Definition::BarbarianAttackForce::IsRaidingForce() const@plt>
    0x28276fd: cmp    al,r15b
    0x2827700: jne    2827760
    0x2827702: cmp    r12d,0xffffffff
    0x2827706: je     282781b
    0x282770c: mov    rdi,QWORD PTR [rbx]
    0x282770f: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x2827714: test   rax,rax
    0x2827717: je     282772e
    0x2827719: mov    rdi,QWORD PTR [rbx]
    0x282771c: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x2827721: mov    rdi,rax
    0x2827724: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x2827729: cmp    eax,r12d
    0x282772c: jg     2827760
    0x282772e: mov    rdi,QWORD PTR [rbx]
    0x2827731: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x2827736: test   rax,rax
    0x2827739: je     282781b
    0x282773f: mov    rdi,QWORD PTR [rbx]
    0x2827742: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x2827747: mov    rdi,rax
    0x282774a: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x282774f: cmp    eax,r12d
    0x2827752: jge    282781b
    0x2827758: nop    DWORD PTR [rax+rax*1+0x0]
    0x2827760: add    rbx,0x8
    0x2827764: cmp    rbp,rbx
    0x2827767: jne    28276f0
    0x2827769: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x282776e: mov    esi,DWORD PTR [r14+0x8]
    0x2827772: mov    rdi,rax
    0x2827775: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x282777a: mov    rdi,rax
    0x282777d: call   1e1b4d0 <GameCore::Definition::BarbarianTribeName::GetTribeTypeReference() const@plt>
    0x2827782: mov    rdi,rax
    0x2827785: call   1f63480 <GameCore::Definition::BarbarianTribe::GetAttackCollection() const@plt>
    0x282778a: mov    rbp,rax
    0x282778d: mov    rdi,rbp
    0x2827790: call   1f028b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::begin() const@plt>
    0x2827795: mov    rbx,rax
    0x2827798: mov    rdi,rbp
    0x282779b: call   1e767c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::end() const@plt>
    0x28277a0: mov    rbp,rax
    0x28277a3: xor    r14d,r14d
    0x28277a6: cmp    rbx,rbp
    0x28277a9: je     2827823
    0x28277ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x28277b0: mov    rdi,QWORD PTR [rbx]
    0x28277b3: test   rdi,rdi
    0x28277b6: je     2827810
    0x28277b8: call   1e42ff0 <GameCore::Definition::BarbarianAttackForce::IsRaidingForce() const@plt>
    0x28277bd: cmp    al,r15b
    0x28277c0: jne    2827810
    0x28277c2: cmp    r12d,0xffffffff
    0x28277c6: je     2827820
    0x28277c8: mov    rdi,QWORD PTR [rbx]
    0x28277cb: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x28277d0: test   rax,rax
    0x28277d3: je     28277ea
    0x28277d5: mov    rdi,QWORD PTR [rbx]
    0x28277d8: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x28277dd: mov    rdi,rax
    0x28277e0: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x28277e5: cmp    eax,r12d
    0x28277e8: jg     2827810
    0x28277ea: mov    rdi,QWORD PTR [rbx]
    0x28277ed: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x28277f2: test   rax,rax
    0x28277f5: je     2827820
    0x28277f7: mov    rdi,QWORD PTR [rbx]
    0x28277fa: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x28277ff: mov    rdi,rax
    0x2827802: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x2827807: cmp    eax,r12d
    0x282780a: jge    2827820
    0x282780c: nop    DWORD PTR [rax+0x0]
    0x2827810: add    rbx,0x8
    0x2827814: cmp    rbp,rbx
    0x2827817: jne    28277b0
    0x2827819: jmp    2827823
    0x282781b: mov    rax,QWORD PTR [rbx]
    0x282781e: jmp    2827826
    0x2827820: mov    r14,QWORD PTR [rbx]
    0x2827823: mov    rax,r14
    0x2827826: pop    rbx
    0x2827827: pop    r12
    0x2827829: pop    r14
    0x282782b: pop    r15
    0x282782d: pop    rbp
    0x282782e: ret
    */
    xp2::unimplemented(0x28276a0);
}

// XP2 pending 0x2827970
const GameCore::City::Instance * Instance::GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner) const {
    /* XP2 assembly
    0x2827970: push   rbp
    0x2827971: push   r15
    0x2827973: push   r14
    0x2827975: push   r13
    0x2827977: push   r12
    0x2827979: push   rbx
    0x282797a: sub    rsp,0x48
    0x282797e: mov    r14d,edx
    0x2827981: mov    r15,rdi
    0x2827984: mov    QWORD PTR [rsp+0x30],rsi
    0x2827989: lea    eax,[rsi+0x1]
    0x282798c: mov    DWORD PTR [rsp+0x4],eax
    0x2827990: lea    rbp,[r15+0x48]
    0x2827994: mov    rdi,rbp
    0x2827997: call   1fae680 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x282799c: mov    rbx,rax
    0x282799f: mov    rdi,rbp
    0x28279a2: call   1ea0b40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28279a7: mov    r13,rax
    0x28279aa: cmp    rbx,r13
    0x28279ad: mov    QWORD PTR [rsp+0x20],r15
    0x28279b2: je     2827a77
    0x28279b8: lea    rax,[r15+0x10]
    0x28279bc: mov    QWORD PTR [rsp+0x10],rax
    0x28279c1: xor    eax,eax
    0x28279c3: mov    QWORD PTR [rsp+0x8],rax
    0x28279c8: lea    r15,[rsp+0x28]
    0x28279cd: mov    DWORD PTR [rsp+0x1c],r14d
    0x28279d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28279e0: mov    rdi,r15
    0x28279e3: mov    rsi,rbx
    0x28279e6: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x28279eb: cmp    r14d,0xffffffff
    0x28279ef: je     28279fe
    0x28279f1: mov    rdi,r15
    0x28279f4: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28279f9: cmp    eax,r14d
    0x28279fc: jne    2827a68
    0x28279fe: mov    rdi,r15
    0x2827a01: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827a06: mov    r12,rax
    0x2827a09: test   r12,r12
    0x2827a0c: je     2827a68
    0x2827a0e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2827a13: mov    rbp,rax
    0x2827a16: mov    rdi,r12
    0x2827a19: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2827a1e: mov    rdi,rbp
    0x2827a21: mov    rsi,rax
    0x2827a24: mov    rdx,QWORD PTR [rsp+0x10]
    0x2827a29: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2827a2e: mov    ebp,eax
    0x2827a30: cmp    ebp,DWORD PTR [rsp+0x4]
    0x2827a34: jge    2827a68
    0x2827a36: mov    r14,r15
    0x2827a39: mov    r15,r13
    0x2827a3c: lea    r13,[rsp+0x38]
    0x2827a41: mov    rdi,r13
    0x2827a44: mov    rsi,r12
    0x2827a47: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2827a4c: mov    rdi,r13
    0x2827a4f: mov    r13,r15
    0x2827a52: mov    r15,r14
    0x2827a55: mov    r14d,DWORD PTR [rsp+0x1c]
    0x2827a5a: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827a5f: mov    QWORD PTR [rsp+0x8],rax
    0x2827a64: mov    DWORD PTR [rsp+0x4],ebp
    0x2827a68: add    rbx,0x8
    0x2827a6c: cmp    r13,rbx
    0x2827a6f: jne    28279e0
    0x2827a75: jmp    2827a7e
    0x2827a77: xor    eax,eax
    0x2827a79: mov    QWORD PTR [rsp+0x8],rax
    0x2827a7e: mov    r15,QWORD PTR [rsp+0x20]
    0x2827a83: lea    rbp,[r15+0x60]
    0x2827a87: mov    rdi,rbp
    0x2827a8a: call   1fae680 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2827a8f: mov    rbx,rax
    0x2827a92: mov    rdi,rbp
    0x2827a95: call   1ea0b40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2827a9a: mov    r13,rax
    0x2827a9d: cmp    rbx,r13
    0x2827aa0: je     2827b52
    0x2827aa6: lea    rax,[r15+0x10]
    0x2827aaa: mov    QWORD PTR [rsp+0x10],rax
    0x2827aaf: lea    r15,[rsp+0x28]
    0x2827ab4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2827ac0: mov    rdi,r15
    0x2827ac3: mov    rsi,rbx
    0x2827ac6: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2827acb: cmp    r14d,0xffffffff
    0x2827acf: je     2827ade
    0x2827ad1: mov    rdi,r15
    0x2827ad4: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2827ad9: cmp    eax,r14d
    0x2827adc: jne    2827b45
    0x2827ade: mov    rdi,r15
    0x2827ae1: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827ae6: mov    rbp,rax
    0x2827ae9: test   rbp,rbp
    0x2827aec: je     2827b45
    0x2827aee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2827af3: mov    r12,rax
    0x2827af6: mov    rdi,rbp
    0x2827af9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2827afe: mov    rdi,r12
    0x2827b01: mov    rsi,rax
    0x2827b04: mov    rdx,QWORD PTR [rsp+0x10]
    0x2827b09: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2827b0e: mov    r12d,eax
    0x2827b11: cmp    r12d,DWORD PTR [rsp+0x4]
    0x2827b16: jge    2827b45
    0x2827b18: mov    r15,r13
    0x2827b1b: lea    r13,[rsp+0x38]
    0x2827b20: mov    rdi,r13
    0x2827b23: mov    rsi,rbp
    0x2827b26: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2827b2b: mov    rdi,r13
    0x2827b2e: mov    r13,r15
    0x2827b31: lea    r15,[rsp+0x28]
    0x2827b36: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827b3b: mov    QWORD PTR [rsp+0x8],rax
    0x2827b40: mov    DWORD PTR [rsp+0x4],r12d
    0x2827b45: add    rbx,0x8
    0x2827b49: cmp    r13,rbx
    0x2827b4c: jne    2827ac0
    0x2827b52: mov    rax,QWORD PTR [rsp+0x8]
    0x2827b57: test   rax,rax
    0x2827b5a: jne    2827b82
    0x2827b5c: mov    rsi,QWORD PTR [rsp+0x20]
    0x2827b61: add    rsi,0x10
    0x2827b65: lea    rbx,[rsp+0x40]
    0x2827b6a: mov    rdi,rbx
    0x2827b6d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2827b72: mov    edi,r14d
    0x2827b75: mov    rsi,rbx
    0x2827b78: mov    rdx,QWORD PTR [rsp+0x30]
    0x2827b7d: call   1e2b6f0 <GameCore::Rules::Cities::Shared::Instance::GetNearestPlayerCity(GameCore::PlayerTypes, GameCore::PlotCoord, int)@plt>
    0x2827b82: add    rsp,0x48
    0x2827b86: pop    rbx
    0x2827b87: pop    r12
    0x2827b89: pop    r13
    0x2827b8b: pop    r14
    0x2827b8d: pop    r15
    0x2827b8f: pop    rbp
    0x2827b90: ret
    */
    xp2::unimplemented(0x2827970);
}

// XP2 pending 0x2838390
Instance::~Instance() {
    /* XP2 assembly
    0x2838390: push   rbx
    0x2838391: mov    rbx,rdi
    0x2838394: lea    rdi,[rbx+0x178]
    0x283839b: call   1effb10 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::~WeightedVector()@plt>
    0x28383a0: lea    rdi,[rbx+0x158]
    0x28383a7: call   1e5e720 <eastl::vector<GameCore::Barbarian::Instance::ClanPlayerStats, eastl::allocator>::~vector()@plt>
    0x28383ac: lea    rdi,[rbx+0x138]
    0x28383b3: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x28383b8: lea    rdi,[rbx+0x110]
    0x28383bf: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x28383c4: lea    rdi,[rbx+0xb8]
    0x28383cb: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x28383d0: lea    rdi,[rbx+0x90]
    0x28383d7: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28383dc: lea    rdi,[rbx+0x60]
    0x28383e0: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28383e5: add    rbx,0x48
    0x28383e9: mov    rdi,rbx
    0x28383ec: pop    rbx
    0x28383ed: jmp    1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2838390);
}

// XP2 pending 0x2829cf0
xp2::Type<"AutoVariableString"> Instance::ClanPlayerStats::toString() const {
    /* XP2 assembly
    0x2829cf0: push   rbp
    0x2829cf1: push   r15
    0x2829cf3: push   r14
    0x2829cf5: push   r13
    0x2829cf7: push   r12
    0x2829cf9: push   rbx
    0x2829cfa: sub    rsp,0x28
    0x2829cfe: mov    rbx,rsi
    0x2829d01: mov    r14,rdi
    0x2829d04: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2829d09: mov    esi,0x100
    0x2829d0e: mov    rdi,r14
    0x2829d11: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2829d16: mov    eax,DWORD PTR [rbx]
    0x2829d18: mov    DWORD PTR [rsp+0xc],eax
    0x2829d1c: mov    r12d,DWORD PTR [rbx+0x4]
    0x2829d20: mov    r13d,DWORD PTR [rbx+0x8]
    0x2829d24: mov    ebp,DWORD PTR [rbx+0xc]
    0x2829d27: mov    eax,DWORD PTR [rbx+0x10]
    0x2829d2a: mov    QWORD PTR [rsp+0x20],rax
    0x2829d2f: lea    rdi,[rbx+0x28]
    0x2829d33: call   1eefee0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::size() const@plt>
    0x2829d38: mov    QWORD PTR [rsp+0x18],rax
    0x2829d3d: mov    eax,DWORD PTR [rbx+0x14]
    0x2829d40: mov    QWORD PTR [rsp+0x10],rax
    0x2829d45: mov    r10d,DWORD PTR [rbx+0x18]
    0x2829d49: mov    r11d,DWORD PTR [rbx+0x1c]
    0x2829d4d: mov    r15d,DWORD PTR [rbx+0x20]
    0x2829d51: mov    ebx,DWORD PTR [rbx+0x24]
    0x2829d54: sub    rsp,0x8
    0x2829d58: lea    rsi,[rip+0x6efb8c]        # 2f198eb <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0x2db>
    0x2829d5f: mov    eax,0x0
    0x2829d64: mov    rdi,r14
    0x2829d67: mov    edx,DWORD PTR [rsp+0x14]
    0x2829d6b: mov    ecx,r12d
    0x2829d6e: mov    r8d,r13d
    0x2829d71: mov    r9d,ebp
    0x2829d74: push   rbx
    0x2829d75: push   r15
    0x2829d77: push   r11
    0x2829d79: push   r10
    0x2829d7b: push   QWORD PTR [rsp+0x38]
    0x2829d7f: push   QWORD PTR [rsp+0x48]
    0x2829d83: push   QWORD PTR [rsp+0x58]
    0x2829d87: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2829d8c: add    rsp,0x40
    0x2829d90: mov    rax,r14
    0x2829d93: add    rsp,0x28
    0x2829d97: pop    rbx
    0x2829d98: pop    r12
    0x2829d9a: pop    r13
    0x2829d9c: pop    r14
    0x2829d9e: pop    r15
    0x2829da0: pop    rbp
    0x2829da1: ret
    0x2829da2: mov    rbx,rax
    0x2829da5: mov    rdi,r14
    0x2829da8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2829dad: mov    rdi,rbx
    0x2829db0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2829cf0);
}

// XP2 pending 0x282a970
Instance::ClanPlayerStats::~ClanPlayerStats() {
    /* XP2 assembly
    0x282a970: add    rdi,0x28
    0x282a974: jmp    1ec90f0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x282a970);
}

// XP2 pending 0x282a9f0
Instance::ClanPlayerStats & Instance::ClanPlayerStats::operator=(const Instance::ClanPlayerStats &) {
    /* XP2 assembly
    0x282a9f0: push   rbx
    0x282a9f1: mov    rbx,rdi
    0x282a9f4: mov    rax,QWORD PTR [rsi+0x20]
    0x282a9f8: mov    QWORD PTR [rbx+0x20],rax
    0x282a9fc: movups xmm0,XMMWORD PTR [rsi]
    0x282a9ff: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282aa03: movups XMMWORD PTR [rbx+0x10],xmm1
    0x282aa07: movups XMMWORD PTR [rbx],xmm0
    0x282aa0a: lea    rdi,[rbx+0x28]
    0x282aa0e: add    rsi,0x28
    0x282aa12: call   1e7a540 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator> const&)@plt>
    0x282aa17: mov    rax,rbx
    0x282aa1a: pop    rbx
    0x282aa1b: ret
    */
    xp2::unimplemented(0x282a9f0);
}

// XP2 pending 0x282ad90
Instance::ClanPlayerStats::ClanPlayerStats(const Instance::ClanPlayerStats &) {
    /* XP2 assembly
    0x282ad90: mov    rax,QWORD PTR [rsi+0x20]
    0x282ad94: mov    QWORD PTR [rdi+0x20],rax
    0x282ad98: movups xmm0,XMMWORD PTR [rsi]
    0x282ad9b: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282ad9f: movups XMMWORD PTR [rdi+0x10],xmm1
    0x282ada3: movups XMMWORD PTR [rdi],xmm0
    0x282ada6: add    rdi,0x28
    0x282adaa: add    rsi,0x28
    0x282adae: jmp    1e885d0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::vector(eastl::vector<GameCore::UnitTypes, eastl::allocator> const&)@plt>
    */
    xp2::unimplemented(0x282ad90);
}

// XP2 pending 0x282b140
Instance::ClanPlayerStats::ClanPlayerStats(Instance::ClanPlayerStats &&) {
    /* XP2 assembly
    0x282b140: mov    rax,QWORD PTR [rsi+0x20]
    0x282b144: mov    QWORD PTR [rdi+0x20],rax
    0x282b148: movups xmm0,XMMWORD PTR [rsi]
    0x282b14b: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282b14f: movups XMMWORD PTR [rdi+0x10],xmm1
    0x282b153: movups XMMWORD PTR [rdi],xmm0
    0x282b156: add    rdi,0x28
    0x282b15a: add    rsi,0x28
    0x282b15e: jmp    1e90ba0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::vector(eastl::vector<GameCore::UnitTypes, eastl::allocator>&&)@plt>
    */
    xp2::unimplemented(0x282b140);
}

// XP2 pending 0x282b510
Instance::ClanPlayerStats & Instance::ClanPlayerStats::operator=(Instance::ClanPlayerStats &&) {
    /* XP2 assembly
    0x282b510: push   rbx
    0x282b511: mov    rbx,rdi
    0x282b514: mov    rax,QWORD PTR [rsi+0x20]
    0x282b518: mov    QWORD PTR [rbx+0x20],rax
    0x282b51c: movups xmm0,XMMWORD PTR [rsi]
    0x282b51f: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282b523: movups XMMWORD PTR [rbx+0x10],xmm1
    0x282b527: movups XMMWORD PTR [rbx],xmm0
    0x282b52a: lea    rdi,[rbx+0x28]
    0x282b52e: add    rsi,0x28
    0x282b532: call   1f58700 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator>&&)@plt>
    0x282b537: mov    rax,rbx
    0x282b53a: pop    rbx
    0x282b53b: ret
    */
    xp2::unimplemented(0x282b510);
}

} // namespace xp2::GameCore::Barbarian
