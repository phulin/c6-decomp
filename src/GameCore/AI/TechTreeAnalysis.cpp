#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {

// XP2 pending 0x2184070
AutoVariableString TechTreeAnalysis::toString() const {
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

// Linux XP2 RVA 0x2184100
TechTreeAnalysis::TechTreeAnalysis() : m_tech{-1}, m_nextTech{-1}, m_player(nullptr),
    m_value{}, m_fullValue{}, m_hasTech(false), m_hasBoost(false), m_isLeaf(false),
    m_isRepeatable(false), m_turnsToResearch(-1) {}

// Linux XP2 RVA 0x2184170
TechTreeAnalysis::~TechTreeAnalysis() = default;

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

// Linux XP2 RVA 0x21843a0
void TechTreeAnalysis::Reset() {
    m_turnsToResearch = -1;
    m_units.clear();
    m_buildings.clear();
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

// Linux XP2 RVA 0x2184770
void TechTreeAnalysis::CalculateFullValue(const Rows& techAnalysis, bool isFavored) {
    if (m_turnsToResearch < 0) return;

    ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> level;
    level.push_back(m_tech);
    const auto* game = m_player->game;
    const auto* rules = game && game->components ? Game::Techs::Get(*game->components) : nullptr;
    if (!rules) {
        if (const auto* upkeep = m_player->active_upkeep()) rules = &upkeep->tech_rules;
        else if (game && game->grants) rules = &game->grants->techs;
        else throw std::logic_error("missing techs for tree analysis");
    }
    for (int depth = 0; depth < ALLOWED_DEPTH && !level.empty(); ++depth) {
        decltype(level) next;
        for (const auto tech : level) {
            // The goal's contribution is already in the running value.
            if (tech != m_tech)
                m_fullValue += std::max(techAnalysis[static_cast<int>(tech)].m_value, FixedPoint{0});
            for (const auto id : rules->GetTechPrerequisites(static_cast<int>(tech))) {
                if (!m_player->GetTechs()->HasTech(*rules, id) && std::ranges::find(next, TechTypes{id}) == next.end())
                    next.push_back(TechTypes{id});
            }
        }
        level = next;
    }
    if (isFavored) m_fullValue *= FixedPoint{1.5f};
}

// Linux XP2 RVA 0x2189d00
GameCore::TechTypes TechTreeAnalysis::GoalTech() const { return m_tech; }

// Linux XP2 RVA 0x2189d20
FixedPoint TechTreeAnalysis::Value() const { return m_fullValue; }

// Linux XP2 RVA 0x2189d70
GameCore::TechTypes TechTreeAnalysis::NextTech() const { return m_nextTech; }

// Linux XP2 RVA 0x2189db0
int TechTreeAnalysis::GetNumTurns() const { return m_turnsToResearch; }

// Linux XP2 RVA 0x2189dc0
bool TechTreeAnalysis::HasBoost() const { return m_hasBoost; }

// Linux XP2 RVA 0x2189f60
bool TechTreeAnalysis::HasTech() const { return m_hasTech; }

// Linux XP2 RVA 0x2189fb0
int TechTreeAnalysis::GetNumUnits() const { return static_cast<int>(m_units.size()); }

// Linux XP2 RVA 0x2189fc0
UnitTypes TechTreeAnalysis::GetUnit(int i) const { return m_units[i]; }

// Linux XP2 RVA 0x218a000
void TechTreeAnalysis::Increase(FixedPoint amount) {
    if (!m_hasTech) m_fullValue += amount;
}

// Linux XP2 RVA 0x218a5f0
bool TechTreeAnalysis::IsLeaf() const { return m_isLeaf; }

// Linux XP2 RVA 0x218d860
TechTreeAnalysis::TechTreeAnalysis(const TechTreeAnalysis&) = default;

// Linux XP2 RVA 0x2190b00
FixedPoint TechTreeAnalysis::SoloValue() const { return m_value; }

// Linux XP2 RVA 0x2190b20
TechTreeAnalysis& TechTreeAnalysis::operator=(const TechTreeAnalysis&) = default;

} // namespace GameCore::AI
