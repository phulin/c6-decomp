#include "xp2/GameCore/AI/TechTreeAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2184070
xp2::Type<"AutoVariableString"> TechTreeAnalysis::toString() const {
    /* XP2 assembly
    0x2184070: push   rbp
    0x2184071: push   r15
    0x2184073: push   r14
    0x2184075: push   rbx
    0x2184076: push   rax
    0x2184077: mov    rbx,rsi
    0x218407a: mov    r14,rdi
    0x218407d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2184082: mov    esi,0x80
    0x2184087: mov    rdi,r14
    0x218408a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x218408f: mov    r15d,DWORD PTR [rbx]
    0x2184092: mov    ebp,DWORD PTR [rbx+0x4]
    0x2184095: lea    rdi,[rbx+0x10]
    0x2184099: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x218409e: cvtss2sd xmm0,xmm0
    0x21840a2: movsd  QWORD PTR [rsp],xmm0
    0x21840a7: lea    rdi,[rbx+0x14]
    0x21840ab: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21840b0: cvtss2sd xmm1,xmm0
    0x21840b4: mov    r8d,DWORD PTR [rbx+0x1c]
    0x21840b8: lea    rsi,[rip+0xcaa7de]        # 2e2e89d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xdd>
    0x21840bf: mov    al,0x2
    0x21840c1: mov    rdi,r14
    0x21840c4: mov    edx,r15d
    0x21840c7: mov    ecx,ebp
    0x21840c9: movsd  xmm0,QWORD PTR [rsp]
    0x21840ce: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21840d3: mov    rax,r14
    0x21840d6: add    rsp,0x8
    0x21840da: pop    rbx
    0x21840db: pop    r14
    0x21840dd: pop    r15
    0x21840df: pop    rbp
    0x21840e0: ret
    0x21840e1: mov    rbx,rax
    0x21840e4: mov    rdi,r14
    0x21840e7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21840ec: mov    rdi,rbx
    0x21840ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2184070);
}

// XP2 pending 0x2184100
TechTreeAnalysis::TechTreeAnalysis() {
    /* XP2 assembly
    0x2184100: push   r14
    0x2184102: push   rbx
    0x2184103: push   rax
    0x2184104: mov    rbx,rdi
    0x2184107: mov    QWORD PTR [rbx],0xffffffffffffffff
    0x218410e: mov    QWORD PTR [rbx+0x8],0x0
    0x2184116: lea    rdi,[rbx+0x10]
    0x218411a: xor    esi,esi
    0x218411c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2184121: lea    rdi,[rbx+0x14]
    0x2184125: xor    esi,esi
    0x2184127: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x218412c: mov    WORD PTR [rbx+0x18],0x0
    0x2184132: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x2184139: lea    r14,[rbx+0x20]
    0x218413d: mov    rdi,r14
    0x2184140: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2184145: add    rbx,0x38
    0x2184149: mov    rdi,rbx
    0x218414c: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2184151: add    rsp,0x8
    0x2184155: pop    rbx
    0x2184156: pop    r14
    0x2184158: ret
    0x2184159: mov    rbx,rax
    0x218415c: mov    rdi,r14
    0x218415f: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184164: mov    rdi,rbx
    0x2184167: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2184100);
}

// XP2 pending 0x2184170
TechTreeAnalysis::~TechTreeAnalysis() {
    /* XP2 assembly
    0x2184170: push   rbx
    0x2184171: mov    rbx,rdi
    0x2184174: lea    rdi,[rbx+0x38]
    0x2184178: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x218417d: add    rbx,0x20
    0x2184181: mov    rdi,rbx
    0x2184184: pop    rbx
    0x2184185: jmp    1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2184170);
}

// XP2 pending 0x2184190
void TechTreeAnalysis::Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x2184190: push   rbp
    0x2184191: push   r15
    0x2184193: push   r14
    0x2184195: push   r13
    0x2184197: push   r12
    0x2184199: push   rbx
    0x218419a: sub    rsp,0x18
    0x218419e: mov    r13d,esi
    0x21841a1: mov    rbp,rdi
    0x21841a4: mov    DWORD PTR [rbp+0x0],r13d
    0x21841a8: mov    rbx,rdx
    0x21841ab: mov    DWORD PTR [rbp+0x4],r13d
    0x21841af: mov    WORD PTR [rbp+0x18],0x0
    0x21841b5: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21841ba: mov    rdi,rax
    0x21841bd: mov    esi,r13d
    0x21841c0: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x21841c5: mov    rdi,rax
    0x21841c8: call   1f00300 <GameCore::Definition::Technology::IsRepeatable() const@plt>
    0x21841cd: mov    BYTE PTR [rbp+0x1b],al
    0x21841d0: mov    QWORD PTR [rbp+0x8],rbx
    0x21841d4: lea    rdi,[rbp+0x10]
    0x21841d8: xor    esi,esi
    0x21841da: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21841df: mov    QWORD PTR [rsp+0x8],rbp
    0x21841e4: lea    rdi,[rbp+0x14]
    0x21841e8: xor    esi,esi
    0x21841ea: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21841ef: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21841f4: mov    rbp,rax
    0x21841f7: mov    rdi,rbp
    0x21841fa: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21841ff: mov    rbx,rax
    0x2184202: mov    rdi,rbp
    0x2184205: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x218420a: mov    r15,rax
    0x218420d: cmp    rbx,r15
    0x2184210: je     2184266
    0x2184212: mov    rax,QWORD PTR [rsp+0x8]
    0x2184217: lea    r12,[rax+0x20]
    0x218421b: lea    rbp,[rsp+0x14]
    0x2184220: mov    rdi,QWORD PTR [rbx]
    0x2184223: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x2184228: test   rax,rax
    0x218422b: je     218425d
    0x218422d: mov    rdi,QWORD PTR [rbx]
    0x2184230: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x2184235: mov    rdi,rax
    0x2184238: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x218423d: mov    rcx,QWORD PTR [rsp+0x8]
    0x2184242: cmp    eax,DWORD PTR [rcx]
    0x2184244: jne    218425d
    0x2184246: mov    rdi,QWORD PTR [rbx]
    0x2184249: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x218424e: mov    DWORD PTR [rsp+0x14],eax
    0x2184252: mov    rdi,r12
    0x2184255: mov    rsi,rbp
    0x2184258: call   1f761c0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitTypes&&)@plt>
    0x218425d: add    rbx,0x8
    0x2184261: cmp    r15,rbx
    0x2184264: jne    2184220
    0x2184266: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x218426b: mov    rbp,rax
    0x218426e: mov    rdi,rbp
    0x2184271: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x2184276: mov    rbx,rax
    0x2184279: mov    rdi,rbp
    0x218427c: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2184281: mov    r15,rax
    0x2184284: cmp    rbx,r15
    0x2184287: je     21842ee
    0x2184289: mov    rax,QWORD PTR [rsp+0x8]
    0x218428e: lea    r12,[rax+0x38]
    0x2184292: lea    rbp,[rsp+0x10]
    0x2184297: nop    WORD PTR [rax+rax*1+0x0]
    0x21842a0: mov    rdi,QWORD PTR [rbx]
    0x21842a3: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21842a8: test   rax,rax
    0x21842ab: je     21842e5
    0x21842ad: mov    rdi,QWORD PTR [rbx]
    0x21842b0: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21842b5: mov    rdi,rax
    0x21842b8: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x21842bd: mov    rcx,QWORD PTR [rsp+0x8]
    0x21842c2: cmp    eax,DWORD PTR [rcx]
    0x21842c4: jne    21842e5
    0x21842c6: mov    rdi,QWORD PTR [rbx]
    0x21842c9: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21842ce: mov    rdi,rax
    0x21842d1: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x21842d6: mov    DWORD PTR [rsp+0x10],eax
    0x21842da: mov    rdi,r12
    0x21842dd: mov    rsi,rbp
    0x21842e0: call   1e01730 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::BuildingTypes&&)@plt>
    0x21842e5: add    rbx,0x8
    0x21842e9: cmp    r15,rbx
    0x21842ec: jne    21842a0
    0x21842ee: mov    rax,QWORD PTR [rsp+0x8]
    0x21842f3: mov    BYTE PTR [rax+0x1a],0x1
    0x21842f7: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21842fc: mov    r15,rax
    0x21842ff: mov    rdi,r15
    0x2184302: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x2184307: mov    rbx,rax
    0x218430a: mov    rdi,r15
    0x218430d: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x2184312: mov    r12,rax
    0x2184315: cmp    rbx,r12
    0x2184318: jne    2184329
    0x218431a: jmp    2184384
    0x218431c: nop    DWORD PTR [rax+0x0]
    0x2184320: add    rbx,0x4
    0x2184324: cmp    rbx,r12
    0x2184327: je     2184384
    0x2184329: mov    esi,DWORD PTR [rbx]
    0x218432b: mov    rdi,r15
    0x218432e: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x2184333: mov    r14,rax
    0x2184336: mov    rdi,r14
    0x2184339: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x218433e: mov    rbp,rax
    0x2184341: mov    rdi,r14
    0x2184344: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2184349: cmp    rbp,rax
    0x218434c: je     2184379
    0x218434e: xchg   ax,ax
    0x2184350: cmp    DWORD PTR [rbp+0x0],r13d
    0x2184354: je     2184370
    0x2184356: add    rbp,0x4
    0x218435a: cmp    rax,rbp
    0x218435d: jne    2184350
    0x218435f: jmp    2184379
    0x2184361: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2184370: mov    rax,QWORD PTR [rsp+0x8]
    0x2184375: mov    BYTE PTR [rax+0x1a],0x0
    0x2184379: mov    rax,QWORD PTR [rsp+0x8]
    0x218437e: cmp    BYTE PTR [rax+0x1a],0x0
    0x2184382: jne    2184320
    0x2184384: add    rsp,0x18
    0x2184388: pop    rbx
    0x2184389: pop    r12
    0x218438b: pop    r13
    0x218438d: pop    r14
    0x218438f: pop    r15
    0x2184391: pop    rbp
    0x2184392: ret
    */
    xp2::unimplemented(0x2184190);
}

// XP2 pending 0x21843a0
void TechTreeAnalysis::Reset() {
    /* XP2 assembly
    0x21843a0: push   rbx
    0x21843a1: mov    rbx,rdi
    0x21843a4: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x21843ab: lea    rdi,[rbx+0x20]
    0x21843af: call   1eb7580 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21843b4: add    rbx,0x38
    0x21843b8: mov    rdi,rbx
    0x21843bb: pop    rbx
    0x21843bc: jmp    1f63360 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x21843a0);
}

// XP2 pending 0x21843d0
void TechTreeAnalysis::Evaluate() {
    /* XP2 assembly
    0x21843d0: push   rbp
    0x21843d1: push   r15
    0x21843d3: push   r14
    0x21843d5: push   r13
    0x21843d7: push   r12
    0x21843d9: push   rbx
    0x21843da: sub    rsp,0x78
    0x21843de: mov    r12,rdi
    0x21843e1: mov    eax,DWORD PTR [r12]
    0x21843e5: mov    DWORD PTR [r12+0x4],eax
    0x21843ea: mov    rdi,QWORD PTR [r12+0x8]
    0x21843ef: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21843f4: mov    rbx,rax
    0x21843f7: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21843fc: mov    QWORD PTR [rsp+0x30],rax
    0x2184401: mov    DWORD PTR [r12+0x1c],0xffffffff
    0x218440a: mov    QWORD PTR [rsp+0x18],rbx
    0x218440f: mov    rdi,rbx
    0x2184412: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x2184417: mov    rdi,rax
    0x218441a: call   1f9e040 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front() const@plt>
    0x218441f: test   rax,rax
    0x2184422: je     2184486
    0x2184424: mov    eax,DWORD PTR [rax]
    0x2184426: mov    DWORD PTR [rsp+0x14],eax
    0x218442a: cmp    BYTE PTR [r12+0x19],0x0
    0x2184430: je     2184496
    0x2184432: cmp    BYTE PTR [r12+0x1b],0x0
    0x2184438: jne    21844b1
    0x218443a: cmp    BYTE PTR [r12+0x18],0x0
    0x2184440: jne    2184454
    0x2184442: mov    esi,DWORD PTR [r12]
    0x2184446: mov    rdi,QWORD PTR [rsp+0x18]
    0x218444b: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2184450: test   al,al
    0x2184452: je     21844b1
    0x2184454: mov    BYTE PTR [r12+0x18],0x1
    0x218445a: lea    rdi,[r12+0x10]
    0x218445f: xor    esi,esi
    0x2184461: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2184466: lea    rsi,[r12+0x10]
    0x218446b: add    r12,0x14
    0x218446f: mov    rdi,r12
    0x2184472: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2184477: add    rsp,0x78
    0x218447b: pop    rbx
    0x218447c: pop    r12
    0x218447e: pop    r13
    0x2184480: pop    r14
    0x2184482: pop    r15
    0x2184484: pop    rbp
    0x2184485: ret
    0x2184486: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x218448e: cmp    BYTE PTR [r12+0x19],0x0
    0x2184494: jne    2184432
    0x2184496: mov    esi,DWORD PTR [r12]
    0x218449a: mov    rdi,QWORD PTR [rsp+0x18]
    0x218449f: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x21844a4: mov    BYTE PTR [r12+0x19],al
    0x21844a9: cmp    BYTE PTR [r12+0x1b],0x0
    0x21844af: je     218443a
    0x21844b1: lea    rbx,[rsp+0x60]
    0x21844b6: mov    rdi,rbx
    0x21844b9: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21844be: mov    rdi,rbx
    0x21844c1: mov    rsi,r12
    0x21844c4: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x21844c9: xor    r14d,r14d
    0x21844cc: lea    rbx,[rsp+0x60]
    0x21844d1: lea    r15,[rsp+0x40]
    0x21844d6: xor    ebp,ebp
    0x21844d8: mov    QWORD PTR [rsp+0x38],r12
    0x21844dd: mov    rdi,rbx
    0x21844e0: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21844e5: test   eax,eax
    0x21844e7: je     218466d
    0x21844ed: mov    rdi,r15
    0x21844f0: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21844f5: mov    DWORD PTR [rsp+0x28],ebp
    0x21844f9: mov    rdi,rbx
    0x21844fc: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2184501: mov    rbp,rax
    0x2184504: mov    rdi,rbx
    0x2184507: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x218450c: mov    QWORD PTR [rsp+0x58],rax
    0x2184511: cmp    rbp,rax
    0x2184514: je     2184640
    0x218451a: mov    ebx,DWORD PTR [rbp+0x0]
    0x218451d: mov    rdi,QWORD PTR [r12+0x8]
    0x2184522: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2184527: mov    rdi,rax
    0x218452a: mov    esi,ebx
    0x218452c: call   1e81dd0 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x2184531: mov    r15d,eax
    0x2184534: test   r15d,r15d
    0x2184537: jg     218454a
    0x2184539: xor    edx,edx
    0x218453b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2184540: mov    esi,ebx
    0x2184542: call   1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x2184547: mov    r15d,eax
    0x218454a: mov    rdi,QWORD PTR [r12+0x8]
    0x218454f: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2184554: mov    rdi,rax
    0x2184557: mov    esi,ebx
    0x2184559: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x218455e: mov    DWORD PTR [rsp+0x2c],r14d
    0x2184563: test   al,al
    0x2184565: jne    2184620
    0x218456b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2184570: mov    esi,ebx
    0x2184572: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x2184577: mov    rbx,rax
    0x218457a: mov    rdi,rbx
    0x218457d: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2184582: mov    r12,rax
    0x2184585: mov    rdi,rbx
    0x2184588: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x218458d: mov    r14,rax
    0x2184590: cmp    r12,r14
    0x2184593: jne    21845a9
    0x2184595: jmp    2184620
    0x218459a: nop    WORD PTR [rax+rax*1+0x0]
    0x21845a0: add    r12,0x4
    0x21845a4: cmp    r12,r14
    0x21845a7: je     2184620
    0x21845a9: mov    esi,DWORD PTR [r12]
    0x21845ad: mov    DWORD PTR [rsp+0x10],esi
    0x21845b1: mov    rdi,QWORD PTR [rsp+0x18]
    0x21845b6: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x21845bb: test   al,al
    0x21845bd: jne    21845a0
    0x21845bf: lea    r13,[rsp+0x40]
    0x21845c4: mov    rdi,r13
    0x21845c7: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21845cc: mov    rbx,rax
    0x21845cf: mov    rdi,r13
    0x21845d2: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21845d7: cmp    rbx,rax
    0x21845da: je     21845ed
    0x21845dc: mov    ecx,DWORD PTR [rsp+0x10]
    0x21845e0: cmp    DWORD PTR [rbx],ecx
    0x21845e2: je     21845ed
    0x21845e4: add    rbx,0x4
    0x21845e8: cmp    rax,rbx
    0x21845eb: jne    21845e0
    0x21845ed: lea    rdi,[rsp+0x40]
    0x21845f2: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21845f7: cmp    rbx,rax
    0x21845fa: jne    21845a0
    0x21845fc: lea    rdi,[rsp+0x40]
    0x2184601: lea    rsi,[rsp+0x10]
    0x2184606: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x218460b: mov    eax,DWORD PTR [rsp+0x10]
    0x218460f: cmp    eax,DWORD PTR [rsp+0x14]
    0x2184613: je     21845a0
    0x2184615: mov    rcx,QWORD PTR [rsp+0x38]
    0x218461a: mov    DWORD PTR [rcx+0x4],eax
    0x218461d: jmp    21845a0
    0x218461f: nop
    0x2184620: mov    r14d,DWORD PTR [rsp+0x2c]
    0x2184625: add    r14d,r15d
    0x2184628: add    rbp,0x4
    0x218462c: cmp    rbp,QWORD PTR [rsp+0x58]
    0x2184631: mov    r12,QWORD PTR [rsp+0x38]
    0x2184636: jne    218451a
    0x218463c: nop    DWORD PTR [rax+0x0]
    0x2184640: lea    rbx,[rsp+0x60]
    0x2184645: mov    rdi,rbx
    0x2184648: lea    r15,[rsp+0x40]
    0x218464d: mov    rsi,r15
    0x2184650: call   1e8ce00 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2184655: mov    ebp,DWORD PTR [rsp+0x28]
    0x2184659: add    ebp,0x1
    0x218465c: mov    rdi,r15
    0x218465f: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184664: cmp    ebp,0x3
    0x2184667: jb     21844dd
    0x218466d: lea    rdi,[rsp+0x60]
    0x2184672: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2184677: test   eax,eax
    0x2184679: jne    2184727
    0x218467f: xor    eax,eax
    0x2184681: test   r14d,r14d
    0x2184684: cmovns eax,r14d
    0x2184688: mov    DWORD PTR [r12+0x1c],eax
    0x218468d: mov    rdi,QWORD PTR [r12+0x8]
    0x2184692: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2184697: lea    rdi,[rsp+0x40]
    0x218469c: mov    rsi,rax
    0x218469f: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x21846a4: mov    r14d,DWORD PTR [r12]
    0x21846a8: lea    rdi,[rsp+0x20]
    0x21846ad: lea    rsi,[rsp+0x40]
    0x21846b2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21846b7: mov    r15d,DWORD PTR [r12+0x1c]
    0x21846bc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21846c1: mov    rdi,rax
    0x21846c4: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21846c9: mov    esi,0x1
    0x21846ce: mov    rdi,rax
    0x21846d1: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x21846d6: mov    ebx,eax
    0x21846d8: mov    rbp,QWORD PTR [r12+0x8]
    0x21846dd: mov    rdi,rbp
    0x21846e0: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x21846e5: mov    rdi,rax
    0x21846e8: call   1ea17c0 <GameCore::AI::Research::GetTechModifierAnalyzers() const@plt>
    0x21846ed: movsxd rsi,DWORD PTR [r12]
    0x21846f1: mov    rdi,rax
    0x21846f4: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21846f9: mov    QWORD PTR [rsp],rax
    0x21846fd: lea    rdi,[rsp+0x10]
    0x2184702: lea    rdx,[rsp+0x20]
    0x2184707: mov    esi,r14d
    0x218470a: mov    ecx,r15d
    0x218470d: mov    r8d,ebx
    0x2184710: mov    r9,rbp
    0x2184713: call   1e42fc0 <GameCore::AI::ValueManager::Value(GameCore::TechTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2184718: lea    rdi,[r12+0x10]
    0x218471d: lea    rsi,[rsp+0x10]
    0x2184722: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2184727: lea    rdi,[rsp+0x60]
    0x218472c: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184731: jmp    2184466
    0x2184736: jmp    218473e
    0x2184738: jmp    218473e
    0x218473a: jmp    218473e
    0x218473c: jmp    2184747
    0x218473e: mov    rbx,rax
    0x2184741: jmp    2184754
    0x2184743: jmp    2184747
    0x2184745: jmp    2184747
    0x2184747: mov    rbx,rax
    0x218474a: lea    rdi,[rsp+0x40]
    0x218474f: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184754: lea    rdi,[rsp+0x60]
    0x2184759: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x218475e: mov    rdi,rbx
    0x2184761: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21843d0);
}

// XP2 pending 0x2184770
void TechTreeAnalysis::CalculateFullValue(const xp2::Type<"Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> >"> & techAnalysis, bool isFavored) {
    /* XP2 assembly
    0x2184770: push   rbp
    0x2184771: push   r15
    0x2184773: push   r14
    0x2184775: push   r13
    0x2184777: push   r12
    0x2184779: push   rbx
    0x218477a: sub    rsp,0x68
    0x218477e: mov    QWORD PTR [rsp+0x20],rsi
    0x2184783: mov    r14,rdi
    0x2184786: cmp    DWORD PTR [r14+0x1c],0x0
    0x218478b: js     2184985
    0x2184791: mov    DWORD PTR [rsp+0x10],edx
    0x2184795: lea    rbx,[rsp+0x50]
    0x218479a: mov    rdi,rbx
    0x218479d: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21847a2: mov    rdi,rbx
    0x21847a5: mov    rsi,r14
    0x21847a8: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x21847ad: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21847b2: mov    QWORD PTR [rsp+0x30],rax
    0x21847b7: lea    rax,[r14+0x14]
    0x21847bb: mov    QWORD PTR [rsp+0x18],rax
    0x21847c0: xor    ebx,ebx
    0x21847c2: lea    rbp,[rsp+0x50]
    0x21847c7: lea    r15,[rsp+0x8]
    0x21847cc: mov    rdi,rbp
    0x21847cf: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21847d4: test   eax,eax
    0x21847d6: je     2184953
    0x21847dc: lea    rdi,[rsp+0x38]
    0x21847e1: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21847e6: mov    DWORD PTR [rsp+0x14],ebx
    0x21847ea: mov    rdi,rbp
    0x21847ed: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21847f2: mov    r12,rax
    0x21847f5: mov    rdi,rbp
    0x21847f8: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21847fd: mov    QWORD PTR [rsp+0x28],rax
    0x2184802: cmp    r12,rax
    0x2184805: je     2184920
    0x218480b: movsxd rbx,DWORD PTR [r12]
    0x218480f: cmp    ebx,DWORD PTR [r14]
    0x2184812: je     2184850
    0x2184814: mov    rdi,QWORD PTR [rsp+0x20]
    0x2184819: mov    rsi,rbx
    0x218481c: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2184821: mov    rbp,rax
    0x2184824: xor    esi,esi
    0x2184826: mov    rdi,r15
    0x2184829: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x218482e: add    rbp,0x10
    0x2184832: mov    rdi,rbp
    0x2184835: mov    rsi,r15
    0x2184838: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x218483d: test   al,al
    0x218483f: cmovne rbp,r15
    0x2184843: mov    rdi,QWORD PTR [rsp+0x18]
    0x2184848: mov    rsi,rbp
    0x218484b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2184850: mov    rdi,QWORD PTR [rsp+0x30]
    0x2184855: mov    esi,ebx
    0x2184857: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x218485c: mov    rbp,rax
    0x218485f: mov    rdi,rbp
    0x2184862: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2184867: mov    rbx,rax
    0x218486a: mov    rdi,rbp
    0x218486d: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2184872: mov    r15,rax
    0x2184875: cmp    rbx,r15
    0x2184878: lea    rbp,[rsp+0x38]
    0x218487d: je     2184909
    0x2184883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2184890: mov    eax,DWORD PTR [rbx]
    0x2184892: mov    DWORD PTR [rsp+0x8],eax
    0x2184896: mov    rdi,QWORD PTR [r14+0x8]
    0x218489a: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x218489f: mov    esi,DWORD PTR [rsp+0x8]
    0x21848a3: mov    rdi,rax
    0x21848a6: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x21848ab: test   al,al
    0x21848ad: jne    2184900
    0x21848af: mov    rdi,rbp
    0x21848b2: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21848b7: mov    r13,rax
    0x21848ba: mov    rdi,rbp
    0x21848bd: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21848c2: cmp    r13,rax
    0x21848c5: je     21848df
    0x21848c7: mov    ecx,DWORD PTR [rsp+0x8]
    0x21848cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21848d0: cmp    DWORD PTR [r13+0x0],ecx
    0x21848d4: je     21848df
    0x21848d6: add    r13,0x4
    0x21848da: cmp    rax,r13
    0x21848dd: jne    21848d0
    0x21848df: mov    rdi,rbp
    0x21848e2: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21848e7: cmp    r13,rax
    0x21848ea: jne    2184900
    0x21848ec: mov    rdi,rbp
    0x21848ef: lea    rsi,[rsp+0x8]
    0x21848f4: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x21848f9: nop    DWORD PTR [rax+0x0]
    0x2184900: add    rbx,0x4
    0x2184904: cmp    rbx,r15
    0x2184907: jne    2184890
    0x2184909: add    r12,0x4
    0x218490d: cmp    r12,QWORD PTR [rsp+0x28]
    0x2184912: lea    r15,[rsp+0x8]
    0x2184917: jne    218480b
    0x218491d: nop    DWORD PTR [rax]
    0x2184920: mov    r12,r15
    0x2184923: lea    rbp,[rsp+0x50]
    0x2184928: mov    rdi,rbp
    0x218492b: lea    r15,[rsp+0x38]
    0x2184930: mov    rsi,r15
    0x2184933: call   1e8ce00 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2184938: mov    ebx,DWORD PTR [rsp+0x14]
    0x218493c: add    ebx,0x1
    0x218493f: mov    rdi,r15
    0x2184942: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184947: cmp    ebx,0x3
    0x218494a: mov    r15,r12
    0x218494d: jb     21847cc
    0x2184953: cmp    BYTE PTR [rsp+0x10],0x0
    0x2184958: je     218497b
    0x218495a: lea    rdi,[rsp+0x38]
    0x218495f: movss  xmm0,DWORD PTR [rip+0xc779e1]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x2184967: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x218496c: lea    rsi,[rsp+0x38]
    0x2184971: mov    rdi,QWORD PTR [rsp+0x18]
    0x2184976: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x218497b: lea    rdi,[rsp+0x50]
    0x2184980: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184985: add    rsp,0x68
    0x2184989: pop    rbx
    0x218498a: pop    r12
    0x218498c: pop    r13
    0x218498e: pop    r14
    0x2184990: pop    r15
    0x2184992: pop    rbp
    0x2184993: ret
    0x2184994: jmp    21849a0
    0x2184996: jmp    21849a0
    0x2184998: jmp    21849a0
    0x218499a: jmp    21849a7
    0x218499c: jmp    21849a7
    0x218499e: jmp    21849a7
    0x21849a0: mov    rbx,rax
    0x21849a3: jmp    21849b4
    0x21849a5: jmp    21849a7
    0x21849a7: mov    rbx,rax
    0x21849aa: lea    rdi,[rsp+0x38]
    0x21849af: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21849b4: lea    rdi,[rsp+0x50]
    0x21849b9: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21849be: mov    rdi,rbx
    0x21849c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2184770);
}

// XP2 pending 0x2189d00
GameCore::TechTypes TechTreeAnalysis::GoalTech() const {
    /* XP2 assembly
    0x2189d00: mov    eax,DWORD PTR [rdi]
    0x2189d02: ret
    */
    xp2::unimplemented(0x2189d00);
}

// XP2 pending 0x2189d20
GameCore::FixedPoint TechTreeAnalysis::Value() const {
    /* XP2 assembly
    0x2189d20: push   rbx
    0x2189d21: mov    rbx,rdi
    0x2189d24: add    rsi,0x14
    0x2189d28: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2189d2d: mov    rax,rbx
    0x2189d30: pop    rbx
    0x2189d31: ret
    */
    xp2::unimplemented(0x2189d20);
}

// XP2 pending 0x2189d70
GameCore::TechTypes TechTreeAnalysis::NextTech() const {
    /* XP2 assembly
    0x2189d70: mov    eax,DWORD PTR [rdi+0x4]
    0x2189d73: ret
    */
    xp2::unimplemented(0x2189d70);
}

// XP2 pending 0x2189db0
int TechTreeAnalysis::GetNumTurns() const {
    /* XP2 assembly
    0x2189db0: mov    eax,DWORD PTR [rdi+0x1c]
    0x2189db3: ret
    */
    xp2::unimplemented(0x2189db0);
}

// XP2 pending 0x2189dc0
bool TechTreeAnalysis::HasBoost() const {
    /* XP2 assembly
    0x2189dc0: mov    al,BYTE PTR [rdi+0x19]
    0x2189dc3: ret
    */
    xp2::unimplemented(0x2189dc0);
}

// XP2 pending 0x2189f60
bool TechTreeAnalysis::HasTech() const {
    /* XP2 assembly
    0x2189f60: mov    al,BYTE PTR [rdi+0x18]
    0x2189f63: ret
    */
    xp2::unimplemented(0x2189f60);
}

// XP2 pending 0x2189fb0
int TechTreeAnalysis::GetNumUnits() const {
    /* XP2 assembly
    0x2189fb0: add    rdi,0x20
    0x2189fb4: jmp    1e74f50 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2189fb0);
}

// XP2 pending 0x2189fc0
GameCore::UnitTypes TechTreeAnalysis::GetUnit(int i) const {
    /* XP2 assembly
    0x2189fc0: push   rax
    0x2189fc1: add    rdi,0x20
    0x2189fc5: movsxd rsi,esi
    0x2189fc8: call   1f11a30 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2189fcd: mov    eax,DWORD PTR [rax]
    0x2189fcf: pop    rcx
    0x2189fd0: ret
    */
    xp2::unimplemented(0x2189fc0);
}

// XP2 pending 0x218a000
void TechTreeAnalysis::Increase(GameCore::FixedPoint amount) {
    /* XP2 assembly
    0x218a000: push   rax
    0x218a001: cmp    BYTE PTR [rdi+0x18],0x0
    0x218a005: je     218a009
    0x218a007: pop    rax
    0x218a008: ret
    0x218a009: add    rdi,0x14
    0x218a00d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x218a012: pop    rax
    0x218a013: ret
    */
    xp2::unimplemented(0x218a000);
}

// XP2 pending 0x218a5f0
bool TechTreeAnalysis::IsLeaf() const {
    /* XP2 assembly
    0x218a5f0: mov    al,BYTE PTR [rdi+0x1a]
    0x218a5f3: ret
    */
    xp2::unimplemented(0x218a5f0);
}

// XP2 pending 0x218d860
TechTreeAnalysis::TechTreeAnalysis(const GameCore::AI::TechTreeAnalysis &) {
    /* XP2 assembly
    0x218d860: push   r15
    0x218d862: push   r14
    0x218d864: push   rbx
    0x218d865: mov    r15,rsi
    0x218d868: mov    rbx,rdi
    0x218d86b: movups xmm0,XMMWORD PTR [r15]
    0x218d86f: movups XMMWORD PTR [rbx],xmm0
    0x218d872: lea    rdi,[rbx+0x10]
    0x218d876: lea    rsi,[r15+0x10]
    0x218d87a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x218d87f: lea    rdi,[rbx+0x14]
    0x218d883: lea    rsi,[r15+0x14]
    0x218d887: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x218d88c: mov    rax,QWORD PTR [r15+0x18]
    0x218d890: mov    QWORD PTR [rbx+0x18],rax
    0x218d894: lea    r14,[rbx+0x20]
    0x218d898: lea    rsi,[r15+0x20]
    0x218d89c: mov    rdi,r14
    0x218d89f: call   1e80dc0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x218d8a4: add    rbx,0x38
    0x218d8a8: add    r15,0x38
    0x218d8ac: mov    rdi,rbx
    0x218d8af: mov    rsi,r15
    0x218d8b2: call   1f9bf50 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x218d8b7: pop    rbx
    0x218d8b8: pop    r14
    0x218d8ba: pop    r15
    0x218d8bc: ret
    0x218d8bd: mov    rbx,rax
    0x218d8c0: mov    rdi,r14
    0x218d8c3: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x218d8c8: mov    rdi,rbx
    0x218d8cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x218d860);
}

// XP2 pending 0x2190b00
GameCore::FixedPoint TechTreeAnalysis::SoloValue() const {
    /* XP2 assembly
    0x2190b00: push   rbx
    0x2190b01: mov    rbx,rdi
    0x2190b04: add    rsi,0x10
    0x2190b08: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2190b0d: mov    rax,rbx
    0x2190b10: pop    rbx
    0x2190b11: ret
    */
    xp2::unimplemented(0x2190b00);
}

// XP2 pending 0x2190b20
GameCore::AI::TechTreeAnalysis & TechTreeAnalysis::operator=(const GameCore::AI::TechTreeAnalysis &) {
    /* XP2 assembly
    0x2190b20: push   r14
    0x2190b22: push   rbx
    0x2190b23: push   rax
    0x2190b24: mov    rbx,rsi
    0x2190b27: mov    r14,rdi
    0x2190b2a: movups xmm0,XMMWORD PTR [rbx]
    0x2190b2d: movups XMMWORD PTR [r14],xmm0
    0x2190b31: lea    rdi,[r14+0x10]
    0x2190b35: lea    rsi,[rbx+0x10]
    0x2190b39: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2190b3e: lea    rdi,[r14+0x14]
    0x2190b42: lea    rsi,[rbx+0x14]
    0x2190b46: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2190b4b: mov    rax,QWORD PTR [rbx+0x18]
    0x2190b4f: mov    QWORD PTR [r14+0x18],rax
    0x2190b53: lea    rdi,[r14+0x20]
    0x2190b57: lea    rsi,[rbx+0x20]
    0x2190b5b: call   1e040c0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2190b60: lea    rdi,[r14+0x38]
    0x2190b64: add    rbx,0x38
    0x2190b68: mov    rsi,rbx
    0x2190b6b: call   1f7cbd0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2190b70: mov    rax,r14
    0x2190b73: add    rsp,0x8
    0x2190b77: pop    rbx
    0x2190b78: pop    r14
    0x2190b7a: ret
    */
    xp2::unimplemented(0x2190b20);
}

} // namespace xp2::GameCore::AI
