#include "xp2/GameCore/Cache/Unit/Manager.hpp"

namespace xp2::GameCore::Cache::Unit {

// XP2 pending 0x2805fd0
const GameCore::Cache::Unit::Instance * Manager::GetUnit(const GameCore::Player::ComponentID & kUnitID) {
    /* XP2 assembly
    0x2805fd0: push   r14
    0x2805fd2: push   rbx
    0x2805fd3: push   rax
    0x2805fd4: mov    rbx,rdi
    0x2805fd7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2805fdc: test   al,al
    0x2805fde: je     2806013
    0x2805fe0: mov    rdi,rbx
    0x2805fe3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2805fe8: mov    edi,eax
    0x2805fea: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2805fef: mov    rdi,rax
    0x2805ff2: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2805ff7: mov    r14,rax
    0x2805ffa: mov    rdi,rbx
    0x2805ffd: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806002: mov    rdi,r14
    0x2806005: mov    esi,eax
    0x2806007: add    rsp,0x8
    0x280600b: pop    rbx
    0x280600c: pop    r14
    0x280600e: jmp    1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2806013: xor    eax,eax
    0x2806015: add    rsp,0x8
    0x2806019: pop    rbx
    0x280601a: pop    r14
    0x280601c: ret
    */
    xp2::unimplemented(0x2805fd0);
}

// XP2 pending 0x2806470
xp2::Type<"Localization::String"> Manager::GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash eCommand, GameCore::PlayerTypes ePlayer, GameCore::Cache::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2806470: push   rbp
    0x2806471: push   r15
    0x2806473: push   r14
    0x2806475: push   r12
    0x2806477: push   rbx
    0x2806478: sub    rsp,0x80
    0x280647f: mov    rbx,rcx
    0x2806482: mov    r14d,edx
    0x2806485: mov    ebp,esi
    0x2806487: mov    r15,rdi
    0x280648a: lea    rsi,[rip+0x5f68c1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2806491: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2806496: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x280649b: mov    rcx,QWORD PTR [rax]
    0x280649e: mov    rdi,rax
    0x28064a1: mov    esi,ebp
    0x28064a3: call   QWORD PTR [rcx+0x88]
    0x28064a9: mov    rbp,rax
    0x28064ac: test   rbp,rbp
    0x28064af: je     280650c
    0x28064b1: test   rbx,rbx
    0x28064b4: je     28064e7
    0x28064b6: mov    rdi,rbx
    0x28064b9: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28064be: mov    edi,eax
    0x28064c0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28064c5: mov    rdi,rax
    0x28064c8: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28064cd: mov    r12,rax
    0x28064d0: mov    rdi,rbx
    0x28064d3: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x28064d8: mov    rdi,r12
    0x28064db: mov    esi,eax
    0x28064dd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x28064e2: mov    rcx,rax
    0x28064e5: jmp    28064e9
    0x28064e7: xor    ecx,ecx
    0x28064e9: mov    rax,QWORD PTR [rbp+0x0]
    0x28064ed: mov    rdi,rsp
    0x28064f0: mov    rsi,rbp
    0x28064f3: mov    edx,r14d
    0x28064f6: call   QWORD PTR [rax+0x40]
    0x28064f9: mov    rsi,rsp
    0x28064fc: mov    rdi,r15
    0x28064ff: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2806504: mov    rdi,rsp
    0x2806507: call   1e2f960 <Localization::String::~String()@plt>
    0x280650c: mov    rax,r15
    0x280650f: add    rsp,0x80
    0x2806516: pop    rbx
    0x2806517: pop    r12
    0x2806519: pop    r14
    0x280651b: pop    r15
    0x280651d: pop    rbp
    0x280651e: ret
    0x280651f: mov    rbx,rax
    0x2806522: mov    rdi,rsp
    0x2806525: call   1e2f960 <Localization::String::~String()@plt>
    0x280652a: jmp    2806533
    0x280652c: jmp    2806530
    0x280652e: jmp    2806530
    0x2806530: mov    rbx,rax
    0x2806533: mov    rdi,r15
    0x2806536: call   1e2f960 <Localization::String::~String()@plt>
    0x280653b: mov    rdi,rbx
    0x280653e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2806470);
}

// XP2 pending 0x2806730
void Manager::GetUnitAbilitySummaries(GameCore::UnitAbilityTypes eAbilityType, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & OutAbilitySummaries) {
    /* XP2 assembly
    0x2806730: push   rbp
    0x2806731: push   r15
    0x2806733: push   r14
    0x2806735: push   r13
    0x2806737: push   r12
    0x2806739: push   rbx
    0x280673a: sub    rsp,0xc8
    0x2806741: mov    r14,rsi
    0x2806744: mov    ebp,edi
    0x2806746: mov    rdi,r14
    0x2806749: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280674e: cmp    ebp,0xffffffff
    0x2806751: je     280685e
    0x2806757: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x280675c: mov    rdi,rax
    0x280675f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2806764: mov    rbx,rax
    0x2806767: test   rbx,rbx
    0x280676a: je     280685e
    0x2806770: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2806775: mov    rdi,rax
    0x2806778: mov    esi,ebp
    0x280677a: call   1fa66c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::At(unsigned int) const@plt>
    0x280677f: mov    rbp,rax
    0x2806782: test   rbp,rbp
    0x2806785: je     280685e
    0x280678b: mov    rdi,rbx
    0x280678e: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x2806793: mov    QWORD PTR [rsp+0x8],rax
    0x2806798: mov    rdi,rbx
    0x280679b: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x28067a0: mov    r15,rax
    0x28067a3: call   1e5c2b0 <GameEffects::DatabaseUtility::GetUnitAbilityModifiersSql()@plt>
    0x28067a8: mov    rbx,rax
    0x28067ab: mov    rdi,rbp
    0x28067ae: call   1e88260 <GameCore::Definition::UnitAbility::GetUnitAbilityType() const@plt>
    0x28067b3: lea    rdi,[rsp+0x18]
    0x28067b8: mov    rsi,r15
    0x28067bb: mov    rdx,rbx
    0x28067be: mov    rcx,rax
    0x28067c1: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x28067c6: mov    rbx,QWORD PTR [rsp+0x18]
    0x28067cb: mov    rbp,QWORD PTR [rsp+0x20]
    0x28067d0: cmp    rbx,rbp
    0x28067d3: je     2806854
    0x28067d5: lea    r15,[rsp+0x30]
    0x28067da: lea    r12,[rsp+0x48]
    0x28067df: lea    r13,[rsp+0x10]
    0x28067e4: mov    rdi,QWORD PTR [rbx]
    0x28067e7: mov    rax,QWORD PTR [rdi]
    0x28067ea: call   QWORD PTR [rax+0x10]
    0x28067ed: mov    rdi,r15
    0x28067f0: mov    rsi,rax
    0x28067f3: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x28067f8: mov    rdi,r12
    0x28067fb: mov    rsi,QWORD PTR [rsp+0x8]
    0x2806800: mov    rdx,r15
    0x2806803: call   1edf810 <GameEffects::TextProvider::GetSummary(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >) const@plt>
    0x2806808: mov    rdi,r12
    0x280680b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2806810: mov    rdi,r13
    0x2806813: mov    rsi,rax
    0x2806816: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280681b: mov    rdi,r12
    0x280681e: call   1e2f960 <Localization::String::~String()@plt>
    0x2806823: mov    rdi,r15
    0x2806826: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280682b: mov    rdi,r13
    0x280682e: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2806833: test   rax,rax
    0x2806836: je     2806843
    0x2806838: mov    rdi,r14
    0x280683b: mov    rsi,r13
    0x280683e: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2806843: mov    rdi,r13
    0x2806846: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280684b: add    rbx,0x10
    0x280684f: cmp    rbp,rbx
    0x2806852: jne    28067e4
    0x2806854: lea    rdi,[rsp+0x18]
    0x2806859: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x280685e: add    rsp,0xc8
    0x2806865: pop    rbx
    0x2806866: pop    r12
    0x2806868: pop    r13
    0x280686a: pop    r14
    0x280686c: pop    r15
    0x280686e: pop    rbp
    0x280686f: ret
    0x2806870: mov    rbx,rax
    0x2806873: jmp    2806891
    0x2806875: mov    rbx,rax
    0x2806878: lea    rdi,[rsp+0x10]
    0x280687d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2806882: jmp    28068a0
    0x2806884: mov    rbx,rax
    0x2806887: lea    rdi,[rsp+0x48]
    0x280688c: call   1e2f960 <Localization::String::~String()@plt>
    0x2806891: lea    rdi,[rsp+0x30]
    0x2806896: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280689b: jmp    28068a0
    0x280689d: mov    rbx,rax
    0x28068a0: lea    rdi,[rsp+0x18]
    0x28068a5: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x28068aa: mov    rdi,rbx
    0x28068ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2806730);
}

// XP2 pending 0x28068c0
const char * Manager::GetTypeName(GameCore::UnitTypes eType) {
    /* XP2 assembly
    0x28068c0: jmp    1e96810 <GameCore::Types::GetName(GameCore::UnitTypes)@plt>
    */
    xp2::unimplemented(0x28068c0);
}

// XP2 pending 0x28068d0
int Manager::GetQueuedDestination(const GameCore::Player::ComponentID & kUnit) {
    /* XP2 assembly
    0x28068d0: push   rbp
    0x28068d1: push   r15
    0x28068d3: push   r14
    0x28068d5: push   r13
    0x28068d7: push   r12
    0x28068d9: push   rbx
    0x28068da: push   rax
    0x28068db: mov    rbx,rdi
    0x28068de: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x28068e3: mov    r14,rax
    0x28068e6: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28068eb: mov    rcx,QWORD PTR [rax]
    0x28068ee: mov    rdi,rax
    0x28068f1: call   QWORD PTR [rcx+0x40]
    0x28068f4: mov    rdi,rbx
    0x28068f7: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28068fc: mov    edi,eax
    0x28068fe: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2806903: mov    rdi,rax
    0x2806906: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x280690b: mov    rbp,rax
    0x280690e: mov    rdi,rbx
    0x2806911: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806916: mov    rdi,rbp
    0x2806919: mov    esi,eax
    0x280691b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2806920: mov    r12,rax
    0x2806923: mov    r15d,0xffffffff
    0x2806929: test   r12,r12
    0x280692c: je     28069b3
    0x2806932: mov    rdi,r12
    0x2806935: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x280693a: mov    r13,rax
    0x280693d: mov    rdi,r13
    0x2806940: call   1ee89d0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Begin() const@plt>
    0x2806945: mov    rbp,rax
    0x2806948: jmp    2806954
    0x280694a: nop    WORD PTR [rax+rax*1+0x0]
    0x2806950: add    rbp,0x28
    0x2806954: mov    rdi,r13
    0x2806957: call   1f24720 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::End() const@plt>
    0x280695c: cmp    rbp,rax
    0x280695f: je     28069b3
    0x2806961: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2806966: mov    rcx,QWORD PTR [rax]
    0x2806969: mov    esi,DWORD PTR [rbp+0x0]
    0x280696c: mov    rdi,rax
    0x280696f: call   QWORD PTR [rcx+0x88]
    0x2806975: mov    rbx,rax
    0x2806978: mov    rax,QWORD PTR [rbx]
    0x280697b: mov    rdi,rbx
    0x280697e: call   QWORD PTR [rax+0x10]
    0x2806981: cmp    eax,0x580f2f68
    0x2806986: jne    2806950
    0x2806988: mov    rax,QWORD PTR [rbx]
    0x280698b: mov    rdi,rbx
    0x280698e: mov    rsi,r12
    0x2806991: mov    rdx,rbp
    0x2806994: call   QWORD PTR [rax+0x70]
    0x2806997: mov    rbx,rsp
    0x280699a: mov    rdi,rbx
    0x280699d: mov    rsi,rax
    0x28069a0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28069a5: mov    rdi,r14
    0x28069a8: mov    rsi,rbx
    0x28069ab: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x28069b0: mov    r15d,eax
    0x28069b3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28069b8: mov    rcx,QWORD PTR [rax]
    0x28069bb: mov    rdi,rax
    0x28069be: call   QWORD PTR [rcx+0x38]
    0x28069c1: mov    eax,r15d
    0x28069c4: add    rsp,0x8
    0x28069c8: pop    rbx
    0x28069c9: pop    r12
    0x28069cb: pop    r13
    0x28069cd: pop    r14
    0x28069cf: pop    r15
    0x28069d1: pop    rbp
    0x28069d2: ret
    */
    xp2::unimplemented(0x28068d0);
}

// XP2 pending 0x28069e0
bool Manager::GetMoveToPath(const GameCore::Player::ComponentID & kUnit, unsigned int nEndPlotID, GameCore::Cache::Unit::MovementNodeArray & movementNodes, GameCore::Cache::Unit::MovementObstacles & obstacles) {
    /* XP2 assembly
    0x28069e0: push   rbp
    0x28069e1: push   r15
    0x28069e3: push   r14
    0x28069e5: push   r13
    0x28069e7: push   r12
    0x28069e9: push   rbx
    0x28069ea: sub    rsp,0x88
    0x28069f1: mov    rbp,rcx
    0x28069f4: mov    rbx,rdx
    0x28069f7: mov    r14d,esi
    0x28069fa: mov    r13,rdi
    0x28069fd: mov    rdi,rbp
    0x2806a00: call   1e27bb0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::clear()@plt>
    0x2806a05: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806a0a: mov    r15,rax
    0x2806a0d: mov    rdi,r15
    0x2806a10: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2806a15: cmp    eax,r14d
    0x2806a18: jbe    2806e7b
    0x2806a1e: mov    QWORD PTR [rsp+0x68],rbp
    0x2806a23: mov    QWORD PTR [rsp+0x48],rbx
    0x2806a28: mov    rdi,rbx
    0x2806a2b: call   1f27110 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2806a30: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2806a35: mov    rcx,QWORD PTR [rax]
    0x2806a38: mov    rdi,rax
    0x2806a3b: call   QWORD PTR [rcx+0x40]
    0x2806a3e: mov    rdi,r13
    0x2806a41: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2806a46: mov    edi,eax
    0x2806a48: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2806a4d: mov    rdi,rax
    0x2806a50: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2806a55: mov    rbp,rax
    0x2806a58: mov    rdi,r13
    0x2806a5b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806a60: mov    rdi,rbp
    0x2806a63: mov    esi,eax
    0x2806a65: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2806a6a: mov    r12,rax
    0x2806a6d: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806a72: mov    rcx,QWORD PTR [rax]
    0x2806a75: mov    rdi,rax
    0x2806a78: mov    esi,r14d
    0x2806a7b: call   QWORD PTR [rcx+0x48]
    0x2806a7e: mov    r14,rax
    0x2806a81: mov    rdi,r13
    0x2806a84: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2806a89: mov    rdi,r15
    0x2806a8c: mov    esi,eax
    0x2806a8e: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2806a93: mov    r13,rax
    0x2806a96: xor    ebp,ebp
    0x2806a98: test   r12,r12
    0x2806a9b: je     2806e8b
    0x2806aa1: test   r14,r14
    0x2806aa4: je     2806e8b
    0x2806aaa: mov    rdi,r12
    0x2806aad: call   1ee4ce0 <GameCore::Unit::Instance::CanAttack() const@plt>
    0x2806ab2: mov    ebx,0x4000
    0x2806ab7: test   al,al
    0x2806ab9: je     2806ad3
    0x2806abb: mov    rdi,r12
    0x2806abe: call   1f6f0b0 <GameCore::Unit::Instance::GetAttacksRemaining() const@plt>
    0x2806ac3: xor    ebx,ebx
    0x2806ac5: test   eax,eax
    0x2806ac7: setg   bl
    0x2806aca: shl    ebx,0x4
    0x2806acd: or     ebx,0x4000
    0x2806ad3: lea    rdi,[rsp+0x28]
    0x2806ad8: call   1f13bc0 <GameCore::Pathfinder::ResultNodeArray::ResultNodeArray()@plt>
    0x2806add: mov    rdi,r12
    0x2806ae0: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2806ae5: mov    rbp,rax
    0x2806ae8: lea    rdi,[rsp+0x80]
    0x2806af0: mov    rsi,r14
    0x2806af3: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2806af8: lea    rdi,[rsp+0x28]
    0x2806afd: lea    rdx,[rsp+0x80]
    0x2806b05: mov    rsi,rbp
    0x2806b08: mov    ecx,ebx
    0x2806b0a: call   1f62530 <GameCore::Formation::Movement::TestMoveTo(GameCore::Pathfinder::ResultNodeArray&, GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x2806b0f: test   eax,eax
    0x2806b11: mov    rbx,QWORD PTR [rsp+0x48]
    0x2806b16: jle    2806e7f
    0x2806b1c: lea    rdi,[rsp+0x28]
    0x2806b21: call   1ea2ed0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2806b26: mov    bpl,0x1
    0x2806b29: test   eax,eax
    0x2806b2b: je     2806e81
    0x2806b31: call   1f97670 <GameCore::Map::Route::Manager::Get()@plt>
    0x2806b36: mov    r14,rax
    0x2806b39: mov    QWORD PTR [rsp+0x10],r13
    0x2806b3e: mov    rdi,r15
    0x2806b41: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2806b46: mov    DWORD PTR [rsp+0x24],eax
    0x2806b4a: mov    rdi,r15
    0x2806b4d: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2806b52: mov    DWORD PTR [rsp+0x20],eax
    0x2806b56: mov    rdi,r15
    0x2806b59: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2806b5e: mov    BYTE PTR [rsp+0x3],al
    0x2806b62: mov    rdi,r15
    0x2806b65: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2806b6a: mov    BYTE PTR [rsp+0x2],al
    0x2806b6e: lea    rdi,[rsp+0x28]
    0x2806b73: call   1ea2ed0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2806b78: mov    esi,eax
    0x2806b7a: mov    rdi,rbx
    0x2806b7d: call   1f31f70 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2806b82: lea    rdi,[rsp+0x28]
    0x2806b87: call   1ea2ed0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2806b8c: mov    r13d,eax
    0x2806b8f: test   r13d,r13d
    0x2806b92: je     2806e81
    0x2806b98: mov    QWORD PTR [rsp+0x8],r14
    0x2806b9d: mov    r12d,r13d
    0x2806ba0: add    r13d,0xffffffff
    0x2806ba4: mov    ebp,0xffffffff
    0x2806ba9: lea    rdi,[rsp+0x28]
    0x2806bae: mov    rsi,r13
    0x2806bb1: call   1f98bc0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806bb6: mov    r14,rax
    0x2806bb9: mov    rdi,QWORD PTR [rsp+0x48]
    0x2806bbe: mov    rsi,r13
    0x2806bc1: call   1ee3900 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806bc6: mov    rbx,rax
    0x2806bc9: mov    rdi,rbx
    0x2806bcc: mov    rsi,r14
    0x2806bcf: call   1e00460 <GameCore::Cache::Unit::MovementNode::Copy(GameCore::Pathfinder::ResultNode const&)@plt>
    0x2806bd4: mov    WORD PTR [rbx+0x12],bp
    0x2806bd8: mov    rax,QWORD PTR [r15]
    0x2806bdb: movsx  esi,WORD PTR [r14+0xc]
    0x2806be0: movsx  edx,WORD PTR [r14+0xe]
    0x2806be5: mov    rdi,r15
    0x2806be8: call   QWORD PTR [rax+0x68]
    0x2806beb: mov    rbp,rax
    0x2806bee: mov    rdi,rbp
    0x2806bf1: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2806bf6: mov    QWORD PTR [rsp+0x60],rbx
    0x2806bfb: mov    rdi,QWORD PTR [rsp+0x10]
    0x2806c00: mov    esi,eax
    0x2806c02: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2806c07: mov    BYTE PTR [rsp+0x4],al
    0x2806c0b: mov    rdi,rbp
    0x2806c0e: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x2806c13: cmp    r12d,0x1
    0x2806c17: je     2806ce0
    0x2806c1d: test   al,al
    0x2806c1f: je     2806ce0
    0x2806c25: mov    eax,0xfffffffe
    0x2806c2a: lea    esi,[r12+rax*1]
    0x2806c2e: lea    rdi,[rsp+0x28]
    0x2806c33: call   1f98bc0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806c38: mov    rbx,rax
    0x2806c3b: movsx  esi,WORD PTR [r14+0xc]
    0x2806c40: movsx  edx,WORD PTR [r14+0xe]
    0x2806c45: movsx  ecx,WORD PTR [rbx+0xc]
    0x2806c49: movsx  r8d,WORD PTR [rbx+0xe]
    0x2806c4e: mov    rdi,r15
    0x2806c51: call   1e347c0 <GameCore::Map::IInstance::GetDirectionToPlot(int, int, int, int) const@plt>
    0x2806c56: mov    rdi,rbp
    0x2806c59: mov    esi,eax
    0x2806c5b: call   1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    0x2806c60: test   al,al
    0x2806c62: je     2806ce0
    0x2806c64: mov    rdi,rbp
    0x2806c67: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2806c6c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2806c71: mov    esi,eax
    0x2806c73: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2806c78: test   al,al
    0x2806c7a: jne    2806cb0
    0x2806c7c: movsx  esi,WORD PTR [rbx+0xc]
    0x2806c80: movsx  edx,WORD PTR [rbx+0xe]
    0x2806c84: mov    rdi,r15
    0x2806c87: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x2806c8c: test   al,al
    0x2806c8e: je     2806ce0
    0x2806c90: movsx  esi,WORD PTR [rbx+0xc]
    0x2806c94: movsx  edx,WORD PTR [rbx+0xe]
    0x2806c98: mov    rdi,r15
    0x2806c9b: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2806ca0: mov    rdi,QWORD PTR [rsp+0x10]
    0x2806ca5: mov    esi,eax
    0x2806ca7: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2806cac: test   al,al
    0x2806cae: je     2806ce0
    0x2806cb0: movsx  esi,WORD PTR [r14+0xc]
    0x2806cb5: movsx  edx,WORD PTR [r14+0xe]
    0x2806cba: mov    rdi,r15
    0x2806cbd: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2806cc2: lea    rbx,[rsp+0x18]
    0x2806cc7: mov    rdi,rbx
    0x2806cca: mov    esi,eax
    0x2806ccc: call   1f2f790 <GameCore::Unit::Movement::PlotEntry::PlotEntry(int)@plt>
    0x2806cd1: mov    rdi,QWORD PTR [rsp+0x68]
    0x2806cd6: mov    rsi,rbx
    0x2806cd9: call   1e48a30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntry&&)@plt>
    0x2806cde: xchg   ax,ax
    0x2806ce0: cmp    r12d,0x1
    0x2806ce4: setne  al
    0x2806ce7: and    al,BYTE PTR [rsp+0x4]
    0x2806ceb: cmp    al,0x1
    0x2806ced: jne    2806e59
    0x2806cf3: mov    eax,0xfffffffe
    0x2806cf8: lea    esi,[r12+rax*1]
    0x2806cfc: lea    rdi,[rsp+0x28]
    0x2806d01: call   1f98bc0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806d06: mov    rbp,rax
    0x2806d09: lea    rdi,[rsp+0x78]
    0x2806d0e: mov    rsi,r14
    0x2806d11: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d16: lea    rbx,[rsp+0x18]
    0x2806d1b: mov    rdi,rbx
    0x2806d1e: mov    rsi,rbp
    0x2806d21: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d26: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2806d2e: lea    rdi,[rsp+0x78]
    0x2806d33: mov    rsi,rbx
    0x2806d36: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2806d3b: test   al,al
    0x2806d3d: je     2806e61
    0x2806d43: mov    rdi,rbx
    0x2806d46: mov    rsi,r14
    0x2806d49: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d4e: mov    rsi,rbp
    0x2806d51: lea    rbp,[rsp+0x70]
    0x2806d56: mov    rdi,rbp
    0x2806d59: mov    QWORD PTR [rsp+0x58],rsi
    0x2806d5e: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d63: movzx  r8d,BYTE PTR [rsp+0x3]
    0x2806d69: movzx  r9d,BYTE PTR [rsp+0x2]
    0x2806d6f: mov    rdi,rbx
    0x2806d72: mov    rsi,rbp
    0x2806d75: mov    edx,DWORD PTR [rsp+0x24]
    0x2806d79: mov    ecx,DWORD PTR [rsp+0x20]
    0x2806d7d: call   1f3e210 <GameCore::Map::IsAdjacentPlotCoord(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x2806d82: test   al,al
    0x2806d84: jne    2806e61
    0x2806d8a: mov    rdi,rbx
    0x2806d8d: mov    rsi,r14
    0x2806d90: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d95: mov    rdi,QWORD PTR [rsp+0x8]
    0x2806d9a: mov    rsi,rbx
    0x2806d9d: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x2806da2: mov    QWORD PTR [rsp+0x40],rax
    0x2806da7: mov    rdi,rbx
    0x2806daa: mov    rbp,QWORD PTR [rsp+0x58]
    0x2806daf: mov    rsi,rbp
    0x2806db2: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806db7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2806dbc: mov    rsi,rbx
    0x2806dbf: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x2806dc4: cmp    QWORD PTR [rsp+0x40],0x0
    0x2806dca: je     2806e61
    0x2806dd0: test   rax,rax
    0x2806dd3: lea    rbx,[rsp+0x70]
    0x2806dd8: je     2806e61
    0x2806dde: mov    QWORD PTR [rsp+0x50],rax
    0x2806de3: lea    rdi,[rsp+0x18]
    0x2806de8: mov    rsi,r14
    0x2806deb: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806df0: mov    rdi,rbx
    0x2806df3: mov    rsi,rbp
    0x2806df6: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806dfb: mov    rdi,QWORD PTR [rsp+0x8]
    0x2806e00: lea    rsi,[rsp+0x18]
    0x2806e05: mov    rdx,rbx
    0x2806e08: call   1f84e80 <GameCore::Map::Route::Manager::GetSharedArea(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2806e0d: mov    rbp,rax
    0x2806e10: test   rbp,rbp
    0x2806e13: je     2806e61
    0x2806e15: mov    rdi,QWORD PTR [rsp+0x40]
    0x2806e1a: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x2806e1f: mov    rbx,QWORD PTR [rsp+0x8]
    0x2806e24: mov    rdi,rbx
    0x2806e27: mov    rsi,rbp
    0x2806e2a: mov    rdx,rax
    0x2806e2d: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x2806e32: mov    rcx,QWORD PTR [rsp+0x60]
    0x2806e37: mov    WORD PTR [rcx+0x10],ax
    0x2806e3b: mov    rdi,QWORD PTR [rsp+0x50]
    0x2806e40: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x2806e45: mov    rdi,rbx
    0x2806e48: mov    rsi,rbp
    0x2806e4b: mov    rdx,rax
    0x2806e4e: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x2806e53: mov    DWORD PTR [rsp+0x4],eax
    0x2806e57: jmp    2806e61
    0x2806e59: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2806e61: add    r12,0xffffffffffffffff
    0x2806e65: add    r13,0xffffffffffffffff
    0x2806e69: test   r12d,r12d
    0x2806e6c: mov    ebp,DWORD PTR [rsp+0x4]
    0x2806e70: jne    2806ba9
    0x2806e76: mov    bpl,0x1
    0x2806e79: jmp    2806e81
    0x2806e7b: xor    ebp,ebp
    0x2806e7d: jmp    2806e99
    0x2806e7f: xor    ebp,ebp
    0x2806e81: lea    rdi,[rsp+0x28]
    0x2806e86: call   1f3c790 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2806e8b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2806e90: mov    rcx,QWORD PTR [rax]
    0x2806e93: mov    rdi,rax
    0x2806e96: call   QWORD PTR [rcx+0x38]
    0x2806e99: mov    eax,ebp
    0x2806e9b: add    rsp,0x88
    0x2806ea2: pop    rbx
    0x2806ea3: pop    r12
    0x2806ea5: pop    r13
    0x2806ea7: pop    r14
    0x2806ea9: pop    r15
    0x2806eab: pop    rbp
    0x2806eac: ret
    0x2806ead: jmp    2806ecb
    0x2806eaf: jmp    2806ecb
    0x2806eb1: jmp    2806ecb
    0x2806eb3: jmp    2806ecb
    0x2806eb5: jmp    2806ecb
    0x2806eb7: jmp    2806ecb
    0x2806eb9: jmp    2806ecb
    0x2806ebb: jmp    2806ecb
    0x2806ebd: jmp    2806ecb
    0x2806ebf: jmp    2806ecb
    0x2806ec1: jmp    2806ecb
    0x2806ec3: jmp    2806ecb
    0x2806ec5: jmp    2806ecb
    0x2806ec7: jmp    2806ecb
    0x2806ec9: jmp    2806ecb
    0x2806ecb: mov    rbx,rax
    0x2806ece: lea    rdi,[rsp+0x28]
    0x2806ed3: call   1f3c790 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2806ed8: mov    rdi,rbx
    0x2806edb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28069e0);
}

// XP2 pending 0x2806ee0
bool Manager::GetReachableZonesOfControl(const GameCore::Player::ComponentID & kUnit, GameCore::Cache::Unit::PlotList & hexList, bool bOnlyVisible) {
    /* XP2 assembly
    0x2806ee0: push   rbp
    0x2806ee1: push   r15
    0x2806ee3: push   r14
    0x2806ee5: push   r13
    0x2806ee7: push   r12
    0x2806ee9: push   rbx
    0x2806eea: sub    rsp,0xa8
    0x2806ef1: mov    r12d,edx
    0x2806ef4: mov    r14,rsi
    0x2806ef7: mov    rbx,rdi
    0x2806efa: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2806eff: mov    rcx,QWORD PTR [rax]
    0x2806f02: mov    rdi,rax
    0x2806f05: call   QWORD PTR [rcx+0x40]
    0x2806f08: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806f0d: mov    r13,rax
    0x2806f10: mov    rdi,rbx
    0x2806f13: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2806f18: mov    edi,eax
    0x2806f1a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2806f1f: mov    r15,rax
    0x2806f22: mov    rdi,r15
    0x2806f25: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2806f2a: mov    rbp,rax
    0x2806f2d: mov    rdi,rbx
    0x2806f30: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806f35: mov    rdi,rbp
    0x2806f38: mov    esi,eax
    0x2806f3a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2806f3f: mov    rbp,rax
    0x2806f42: test   rbp,rbp
    0x2806f45: je     28071d0
    0x2806f4b: mov    rdi,rbp
    0x2806f4e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2806f53: mov    rdi,rax
    0x2806f56: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2806f5b: test   al,al
    0x2806f5d: je     28071d0
    0x2806f63: mov    QWORD PTR [rsp+0x40],r13
    0x2806f68: mov    QWORD PTR [rsp+0x38],r15
    0x2806f6d: mov    QWORD PTR [rsp+0x48],r14
    0x2806f72: mov    rdi,rbp
    0x2806f75: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2806f7a: mov    r15,rax
    0x2806f7d: mov    rdi,r15
    0x2806f80: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x2806f85: mov    DWORD PTR [rsp+0x18],eax
    0x2806f89: mov    rdi,rbp
    0x2806f8c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2806f91: lea    r14,[rsp+0xa0]
    0x2806f99: mov    rdi,r14
    0x2806f9c: mov    rsi,rax
    0x2806f9f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2806fa4: mov    rdi,rbp
    0x2806fa7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2806fac: mov    r13d,eax
    0x2806faf: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806fb4: mov    rbx,rax
    0x2806fb7: mov    rdi,rbp
    0x2806fba: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2806fbf: mov    rdi,rbx
    0x2806fc2: mov    esi,eax
    0x2806fc4: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2806fc9: mov    QWORD PTR [rsp+0x50],rax
    0x2806fce: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806fd3: mov    rcx,QWORD PTR [rax]
    0x2806fd6: mov    rdi,rax
    0x2806fd9: call   QWORD PTR [rcx+0xc0]
    0x2806fdf: mov    rdi,rax
    0x2806fe2: mov    rsi,r14
    0x2806fe5: mov    DWORD PTR [rsp+0x1c],r13d
    0x2806fea: mov    edx,r13d
    0x2806fed: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2806ff2: xor    edx,edx
    0x2806ff4: mov    rdi,r15
    0x2806ff7: mov    rsi,rax
    0x2806ffa: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x2806fff: mov    DWORD PTR [rsp+0x14],eax
    0x2807003: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2807008: mov    rdi,rax
    0x280700b: call   1e6f280 <GameCore::Game::GlobalParameters::PLOT_UNIT_LIMIT() const@plt>
    0x2807010: mov    DWORD PTR [rsp+0x10],eax
    0x2807014: lea    rbx,[rsp+0x68]
    0x2807019: mov    rdi,rbx
    0x280701c: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x2807021: xor    edx,edx
    0x2807023: mov    ecx,0x1
    0x2807028: mov    rdi,rbx
    0x280702b: mov    rsi,rbp
    0x280702e: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x2807033: lea    rsi,[rsp+0x68]
    0x2807038: xor    edx,edx
    0x280703a: mov    ecx,0x1
    0x280703f: mov    r8d,0x800
    0x2807045: mov    rdi,r15
    0x2807048: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x280704d: lea    rdi,[rsp+0x68]
    0x2807052: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2807057: mov    r14,rax
    0x280705a: mov    QWORD PTR [rsp+0x30],rbp
    0x280705f: lea    rdi,[rsp+0x68]
    0x2807064: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2807069: mov    r15,QWORD PTR [rsp+0x38]
    0x280706e: cmp    r14,rax
    0x2807071: je     28071c6
    0x2807077: mov    DWORD PTR [rsp+0xc],r12d
    0x280707c: mov    QWORD PTR [rsp+0x58],rax
    0x2807081: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2807090: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2807095: mov    rcx,QWORD PTR [rax]
    0x2807098: mov    rdi,rax
    0x280709b: mov    rsi,r14
    0x280709e: call   QWORD PTR [rcx+0x78]
    0x28070a1: mov    rbx,rax
    0x28070a4: test   rbx,rbx
    0x28070a7: je     28071b4
    0x28070ad: test   r12b,r12b
    0x28070b0: je     28070c7
    0x28070b2: mov    rdi,QWORD PTR [rsp+0x50]
    0x28070b7: mov    rsi,r14
    0x28070ba: call   1e5e0a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x28070bf: test   al,al
    0x28070c1: je     28071b4
    0x28070c7: mov    rbp,r15
    0x28070ca: lea    r12,[rsp+0x60]
    0x28070cf: mov    rdi,r12
    0x28070d2: mov    rsi,rbx
    0x28070d5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28070da: lea    rdi,[rsp+0x20]
    0x28070df: mov    rsi,r12
    0x28070e2: mov    edx,DWORD PTR [rsp+0x1c]
    0x28070e6: call   1f3d780 <GameCore::LayeredPlotCoord::LayeredPlotCoord(GameCore::PlotCoord const&, unsigned int)@plt>
    0x28070eb: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x28070f0: mov    rbx,rax
    0x28070f3: mov    rdi,rbp
    0x28070f6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x28070fb: mov    r12d,eax
    0x28070fe: mov    rdi,QWORD PTR [rsp+0x30]
    0x2807103: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2807108: mov    rdi,rax
    0x280710b: call   1fb8c28 <GameCore::Unit::Religion::GetReligionType() const@plt>
    0x2807110: mov    r13d,eax
    0x2807113: lea    rdi,[rsp+0x88]
    0x280711b: lea    rsi,[rsp+0x20]
    0x2807120: call   1faf710 <GameCore::LayeredPlotCoord::LayeredPlotCoord(GameCore::LayeredPlotCoord const&)@plt>
    0x2807125: xor    r15d,r15d
    0x2807128: mov    eax,DWORD PTR [rsp+0x10]
    0x280712c: cmp    DWORD PTR [rsp+0x14],eax
    0x2807130: setae  r15b
    0x2807134: lea    rbp,[rsp+0x98]
    0x280713c: mov    rdi,rbp
    0x280713f: lea    rsi,[rsp+0x20]
    0x2807144: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2807149: mov    DWORD PTR [rsp],r15d
    0x280714d: mov    r15,QWORD PTR [rsp+0x38]
    0x2807152: mov    rdi,rbx
    0x2807155: mov    esi,r12d
    0x2807158: mov    edx,DWORD PTR [rsp+0x18]
    0x280715c: mov    ecx,r13d
    0x280715f: lea    r8,[rsp+0x88]
    0x2807167: mov    r9,rbp
    0x280716a: call   1f91620 <GameCore::Rules::Movement::Instance::IsInEnemyZOC(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::ReligionTypes, GameCore::LayeredPlotCoord, GameCore::PlotCoord, bool)@plt>
    0x280716f: test   al,al
    0x2807171: je     28071af
    0x2807173: mov    rdi,QWORD PTR [rsp+0x30]
    0x2807178: call   1eeee90 <GameCore::Unit::Instance::IgnoresZOC() const@plt>
    0x280717d: test   al,al
    0x280717f: jne    28071af
    0x2807181: mov    esi,DWORD PTR [rsp+0x20]
    0x2807185: mov    edx,DWORD PTR [rsp+0x24]
    0x2807189: mov    rdi,QWORD PTR [rsp+0x40]
    0x280718e: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2807193: lea    rbx,[rsp+0x60]
    0x2807198: mov    rdi,rbx
    0x280719b: mov    esi,eax
    0x280719d: call   1f2f790 <GameCore::Unit::Movement::PlotEntry::PlotEntry(int)@plt>
    0x28071a2: mov    rdi,QWORD PTR [rsp+0x48]
    0x28071a7: mov    rsi,rbx
    0x28071aa: call   1e48a30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntry&&)@plt>
    0x28071af: mov    r12d,DWORD PTR [rsp+0xc]
    0x28071b4: add    r14,0x8
    0x28071b8: mov    rax,QWORD PTR [rsp+0x58]
    0x28071bd: cmp    rax,r14
    0x28071c0: jne    2807090
    0x28071c6: lea    rdi,[rsp+0x68]
    0x28071cb: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x28071d0: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28071d5: mov    rcx,QWORD PTR [rax]
    0x28071d8: mov    rdi,rax
    0x28071db: call   QWORD PTR [rcx+0x38]
    0x28071de: xor    eax,eax
    0x28071e0: add    rsp,0xa8
    0x28071e7: pop    rbx
    0x28071e8: pop    r12
    0x28071ea: pop    r13
    0x28071ec: pop    r14
    0x28071ee: pop    r15
    0x28071f0: pop    rbp
    0x28071f1: ret
    0x28071f2: jmp    28071fe
    0x28071f4: jmp    28071fe
    0x28071f6: jmp    28071fe
    0x28071f8: jmp    28071fe
    0x28071fa: jmp    28071fe
    0x28071fc: jmp    28071fe
    0x28071fe: mov    rbx,rax
    0x2807201: lea    rdi,[rsp+0x68]
    0x2807206: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x280720b: mov    rdi,rbx
    0x280720e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2806ee0);
}

// XP2 pending 0x2807220
bool Manager::GetReachableMovement(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList) {
    /* XP2 assembly
    0x2807220: push   rbp
    0x2807221: push   r15
    0x2807223: push   r14
    0x2807225: push   r13
    0x2807227: push   r12
    0x2807229: push   rbx
    0x280722a: sub    rsp,0x38
    0x280722e: mov    r14,rdx
    0x2807231: mov    r12d,esi
    0x2807234: mov    rbx,rdi
    0x2807237: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x280723c: mov    rcx,QWORD PTR [rax]
    0x280723f: mov    rdi,rax
    0x2807242: call   QWORD PTR [rcx+0x40]
    0x2807245: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x280724a: mov    r15,rax
    0x280724d: mov    rdi,rbx
    0x2807250: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2807255: mov    edi,eax
    0x2807257: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x280725c: mov    rdi,rax
    0x280725f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807264: mov    rbp,rax
    0x2807267: mov    rdi,rbx
    0x280726a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x280726f: mov    rdi,rbp
    0x2807272: mov    esi,eax
    0x2807274: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807279: mov    rbx,rax
    0x280727c: test   rbx,rbx
    0x280727f: je     280736e
    0x2807285: mov    rdi,rbx
    0x2807288: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x280728d: mov    rdi,rax
    0x2807290: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2807295: test   al,al
    0x2807297: je     280736e
    0x280729d: mov    rdi,rbx
    0x28072a0: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x28072a5: mov    r13,rax
    0x28072a8: lea    rbp,[rsp+0x10]
    0x28072ad: mov    rdi,rbp
    0x28072b0: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x28072b5: xor    edx,edx
    0x28072b7: mov    ecx,0x1
    0x28072bc: mov    rdi,rbp
    0x28072bf: mov    rsi,rbx
    0x28072c2: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x28072c7: lea    rsi,[rsp+0x10]
    0x28072cc: xor    edx,edx
    0x28072ce: mov    r8d,0x11
    0x28072d4: mov    rdi,r13
    0x28072d7: mov    ecx,r12d
    0x28072da: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x28072df: lea    rdi,[rsp+0x10]
    0x28072e4: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x28072e9: mov    rbp,rax
    0x28072ec: lea    rdi,[rsp+0x10]
    0x28072f1: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x28072f6: mov    rbx,rax
    0x28072f9: cmp    rbp,rbx
    0x28072fc: je     2807364
    0x28072fe: lea    r12,[rsp+0x8]
    0x2807303: lea    r13,[rsp+0x30]
    0x2807308: nop    DWORD PTR [rax+rax*1+0x0]
    0x2807310: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2807315: mov    rcx,QWORD PTR [rax]
    0x2807318: mov    rdi,rax
    0x280731b: mov    rsi,rbp
    0x280731e: call   QWORD PTR [rcx+0x78]
    0x2807321: test   rax,rax
    0x2807324: je     280735b
    0x2807326: mov    rdi,r12
    0x2807329: mov    rsi,rax
    0x280732c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2807331: mov    esi,DWORD PTR [rsp+0x8]
    0x2807335: mov    edx,DWORD PTR [rsp+0xc]
    0x2807339: mov    rdi,r15
    0x280733c: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2807341: mov    edx,0x1
    0x2807346: mov    rdi,r13
    0x2807349: mov    esi,eax
    0x280734b: call   1f8fd60 <GameCore::Unit::Movement::PlotEntryWithTurns::PlotEntryWithTurns(int, int)@plt>
    0x2807350: mov    rdi,r14
    0x2807353: mov    rsi,r13
    0x2807356: call   1e77260 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntryWithTurns&&)@plt>
    0x280735b: add    rbp,0x8
    0x280735f: cmp    rbx,rbp
    0x2807362: jne    2807310
    0x2807364: lea    rdi,[rsp+0x10]
    0x2807369: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x280736e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2807373: mov    rcx,QWORD PTR [rax]
    0x2807376: mov    rdi,rax
    0x2807379: call   QWORD PTR [rcx+0x38]
    0x280737c: xor    eax,eax
    0x280737e: add    rsp,0x38
    0x2807382: pop    rbx
    0x2807383: pop    r12
    0x2807385: pop    r13
    0x2807387: pop    r14
    0x2807389: pop    r15
    0x280738b: pop    rbp
    0x280738c: ret
    0x280738d: jmp    2807397
    0x280738f: jmp    2807397
    0x2807391: jmp    2807397
    0x2807393: jmp    2807397
    0x2807395: jmp    2807397
    0x2807397: mov    rbx,rax
    0x280739a: lea    rdi,[rsp+0x10]
    0x280739f: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x28073a4: mov    rdi,rbx
    0x28073a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2807220);
}

// XP2 pending 0x28073b0
bool Manager::GetReachableTargets(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList, const GameCore::Cache::Unit::CombatTypesArray * pkExcludeCombatTypes, const GameCore::Cache::Unit::CombatTypesArray * pkIncludeCombatTypes) {
    /* XP2 assembly
    0x28073b0: push   rbp
    0x28073b1: push   r15
    0x28073b3: push   r14
    0x28073b5: push   r13
    0x28073b7: push   r12
    0x28073b9: push   rbx
    0x28073ba: sub    rsp,0x68
    0x28073be: mov    QWORD PTR [rsp+0x10],r8
    0x28073c3: mov    QWORD PTR [rsp+0x18],rcx
    0x28073c8: mov    r15,rdx
    0x28073cb: mov    r14d,esi
    0x28073ce: mov    rbx,rdi
    0x28073d1: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28073d6: mov    rcx,QWORD PTR [rax]
    0x28073d9: mov    rdi,rax
    0x28073dc: call   QWORD PTR [rcx+0x40]
    0x28073df: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x28073e4: mov    r12,rax
    0x28073e7: mov    rdi,rbx
    0x28073ea: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28073ef: mov    edi,eax
    0x28073f1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28073f6: mov    rdi,rax
    0x28073f9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28073fe: mov    rbp,rax
    0x2807401: mov    rdi,rbx
    0x2807404: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2807409: mov    rdi,rbp
    0x280740c: mov    esi,eax
    0x280740e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807413: mov    rbx,rax
    0x2807416: test   rbx,rbx
    0x2807419: je     2807637
    0x280741f: mov    rdi,rbx
    0x2807422: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2807427: mov    rdi,rax
    0x280742a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x280742f: test   al,al
    0x2807431: je     2807637
    0x2807437: mov    rdi,rbx
    0x280743a: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x280743f: mov    r13,rax
    0x2807442: lea    rbp,[rsp+0x40]
    0x2807447: mov    rdi,rbp
    0x280744a: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x280744f: xor    edx,edx
    0x2807451: mov    ecx,0x1
    0x2807456: mov    rdi,rbp
    0x2807459: mov    rsi,rbx
    0x280745c: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x2807461: lea    rsi,[rsp+0x40]
    0x2807466: xor    edx,edx
    0x2807468: mov    r8d,0x10
    0x280746e: mov    rdi,r13
    0x2807471: mov    ecx,r14d
    0x2807474: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x2807479: lea    rdi,[rsp+0x40]
    0x280747e: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2807483: mov    rbp,rax
    0x2807486: mov    QWORD PTR [rsp+0x20],rbx
    0x280748b: mov    QWORD PTR [rsp+0x30],r12
    0x2807490: mov    QWORD PTR [rsp+0x38],r15
    0x2807495: lea    rdi,[rsp+0x40]
    0x280749a: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x280749f: mov    r15,rax
    0x28074a2: cmp    rbp,r15
    0x28074a5: je     280762d
    0x28074ab: mov    QWORD PTR [rsp+0x8],r15
    0x28074b0: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x28074b5: mov    rcx,QWORD PTR [rax]
    0x28074b8: mov    rdi,rax
    0x28074bb: mov    rsi,rbp
    0x28074be: call   QWORD PTR [rcx+0x78]
    0x28074c1: mov    r12,rax
    0x28074c4: test   r12,r12
    0x28074c7: je     2807620
    0x28074cd: mov    rbx,QWORD PTR [rsp+0x20]
    0x28074d2: mov    rdi,rbx
    0x28074d5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28074da: mov    esi,0xffffffff
    0x28074df: mov    r8d,0x8
    0x28074e5: mov    rdi,rbp
    0x28074e8: mov    edx,eax
    0x28074ea: mov    rcx,rbx
    0x28074ed: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x28074f2: mov    r14,rax
    0x28074f5: test   r14,r14
    0x28074f8: je     2807620
    0x28074fe: mov    rdi,QWORD PTR [rsp+0x20]
    0x2807503: mov    rsi,r14
    0x2807506: call   1f561c0 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x280750b: mov    r13d,eax
    0x280750e: cmp    QWORD PTR [rsp+0x18],0x0
    0x2807514: je     2807566
    0x2807516: mov    rdi,QWORD PTR [rsp+0x18]
    0x280751b: call   1e425b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2807520: mov    r15,rax
    0x2807523: mov    rdi,QWORD PTR [rsp+0x18]
    0x2807528: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x280752d: cmp    r15,rax
    0x2807530: je     280754e
    0x2807532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2807540: cmp    DWORD PTR [r15],r13d
    0x2807543: je     280754e
    0x2807545: add    r15,0x4
    0x2807549: cmp    rax,r15
    0x280754c: jne    2807540
    0x280754e: mov    rdi,QWORD PTR [rsp+0x18]
    0x2807553: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2807558: cmp    r15,rax
    0x280755b: mov    r15,QWORD PTR [rsp+0x8]
    0x2807560: jne    2807620
    0x2807566: cmp    QWORD PTR [rsp+0x10],0x0
    0x280756c: je     28075b4
    0x280756e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2807573: call   1e425b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2807578: mov    rbx,rax
    0x280757b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2807580: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2807585: cmp    rbx,rax
    0x2807588: je     28075a0
    0x280758a: mov    r15,QWORD PTR [rsp+0x8]
    0x280758f: nop
    0x2807590: cmp    DWORD PTR [rbx],r13d
    0x2807593: je     28075a5
    0x2807595: add    rbx,0x4
    0x2807599: cmp    rax,rbx
    0x280759c: jne    2807590
    0x280759e: jmp    28075a5
    0x28075a0: mov    r15,QWORD PTR [rsp+0x8]
    0x28075a5: mov    rdi,QWORD PTR [rsp+0x10]
    0x28075aa: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28075af: cmp    rbx,rax
    0x28075b2: je     2807620
    0x28075b4: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28075b9: mov    rdi,rax
    0x28075bc: mov    rsi,QWORD PTR [rsp+0x20]
    0x28075c1: mov    rdx,r14
    0x28075c4: mov    ecx,r13d
    0x28075c7: call   1f68a10 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)@plt>
    0x28075cc: test   al,al
    0x28075ce: mov    r15,QWORD PTR [rsp+0x8]
    0x28075d3: je     2807620
    0x28075d5: lea    rdi,[rsp+0x28]
    0x28075da: mov    rsi,r12
    0x28075dd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28075e2: mov    esi,DWORD PTR [rsp+0x28]
    0x28075e6: mov    edx,DWORD PTR [rsp+0x2c]
    0x28075ea: mov    rdi,QWORD PTR [rsp+0x30]
    0x28075ef: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x28075f4: mov    edx,0x1
    0x28075f9: lea    rbx,[rsp+0x60]
    0x28075fe: mov    rdi,rbx
    0x2807601: mov    esi,eax
    0x2807603: call   1f8fd60 <GameCore::Unit::Movement::PlotEntryWithTurns::PlotEntryWithTurns(int, int)@plt>
    0x2807608: mov    rdi,QWORD PTR [rsp+0x38]
    0x280760d: mov    rsi,rbx
    0x2807610: call   1e77260 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntryWithTurns&&)@plt>
    0x2807615: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2807620: add    rbp,0x8
    0x2807624: cmp    rbp,r15
    0x2807627: jne    28074b0
    0x280762d: lea    rdi,[rsp+0x40]
    0x2807632: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x2807637: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x280763c: mov    rcx,QWORD PTR [rax]
    0x280763f: mov    rdi,rax
    0x2807642: call   QWORD PTR [rcx+0x38]
    0x2807645: xor    eax,eax
    0x2807647: add    rsp,0x68
    0x280764b: pop    rbx
    0x280764c: pop    r12
    0x280764e: pop    r13
    0x2807650: pop    r14
    0x2807652: pop    r15
    0x2807654: pop    rbp
    0x2807655: ret
    0x2807656: jmp    2807664
    0x2807658: jmp    2807664
    0x280765a: jmp    2807664
    0x280765c: jmp    2807664
    0x280765e: jmp    2807664
    0x2807660: jmp    2807664
    0x2807662: jmp    2807664
    0x2807664: mov    rbx,rax
    0x2807667: lea    rdi,[rsp+0x40]
    0x280766c: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x2807671: mov    rdi,rbx
    0x2807674: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28073b0);
}

// XP2 pending 0x2807680
GameCore::FixedPoint Manager::GetResultProbability(GameCore::Rules::EspionageResultTypes eResult, GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2807680: push   rbp
    0x2807681: push   r15
    0x2807683: push   r14
    0x2807685: push   r13
    0x2807687: push   r12
    0x2807689: push   rbx
    0x280768a: push   rax
    0x280768b: mov    r12,r8
    0x280768e: mov    rbp,rcx
    0x2807691: mov    r14d,edx
    0x2807694: mov    r15d,esi
    0x2807697: mov    r13,rdi
    0x280769a: mov    rdi,rbp
    0x280769d: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28076a2: mov    edi,eax
    0x28076a4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28076a9: mov    rdi,rax
    0x28076ac: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28076b1: mov    rbx,rax
    0x28076b4: mov    rdi,rbp
    0x28076b7: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x28076bc: mov    rdi,rbx
    0x28076bf: mov    esi,eax
    0x28076c1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x28076c6: mov    rbx,rax
    0x28076c9: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x28076ce: mov    QWORD PTR [rsp],r12
    0x28076d2: xor    r9d,r9d
    0x28076d5: mov    rdi,r13
    0x28076d8: mov    rsi,rax
    0x28076db: mov    edx,r15d
    0x28076de: mov    ecx,r14d
    0x28076e1: mov    r8,rbx
    0x28076e4: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x28076e9: mov    rax,r13
    0x28076ec: add    rsp,0x8
    0x28076f0: pop    rbx
    0x28076f1: pop    r12
    0x28076f3: pop    r13
    0x28076f5: pop    r14
    0x28076f7: pop    r15
    0x28076f9: pop    rbp
    0x28076fa: ret
    */
    xp2::unimplemented(0x2807680);
}

// XP2 pending 0x2807700
int Manager::GetTimeToComplete(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2807700: push   rbp
    0x2807701: push   r14
    0x2807703: push   rbx
    0x2807704: mov    rbx,rsi
    0x2807707: mov    r14d,edi
    0x280770a: mov    rdi,rbx
    0x280770d: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2807712: mov    edi,eax
    0x2807714: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2807719: mov    rdi,rax
    0x280771c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807721: mov    rbp,rax
    0x2807724: mov    rdi,rbx
    0x2807727: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x280772c: mov    rdi,rbp
    0x280772f: mov    esi,eax
    0x2807731: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807736: mov    rbx,rax
    0x2807739: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x280773e: mov    rcx,QWORD PTR [rax]
    0x2807741: mov    rcx,QWORD PTR [rcx+0x118]
    0x2807748: mov    rdi,rax
    0x280774b: mov    esi,r14d
    0x280774e: mov    rdx,rbx
    0x2807751: pop    rbx
    0x2807752: pop    r14
    0x2807754: pop    rbp
    0x2807755: jmp    rcx
    */
    xp2::unimplemented(0x2807700);
}

// XP2 pending 0x2807760
xp2::Type<"Localization::String"> Manager::GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2807760: push   rbp
    0x2807761: push   r15
    0x2807763: push   r14
    0x2807765: push   rbx
    0x2807766: push   rax
    0x2807767: mov    rbp,rdx
    0x280776a: mov    r14d,esi
    0x280776d: mov    r15,rdi
    0x2807770: mov    rdi,rbp
    0x2807773: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2807778: mov    edi,eax
    0x280777a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x280777f: mov    rdi,rax
    0x2807782: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807787: mov    rbx,rax
    0x280778a: mov    rdi,rbp
    0x280778d: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x2807792: mov    rdi,rbx
    0x2807795: mov    esi,eax
    0x2807797: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x280779c: mov    rbx,rax
    0x280779f: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x28077a4: mov    rbp,QWORD PTR [rax]
    0x28077a7: mov    rdi,r15
    0x28077aa: mov    rsi,rax
    0x28077ad: mov    edx,r14d
    0x28077b0: mov    rcx,rbx
    0x28077b3: call   QWORD PTR [rbp+0x120]
    0x28077b9: mov    rax,r15
    0x28077bc: add    rsp,0x8
    0x28077c0: pop    rbx
    0x28077c1: pop    r14
    0x28077c3: pop    r15
    0x28077c5: pop    rbp
    0x28077c6: ret
    */
    xp2::unimplemented(0x2807760);
}

// XP2 pending 0x28077d0
xp2::Type<"Localization::String"> Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x28077d0: push   rbp
    0x28077d1: push   r15
    0x28077d3: push   r14
    0x28077d5: push   r13
    0x28077d7: push   r12
    0x28077d9: push   rbx
    0x28077da: sub    rsp,0x28
    0x28077de: mov    QWORD PTR [rsp+0x10],rcx
    0x28077e3: mov    rbp,rdx
    0x28077e6: mov    DWORD PTR [rsp+0xc],esi
    0x28077ea: mov    QWORD PTR [rsp+0x18],rdi
    0x28077ef: mov    rdi,rbp
    0x28077f2: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28077f7: mov    edi,eax
    0x28077f9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28077fe: mov    rdi,rax
    0x2807801: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807806: mov    rbx,rax
    0x2807809: mov    rdi,rbp
    0x280780c: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x2807811: mov    rdi,rbx
    0x2807814: mov    esi,eax
    0x2807816: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x280781b: mov    r13,rax
    0x280781e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2807823: mov    rbp,rax
    0x2807826: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x280782b: mov    rbx,rax
    0x280782e: mov    rax,QWORD PTR [rbx]
    0x2807831: mov    r15,QWORD PTR [rax+0x128]
    0x2807838: mov    rax,QWORD PTR [rbp+0x0]
    0x280783c: mov    r12,QWORD PTR [rax+0x78]
    0x2807840: lea    r14,[rsp+0x20]
    0x2807845: mov    rdi,r14
    0x2807848: mov    rsi,QWORD PTR [rsp+0x10]
    0x280784d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2807852: mov    rdi,rbp
    0x2807855: mov    rsi,r14
    0x2807858: call   r12
    0x280785b: mov    rbp,QWORD PTR [rsp+0x18]
    0x2807860: mov    rdi,rbp
    0x2807863: mov    rsi,rbx
    0x2807866: mov    edx,DWORD PTR [rsp+0xc]
    0x280786a: mov    rcx,r13
    0x280786d: mov    r8,rax
    0x2807870: call   r15
    0x2807873: mov    rax,rbp
    0x2807876: add    rsp,0x28
    0x280787a: pop    rbx
    0x280787b: pop    r12
    0x280787d: pop    r13
    0x280787f: pop    r14
    0x2807881: pop    r15
    0x2807883: pop    rbp
    0x2807884: ret
    */
    xp2::unimplemented(0x28077d0);
}

// XP2 pending 0x2807890
int Manager::GetTravelTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    /* XP2 assembly
    0x2807890: push   r15
    0x2807892: push   r14
    0x2807894: push   rbx
    0x2807895: mov    r15,rsi
    0x2807898: mov    rbx,rdi
    0x280789b: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28078a0: mov    edi,eax
    0x28078a2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28078a7: mov    rdi,rax
    0x28078aa: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28078af: mov    r14,rax
    0x28078b2: mov    rdi,rbx
    0x28078b5: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x28078ba: mov    rdi,r14
    0x28078bd: mov    esi,eax
    0x28078bf: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x28078c4: mov    r14,rax
    0x28078c7: mov    rdi,r15
    0x28078ca: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x28078cf: mov    edi,eax
    0x28078d1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28078d6: mov    rdi,rax
    0x28078d9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28078de: mov    rbx,rax
    0x28078e1: mov    rdi,r15
    0x28078e4: call   1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    0x28078e9: mov    rdi,rbx
    0x28078ec: mov    esi,eax
    0x28078ee: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x28078f3: mov    rbx,rax
    0x28078f6: test   r14,r14
    0x28078f9: je     2807918
    0x28078fb: test   rbx,rbx
    0x28078fe: je     2807918
    0x2807900: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2807905: mov    rdi,rax
    0x2807908: mov    rsi,r14
    0x280790b: mov    rdx,rbx
    0x280790e: pop    rbx
    0x280790f: pop    r14
    0x2807911: pop    r15
    0x2807913: jmp    1ecf720 <GameCore::Rules::Espionage::Instance::GetTravelTime(GameCore::Unit::Instance const*, GameCore::City::Instance const*)@plt>
    0x2807918: xor    eax,eax
    0x280791a: pop    rbx
    0x280791b: pop    r14
    0x280791d: pop    r15
    0x280791f: ret
    */
    xp2::unimplemented(0x2807890);
}

// XP2 pending 0x2807920
int Manager::GetEstablishInCityTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    /* XP2 assembly
    0x2807920: push   r15
    0x2807922: push   r14
    0x2807924: push   rbx
    0x2807925: mov    r15,rsi
    0x2807928: mov    rbx,rdi
    0x280792b: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2807930: mov    edi,eax
    0x2807932: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2807937: mov    rdi,rax
    0x280793a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x280793f: mov    r14,rax
    0x2807942: mov    rdi,rbx
    0x2807945: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x280794a: mov    rdi,r14
    0x280794d: mov    esi,eax
    0x280794f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807954: mov    r14,rax
    0x2807957: mov    rdi,r15
    0x280795a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x280795f: mov    edi,eax
    0x2807961: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2807966: mov    rdi,rax
    0x2807969: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x280796e: mov    rbx,rax
    0x2807971: mov    rdi,r15
    0x2807974: call   1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    0x2807979: mov    rdi,rbx
    0x280797c: mov    esi,eax
    0x280797e: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2807983: mov    rbx,rax
    0x2807986: test   r14,r14
    0x2807989: je     28079a8
    0x280798b: test   rbx,rbx
    0x280798e: je     28079a8
    0x2807990: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2807995: mov    rdi,rax
    0x2807998: mov    rsi,r14
    0x280799b: mov    rdx,rbx
    0x280799e: pop    rbx
    0x280799f: pop    r14
    0x28079a1: pop    r15
    0x28079a3: jmp    1e13550 <GameCore::Rules::Espionage::Instance::GetEstablishInCityTime(GameCore::Unit::Instance const*, GameCore::City::Instance const*)@plt>
    0x28079a8: xor    eax,eax
    0x28079aa: pop    rbx
    0x28079ab: pop    r14
    0x28079ad: pop    r15
    0x28079af: ret
    */
    xp2::unimplemented(0x2807920);
}

} // namespace xp2::GameCore::Cache::Unit
