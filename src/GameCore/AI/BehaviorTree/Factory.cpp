#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Types/Functions.hpp"
#include "String/Basic.hpp"
#include <cstdlib>
#include <stdexcept>
#include <utility>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e0220
const Factory& Factory::Get() {
    const auto* game = Game::GetInstance().components;
    auto* factory = game ? dynamic_cast<const Factory*>(game->GetComponentByIndex(game->behavior_tree_factory_index)) : nullptr;
    if (!factory) throw std::logic_error("missing behavior tree factory");
    return *factory;
}

// Linux XP2 RVA 0x26e0240
Factory& Factory::Edit() {
    auto* game = Game::GetInstance().components;
    auto* factory = game ? dynamic_cast<Factory*>(game->EditComponentByIndex(game->behavior_tree_factory_index)) : nullptr;
    if (!factory) throw std::logic_error("missing behavior tree factory");
    return *factory;
}

// Linux XP2 RVA 0x26e0260
void Factory::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    auto* game = Game::GetInstance().components;
    if (!game) throw std::logic_error("missing game component registry");
    game->behavior_tree_factory_index = game->RegisterComponent(pszComponentID, [create = std::move(kFunc)] {
        return std::unique_ptr<Game::Component::IInstance>(create());
    });
}

// Linux XP2 RVA 0x26e02e0
Factory* Factory::CreateComponent() {
    return new Factory;
}

// Linux XP2 RVA 0x26e0350
Factory::Factory() = default;

// Linux XP2 RVA 0x26e03b0
// Linux XP2 RVA 0x26e0430
Factory::~Factory() = default;

// Linux XP2 RVA 0x26e0450
void Factory::Initialize(GameCore::Game::IInstance * pkParent) {
    /* XP2 assembly
    0x26e0450: push   rbp
    0x26e0451: push   r15
    0x26e0453: push   r14
    0x26e0455: push   r13
    0x26e0457: push   r12
    0x26e0459: push   rbx
    0x26e045a: sub    rsp,0x48
    0x26e045e: mov    rbx,rsi
    0x26e0461: mov    rbp,rdi
    0x26e0464: mov    rax,QWORD PTR [rbp+0x0]
    0x26e0468: call   QWORD PTR [rax+0x20]
    0x26e046b: mov    rdi,rbx
    0x26e046e: call   1ef7320 <GameCore::AI::GlobalAi::IsInstanced(GameCore::Game::IInstance const*)@plt>
    0x26e0473: test   al,al
    0x26e0475: je     26e06b1
    0x26e047b: mov    rdi,rbx
    0x26e047e: call   1e761b0 <GameCore::AI::GlobalAi::Get(GameCore::Game::IInstance const*)@plt>
    0x26e0483: mov    rdi,rax
    0x26e0486: call   1eb0d80 <GameCore::AI::GlobalAi::IsInitialized() const@plt>
    0x26e048b: test   al,al
    0x26e048d: je     26e06b1
    0x26e0493: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x26e0498: mov    rdi,rax
    0x26e049b: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x26e04a0: mov    rbx,rax
    0x26e04a3: mov    rax,QWORD PTR [rbx]
    0x26e04a6: lea    rsi,[rip+0x824f9b]        # 2f05448 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x78>
    0x26e04ad: mov    edx,0xffffffff
    0x26e04b2: mov    rdi,rbx
    0x26e04b5: call   QWORD PTR [rax+0x18]
    0x26e04b8: mov    rdi,QWORD PTR [rbp+0x3c0]
    0x26e04bf: mov    QWORD PTR [rbp+0x3c0],rax
    0x26e04c6: test   rdi,rdi
    0x26e04c9: je     26e04d0
    0x26e04cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e04d0: mov    rax,QWORD PTR [rbx]
    0x26e04d3: lea    rsi,[rip+0x824ffa]        # 2f054d4 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x104>
    0x26e04da: mov    edx,0xffffffff
    0x26e04df: mov    rdi,rbx
    0x26e04e2: call   QWORD PTR [rax+0x18]
    0x26e04e5: mov    rdi,QWORD PTR [rbp+0x3c8]
    0x26e04ec: mov    QWORD PTR [rbp+0x3c8],rax
    0x26e04f3: test   rdi,rdi
    0x26e04f6: je     26e04fd
    0x26e04f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e04fd: mov    rax,QWORD PTR [rbx]
    0x26e0500: lea    rsi,[rip+0x825094]        # 2f0559b <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x1cb>
    0x26e0507: mov    edx,0xffffffff
    0x26e050c: mov    rdi,rbx
    0x26e050f: call   QWORD PTR [rax+0x18]
    0x26e0512: mov    rdi,QWORD PTR [rbp+0x3d0]
    0x26e0519: mov    QWORD PTR [rsp+0x20],rbp
    0x26e051e: mov    QWORD PTR [rbp+0x3d0],rax
    0x26e0525: test   rdi,rdi
    0x26e0528: je     26e052f
    0x26e052a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e052f: call   1e891d0 <GameCore::Definitions::GetBehaviorTreeDefinitions()@plt>
    0x26e0534: mov    r14,rax
    0x26e0537: mov    rdi,r14
    0x26e053a: call   1f9c8c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::GetCount() const@plt>
    0x26e053f: mov    ebx,eax
    0x26e0541: mov    r12d,ebx
    0x26e0544: imul   rbp,r12,0x3a8
    0x26e054b: add    rbp,0x8
    0x26e054f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x26e0554: lea    rdx,[rip+0x824e9a]        # 2f053f5 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x25>
    0x26e055b: mov    ecx,0x3c
    0x26e0560: mov    r8d,0x33
    0x26e0566: xor    r9d,r9d
    0x26e0569: mov    rdi,rbp
    0x26e056c: mov    DWORD PTR [rsp+0x18],eax
    0x26e0570: mov    esi,eax
    0x26e0572: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x26e0577: mov    r13,rax
    0x26e057a: mov    QWORD PTR [r13+0x0],r12
    0x26e057e: test   ebx,ebx
    0x26e0580: je     26e05be
    0x26e0582: lea    rbx,[r13-0x3a0]
    0x26e0589: imul   r15,r12,0xfffffffffffffc58
    0x26e0590: xor    r12d,r12d
    0x26e0593: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e05a0: lea    rbp,[rbx+0x3a8]
    0x26e05a7: mov    rdi,rbp
    0x26e05aa: call   1e53b00 <GameCore::AI::BehaviorTree::BehaviorTree::BehaviorTree()@plt>
    0x26e05af: add    r12,0xfffffffffffffc58
    0x26e05b6: mov    rbx,rbp
    0x26e05b9: cmp    r15,r12
    0x26e05bc: jne    26e05a0
    0x26e05be: add    r13,0x8
    0x26e05c2: mov    rax,QWORD PTR [rsp+0x20]
    0x26e05c7: mov    QWORD PTR [rax+0x18],r13
    0x26e05cb: mov    r13,rax
    0x26e05ce: mov    rdi,r14
    0x26e05d1: call   1eb6c60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::begin() const@plt>
    0x26e05d6: mov    rdi,r14
    0x26e05d9: mov    r14,rax
    0x26e05dc: call   1e87ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::end() const@plt>
    0x26e05e1: mov    QWORD PTR [rsp+0x18],rax
    0x26e05e6: cmp    r14,rax
    0x26e05e9: je     26e06b1
    0x26e05ef: lea    rax,[r13+0x20]
    0x26e05f3: mov    QWORD PTR [rsp+0x30],rax
    0x26e05f8: lea    r15,[rsp+0x28]
    0x26e05fd: lea    rbx,[rsp+0x40]
    0x26e0602: lea    r12,[rsp+0x38]
    0x26e0607: nop    WORD PTR [rax+rax*1+0x0]
    0x26e0610: mov    rbp,r15
    0x26e0613: mov    r15,QWORD PTR [r13+0x18]
    0x26e0617: mov    rdi,QWORD PTR [r14]
    0x26e061a: call   1e5f670 <GameCore::Definition::BehaviorTree::GetCollectionIndex() const@plt>
    0x26e061f: mov    r13d,eax
    0x26e0622: mov    rdi,QWORD PTR [r14]
    0x26e0625: call   1ee8560 <GameCore::Definition::BehaviorTree::GetTreeName() const@plt>
    0x26e062a: mov    rdi,rbp
    0x26e062d: mov    rsi,rax
    0x26e0630: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26e0635: mov    rdi,rbx
    0x26e0638: lea    rsi,[rip+0x8250e2]        # 2f05721 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x351>
    0x26e063f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26e0644: mov    rdi,r12
    0x26e0647: lea    rsi,[rip+0x71c704]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26e064e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26e0653: mov    eax,r13d
    0x26e0656: imul   rax,rax,0x3a8
    0x26e065d: add    r15,rax
    0x26e0660: xorps  xmm0,xmm0
    0x26e0663: movups XMMWORD PTR [rsp],xmm0
    0x26e0667: mov    r13,QWORD PTR [rsp+0x20]
    0x26e066c: mov    rdi,r13
    0x26e066f: mov    rsi,r15
    0x26e0672: lea    r15,[rsp+0x28]
    0x26e0677: mov    rdx,r15
    0x26e067a: mov    rcx,rbx
    0x26e067d: mov    r8,r12
    0x26e0680: mov    r9,QWORD PTR [rsp+0x30]
    0x26e0685: call   1f58cb0 <GameCore::AI::BehaviorTree::Factory::CreateBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&, char const*, char const*)@plt>
    0x26e068a: mov    rdi,r12
    0x26e068d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e0692: mov    rdi,rbx
    0x26e0695: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e069a: mov    rdi,r15
    0x26e069d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e06a2: add    r14,0x8
    0x26e06a6: cmp    QWORD PTR [rsp+0x18],r14
    0x26e06ab: jne    26e0610
    0x26e06b1: add    rsp,0x48
    0x26e06b5: pop    rbx
    0x26e06b6: pop    r12
    0x26e06b8: pop    r13
    0x26e06ba: pop    r14
    0x26e06bc: pop    r15
    0x26e06be: pop    rbp
    0x26e06bf: ret
    0x26e06c0: mov    r14,rax
    0x26e06c3: lea    rdi,[rsp+0x38]
    0x26e06c8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e06cd: jmp    26e06d2
    0x26e06cf: mov    r14,rax
    0x26e06d2: lea    rdi,[rsp+0x40]
    0x26e06d7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e06dc: jmp    26e06e1
    0x26e06de: mov    r14,rax
    0x26e06e1: lea    rdi,[rsp+0x28]
    0x26e06e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e06eb: mov    rdi,r14
    0x26e06ee: call   1f76d40 <_Unwind_Resume@plt>
    0x26e06f3: mov    r14,rax
    0x26e06f6: test   r12,r12
    0x26e06f9: je     26e0718
    0x26e06fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e0700: mov    rdi,rbx
    0x26e0703: call   1e32700 <GameCore::AI::BehaviorTree::BehaviorTree::~BehaviorTree()@plt>
    0x26e0708: add    rbx,0xfffffffffffffc58
    0x26e070f: add    r12,0x3a8
    0x26e0716: jne    26e0700
    0x26e0718: lea    rdx,[rip+0x824cd6]        # 2f053f5 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x25>
    0x26e071f: mov    ecx,0x3c
    0x26e0724: mov    r8d,0x33
    0x26e072a: xor    r9d,r9d
    0x26e072d: mov    rdi,r13
    0x26e0730: mov    esi,DWORD PTR [rsp+0x18]
    0x26e0734: call   1fa3930 <operator delete[](void*, int, char const*, int, int, int)@plt>
    0x26e0739: mov    rdi,r14
    0x26e073c: call   1f76d40 <_Unwind_Resume@plt>
    */
    Reset();
    if (!pkParent || !GlobalAi::IsInstanced(pkParent) || !GlobalAi::Get(pkParent).IsInitialized()) return;
    loadPrototypes();
}

// The simulator registry owns a concrete Game::Instance without the native
// IInstance base. Only initialize the component belonging to that active game.
void Factory::Initialize() {
    if (!Context::Globals::GetGame() || &Factory::Get() != this)
        throw std::logic_error("behavior tree factory belongs to another game");
    Reset();
    if (GlobalAi::IsInstanced() && GlobalAi::Get().IsInitialized()) loadPrototypes();
}

namespace {
struct UnsupportedTreeNode {};
void validateField(const Factory::FactoryNodeData& data, NodeDefinition& definition);
}

void Factory::loadPrototypes() {
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return;
    auto* db = Context::Globals::GetGameplayDatabase();
    if (!db) return;
    // The simulator permits reloading a catalog on the same factory. Discard
    // tag indices along with the prototype slots they refer to.
    m_prototypeManager.EditBlackboard().Clear();
    InitializeBehaviorTreeNodeIndices();
    m_treeCountQuery.reset(db->Query(
        "SELECT COUNT(*) AS NumberOfNodes FROM BehaviorTreeNodes BTN INNER JOIN BehaviorTrees BT "
        "ON BT.TreeName = BTN.TreeName WHERE BT.TreeName = ?", -1));
    m_treeNodesQuery.reset(db->Query(
        "SELECT BTN.NodeId, BTN.JumpTo, ND.NodeType, ND.ShapeId, BTN.TreeName FROM BehaviorTreeNodes BTN "
        "INNER JOIN NodeDefinitions ND ON BTN.NodeType = ND.NodeType WHERE BTN.TreeName = ? ORDER BY BTN.NodeId", -1));
    m_treeNodeDataQuery.reset(db->Query(
        "SELECT TD.DefnId, DT.DataId, TD.Tag, TD.DefaultData FROM TreeData TD "
        "INNER JOIN BehaviorTreeNodes BTN ON BTN.NodeId = TD.NodeId AND BTN.TreeName = TD.TreeName "
        "INNER JOIN NodeDataDefinitions NDD ON NDD.DefnId = TD.DefnId AND NDD.NodeType = BTN.NodeType "
        "INNER JOIN DataTypes DT ON DT.TypeName = NDD.DataType WHERE TD.NodeId = ? AND TD.TreeName = ? "
        "AND TD.ParentTag IS NULL ORDER BY TD.DefnId", -1));
    if (!m_treeCountQuery || !m_treeNodesQuery || !m_treeNodeDataQuery) return;
    definitions = &Definitions::GetBehaviorTreeDefinitions();
    m_protoypeBehaviorTrees = std::make_unique<BehaviorTree[]>(definitions->GetCount());
    for (const auto& row : *definitions) {
        const auto index = row->GetCollectionIndex();
        if (index >= definitions->GetCount()) throw std::out_of_range("behavior tree prototype");
        auto& tree = m_protoypeBehaviorTrees[index];
        try {
            CreateBehaviorTree(tree, row->GetTreeName(), "PROTOTYPE TREE", "", m_prototypeManager, nullptr, nullptr);
        } catch (const UnsupportedTreeNode&) {
            // Never publish a truncated sequence or a wrongly typed union arm.
            m_treeNodeDataQuery->Reset();
            m_treeNodesQuery->Reset();
            tree.Uninitialize();
        }
    }
}

// Linux XP2 RVA 0x26e0750
void Factory::CreateBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & tree, const String::Basic & treeName, const String::Basic & ownerName, const String::Basic & parentTreeName, GameCore::AI::BehaviorTree::Manager & treeManager, const char * parentTag, const char * dataTag) {
    /* XP2 assembly
    0x26e0750: push   rbp
    0x26e0751: push   r15
    0x26e0753: push   r14
    0x26e0755: push   r13
    0x26e0757: push   r12
    0x26e0759: push   rbx
    0x26e075a: sub    rsp,0x88
    0x26e0761: mov    QWORD PTR [rsp+0x40],r9
    0x26e0766: mov    r14,r8
    0x26e0769: mov    r12,rcx
    0x26e076c: mov    r15,rdx
    0x26e076f: mov    QWORD PTR [rsp+0x8],rsi
    0x26e0774: mov    rbx,rdi
    0x26e0777: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x26e077c: mov    rdi,rax
    0x26e077f: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x26e0784: mov    QWORD PTR [rsp+0x30],rbx
    0x26e0789: mov    rbp,QWORD PTR [rbx+0x3c0]
    0x26e0790: test   rbp,rbp
    0x26e0793: je     26e0cd2
    0x26e0799: mov    rax,QWORD PTR [rbp+0x0]
    0x26e079d: mov    rdi,rbp
    0x26e07a0: call   QWORD PTR [rax+0x38]
    0x26e07a3: mov    rax,QWORD PTR [rbp+0x0]
    0x26e07a7: mov    rbx,QWORD PTR [rax+0x90]
    0x26e07ae: mov    rdi,r15
    0x26e07b1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e07b6: mov    esi,0x1
    0x26e07bb: mov    ecx,0xffffffff
    0x26e07c0: mov    rdi,rbp
    0x26e07c3: mov    rdx,rax
    0x26e07c6: call   rbx
    0x26e07c8: mov    rax,QWORD PTR [rbp+0x0]
    0x26e07cc: mov    rdi,rbp
    0x26e07cf: call   QWORD PTR [rax+0x20]
    0x26e07d2: mov    rax,QWORD PTR [rbp+0x0]
    0x26e07d6: xor    esi,esi
    0x26e07d8: mov    rdi,rbp
    0x26e07db: call   QWORD PTR [rax+0xf8]
    0x26e07e1: mov    r13d,eax
    0x26e07e4: mov    rax,QWORD PTR [rbp+0x0]
    0x26e07e8: mov    rdi,rbp
    0x26e07eb: call   QWORD PTR [rax+0x38]
    0x26e07ee: test   r13d,r13d
    0x26e07f1: jle    26e0cd2
    0x26e07f7: mov    rax,QWORD PTR [rsp+0x30]
    0x26e07fc: mov    rbp,QWORD PTR [rax+0x3c8]
    0x26e0803: test   rbp,rbp
    0x26e0806: je     26e0cd2
    0x26e080c: mov    rax,QWORD PTR [rbp+0x0]
    0x26e0810: mov    rdi,rbp
    0x26e0813: call   QWORD PTR [rax+0x38]
    0x26e0816: mov    rax,QWORD PTR [rbp+0x0]
    0x26e081a: mov    rbx,QWORD PTR [rax+0x90]
    0x26e0821: mov    rdi,r15
    0x26e0824: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e0829: mov    esi,0x1
    0x26e082e: mov    ecx,0xffffffff
    0x26e0833: mov    QWORD PTR [rsp+0x28],rbp
    0x26e0838: mov    rdi,rbp
    0x26e083b: mov    rdx,rax
    0x26e083e: call   rbx
    0x26e0840: mov    ecx,0x1
    0x26e0845: mov    rbx,QWORD PTR [rsp+0x8]
    0x26e084a: mov    rdi,rbx
    0x26e084d: mov    esi,r13d
    0x26e0850: mov    rdx,QWORD PTR [rsp+0x40]
    0x26e0855: call   1e81b50 <GameCore::AI::BehaviorTree::BehaviorTree::Initialize(unsigned int, GameCore::AI::BehaviorTree::Manager&, bool)@plt>
    0x26e085a: lea    rdi,[rbx+0x248]
    0x26e0861: mov    rsi,r12
    0x26e0864: call   1f90270 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e0869: mov    rdi,r14
    0x26e086c: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e0871: lea    rbp,[rbx+0x260]
    0x26e0878: test   rax,rax
    0x26e087b: je     26e08ba
    0x26e087d: mov    rdi,rbp
    0x26e0880: call   1f45bf0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0885: mov    rdi,rax
    0x26e0888: mov    rsi,r14
    0x26e088b: call   1fada10 <bool const String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Assign<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e0890: mov    rdi,rbp
    0x26e0893: call   1f45bf0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0898: mov    esi,0x3a
    0x26e089d: mov    rdi,rax
    0x26e08a0: call   1f55170 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char)@plt>
    0x26e08a5: mov    rdi,rbp
    0x26e08a8: call   1f45bf0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e08ad: mov    rdi,rax
    0x26e08b0: mov    rsi,r15
    0x26e08b3: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e08b8: jmp    26e08c5
    0x26e08ba: mov    rdi,rbp
    0x26e08bd: mov    rsi,r15
    0x26e08c0: call   1f90270 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e08c5: movsxd rax,r13d
    0x26e08c8: mov    ecx,0x4
    0x26e08cd: mul    rcx
    0x26e08d0: mov    rbp,0xffffffffffffffff
    0x26e08d7: cmovno rbp,rax
    0x26e08db: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x26e08e0: lea    r14,[rip+0x824b0e]        # 2f053f5 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x25>
    0x26e08e7: xor    r12d,r12d
    0x26e08ea: mov    ecx,0x17d
    0x26e08ef: mov    r8d,0x33
    0x26e08f5: xor    r9d,r9d
    0x26e08f8: mov    rdi,rbp
    0x26e08fb: mov    esi,eax
    0x26e08fd: mov    rdx,r14
    0x26e0900: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x26e0905: mov    QWORD PTR [rsp+0x10],rax
    0x26e090a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x26e090f: mov    ecx,0x17e
    0x26e0914: mov    r8d,0x33
    0x26e091a: xor    r9d,r9d
    0x26e091d: mov    rdi,rbp
    0x26e0920: mov    esi,eax
    0x26e0922: mov    rdx,r14
    0x26e0925: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x26e092a: mov    QWORD PTR [rsp],rax
    0x26e092e: mov    r14,QWORD PTR [rsp+0x28]
    0x26e0933: mov    rax,QWORD PTR [r14]
    0x26e0936: mov    rdi,r14
    0x26e0939: call   QWORD PTR [rax+0x20]
    0x26e093c: mov    r13d,0x0
    0x26e0942: test   al,al
    0x26e0944: je     26e0c0d
    0x26e094a: mov    rax,QWORD PTR [rsp+0x8]
    0x26e094f: lea    r15,[rax+0xd8]
    0x26e0956: lea    rcx,[rax+0x100]
    0x26e095d: mov    QWORD PTR [rsp+0x60],rcx
    0x26e0962: lea    rax,[rax+0xb0]
    0x26e0969: mov    QWORD PTR [rsp+0x38],rax
    0x26e096e: xor    ebp,ebp
    0x26e0970: lea    rax,[rsp+0x48]
    0x26e0975: xor    r13d,r13d
    0x26e0978: xor    r12d,r12d
    0x26e097b: mov    QWORD PTR [rsp+0x18],r13
    0x26e0980: mov    rdi,rax
    0x26e0983: mov    rsi,r14
    0x26e0986: call   1eee090 <GameCore::AI::BehaviorTree::Factory::FactoryNodeDefinition::FactoryNodeDefinition(Database::IDatabaseQuery1*)@plt>
    0x26e098b: test   ebp,ebp
    0x26e098d: jle    26e0a03
    0x26e098f: mov    r14d,DWORD PTR [rsp+0x48]
    0x26e0994: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e09a0: cmp    r14d,ebp
    0x26e09a3: jl     26e0a03
    0x26e09a5: mov    rdi,r15
    0x26e09a8: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e09ad: mov    ebp,r12d
    0x26e09b0: mov    rdi,rax
    0x26e09b3: mov    rsi,rbp
    0x26e09b6: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e09bb: mov    rcx,QWORD PTR [rsp+0x18]
    0x26e09c0: mov    DWORD PTR [rax+0x4],ecx
    0x26e09c3: mov    rax,QWORD PTR [rsp]
    0x26e09c7: mov    ebx,DWORD PTR [rax+rbp*4]
    0x26e09ca: mov    rdi,r15
    0x26e09cd: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e09d2: mov    rdi,rax
    0x26e09d5: mov    rsi,rbp
    0x26e09d8: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e09dd: mov    DWORD PTR [rax+0xc],ebx
    0x26e09e0: mov    rdi,r15
    0x26e09e3: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e09e8: mov    rdi,rax
    0x26e09eb: mov    rsi,rbp
    0x26e09ee: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e09f3: mov    r12d,DWORD PTR [rax]
    0x26e09f6: mov    rax,QWORD PTR [rsp+0x10]
    0x26e09fb: mov    ebp,DWORD PTR [rax+r12*4]
    0x26e09ff: test   ebp,ebp
    0x26e0a01: jg     26e09a0
    0x26e0a03: mov    rdi,r15
    0x26e0a06: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0a0b: mov    rbx,QWORD PTR [rsp+0x18]
    0x26e0a10: mov    r13d,ebx
    0x26e0a13: mov    rdi,rax
    0x26e0a16: mov    rsi,r13
    0x26e0a19: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0a1e: mov    DWORD PTR [rax],r12d
    0x26e0a21: mov    eax,r12d
    0x26e0a24: mov    rcx,QWORD PTR [rsp]
    0x26e0a28: mov    DWORD PTR [rcx+rax*4],ebx
    0x26e0a2b: mov    eax,DWORD PTR [rsp+0x48]
    0x26e0a2f: mov    r14d,DWORD PTR [rsp+0x4c]
    0x26e0a34: mov    DWORD PTR [rsp+0x24],eax
    0x26e0a38: cmp    r14d,eax
    0x26e0a3b: jle    26e0a7b
    0x26e0a3d: lea    ebp,[rbx+0x1]
    0x26e0a40: mov    rdi,r15
    0x26e0a43: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0a48: mov    rdi,rax
    0x26e0a4b: mov    rsi,r13
    0x26e0a4e: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0a53: mov    DWORD PTR [rax+0x8],ebp
    0x26e0a56: mov    rdi,r15
    0x26e0a59: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0a5e: mov    rdi,rax
    0x26e0a61: mov    rsi,r13
    0x26e0a64: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0a69: mov    DWORD PTR [rax+0x10],ebp
    0x26e0a6c: mov    rax,QWORD PTR [rsp+0x10]
    0x26e0a71: mov    DWORD PTR [rax+r13*4],r14d
    0x26e0a75: mov    r12d,ebx
    0x26e0a78: mov    ebp,r14d
    0x26e0a7b: mov    rdi,QWORD PTR [rsp+0x60]
    0x26e0a80: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0a85: mov    rdi,rax
    0x26e0a88: mov    rsi,r13
    0x26e0a8b: call   1e67e00 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0a90: mov    DWORD PTR [rax],0x0
    0x26e0a96: mov    r14d,DWORD PTR [rsp+0x50]
    0x26e0a9b: mov    rbx,QWORD PTR [rsp+0x38]
    0x26e0aa0: mov    rdi,rbx
    0x26e0aa3: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0aa8: mov    rdi,rax
    0x26e0aab: mov    rsi,r13
    0x26e0aae: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0ab3: mov    DWORD PTR [rax+0x4],r14d
    0x26e0ab7: mov    r14d,DWORD PTR [rsp+0x54]
    0x26e0abc: mov    rdi,rbx
    0x26e0abf: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0ac4: mov    rdi,rax
    0x26e0ac7: mov    rsi,r13
    0x26e0aca: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0acf: mov    DWORD PTR [rax],r14d
    0x26e0ad2: mov    rdi,rbx
    0x26e0ad5: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0ada: mov    rdi,rax
    0x26e0add: mov    QWORD PTR [rsp+0x68],r13
    0x26e0ae2: mov    rsi,r13
    0x26e0ae5: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0aea: mov    DWORD PTR [rax+0xb0],0x0
    0x26e0af4: mov    rax,QWORD PTR [rsp+0x30]
    0x26e0af9: mov    r14,QWORD PTR [rax+0x3d0]
    0x26e0b00: mov    rax,QWORD PTR [r14]
    0x26e0b03: mov    rdi,r14
    0x26e0b06: call   QWORD PTR [rax+0x38]
    0x26e0b09: mov    rax,QWORD PTR [r14]
    0x26e0b0c: mov    esi,0x1
    0x26e0b11: mov    rdi,r14
    0x26e0b14: mov    edx,DWORD PTR [rsp+0x24]
    0x26e0b18: call   QWORD PTR [rax+0x68]
    0x26e0b1b: mov    rax,QWORD PTR [r14]
    0x26e0b1e: mov    rdx,QWORD PTR [rsp+0x58]
    0x26e0b23: mov    esi,0x2
    0x26e0b28: mov    ecx,0xffffffff
    0x26e0b2d: mov    rdi,r14
    0x26e0b30: call   QWORD PTR [rax+0x90]
    0x26e0b36: mov    rdx,QWORD PTR [rsp+0xc0]
    0x26e0b3e: test   rdx,rdx
    0x26e0b41: je     26e0b59
    0x26e0b43: mov    rax,QWORD PTR [r14]
    0x26e0b46: mov    esi,0x3
    0x26e0b4b: mov    ecx,0xffffffff
    0x26e0b50: mov    rdi,r14
    0x26e0b53: call   QWORD PTR [rax+0x90]
    0x26e0b59: mov    rax,QWORD PTR [r14]
    0x26e0b5c: mov    rdi,r14
    0x26e0b5f: call   QWORD PTR [rax+0x20]
    0x26e0b62: test   al,al
    0x26e0b64: lea    rbx,[rsp+0x70]
    0x26e0b69: je     26e0be0
    0x26e0b6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e0b70: mov    rdi,rbx
    0x26e0b73: mov    rsi,r14
    0x26e0b76: call   1f76f30 <GameCore::AI::BehaviorTree::Factory::FactoryNodeData::FactoryNodeData(Database::IDatabaseQuery1*)@plt>
    0x26e0b7b: mov    rdi,QWORD PTR [rsp+0x38]
    0x26e0b80: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0b85: mov    rsi,QWORD PTR [rsp+0x68]
    0x26e0b8a: mov    rdi,rax
    0x26e0b8d: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0b92: mov    r13,rax
    0x26e0b95: mov    rdi,QWORD PTR [rsp+0x40]
    0x26e0b9a: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e0b9f: lea    rsi,[rsp+0x70]
    0x26e0ba4: mov    rdx,r13
    0x26e0ba7: mov    rcx,rax
    0x26e0baa: mov    r8,QWORD PTR [rsp+0xc8]
    0x26e0bb2: call   1e81520 <GameCore::AI::BehaviorTree::Factory::InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData&, GameCore::AI::BehaviorTree::NodeDefinition&, GameCore::AI::BehaviorTree::Blackboard&, char const*)@plt>
    0x26e0bb7: lea    rbx,[rsp+0x70]
    0x26e0bbc: mov    rdi,rbx
    0x26e0bbf: call   1f380c0 <GameCore::AI::BehaviorTree::Factory::FactoryNodeData::~FactoryNodeData()@plt>
    0x26e0bc4: mov    rax,QWORD PTR [r14]
    0x26e0bc7: mov    rdi,r14
    0x26e0bca: call   QWORD PTR [rax+0x20]
    0x26e0bcd: test   al,al
    0x26e0bcf: jne    26e0b70
    0x26e0bd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e0be0: mov    rax,QWORD PTR [r14]
    0x26e0be3: mov    rdi,r14
    0x26e0be6: call   QWORD PTR [rax+0x38]
    0x26e0be9: mov    r13,QWORD PTR [rsp+0x18]
    0x26e0bee: add    r13d,0x1
    0x26e0bf2: mov    r14,QWORD PTR [rsp+0x28]
    0x26e0bf7: mov    rax,QWORD PTR [r14]
    0x26e0bfa: mov    rdi,r14
    0x26e0bfd: call   QWORD PTR [rax+0x20]
    0x26e0c00: test   al,al
    0x26e0c02: lea    rax,[rsp+0x48]
    0x26e0c07: jne    26e097b
    0x26e0c0d: mov    rax,QWORD PTR [r14]
    0x26e0c10: mov    rdi,r14
    0x26e0c13: call   QWORD PTR [rax+0x38]
    0x26e0c16: mov    r14,QWORD PTR [rsp+0x8]
    0x26e0c1b: add    r14,0xd8
    0x26e0c22: mov    rdi,r14
    0x26e0c25: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0c2a: test   r12d,r12d
    0x26e0c2d: je     26e0c91
    0x26e0c2f: mov    r15,QWORD PTR [rsp]
    0x26e0c33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e0c40: mov    ebp,r12d
    0x26e0c43: mov    rdi,rax
    0x26e0c46: mov    rsi,rbp
    0x26e0c49: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0c4e: mov    DWORD PTR [rax+0x4],r13d
    0x26e0c52: mov    ebx,DWORD PTR [r15+rbp*4]
    0x26e0c56: mov    rdi,r14
    0x26e0c59: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0c5e: mov    rdi,rax
    0x26e0c61: mov    rsi,rbp
    0x26e0c64: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0c69: mov    DWORD PTR [rax+0xc],ebx
    0x26e0c6c: mov    rdi,r14
    0x26e0c6f: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0c74: mov    rdi,rax
    0x26e0c77: mov    rsi,rbp
    0x26e0c7a: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0c7f: mov    r12d,DWORD PTR [rax]
    0x26e0c82: mov    rdi,r14
    0x26e0c85: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0c8a: test   r12d,r12d
    0x26e0c8d: jne    26e0c40
    0x26e0c8f: jmp    26e0c95
    0x26e0c91: mov    r15,QWORD PTR [rsp]
    0x26e0c95: xor    esi,esi
    0x26e0c97: mov    rdi,rax
    0x26e0c9a: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0c9f: mov    DWORD PTR [rax+0x4],r13d
    0x26e0ca3: mov    ebx,DWORD PTR [r15]
    0x26e0ca6: mov    rdi,r14
    0x26e0ca9: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0cae: xor    esi,esi
    0x26e0cb0: mov    rdi,rax
    0x26e0cb3: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0cb8: mov    DWORD PTR [rax+0xc],ebx
    0x26e0cbb: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e0cc0: test   rdi,rdi
    0x26e0cc3: je     26e0cca
    0x26e0cc5: call   1ed8620 <operator delete[](void*)@plt>
    0x26e0cca: mov    rdi,r15
    0x26e0ccd: call   1ed8620 <operator delete[](void*)@plt>
    0x26e0cd2: add    rsp,0x88
    0x26e0cd9: pop    rbx
    0x26e0cda: pop    r12
    0x26e0cdc: pop    r13
    0x26e0cde: pop    r14
    0x26e0ce0: pop    r15
    0x26e0ce2: pop    rbp
    0x26e0ce3: ret
    0x26e0ce4: mov    rbx,rax
    0x26e0ce7: lea    rdi,[rsp+0x70]
    0x26e0cec: call   1f380c0 <GameCore::AI::BehaviorTree::Factory::FactoryNodeData::~FactoryNodeData()@plt>
    0x26e0cf1: mov    rdi,rbx
    0x26e0cf4: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!m_treeCountQuery) return;
    m_treeCountQuery->Reset();
    m_treeCountQuery->Bind(1, treeName.c_str(), false);
    const int count = m_treeCountQuery->Step() ? m_treeCountQuery->GetInt(0) : 0;
    m_treeCountQuery->Reset();
    if (count <= 0 || !m_treeNodesQuery) return;
    m_treeNodesQuery->Reset();
    m_treeNodesQuery->Bind(1, treeName.c_str(), true);
    tree.Initialize(count, treeManager, true);
    tree.m_ownerName = ownerName.c_str();
    tree.m_name = parentTreeName.c_str();
    if (parentTreeName.GetLength()) tree.m_name += ':';
    tree.m_name += treeName.c_str();

    // All prototypes share one tag table. Validate the complete tree before
    // publishing any tag, so a rejected row cannot free another tree's slot.
    std::vector<std::pair<unsigned, FactoryNodeData>> fields;
    // JumpTo is a database NodeId. Jump and LastChild are dense vector indices.
    std::vector<int> ends(count);
    std::vector<unsigned> last(count);
    unsigned parentIndex = 0, index = 0;
    auto closeParent = [&] {
        auto& state = tree.m_decisionStates[parentIndex];
        state.Jump = index;
        state.LastChild = last[parentIndex];
        parentIndex = state.Parent;
    };
    while (m_treeNodesQuery->Step()) {
        FactoryNodeDefinition row(m_treeNodesQuery.get());
        if (index >= unsigned(count) || row.NodeType < 0) throw UnsupportedTreeNode{};
        while (ends[parentIndex] > 0 && row.NodeId >= ends[parentIndex]) {
            if (!parentIndex) throw UnsupportedTreeNode{};
            closeParent();
        }
        auto& state = tree.m_decisionStates[index];
        state.Parent = parentIndex;
        last[parentIndex] = index;
        if (row.NodeJump > row.NodeId) {
            state.FirstChild = state.StartAt = index + 1;
            ends[index] = row.NodeJump;
            parentIndex = index;
        }
        tree.m_actionStates[index] = ACTION_STATE::BT_READY;
        auto& def = tree.m_definitions[index];
        const auto slot = std::ranges::find(nodeIndices, static_cast<NODE_TYPE>(row.NodeType));
        if (slot == nodeIndices.end()) throw UnsupportedTreeNode{};
        def.NodeType = static_cast<NODE_TYPE>(slot - nodeIndices.begin());
        def.NodeShape = static_cast<NODE_SHAPE>(row.NodeShape);
        def.NumSharedData = 0;
        using enum NODE_TYPE;
        switch (def.NodeType) {
        case NT_SEQUENCE: def.Data.value.emplace<SequenceNodeData>(); break;
        case NT_CONCURRENT: def.Data.value.emplace<ConcurrentNodeData>(); break;
        case NT_NOTIFY_OWNER: def.Data.value.emplace<NotifyOwnerData>(); break;
        case NT_BARBARIAN_SPAWN: def.Data.value.emplace<BarbarianSpawnRateData>(); break;
        case NT_DECODE_TRIGGER: def.Data.value.emplace<DecodeTriggerData>(); break;
        case NT_BARBARIAN_RAID: def.Data.value.emplace<BarbarianRaidingScoreData>(); break;
        case NT_DIFFICULTY_DECORATOR: def.Data.value.emplace<InDifficultyData>(); break;
        case NT_BARBARIAN_RECRUIT: def.Data.value.emplace<BarbarianRecruitData>(); break;
        case NT_OPERATION_PROTECT: def.Data.value.emplace<OperationProtectUnitsData>(); break;
        case NT_CONTRACT_DECORATOR: def.Data.value.emplace<ContractData>(); break;
        case NT_OPERATION_CHANGE_TARGET: def.Data.value.emplace<OperationChangeTargetData>(); break;
        case NT_OPERATION_IS_READY: break;
        case NT_FINDUNIT: def.Data.value.emplace<FindUnitsData>(); break;
        case NT_MOVEUNIT: def.Data.value.emplace<MoveUnitData>(); break;
        case NT_FIND_TARGETS: def.Data.value.emplace<FindTargetsData>(); break;
        case NT_UPGRADE_UNITS: def.Data.value.emplace<UpgradeUnitsData>(); break;
        case NT_LOCK_UNITS: def.Data.value.emplace<LockUnitsData>(); break;
        case NT_PURCHASE_PLOT: def.Data.value.emplace<PurchasePlotData>(); break;
        case NT_CANCEL_CONTRACT: def.Data.value.emplace<CancelContractData>(); break;
        case NT_PLAYER_ABILITY_DECORATOR: def.Data.value.emplace<HasPlayerAbilityData>(); break;
        case NT_BUILD_FROM_CITY: def.Data.value.emplace<BuildFromCityData>(); break;
        case NT_PROTECT_UNIT: def.Data.value.emplace<ProtectUnitData>(); break;
        case NT_ADDGOALTECH: def.Data.value.emplace<AddGoalTechData>(); break;
        case NT_BUILDIMPROVEMENT: def.Data.value.emplace<BuildImprovementData>(); break;
        case NT_BUILDPRODUCTION: def.Data.value.emplace<BuildProductionData>(); break;
        case NT_CHECK_PLOT: def.Data.value.emplace<CheckPlotData>(); break;
        case NT_CLEAR_PLOT: def.Data.value.emplace<ClearPlotData>(); break;
        case NT_RESERVE_PLOT: def.Data.value.emplace<ReservePlotData>(); break;
        case NT_IS_AT_WAR: def.Data.value.emplace<IsAtWarData>(); break;
        case NT_MAKE_FORMATION: def.Data.value.emplace<MakeFormationData>(); break;
        case NT_TURNLIMIT_DECORATOR: def.Data.value.emplace<TurnLimitData>(); break;
        case NT_RECRUIT_UNITS: def.Data.value.emplace<RecruitUnitsData>(); break;
        case NT_OPERATION_MOVE: def.Data.value.emplace<OperationMoveData>(); break;
        case NT_OPERATION_ATTACK:
        case NT_OPERATION_MOVE_ATTACK: def.Data.value.emplace<OperationAttackUnitsData>(); break;
        case NT_NAVAL_CHOOSE_TARGET: def.Data.value.emplace<NavalChooseTargetData>(); break;
        // The stock pillage row allocates an unused string in the generic shared slots.
        case NT_NAVAL_PILLAGE: def.Data.value.emplace<SharedData<const std::string>>(); break;
        case NT_OPERATION_PILLAGE: def.Data.value.emplace<OperationPillageData>(); break;
        case NT_PRIORITY: case NT_NOT: case NT_CITY_THREATENED:
        case NT_OPERATION_CITY_ATTACK: case NT_OPERATION_SIEGE_CITY: case NT_NAVAL_PATROL: break;
        default: throw UnsupportedTreeNode{};
        }

        m_treeNodeDataQuery->Reset();
        m_treeNodeDataQuery->Bind(1, row.NodeId);
        m_treeNodeDataQuery->Bind(2, row.TreeName, false);
        if (parentTag) m_treeNodeDataQuery->Bind(3, parentTag, false);
        while (m_treeNodeDataQuery->Step()) {
            auto& data = fields.emplace_back(index, m_treeNodeDataQuery.get()).second;
            validateField(data, def);
        }
        m_treeNodeDataQuery->Reset();
        ++index;
    }
    m_treeNodesQuery->Reset();
    if (index != unsigned(count)) throw UnsupportedTreeNode{};
    while (parentIndex) closeParent();
    closeParent();
    for (auto& [node, data] : fields)
        InitializeData(data, tree.m_definitions[node], treeManager.EditBlackboard(), dataTag);
}

// Linux XP2 RVA 0x26e0d00
void Factory::Uninitialize() {
    Reset();
}

// Linux XP2 RVA 0x26e0d10
void Factory::Reset() {
    m_treeCountQuery.reset();
    m_treeNodesQuery.reset();
    m_treeNodeDataQuery.reset();
    m_protoypeBehaviorTrees.reset();
    definitions = nullptr;
}

std::span<BehaviorTree> Factory::configure(const Definition::BehaviorTreeCollection& rows) {
    Reset();
    m_protoypeBehaviorTrees = std::make_unique<BehaviorTree[]>(rows.size());
    definitions = &rows;
    return {m_protoypeBehaviorTrees.get(), rows.size()};
}

namespace {
// Visit the SharedData members of the supported union arms in native slot order.
// Runtime counters following them are plain data, never handles.
template<class F>
void visitHandles(NodeData& node, F visit) {
    std::visit([&]<class T>(T& d) {
        if constexpr (std::is_same_v<T, ConcurrentNodeData>) {
            visit(d.MaxFailures);
            visit(d.ExitOnSuccess);
        } else if constexpr (std::is_same_v<T, ContractData>) {
            visit(d.Contract);
            visit(d.MultiContracts);
            visit(d.TurnsUntilRun);
            visit(d.BlockWhileRunning);
            visit(d.TurnsRemaining);
        } else if constexpr (std::is_same_v<T, DecodeTriggerData>) {
            visit(d.OutputUnits);
            visit(d.OutputBuildings);
            visit(d.OutputImprovements);
            visit(d.OutputDistricts);
            visit(d.OutputCity);
            visit(d.OutputLocation);
            visit(d.OutputTech);
            visit(d.OutputCivic);
            visit(d.OutputPresentValue);
        } else if constexpr (std::is_same_v<T, SequenceNodeData>) {
            visit(d.Looping);
        } else if constexpr (std::is_same_v<T, InDifficultyData>) {
            visit(d.LowEndDifficulty);
            visit(d.HighEndDifficulty);
            visit(d.ApplyToOpponent);
            visit(d.FailIfOutside);
        } else if constexpr (std::is_same_v<T, TurnLimitData>) {
            visit(d.TurnLimit);
            visit(d.FailAtLimit);
            visit(d.TurnLimitIsMinimum);
        } else if constexpr (std::is_same_v<T, IntervalData>) {
            visit(d.IntervalDuration);
        } else if constexpr (std::is_same_v<T, UpgradeUnitsData>) {
            visit(d.CanDelete);
        } else if constexpr (std::is_same_v<T, ProtectUnitData>) {
            visit(d.UnitList);
            visit(d.DamagePercentage);
        } else if constexpr (std::is_same_v<T, NavalChooseTargetData>) {
            visit(d.DomainString);
            visit(d.FailIfNoTarget);
        } else if constexpr (std::is_same_v<T, SharedData<const std::string>>) {
            visit(d);
        } else if constexpr (std::is_same_v<T, OperationPillageData>) {
            visit(d.PillageDistricts);
            visit(d.PillageImprovements);
            visit(d.GoodyHuts);
        } else if constexpr (std::is_same_v<T, OperationProtectUnitsData>) {
            visit(d.ProtectPercent);
            visit(d.ProtectOutsideRange);
        } else if constexpr (std::is_same_v<T, OperationAttackUnitsData>) {
            visit(d.NearbyUnits);
            visit(d.LineOfMarch);
            visit(d.AllowUnequalAttacks);
            visit(d.AlwaysRunning);
            visit(d.NearTarget);
        } else if constexpr (std::is_same_v<T, OperationMoveData>) {
            visit(d.MovePosition);
            visit(d.NearestUnit);
            visit(d.IgnoreNewRecruits);
            visit(d.InterUnitDistance);
            visit(d.LeaderUnitTag);
            visit(d.AlwaysRunning);
            visit(d.CanExplore);
        } else if constexpr (std::is_same_v<T, MoveUnitData>) {
            visit(d.UnitList);
            visit(d.Location);
            visit(d.Release);
            visit(d.AllowDanger);
            visit(d.Range);
        } else if constexpr (std::is_same_v<T, LockUnitsData>) {
            visit(d.Lock);
            visit(d.SendReadySignal);
        } else if constexpr (std::is_same_v<T, PurchasePlotData>) {
            visit(d.ActualCity);
            visit(d.Position);
            visit(d.Contract);
        } else if constexpr (std::is_same_v<T, CancelContractData>) {
            visit(d.ContractId);
        } else if constexpr (std::is_same_v<T, HasPlayerAbilityData>) {
            visit(d.FailIfNone);
            visit(d.BuildersMakeWonders);
            visit(d.BuildersMakeDistricts);
        } else if constexpr (std::is_same_v<T, AddGoalTechData>) {
            visit(d.GoalUnits);
            visit(d.GoalBuildings);
            visit(d.GoalImprovements);
            visit(d.GoalPlot);
            visit(d.GoalTechs);
            visit(d.PassAll);
            visit(d.GoalCivics);
            visit(d.ContractIds);
            visit(d.PresentValue);
        } else if constexpr (std::is_same_v<T, BuildImprovementData>) {
            visit(d.WorkerList);
            visit(d.ImprovementLocation);
            visit(d.ImprovementList);
            visit(d.Release);
            visit(d.BuilderLocation);
        } else if constexpr (std::is_same_v<T, BuildProductionData>) {
            visit(d.Location);
            visit(d.Release);
        } else if constexpr (std::is_same_v<T, CheckPlotData>) {
            visit(d.PlotToCheck);
            visit(d.DistrictToCheck);
            visit(d.BuildingsToCheck);
            visit(d.ImprovementsToCheck);
            visit(d.HarvestResource);
            visit(d.BuilderList);
            visit(d.PlotToMove);
        } else if constexpr (std::is_same_v<T, ClearPlotData>) {
            visit(d.BuilderUnit);
            visit(d.ReleaseWhenDone);
            visit(d.PlotToClear);
            visit(d.ResourceHarvesting);
        } else if constexpr (std::is_same_v<T, ReservePlotData>) {
            visit(d.PlotToCheck);
            visit(d.ActualCity);
            visit(d.ReservationValue);
            visit(d.ReservationTag);
        } else if constexpr (std::is_same_v<T, IsAtWarData>) {
            visit(d.MinimumNeeded);
            visit(d.IncludeBarbarians);
            visit(d.WithOperationTarget);
            visit(d.SkipMinors);
        } else if constexpr (std::is_same_v<T, MakeFormationData>) {
            visit(d.DestroyFormation);
            visit(d.CombatUnitTag);
            visit(d.CivilianUnitTag);
            visit(d.SupportUnitTag);
            visit(d.NavalUnitTag);
        } else if constexpr (std::is_same_v<T, NotifyOwnerData>) {
            visit(d.ExtraData);
        } else if constexpr (std::is_same_v<T, FindTargetsData>) {
            visit(d.NearestOwnedCity);
            visit(d.District);
            visit(d.Buildings);
            visit(d.ContractValue);
        } else if constexpr (std::is_same_v<T, FindUnitsData>) {
            visit(d.NeededUnits);
            visit(d.GoalLocation);
            visit(d.LocatedUnits);
            visit(d.UpgradeableUnits);
            visit(d.UnitTypeName);
        } else if constexpr (std::is_same_v<T, OperationChangeTargetData>) {
            visit(d.StrengthWithBackup);
            visit(d.StrengthForFailure);
            visit(d.FailOnInvalid);
            visit(d.RequiredAiTag);
            visit(d.AlwaysSwap);
        } else if constexpr (std::is_same_v<T, BuildFromCityData>) {
            visit(d.DesiredUnits);
            visit(d.DesiredBuildings);
            visit(d.RequiredCity);
            visit(d.ReleaseUnitWhenBuilt);
            visit(d.ContractId);
            visit(d.ContractPriority);
            visit(d.DesiredDistricts);
            visit(d.DesiredLocation);
            visit(d.PresentValue);
        } else if constexpr (std::is_same_v<T, RecruitUnitsData>) {
            visit(d.OperationInProgress);
            visit(d.UnitContract);
            visit(d.AllowedRange);
            visit(d.AllowCreation);
            visit(d.RecruitValue);
            visit(d.TimeLimit);
            visit(d.AllowStealing);
            visit(d.AllowLevying);
        } else if constexpr (std::is_same_v<T, BarbarianRecruitData>) {
            visit(d.TribeNumber);
            visit(d.NumMelee);
            visit(d.NumRanged);
            visit(d.NumSiege);
            visit(d.NumSupport);
            visit(d.RaidingParty);
        } else if constexpr (std::is_same_v<T, BarbarianSpawnRateData>) {
            visit(d.TribeNumber);
            visit(d.NewRate);
            visit(d.RaidingForce);
        } else if constexpr (std::is_same_v<T, BarbarianRaidingScoreData>) {
            visit(d.TribeNumber);
            visit(d.NeededScore);
            visit(d.SignalAtStart);
        } else static_assert(std::is_same_v<T, std::monostate>);
    }, node.value);
}

template<class T>
constexpr DataTypes fieldKind() {
    using enum DataTypes;
    if constexpr (std::is_same_v<T, int>) return INT_DATA;
    else if constexpr (std::is_same_v<T, bool>) return BOOL_DATA;
    else if constexpr (std::is_same_v<T, std::string>) return STRING_DATA;
    else if constexpr (std::is_same_v<T, PlotCoord>) return MAP_POINT_DATA;
    else if constexpr (std::is_same_v<T, FixedPointT<8>>) return FIXED_POINT_DATA;
    else if constexpr (std::is_same_v<T, PriorityList<UnitTypes>>) return UNIT_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<TechTypes>>) return TECH_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<BuildingTypes>>) return BUILDING_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<ImprovementTypes>>) return IMPROVEMENT_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<unsigned>>) return ID_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<DistrictTypes>>) return DISTRICT_LIST;
    else {
        static_assert(std::is_same_v<T, PriorityList<CivicTypes>>);
        return CIVICS_LIST;
    }
}

bool skipField(const Factory::FactoryNodeData& data) {
    return data.Tag == "Unused" || (!data.Tag.GetLength() && !data.Default.GetLength()) ||
           data.Type < 0 || data.Type >= dataTypeCount;
}

void validateField(const Factory::FactoryNodeData& data, NodeDefinition& definition) {
    if (skipField(data)) return;
    int slot = 0;
    bool matches = false;
    visitHandles(definition.Data, [&]<class T>(SharedData<T>&) {
        if (slot++ == data.Index) matches = data.Type == int(fieldKind<StoredValue<T>>());
    });
    if (!matches) throw UnsupportedTreeNode{};
}
} // namespace

// Linux XP2 RVA 0x26e0de0
void Factory::CopyBehaviorTree(BehaviorTree& newTree, const std::string& treeName, const std::string& ownerName, Manager& newTreeManager) const {
    /* XP2 assembly
    0x26e0de0: push   rbp
    0x26e0de1: push   r15
    0x26e0de3: push   r14
    0x26e0de5: push   r13
    0x26e0de7: push   r12
    0x26e0de9: push   rbx
    0x26e0dea: sub    rsp,0x178
    0x26e0df1: mov    QWORD PTR [rsp+0x8],r8
    0x26e0df6: mov    r14,rcx
    0x26e0df9: mov    r15,rdx
    0x26e0dfc: mov    QWORD PTR [rsp+0x28],rsi
    0x26e0e01: mov    QWORD PTR [rsp+0x10],rdi
    0x26e0e06: call   1e891d0 <GameCore::Definitions::GetBehaviorTreeDefinitions()@plt>
    0x26e0e0b: mov    r12,rax
    0x26e0e0e: mov    rdi,r15
    0x26e0e11: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e0e16: mov    rdi,rax
    0x26e0e19: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26e0e1e: mov    r13d,eax
    0x26e0e21: mov    rdi,r12
    0x26e0e24: call   1eb6c60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::begin() const@plt>
    0x26e0e29: mov    rbx,rax
    0x26e0e2c: mov    rdi,r12
    0x26e0e2f: call   1e87ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::end() const@plt>
    0x26e0e34: mov    rbp,rax
    0x26e0e37: mov    DWORD PTR [rsp+0x50],r13d
    0x26e0e3c: cmp    rbx,rbp
    0x26e0e3f: je     26e0e68
    0x26e0e41: lea    r13,[rsp+0x50]
    0x26e0e46: cs nop WORD PTR [rax+rax*1+0x0]
    0x26e0e50: mov    rsi,QWORD PTR [rbx]
    0x26e0e53: mov    rdi,r13
    0x26e0e56: call   26e20a0 <GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::$_0::operator()(GameCore::Definition::BehaviorTree const*) const>
    0x26e0e5b: test   al,al
    0x26e0e5d: jne    26e0e68
    0x26e0e5f: add    rbx,0x8
    0x26e0e63: cmp    rbp,rbx
    0x26e0e66: jne    26e0e50
    0x26e0e68: mov    rdi,r12
    0x26e0e6b: call   1e87ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::end() const@plt>
    0x26e0e70: cmp    rbx,rax
    0x26e0e73: je     26e1832
    0x26e0e79: mov    rax,QWORD PTR [rsp+0x10]
    0x26e0e7e: mov    r12,QWORD PTR [rax+0x18]
    0x26e0e82: mov    rdi,QWORD PTR [rbx]
    0x26e0e85: call   1e5f670 <GameCore::Definition::BehaviorTree::GetCollectionIndex() const@plt>
    0x26e0e8a: mov    eax,eax
    0x26e0e8c: imul   r13,rax,0x3a8
    0x26e0e93: mov    esi,DWORD PTR [r12+r13*1+0xa8]
    0x26e0e9b: xor    ebx,ebx
    0x26e0e9d: xor    ecx,ecx
    0x26e0e9f: mov    rbp,QWORD PTR [rsp+0x28]
    0x26e0ea4: mov    rdi,rbp
    0x26e0ea7: mov    rdx,QWORD PTR [rsp+0x8]
    0x26e0eac: call   1e81b50 <GameCore::AI::BehaviorTree::BehaviorTree::Initialize(unsigned int, GameCore::AI::BehaviorTree::Manager&, bool)@plt>
    0x26e0eb1: lea    rdi,[rbp+0x248]
    0x26e0eb8: mov    rsi,r14
    0x26e0ebb: call   1f90270 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e0ec0: lea    rdi,[rbp+0x260]
    0x26e0ec7: mov    rsi,r15
    0x26e0eca: call   1f90270 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e0ecf: lea    rdi,[rbp+0xd8]
    0x26e0ed6: lea    rsi,[r12+r13*1]
    0x26e0eda: add    rsi,0xe8
    0x26e0ee1: call   1e0bb90 <void CopyAssignment<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&, Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e0ee6: lea    rdi,[rbp+0x100]
    0x26e0eed: lea    rsi,[r12+r13*1]
    0x26e0ef1: add    rsi,0x110
    0x26e0ef8: call   1eb79a0 <void CopyAssignment<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&, Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e0efd: lea    rbp,[rsp+0x50]
    0x26e0f02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e0f10: mov    rdi,rbp
    0x26e0f13: call   26e18d0 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x26e0f18: add    rbx,0xffffffffffffffe8
    0x26e0f1c: add    rbp,0x18
    0x26e0f20: cmp    rbx,0xfffffffffffffee0
    0x26e0f27: jne    26e0f10
    0x26e0f29: mov    rdi,QWORD PTR [rsp+0x28]
    0x26e0f2e: add    rdi,0xb0
    0x26e0f35: lea    r14,[r12+r13*1]
    0x26e0f39: add    r14,0xc0
    0x26e0f40: mov    QWORD PTR [rsp+0x28],rdi
    0x26e0f45: mov    rsi,r14
    0x26e0f48: call   1eda4f0 <void CopyAssignment<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&, Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e0f4d: mov    rdi,r14
    0x26e0f50: call   1f5f8c0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e0f55: test   eax,eax
    0x26e0f57: je     26e1804
    0x26e0f5d: add    QWORD PTR [rsp+0x10],0x20
    0x26e0f63: xor    ebp,ebp
    0x26e0f65: mov    QWORD PTR [rsp+0x38],r14
    0x26e0f6a: mov    rdi,r14
    0x26e0f6d: mov    rsi,rbp
    0x26e0f70: call   1e71da0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26e0f75: mov    rbx,rax
    0x26e0f78: mov    rdi,QWORD PTR [rsp+0x28]
    0x26e0f7d: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26e0f82: mov    rdi,rax
    0x26e0f85: mov    QWORD PTR [rsp+0x40],rbp
    0x26e0f8a: mov    rsi,rbp
    0x26e0f8d: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e0f92: mov    QWORD PTR [rsp+0x20],rax
    0x26e0f97: add    rbx,0x8
    0x26e0f9b: xor    r13d,r13d
    0x26e0f9e: mov    rsi,rbx
    0x26e0fa1: mov    QWORD PTR [rsp+0x18],rsi
    0x26e0fa6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26e0fb0: mov    rax,r13
    0x26e0fb3: shl    rax,0x4
    0x26e0fb7: cmp    QWORD PTR [rsi+rax*1],0x0
    0x26e0fbc: je     26e17d5
    0x26e0fc2: movsxd r15,DWORD PTR [rsi+rax*1+0x8]
    0x26e0fc7: lea    rcx,[r15+r15*2]
    0x26e0fcb: lea    rbx,[rsp+rcx*8]
    0x26e0fcf: add    rbx,0x50
    0x26e0fd3: mov    ebp,DWORD PTR [rsi+rax*1+0xc]
    0x26e0fd7: mov    rdi,rbx
    0x26e0fda: call   26e1910 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x26e0fdf: mov    r14,rax
    0x26e0fe2: mov    QWORD PTR [rsp+0x48],rbx
    0x26e0fe7: mov    rdi,rbx
    0x26e0fea: call   26e1920 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x26e0fef: mov    r12,rax
    0x26e0ff2: mov    DWORD PTR [rsp+0x4],ebp
    0x26e0ff6: mov    DWORD PTR [rsp+0x30],ebp
    0x26e0ffa: cmp    r14,r12
    0x26e0ffd: je     26e1028
    0x26e0fff: lea    rbx,[rsp+0x30]
    0x26e1004: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e1010: mov    rdi,rbx
    0x26e1013: mov    rsi,r14
    0x26e1016: call   26e2140 <GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::$_1::operator()(GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup const&) const>
    0x26e101b: test   al,al
    0x26e101d: jne    26e1028
    0x26e101f: add    r14,0x8
    0x26e1023: cmp    r12,r14
    0x26e1026: jne    26e1010
    0x26e1028: cmp    r15d,0xb
    0x26e102c: mov    rsi,QWORD PTR [rsp+0x18]
    0x26e1031: ja     26e17d5
    0x26e1037: mov    eax,r15d
    0x26e103a: lea    rcx,[rip+0x82432f]        # 2f05370 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x140>
    0x26e1041: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26e1045: add    rax,rcx
    0x26e1048: jmp    rax
    0x26e104a: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e104f: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1054: mov    rdi,rax
    0x26e1057: mov    esi,r15d
    0x26e105a: call   1dfe710 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e105f: mov    rbp,rax
    0x26e1062: cmp    r14,r12
    0x26e1065: je     26e1266
    0x26e106b: mov    ebx,DWORD PTR [r14+0x4]
    0x26e106f: xor    r14d,r14d
    0x26e1072: jmp    26e12b2
    0x26e1077: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e107c: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1081: mov    rdi,rax
    0x26e1084: mov    esi,r15d
    0x26e1087: call   1e1c5b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e108c: mov    rbp,rax
    0x26e108f: cmp    r14,r12
    0x26e1092: je     26e12d3
    0x26e1098: mov    ebx,DWORD PTR [r14+0x4]
    0x26e109c: xor    r14d,r14d
    0x26e109f: jmp    26e131f
    0x26e10a4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e10a9: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e10ae: mov    rdi,rax
    0x26e10b1: mov    esi,r15d
    0x26e10b4: call   1e95470 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e10b9: mov    rbp,rax
    0x26e10bc: cmp    r14,r12
    0x26e10bf: je     26e1343
    0x26e10c5: mov    ebx,DWORD PTR [r14+0x4]
    0x26e10c9: xor    r14d,r14d
    0x26e10cc: jmp    26e138f
    0x26e10d1: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e10d6: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e10db: mov    rdi,rax
    0x26e10de: mov    esi,r15d
    0x26e10e1: call   1e6b8f0 <GameCore::AI::BehaviorTree::BlackboardVector<int>* GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e10e6: mov    rbp,rax
    0x26e10e9: cmp    r14,r12
    0x26e10ec: je     26e13b3
    0x26e10f2: mov    ebx,DWORD PTR [r14+0x4]
    0x26e10f6: xor    r14d,r14d
    0x26e10f9: jmp    26e13ff
    0x26e10fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1103: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1108: mov    rdi,rax
    0x26e110b: mov    esi,r15d
    0x26e110e: call   1ef0af0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>* GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1113: mov    rbp,rax
    0x26e1116: cmp    r14,r12
    0x26e1119: je     26e1423
    0x26e111f: mov    ebx,DWORD PTR [r14+0x4]
    0x26e1123: xor    r14d,r14d
    0x26e1126: jmp    26e146f
    0x26e112b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1130: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1135: mov    rdi,rax
    0x26e1138: mov    esi,r15d
    0x26e113b: call   1ec5960 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>* GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1140: mov    rbp,rax
    0x26e1143: cmp    r14,r12
    0x26e1146: je     26e1493
    0x26e114c: mov    ebx,DWORD PTR [r14+0x4]
    0x26e1150: xor    r14d,r14d
    0x26e1153: jmp    26e14df
    0x26e1158: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e115d: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1162: mov    rdi,rax
    0x26e1165: mov    esi,r15d
    0x26e1168: call   1eba060 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >* GameCore::AI::BehaviorTree::Blackboard::GetList<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e116d: mov    rbp,rax
    0x26e1170: cmp    r14,r12
    0x26e1173: je     26e1503
    0x26e1179: mov    ebx,DWORD PTR [r14+0x4]
    0x26e117d: xor    r14d,r14d
    0x26e1180: jmp    26e154f
    0x26e1185: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e118a: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e118f: mov    rdi,rax
    0x26e1192: mov    esi,r15d
    0x26e1195: call   1e19460 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e119a: mov    rbp,rax
    0x26e119d: cmp    r14,r12
    0x26e11a0: je     26e1573
    0x26e11a6: mov    ebx,DWORD PTR [r14+0x4]
    0x26e11aa: xor    r14d,r14d
    0x26e11ad: jmp    26e15bf
    0x26e11b2: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e11b7: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e11bc: mov    rdi,rax
    0x26e11bf: mov    esi,r15d
    0x26e11c2: call   1e472e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e11c7: mov    rbp,rax
    0x26e11ca: cmp    r14,r12
    0x26e11cd: je     26e15e3
    0x26e11d3: mov    ebx,DWORD PTR [r14+0x4]
    0x26e11d7: xor    r14d,r14d
    0x26e11da: jmp    26e162f
    0x26e11df: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e11e4: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e11e9: mov    rdi,rax
    0x26e11ec: mov    esi,r15d
    0x26e11ef: call   1edaf40 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >* GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8u> >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e11f4: mov    rbp,rax
    0x26e11f7: cmp    r14,r12
    0x26e11fa: je     26e1653
    0x26e1200: mov    ebx,DWORD PTR [r14+0x4]
    0x26e1204: xor    r14d,r14d
    0x26e1207: jmp    26e169f
    0x26e120c: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1211: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1216: mov    rdi,rax
    0x26e1219: mov    esi,r15d
    0x26e121c: call   1edc530 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1221: mov    rbp,rax
    0x26e1224: cmp    r14,r12
    0x26e1227: je     26e16c3
    0x26e122d: mov    ebx,DWORD PTR [r14+0x4]
    0x26e1231: xor    r14d,r14d
    0x26e1234: jmp    26e170f
    0x26e1239: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e123e: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1243: mov    rdi,rax
    0x26e1246: mov    esi,r15d
    0x26e1249: call   1e76840 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e124e: mov    rbp,rax
    0x26e1251: cmp    r14,r12
    0x26e1254: je     26e1730
    0x26e125a: mov    ebx,DWORD PTR [r14+0x4]
    0x26e125e: xor    r14d,r14d
    0x26e1261: jmp    26e177c
    0x26e1266: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e126b: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e1270: mov    rdi,rax
    0x26e1273: mov    esi,r15d
    0x26e1276: call   1e09f60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > > const* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e127b: mov    r14,rax
    0x26e127e: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1283: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1288: mov    rdi,rax
    0x26e128b: mov    esi,r15d
    0x26e128e: call   1dfe710 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1293: mov    rbx,rax
    0x26e1296: mov    rdi,r14
    0x26e1299: mov    esi,DWORD PTR [rsp+0x4]
    0x26e129d: call   1f20d70 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int) const@plt>
    0x26e12a2: mov    rdi,rbx
    0x26e12a5: mov    rsi,rax
    0x26e12a8: call   1f7ff60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e12ad: mov    ebx,eax
    0x26e12af: mov    r14b,0x1
    0x26e12b2: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e12b7: mov    esi,r13d
    0x26e12ba: call   1e5faa0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e12bf: xor    edx,edx
    0x26e12c1: mov    rdi,rax
    0x26e12c4: mov    rsi,rbp
    0x26e12c7: mov    ecx,ebx
    0x26e12c9: call   1e4e880 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e12ce: jmp    26e17a0
    0x26e12d3: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e12d8: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e12dd: mov    rdi,rax
    0x26e12e0: mov    esi,r15d
    0x26e12e3: call   1f90bb0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > > const* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e12e8: mov    r14,rax
    0x26e12eb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e12f0: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e12f5: mov    rdi,rax
    0x26e12f8: mov    esi,r15d
    0x26e12fb: call   1e1c5b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1300: mov    rbx,rax
    0x26e1303: mov    rdi,r14
    0x26e1306: mov    esi,DWORD PTR [rsp+0x4]
    0x26e130a: call   1f98b10 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int) const@plt>
    0x26e130f: mov    rdi,rbx
    0x26e1312: mov    rsi,rax
    0x26e1315: call   1e5b4e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e131a: mov    ebx,eax
    0x26e131c: mov    r14b,0x1
    0x26e131f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1324: mov    esi,r13d
    0x26e1327: call   1e365a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e132c: mov    edx,0x1
    0x26e1331: mov    rdi,rax
    0x26e1334: mov    rsi,rbp
    0x26e1337: mov    ecx,ebx
    0x26e1339: call   1eef990 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e133e: jmp    26e17a0
    0x26e1343: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e1348: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e134d: mov    rdi,rax
    0x26e1350: mov    esi,r15d
    0x26e1353: call   1e03da0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > > const* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e1358: mov    r14,rax
    0x26e135b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1360: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1365: mov    rdi,rax
    0x26e1368: mov    esi,r15d
    0x26e136b: call   1e95470 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1370: mov    rbx,rax
    0x26e1373: mov    rdi,r14
    0x26e1376: mov    esi,DWORD PTR [rsp+0x4]
    0x26e137a: call   1eb5cc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int) const@plt>
    0x26e137f: mov    rdi,rbx
    0x26e1382: mov    rsi,rax
    0x26e1385: call   1e6b660 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e138a: mov    ebx,eax
    0x26e138c: mov    r14b,0x1
    0x26e138f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1394: mov    esi,r13d
    0x26e1397: call   1f12ca0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e139c: mov    edx,0x2
    0x26e13a1: mov    rdi,rax
    0x26e13a4: mov    rsi,rbp
    0x26e13a7: mov    ecx,ebx
    0x26e13a9: call   1e28f20 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e13ae: jmp    26e17a0
    0x26e13b3: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e13b8: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e13bd: mov    rdi,rax
    0x26e13c0: mov    esi,r15d
    0x26e13c3: call   1ed19f0 <GameCore::AI::BehaviorTree::BlackboardVector<int> const* GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e13c8: mov    r14,rax
    0x26e13cb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e13d0: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e13d5: mov    rdi,rax
    0x26e13d8: mov    esi,r15d
    0x26e13db: call   1e6b8f0 <GameCore::AI::BehaviorTree::BlackboardVector<int>* GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e13e0: mov    rbx,rax
    0x26e13e3: mov    rdi,r14
    0x26e13e6: mov    esi,DWORD PTR [rsp+0x4]
    0x26e13ea: call   1e57ae0 <GameCore::AI::BehaviorTree::BlackboardVector<int>::operator[](int) const@plt>
    0x26e13ef: mov    rdi,rbx
    0x26e13f2: mov    rsi,rax
    0x26e13f5: call   1e18d30 <GameCore::AI::BehaviorTree::BlackboardVector<int>::emplace(int const&)@plt>
    0x26e13fa: mov    ebx,eax
    0x26e13fc: mov    r14b,0x1
    0x26e13ff: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1404: mov    esi,r13d
    0x26e1407: call   1f78f00 <GameCore::AI::BehaviorTree::SharedData<int>& GameCore::AI::BehaviorTree::NodeDefinition::Get<int>(unsigned int)@plt>
    0x26e140c: mov    edx,0x3
    0x26e1411: mov    rdi,rax
    0x26e1414: mov    rsi,rbp
    0x26e1417: mov    ecx,ebx
    0x26e1419: call   1e9f020 <GameCore::AI::BehaviorTree::SharedData<int>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<int>*, int, unsigned int)@plt>
    0x26e141e: jmp    26e17a0
    0x26e1423: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e1428: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e142d: mov    rdi,rax
    0x26e1430: mov    esi,r15d
    0x26e1433: call   1f52cf0 <GameCore::AI::BehaviorTree::BlackboardVector<bool> const* GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e1438: mov    r14,rax
    0x26e143b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1440: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1445: mov    rdi,rax
    0x26e1448: mov    esi,r15d
    0x26e144b: call   1ef0af0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>* GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1450: mov    rbx,rax
    0x26e1453: mov    rdi,r14
    0x26e1456: mov    esi,DWORD PTR [rsp+0x4]
    0x26e145a: call   1f66910 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::operator[](int) const@plt>
    0x26e145f: mov    rdi,rbx
    0x26e1462: mov    rsi,rax
    0x26e1465: call   1f7f320 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::emplace(bool const&)@plt>
    0x26e146a: mov    ebx,eax
    0x26e146c: mov    r14b,0x1
    0x26e146f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1474: mov    esi,r13d
    0x26e1477: call   1e19270 <GameCore::AI::BehaviorTree::SharedData<bool>& GameCore::AI::BehaviorTree::NodeDefinition::Get<bool>(unsigned int)@plt>
    0x26e147c: mov    edx,0x4
    0x26e1481: mov    rdi,rax
    0x26e1484: mov    rsi,rbp
    0x26e1487: mov    ecx,ebx
    0x26e1489: call   1ed1e60 <GameCore::AI::BehaviorTree::SharedData<bool>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<bool>*, int, unsigned int)@plt>
    0x26e148e: jmp    26e17a0
    0x26e1493: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e1498: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e149d: mov    rdi,rax
    0x26e14a0: mov    esi,r15d
    0x26e14a3: call   1e572b0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> const* GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e14a8: mov    r14,rax
    0x26e14ab: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e14b0: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e14b5: mov    rdi,rax
    0x26e14b8: mov    esi,r15d
    0x26e14bb: call   1ec5960 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>* GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e14c0: mov    rbx,rax
    0x26e14c3: mov    rdi,r14
    0x26e14c6: mov    esi,DWORD PTR [rsp+0x4]
    0x26e14ca: call   1e23dd0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::operator[](int) const@plt>
    0x26e14cf: mov    rdi,rbx
    0x26e14d2: mov    rsi,rax
    0x26e14d5: call   1f56610 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::emplace(GameCore::PlotCoord const&)@plt>
    0x26e14da: mov    ebx,eax
    0x26e14dc: mov    r14b,0x1
    0x26e14df: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e14e4: mov    esi,r13d
    0x26e14e7: call   1f28e90 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>& GameCore::AI::BehaviorTree::NodeDefinition::Get<GameCore::PlotCoord>(unsigned int)@plt>
    0x26e14ec: mov    edx,0x5
    0x26e14f1: mov    rdi,rax
    0x26e14f4: mov    rsi,rbp
    0x26e14f7: mov    ecx,ebx
    0x26e14f9: call   1ef0870 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>*, int, unsigned int)@plt>
    0x26e14fe: jmp    26e17a0
    0x26e1503: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e1508: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e150d: mov    rdi,rax
    0x26e1510: mov    esi,r15d
    0x26e1513: call   1f49230 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> > const* GameCore::AI::BehaviorTree::Blackboard::GetList<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e1518: mov    r14,rax
    0x26e151b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1520: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1525: mov    rdi,rax
    0x26e1528: mov    esi,r15d
    0x26e152b: call   1eba060 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >* GameCore::AI::BehaviorTree::Blackboard::GetList<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1530: mov    rbx,rax
    0x26e1533: mov    rdi,r14
    0x26e1536: mov    esi,DWORD PTR [rsp+0x4]
    0x26e153a: call   1f420d0 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator[](int) const@plt>
    0x26e153f: mov    rdi,rbx
    0x26e1542: mov    rsi,rax
    0x26e1545: call   1e64c70 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::emplace(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e154a: mov    ebx,eax
    0x26e154c: mov    r14b,0x1
    0x26e154f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1554: mov    esi,r13d
    0x26e1557: call   1e301e0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >& GameCore::AI::BehaviorTree::NodeDefinition::Get<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(unsigned int)@plt>
    0x26e155c: mov    edx,0x6
    0x26e1561: mov    rdi,rax
    0x26e1564: mov    rsi,rbp
    0x26e1567: mov    ecx,ebx
    0x26e1569: call   1e33b60 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >*, int, unsigned int)@plt>
    0x26e156e: jmp    26e17a0
    0x26e1573: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e1578: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e157d: mov    rdi,rax
    0x26e1580: mov    esi,r15d
    0x26e1583: call   1e4a2b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > > const* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e1588: mov    r14,rax
    0x26e158b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1590: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1595: mov    rdi,rax
    0x26e1598: mov    esi,r15d
    0x26e159b: call   1e19460 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e15a0: mov    rbx,rax
    0x26e15a3: mov    rdi,r14
    0x26e15a6: mov    esi,DWORD PTR [rsp+0x4]
    0x26e15aa: call   1ef3c30 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int) const@plt>
    0x26e15af: mov    rdi,rbx
    0x26e15b2: mov    rsi,rax
    0x26e15b5: call   1f8c900 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e15ba: mov    ebx,eax
    0x26e15bc: mov    r14b,0x1
    0x26e15bf: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e15c4: mov    esi,r13d
    0x26e15c7: call   1e3e190 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e15cc: mov    edx,0x7
    0x26e15d1: mov    rdi,rax
    0x26e15d4: mov    rsi,rbp
    0x26e15d7: mov    ecx,ebx
    0x26e15d9: call   1e890d0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e15de: jmp    26e17a0
    0x26e15e3: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e15e8: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e15ed: mov    rdi,rax
    0x26e15f0: mov    esi,r15d
    0x26e15f3: call   1eb57f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > > const* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e15f8: mov    r14,rax
    0x26e15fb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1600: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1605: mov    rdi,rax
    0x26e1608: mov    esi,r15d
    0x26e160b: call   1e472e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1610: mov    rbx,rax
    0x26e1613: mov    rdi,r14
    0x26e1616: mov    esi,DWORD PTR [rsp+0x4]
    0x26e161a: call   1f733f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int) const@plt>
    0x26e161f: mov    rdi,rbx
    0x26e1622: mov    rsi,rax
    0x26e1625: call   1f686f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e162a: mov    ebx,eax
    0x26e162c: mov    r14b,0x1
    0x26e162f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1634: mov    esi,r13d
    0x26e1637: call   1f5ce50 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e163c: mov    edx,0x8
    0x26e1641: mov    rdi,rax
    0x26e1644: mov    rsi,rbp
    0x26e1647: mov    ecx,ebx
    0x26e1649: call   1e28050 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e164e: jmp    26e17a0
    0x26e1653: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e1658: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e165d: mov    rdi,rax
    0x26e1660: mov    esi,r15d
    0x26e1663: call   1ea2520 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> > const* GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8u> >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e1668: mov    r14,rax
    0x26e166b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e1670: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1675: mov    rdi,rax
    0x26e1678: mov    esi,r15d
    0x26e167b: call   1edaf40 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >* GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8u> >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1680: mov    rbx,rax
    0x26e1683: mov    rdi,r14
    0x26e1686: mov    esi,DWORD PTR [rsp+0x4]
    0x26e168a: call   1e038f0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::operator[](int) const@plt>
    0x26e168f: mov    rdi,rbx
    0x26e1692: mov    rsi,rax
    0x26e1695: call   1f189e0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::emplace(FixedPointT<8u> const&)@plt>
    0x26e169a: mov    ebx,eax
    0x26e169c: mov    r14b,0x1
    0x26e169f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e16a4: mov    esi,r13d
    0x26e16a7: call   1ecedc0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> >& GameCore::AI::BehaviorTree::NodeDefinition::Get<FixedPointT<8u> >(unsigned int)@plt>
    0x26e16ac: mov    edx,0x9
    0x26e16b1: mov    rdi,rax
    0x26e16b4: mov    rsi,rbp
    0x26e16b7: mov    ecx,ebx
    0x26e16b9: call   1f73bb0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >*, int, unsigned int)@plt>
    0x26e16be: jmp    26e17a0
    0x26e16c3: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e16c8: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e16cd: mov    rdi,rax
    0x26e16d0: mov    esi,r15d
    0x26e16d3: call   1e5b180 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > > const* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e16d8: mov    r14,rax
    0x26e16db: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e16e0: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e16e5: mov    rdi,rax
    0x26e16e8: mov    esi,r15d
    0x26e16eb: call   1edc530 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e16f0: mov    rbx,rax
    0x26e16f3: mov    rdi,r14
    0x26e16f6: mov    esi,DWORD PTR [rsp+0x4]
    0x26e16fa: call   1f5cdb0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int) const@plt>
    0x26e16ff: mov    rdi,rbx
    0x26e1702: mov    rsi,rax
    0x26e1705: call   1efe2c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e170a: mov    ebx,eax
    0x26e170c: mov    r14b,0x1
    0x26e170f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1714: mov    esi,r13d
    0x26e1717: call   1f50800 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e171c: mov    edx,0xa
    0x26e1721: mov    rdi,rax
    0x26e1724: mov    rsi,rbp
    0x26e1727: mov    ecx,ebx
    0x26e1729: call   1e908b0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e172e: jmp    26e17a0
    0x26e1730: mov    rdi,QWORD PTR [rsp+0x10]
    0x26e1735: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26e173a: mov    rdi,rax
    0x26e173d: mov    esi,r15d
    0x26e1740: call   1fabad0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > > const* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes) const@plt>
    0x26e1745: mov    r14,rax
    0x26e1748: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e174d: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26e1752: mov    rdi,rax
    0x26e1755: mov    esi,r15d
    0x26e1758: call   1e76840 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e175d: mov    rbx,rax
    0x26e1760: mov    rdi,r14
    0x26e1763: mov    esi,DWORD PTR [rsp+0x4]
    0x26e1767: call   1e8e9f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int) const@plt>
    0x26e176c: mov    rdi,rbx
    0x26e176f: mov    rsi,rax
    0x26e1772: call   1ed37f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e1777: mov    ebx,eax
    0x26e1779: mov    r14b,0x1
    0x26e177c: mov    rdi,QWORD PTR [rsp+0x20]
    0x26e1781: mov    esi,r13d
    0x26e1784: call   1e24430 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1789: mov    edx,0xb
    0x26e178e: mov    rdi,rax
    0x26e1791: mov    rsi,rbp
    0x26e1794: mov    ecx,ebx
    0x26e1796: call   1f201f0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e179b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e17a0: test   r14b,r14b
    0x26e17a3: mov    rsi,QWORD PTR [rsp+0x18]
    0x26e17a8: je     26e17d5
    0x26e17aa: mov    rbp,QWORD PTR [rsp+0x48]
    0x26e17af: mov    rdi,rbp
    0x26e17b2: call   26e1940 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::push_back()>
    0x26e17b7: mov    rdi,rbp
    0x26e17ba: call   26e1980 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::back()>
    0x26e17bf: mov    ecx,DWORD PTR [rsp+0x4]
    0x26e17c3: mov    DWORD PTR [rax],ecx
    0x26e17c5: mov    rdi,rbp
    0x26e17c8: call   26e1980 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::back()>
    0x26e17cd: mov    DWORD PTR [rax+0x4],ebx
    0x26e17d0: mov    rsi,QWORD PTR [rsp+0x18]
    0x26e17d5: add    r13,0x1
    0x26e17d9: cmp    r13,0x9
    0x26e17dd: jb     26e0fb0
    0x26e17e3: mov    rbp,QWORD PTR [rsp+0x40]
    0x26e17e8: add    rbp,0x1
    0x26e17ec: mov    r14,QWORD PTR [rsp+0x38]
    0x26e17f1: mov    rdi,r14
    0x26e17f4: call   1f5f8c0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e17f9: mov    eax,eax
    0x26e17fb: cmp    rbp,rax
    0x26e17fe: jb     26e0f6a
    0x26e1804: lea    rbx,[rsp+0x158]
    0x26e180c: mov    rbp,0xfffffffffffffee0
    0x26e1813: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e1820: mov    rdi,rbx
    0x26e1823: call   26e1900 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x26e1828: add    rbx,0xffffffffffffffe8
    0x26e182c: add    rbp,0x18
    0x26e1830: jne    26e1820
    0x26e1832: add    rsp,0x178
    0x26e1839: pop    rbx
    0x26e183a: pop    r12
    0x26e183c: pop    r13
    0x26e183e: pop    r14
    0x26e1840: pop    r15
    0x26e1842: pop    rbp
    0x26e1843: ret
    0x26e1844: jmp    26e1878
    0x26e1846: jmp    26e1878
    0x26e1848: jmp    26e1878
    0x26e184a: jmp    26e1878
    0x26e184c: jmp    26e1878
    0x26e184e: jmp    26e1878
    0x26e1850: jmp    26e1878
    0x26e1852: jmp    26e1878
    0x26e1854: jmp    26e1878
    0x26e1856: jmp    26e1878
    0x26e1858: jmp    26e1878
    0x26e185a: jmp    26e1878
    0x26e185c: jmp    26e1878
    0x26e185e: jmp    26e1878
    0x26e1860: jmp    26e1878
    0x26e1862: jmp    26e1878
    0x26e1864: jmp    26e1878
    0x26e1866: jmp    26e1878
    0x26e1868: jmp    26e1878
    0x26e186a: jmp    26e1878
    0x26e186c: jmp    26e1878
    0x26e186e: jmp    26e1878
    0x26e1870: jmp    26e1878
    0x26e1872: jmp    26e1878
    0x26e1874: jmp    26e1878
    0x26e1876: jmp    26e1878
    0x26e1878: mov    r14,rax
    0x26e187b: lea    rbp,[rsp+0x158]
    0x26e1883: mov    rbx,0xfffffffffffffee0
    0x26e188a: nop    WORD PTR [rax+rax*1+0x0]
    0x26e1890: mov    rdi,rbp
    0x26e1893: call   26e1900 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x26e1898: add    rbp,0xffffffffffffffe8
    0x26e189c: add    rbx,0x18
    0x26e18a0: jne    26e1890
    0x26e18a2: jmp    26e18c2
    0x26e18a4: mov    r14,rax
    0x26e18a7: test   rbx,rbx
    0x26e18aa: je     26e18c2
    0x26e18ac: add    rbp,0xffffffffffffffe8
    0x26e18b0: mov    rdi,rbp
    0x26e18b3: call   26e1900 <Types::Vector<GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const::DataIndexLookup, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x26e18b8: add    rbp,0xffffffffffffffe8
    0x26e18bc: add    rbx,0x18
    0x26e18c0: jne    26e18b0
    0x26e18c2: mov    rdi,r14
    0x26e18c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!definitions) return;
    const auto hash = GameCore::Utilities::MakeHash(treeName.c_str());
    const auto row = std::ranges::find_if(*definitions, [hash](const auto& def) {
        return def->GetTreeNameHash() == hash;
    });
    if (row == definitions->end()) return;
    const auto index = (*row)->GetCollectionIndex();
    if (index >= definitions->size()) throw std::out_of_range("behavior tree prototype");
    const auto& prototype = m_protoypeBehaviorTrees[index];
    newTree.Initialize(prototype.m_numNodes, newTreeManager, false);
    newTree.m_ownerName = ownerName;
    newTree.m_name = treeName;
    newTree.m_decisionStates = prototype.m_decisionStates;
    newTree.m_actionStates = prototype.m_actionStates;
    struct Mapping { unsigned original, local; };
    std::array<std::vector<Mapping>, dataTypeCount> mappings;
    newTree.m_definitions = prototype.m_definitions;
    // XP2 scans all nine possible slots (0x26e17d9). NumSharedData is a
    // count, not an upper bound on DefnId for sparse outputs such as Decode Trigger.
    for (auto& def : newTree.m_definitions) {
        visitHandles(def.Data, [&]<class T>(SharedData<T>& handle) {
            if (!handle.Get()) return;
            const int type = handle.DataType();
            const auto kind = static_cast<DataTypes>(type);
            const auto original = handle.Index();
            auto& table = mappings.at(type);
            const auto found = std::ranges::find(table, original, &Mapping::original);
            auto* list = newTreeManager.EditBlackboard().GetList<T>(kind);
            if (found != table.end()) {
                handle.Initialize(list, type, found->local);
                return;
            }
            const auto* source = m_prototypeManager.GetBlackboard().GetList<T>(kind);
            const unsigned local = list->emplace((*source)[original]);
            handle.Initialize(list, type, local);
            table.push_back({original, local});
        });
    }
}

// Linux XP2 RVA 0x26e19a0
void Factory::InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag) {
    /* XP2 assembly
    0x26e19a0: push   rbp
    0x26e19a1: push   r15
    0x26e19a3: push   r14
    0x26e19a5: push   r13
    0x26e19a7: push   r12
    0x26e19a9: push   rbx
    0x26e19aa: sub    rsp,0x18
    0x26e19ae: mov    rbx,r8
    0x26e19b1: mov    r14,rcx
    0x26e19b4: mov    r12,rdx
    0x26e19b7: mov    rbp,rsi
    0x26e19ba: lea    r15,[rbp+0x8]
    0x26e19be: lea    rsi,[rip+0x823d6b]        # 2f05730 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x360>
    0x26e19c5: mov    rdi,r15
    0x26e19c8: call   1f10b20 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(char const*) const@plt>
    0x26e19cd: test   al,al
    0x26e19cf: je     26e19e0
    0x26e19d1: add    rsp,0x18
    0x26e19d5: pop    rbx
    0x26e19d6: pop    r12
    0x26e19d8: pop    r13
    0x26e19da: pop    r14
    0x26e19dc: pop    r15
    0x26e19de: pop    rbp
    0x26e19df: ret
    0x26e19e0: mov    rdi,r15
    0x26e19e3: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e19e8: test   rax,rax
    0x26e19eb: je     26e1a0e
    0x26e19ed: test   rbx,rbx
    0x26e19f0: je     26e1a1c
    0x26e19f2: lea    rsi,[rip+0x8207f9]        # 2f021f2 <typeinfo name for GameCore::ObjectPairing::Manager+0xa2>
    0x26e19f9: mov    rdi,r15
    0x26e19fc: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26e1a01: mov    rdi,r15
    0x26e1a04: mov    rsi,rbx
    0x26e1a07: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26e1a0c: jmp    26e1a1c
    0x26e1a0e: lea    rdi,[rbp+0x10]
    0x26e1a12: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e1a17: test   rax,rax
    0x26e1a1a: je     26e19d1
    0x26e1a1c: mov    eax,DWORD PTR [r12+0xb0]
    0x26e1a24: lea    ecx,[rax+0x1]
    0x26e1a27: mov    DWORD PTR [r12+0xb0],ecx
    0x26e1a2f: mov    ecx,DWORD PTR [rbp+0x4]
    0x26e1a32: cmp    rcx,0xb
    0x26e1a36: ja     26e1a8d
    0x26e1a38: lea    rax,[rip+0x823961]        # 2f053a0 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x170>
    0x26e1a3f: movsxd rcx,DWORD PTR [rax+rcx*4]
    0x26e1a43: add    rcx,rax
    0x26e1a46: jmp    rcx
    0x26e1a48: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1a4b: mov    rdi,r12
    0x26e1a4e: call   1e5faa0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1a53: mov    rbx,rax
    0x26e1a56: xor    esi,esi
    0x26e1a58: mov    rdi,r14
    0x26e1a5b: call   1dfe710 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1a60: mov    rbp,rax
    0x26e1a63: xor    edx,edx
    0x26e1a65: mov    rdi,r14
    0x26e1a68: mov    rsi,r15
    0x26e1a6b: call   1e1a890 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, (GameCore::AI::BehaviorTree::DataTypes)0>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26e1a70: xor    edx,edx
    0x26e1a72: mov    rdi,rbx
    0x26e1a75: mov    rsi,rbp
    0x26e1a78: mov    ecx,eax
    0x26e1a7a: add    rsp,0x18
    0x26e1a7e: pop    rbx
    0x26e1a7f: pop    r12
    0x26e1a81: pop    r13
    0x26e1a83: pop    r14
    0x26e1a85: pop    r15
    0x26e1a87: pop    rbp
    0x26e1a88: jmp    1e4e880 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e1a8d: mov    DWORD PTR [r12+0xb0],eax
    0x26e1a95: jmp    26e19d1
    0x26e1a9a: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1a9d: mov    rdi,r12
    0x26e1aa0: call   1e365a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1aa5: mov    rbx,rax
    0x26e1aa8: mov    esi,0x1
    0x26e1aad: mov    rdi,r14
    0x26e1ab0: call   1e1c5b0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1ab5: mov    rbp,rax
    0x26e1ab8: xor    edx,edx
    0x26e1aba: mov    rdi,r14
    0x26e1abd: mov    rsi,r15
    0x26e1ac0: call   1fa5ba0 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, (GameCore::AI::BehaviorTree::DataTypes)1>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26e1ac5: mov    edx,0x1
    0x26e1aca: mov    rdi,rbx
    0x26e1acd: mov    rsi,rbp
    0x26e1ad0: mov    ecx,eax
    0x26e1ad2: add    rsp,0x18
    0x26e1ad6: pop    rbx
    0x26e1ad7: pop    r12
    0x26e1ad9: pop    r13
    0x26e1adb: pop    r14
    0x26e1add: pop    r15
    0x26e1adf: pop    rbp
    0x26e1ae0: jmp    1eef990 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e1ae5: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1ae8: mov    rdi,r12
    0x26e1aeb: call   1f12ca0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1af0: mov    rbx,rax
    0x26e1af3: mov    esi,0x2
    0x26e1af8: mov    rdi,r14
    0x26e1afb: call   1e95470 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1b00: mov    rbp,rax
    0x26e1b03: xor    edx,edx
    0x26e1b05: mov    rdi,r14
    0x26e1b08: mov    rsi,r15
    0x26e1b0b: call   1f9d050 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, (GameCore::AI::BehaviorTree::DataTypes)2>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26e1b10: mov    edx,0x2
    0x26e1b15: mov    rdi,rbx
    0x26e1b18: mov    rsi,rbp
    0x26e1b1b: mov    ecx,eax
    0x26e1b1d: add    rsp,0x18
    0x26e1b21: pop    rbx
    0x26e1b22: pop    r12
    0x26e1b24: pop    r13
    0x26e1b26: pop    r14
    0x26e1b28: pop    r15
    0x26e1b2a: pop    rbp
    0x26e1b2b: jmp    1e28f20 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e1b30: lea    rbx,[rbp+0x10]
    0x26e1b34: mov    rdi,rbx
    0x26e1b37: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e1b3c: test   rax,rax
    0x26e1b3f: je     26e1e68
    0x26e1b45: mov    rdi,rbx
    0x26e1b48: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e1b4d: xor    esi,esi
    0x26e1b4f: mov    edx,0xa
    0x26e1b54: mov    rdi,rax
    0x26e1b57: call   1f3d7d0 <Platform::strtol(char const*, char**, int)@plt>
    0x26e1b5c: mov    DWORD PTR [rsp+0xc],eax
    0x26e1b60: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1b63: mov    rdi,r12
    0x26e1b66: call   1f78f00 <GameCore::AI::BehaviorTree::SharedData<int>& GameCore::AI::BehaviorTree::NodeDefinition::Get<int>(unsigned int)@plt>
    0x26e1b6b: mov    rbx,rax
    0x26e1b6e: mov    esi,0x3
    0x26e1b73: mov    rdi,r14
    0x26e1b76: call   1e6b8f0 <GameCore::AI::BehaviorTree::BlackboardVector<int>* GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1b7b: mov    rbp,rax
    0x26e1b7e: lea    rdx,[rsp+0xc]
    0x26e1b83: mov    rdi,r14
    0x26e1b86: mov    rsi,r15
    0x26e1b89: call   1f3dac0 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<int, (GameCore::AI::BehaviorTree::DataTypes)3>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, int const*)@plt>
    0x26e1b8e: mov    edx,0x3
    0x26e1b93: mov    rdi,rbx
    0x26e1b96: mov    rsi,rbp
    0x26e1b99: mov    ecx,eax
    0x26e1b9b: call   1e9f020 <GameCore::AI::BehaviorTree::SharedData<int>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<int>*, int, unsigned int)@plt>
    0x26e1ba0: jmp    26e19d1
    0x26e1ba5: lea    rbx,[rbp+0x10]
    0x26e1ba9: mov    rdi,rbx
    0x26e1bac: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e1bb1: test   rax,rax
    0x26e1bb4: je     26e1eb3
    0x26e1bba: mov    BYTE PTR [rsp+0xb],0x1
    0x26e1bbf: lea    rsi,[rip+0x753611]        # 2e351d7 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1b7>
    0x26e1bc6: mov    rdi,rbx
    0x26e1bc9: call   1f10b20 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(char const*) const@plt>
    0x26e1bce: test   al,al
    0x26e1bd0: je     26e1bd7
    0x26e1bd2: mov    BYTE PTR [rsp+0xb],0x0
    0x26e1bd7: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1bda: mov    rdi,r12
    0x26e1bdd: call   1e19270 <GameCore::AI::BehaviorTree::SharedData<bool>& GameCore::AI::BehaviorTree::NodeDefinition::Get<bool>(unsigned int)@plt>
    0x26e1be2: mov    rbx,rax
    0x26e1be5: mov    esi,0x4
    0x26e1bea: mov    rdi,r14
    0x26e1bed: call   1ef0af0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>* GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1bf2: mov    rbp,rax
    0x26e1bf5: lea    rdx,[rsp+0xb]
    0x26e1bfa: mov    rdi,r14
    0x26e1bfd: mov    rsi,r15
    0x26e1c00: call   1f52c50 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<bool, (GameCore::AI::BehaviorTree::DataTypes)4>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, bool const*)@plt>
    0x26e1c05: mov    edx,0x4
    0x26e1c0a: mov    rdi,rbx
    0x26e1c0d: mov    rsi,rbp
    0x26e1c10: mov    ecx,eax
    0x26e1c12: call   1ed1e60 <GameCore::AI::BehaviorTree::SharedData<bool>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<bool>*, int, unsigned int)@plt>
    0x26e1c17: jmp    26e19d1
    0x26e1c1c: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1c1f: mov    rdi,r12
    0x26e1c22: call   1f28e90 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>& GameCore::AI::BehaviorTree::NodeDefinition::Get<GameCore::PlotCoord>(unsigned int)@plt>
    0x26e1c27: mov    rbx,rax
    0x26e1c2a: mov    esi,0x5
    0x26e1c2f: mov    rdi,r14
    0x26e1c32: call   1ec5960 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>* GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1c37: mov    rbp,rax
    0x26e1c3a: xor    edx,edx
    0x26e1c3c: mov    rdi,r14
    0x26e1c3f: mov    rsi,r15
    0x26e1c42: call   1ee3b30 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<GameCore::PlotCoord, (GameCore::AI::BehaviorTree::DataTypes)5>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::PlotCoord const*)@plt>
    0x26e1c47: mov    edx,0x5
    0x26e1c4c: mov    rdi,rbx
    0x26e1c4f: mov    rsi,rbp
    0x26e1c52: mov    ecx,eax
    0x26e1c54: add    rsp,0x18
    0x26e1c58: pop    rbx
    0x26e1c59: pop    r12
    0x26e1c5b: pop    r13
    0x26e1c5d: pop    r14
    0x26e1c5f: pop    r15
    0x26e1c61: pop    rbp
    0x26e1c62: jmp    1ef0870 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>*, int, unsigned int)@plt>
    0x26e1c67: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1c6a: mov    rdi,r12
    0x26e1c6d: call   1e301e0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >& GameCore::AI::BehaviorTree::NodeDefinition::Get<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(unsigned int)@plt>
    0x26e1c72: mov    r12,rax
    0x26e1c75: mov    esi,0x6
    0x26e1c7a: mov    rdi,r14
    0x26e1c7d: call   1eba060 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >* GameCore::AI::BehaviorTree::Blackboard::GetList<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1c82: mov    rbx,rax
    0x26e1c85: add    rbp,0x10
    0x26e1c89: mov    rdi,r14
    0x26e1c8c: mov    rsi,r15
    0x26e1c8f: mov    rdx,rbp
    0x26e1c92: call   1edce70 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, (GameCore::AI::BehaviorTree::DataTypes)6>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const*)@plt>
    0x26e1c97: mov    edx,0x6
    0x26e1c9c: mov    rdi,r12
    0x26e1c9f: mov    rsi,rbx
    0x26e1ca2: mov    ecx,eax
    0x26e1ca4: add    rsp,0x18
    0x26e1ca8: pop    rbx
    0x26e1ca9: pop    r12
    0x26e1cab: pop    r13
    0x26e1cad: pop    r14
    0x26e1caf: pop    r15
    0x26e1cb1: pop    rbp
    0x26e1cb2: jmp    1e33b60 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >*, int, unsigned int)@plt>
    0x26e1cb7: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1cba: mov    rdi,r12
    0x26e1cbd: call   1e3e190 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1cc2: mov    rbx,rax
    0x26e1cc5: mov    esi,0x7
    0x26e1cca: mov    rdi,r14
    0x26e1ccd: call   1e19460 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1cd2: mov    rbp,rax
    0x26e1cd5: xor    edx,edx
    0x26e1cd7: mov    rdi,r14
    0x26e1cda: mov    rsi,r15
    0x26e1cdd: call   1e4da90 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, (GameCore::AI::BehaviorTree::DataTypes)7>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26e1ce2: mov    edx,0x7
    0x26e1ce7: mov    rdi,rbx
    0x26e1cea: mov    rsi,rbp
    0x26e1ced: mov    ecx,eax
    0x26e1cef: add    rsp,0x18
    0x26e1cf3: pop    rbx
    0x26e1cf4: pop    r12
    0x26e1cf6: pop    r13
    0x26e1cf8: pop    r14
    0x26e1cfa: pop    r15
    0x26e1cfc: pop    rbp
    0x26e1cfd: jmp    1e890d0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e1d02: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1d05: mov    rdi,r12
    0x26e1d08: call   1f5ce50 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1d0d: mov    rbx,rax
    0x26e1d10: mov    esi,0x8
    0x26e1d15: mov    rdi,r14
    0x26e1d18: call   1e472e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1d1d: mov    rbp,rax
    0x26e1d20: xor    edx,edx
    0x26e1d22: mov    rdi,r14
    0x26e1d25: mov    rsi,r15
    0x26e1d28: call   1effb80 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, (GameCore::AI::BehaviorTree::DataTypes)8>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26e1d2d: mov    edx,0x8
    0x26e1d32: mov    rdi,rbx
    0x26e1d35: mov    rsi,rbp
    0x26e1d38: mov    ecx,eax
    0x26e1d3a: add    rsp,0x18
    0x26e1d3e: pop    rbx
    0x26e1d3f: pop    r12
    0x26e1d41: pop    r13
    0x26e1d43: pop    r14
    0x26e1d45: pop    r15
    0x26e1d47: pop    rbp
    0x26e1d48: jmp    1e28050 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e1d4d: lea    rbx,[rbp+0x10]
    0x26e1d51: mov    rdi,rbx
    0x26e1d54: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e1d59: test   rax,rax
    0x26e1d5c: je     26e1efe
    0x26e1d62: lea    r13,[rsp+0x10]
    0x26e1d67: xor    esi,esi
    0x26e1d69: mov    rdi,r13
    0x26e1d6c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26e1d71: mov    rdi,rbx
    0x26e1d74: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e1d79: xor    esi,esi
    0x26e1d7b: mov    rdi,rax
    0x26e1d7e: call   1f46540 <Platform::strtod(char const*, char**)@plt>
    0x26e1d83: cvtsd2ss xmm0,xmm0
    0x26e1d87: mov    rdi,r13
    0x26e1d8a: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x26e1d8f: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1d92: mov    rdi,r12
    0x26e1d95: call   1ecedc0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> >& GameCore::AI::BehaviorTree::NodeDefinition::Get<FixedPointT<8u> >(unsigned int)@plt>
    0x26e1d9a: mov    rbx,rax
    0x26e1d9d: mov    esi,0x9
    0x26e1da2: mov    rdi,r14
    0x26e1da5: call   1edaf40 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >* GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8u> >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1daa: mov    rbp,rax
    0x26e1dad: mov    rdi,r14
    0x26e1db0: mov    rsi,r15
    0x26e1db3: mov    rdx,r13
    0x26e1db6: call   1e25870 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<FixedPointT<8u>, (GameCore::AI::BehaviorTree::DataTypes)9>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, FixedPointT<8u> const*)@plt>
    0x26e1dbb: mov    edx,0x9
    0x26e1dc0: mov    rdi,rbx
    0x26e1dc3: mov    rsi,rbp
    0x26e1dc6: mov    ecx,eax
    0x26e1dc8: call   1f73bb0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >*, int, unsigned int)@plt>
    0x26e1dcd: jmp    26e19d1
    0x26e1dd2: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1dd5: mov    rdi,r12
    0x26e1dd8: call   1f50800 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1ddd: mov    rbx,rax
    0x26e1de0: mov    esi,0xa
    0x26e1de5: mov    rdi,r14
    0x26e1de8: call   1edc530 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1ded: mov    rbp,rax
    0x26e1df0: xor    edx,edx
    0x26e1df2: mov    rdi,r14
    0x26e1df5: mov    rsi,r15
    0x26e1df8: call   1e06ae0 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, (GameCore::AI::BehaviorTree::DataTypes)10>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26e1dfd: mov    edx,0xa
    0x26e1e02: mov    rdi,rbx
    0x26e1e05: mov    rsi,rbp
    0x26e1e08: mov    ecx,eax
    0x26e1e0a: add    rsp,0x18
    0x26e1e0e: pop    rbx
    0x26e1e0f: pop    r12
    0x26e1e11: pop    r13
    0x26e1e13: pop    r14
    0x26e1e15: pop    r15
    0x26e1e17: pop    rbp
    0x26e1e18: jmp    1e908b0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e1e1d: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1e20: mov    rdi,r12
    0x26e1e23: call   1e24430 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >& GameCore::AI::BehaviorTree::NodeDefinition::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(unsigned int)@plt>
    0x26e1e28: mov    rbx,rax
    0x26e1e2b: mov    esi,0xb
    0x26e1e30: mov    rdi,r14
    0x26e1e33: call   1e76840 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >* GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1e38: mov    rbp,rax
    0x26e1e3b: xor    edx,edx
    0x26e1e3d: mov    rdi,r14
    0x26e1e40: mov    rsi,r15
    0x26e1e43: call   1e7b5b0 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, (GameCore::AI::BehaviorTree::DataTypes)11>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26e1e48: mov    edx,0xb
    0x26e1e4d: mov    rdi,rbx
    0x26e1e50: mov    rsi,rbp
    0x26e1e53: mov    ecx,eax
    0x26e1e55: add    rsp,0x18
    0x26e1e59: pop    rbx
    0x26e1e5a: pop    r12
    0x26e1e5c: pop    r13
    0x26e1e5e: pop    r14
    0x26e1e60: pop    r15
    0x26e1e62: pop    rbp
    0x26e1e63: jmp    1f201f0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >*, int, unsigned int)@plt>
    0x26e1e68: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1e6b: mov    rdi,r12
    0x26e1e6e: call   1f78f00 <GameCore::AI::BehaviorTree::SharedData<int>& GameCore::AI::BehaviorTree::NodeDefinition::Get<int>(unsigned int)@plt>
    0x26e1e73: mov    rbx,rax
    0x26e1e76: mov    esi,0x3
    0x26e1e7b: mov    rdi,r14
    0x26e1e7e: call   1e6b8f0 <GameCore::AI::BehaviorTree::BlackboardVector<int>* GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1e83: mov    rbp,rax
    0x26e1e86: xor    edx,edx
    0x26e1e88: mov    rdi,r14
    0x26e1e8b: mov    rsi,r15
    0x26e1e8e: call   1f3dac0 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<int, (GameCore::AI::BehaviorTree::DataTypes)3>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, int const*)@plt>
    0x26e1e93: mov    edx,0x3
    0x26e1e98: mov    rdi,rbx
    0x26e1e9b: mov    rsi,rbp
    0x26e1e9e: mov    ecx,eax
    0x26e1ea0: add    rsp,0x18
    0x26e1ea4: pop    rbx
    0x26e1ea5: pop    r12
    0x26e1ea7: pop    r13
    0x26e1ea9: pop    r14
    0x26e1eab: pop    r15
    0x26e1ead: pop    rbp
    0x26e1eae: jmp    1e9f020 <GameCore::AI::BehaviorTree::SharedData<int>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<int>*, int, unsigned int)@plt>
    0x26e1eb3: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1eb6: mov    rdi,r12
    0x26e1eb9: call   1e19270 <GameCore::AI::BehaviorTree::SharedData<bool>& GameCore::AI::BehaviorTree::NodeDefinition::Get<bool>(unsigned int)@plt>
    0x26e1ebe: mov    rbx,rax
    0x26e1ec1: mov    esi,0x4
    0x26e1ec6: mov    rdi,r14
    0x26e1ec9: call   1ef0af0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>* GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1ece: mov    rbp,rax
    0x26e1ed1: xor    edx,edx
    0x26e1ed3: mov    rdi,r14
    0x26e1ed6: mov    rsi,r15
    0x26e1ed9: call   1f52c50 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<bool, (GameCore::AI::BehaviorTree::DataTypes)4>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, bool const*)@plt>
    0x26e1ede: mov    edx,0x4
    0x26e1ee3: mov    rdi,rbx
    0x26e1ee6: mov    rsi,rbp
    0x26e1ee9: mov    ecx,eax
    0x26e1eeb: add    rsp,0x18
    0x26e1eef: pop    rbx
    0x26e1ef0: pop    r12
    0x26e1ef2: pop    r13
    0x26e1ef4: pop    r14
    0x26e1ef6: pop    r15
    0x26e1ef8: pop    rbp
    0x26e1ef9: jmp    1ed1e60 <GameCore::AI::BehaviorTree::SharedData<bool>::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<bool>*, int, unsigned int)@plt>
    0x26e1efe: mov    esi,DWORD PTR [rbp+0x0]
    0x26e1f01: mov    rdi,r12
    0x26e1f04: call   1ecedc0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> >& GameCore::AI::BehaviorTree::NodeDefinition::Get<FixedPointT<8u> >(unsigned int)@plt>
    0x26e1f09: mov    rbx,rax
    0x26e1f0c: mov    esi,0x9
    0x26e1f11: mov    rdi,r14
    0x26e1f14: call   1edaf40 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >* GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8u> >(GameCore::AI::BehaviorTree::DataTypes)@plt>
    0x26e1f19: mov    rbp,rax
    0x26e1f1c: xor    edx,edx
    0x26e1f1e: mov    rdi,r14
    0x26e1f21: mov    rsi,r15
    0x26e1f24: call   1e25870 <unsigned int GameCore::AI::BehaviorTree::Blackboard::Get<FixedPointT<8u>, (GameCore::AI::BehaviorTree::DataTypes)9>(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, FixedPointT<8u> const*)@plt>
    0x26e1f29: mov    edx,0x9
    0x26e1f2e: mov    rdi,rbx
    0x26e1f31: mov    rsi,rbp
    0x26e1f34: mov    ecx,eax
    0x26e1f36: add    rsp,0x18
    0x26e1f3a: pop    rbx
    0x26e1f3b: pop    r12
    0x26e1f3d: pop    r13
    0x26e1f3f: pop    r14
    0x26e1f41: pop    r15
    0x26e1f43: pop    rbp
    0x26e1f44: jmp    1f73bb0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> >::Initialize(GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >*, int, unsigned int)@plt>
    */
    if (skipField(data)) return;
    std::optional<unsigned> tag;
    if (data.Tag.GetLength()) {
        if (dataTag) {
            std::string qualified(data.Tag.c_str());
            qualified += ": ";
            qualified += dataTag;
            data.Tag = qualified.c_str();
        }
        tag = data.Tag.Hash();
    }
    ++definition.NumSharedData;
    int slot = 0;
    visitHandles(definition.Data, [&]<class T>(SharedData<T>& field) {
        if (slot++ != data.Index) return;
        using Value = StoredValue<T>;
        constexpr auto kind = fieldKind<Value>();
        // Only strings always pass a default. A null default keeps the
        // existing value when another node references the same tag.
        std::optional<Value> value;
        if constexpr (kind == DataTypes::STRING_DATA) value.emplace(data.Default.c_str());
        else if (data.Default.GetLength()) {
            if constexpr (kind == DataTypes::INT_DATA)
                value.emplace(int(std::strtol(data.Default.c_str(), nullptr, 10)));
            else if constexpr (kind == DataTypes::BOOL_DATA)
                value.emplace(!(data.Default == "0"));
            else if constexpr (kind == DataTypes::FIXED_POINT_DATA)
                value.emplace(static_cast<float>(std::strtod(data.Default.c_str(), nullptr)));
        }
        auto* list = blackboard.GetList<Value>(kind);
        const auto index = blackboard.Get<Value, kind>(tag, value ? &*value : nullptr);
        field.Initialize(list, data.Type, index);
    });
}

// Linux XP2 RVA 0x26e1fe0
Factory::FactoryNodeData::FactoryNodeData(Database::IDatabaseQuery1* query) {
    Index = query->GetInt(0);
    Type = query->GetInt(1);
    Tag = query->GetText(2);
    Default = query->GetText(3);
}

// Linux XP2 RVA 0x26e2d80
Factory::FactoryNodeData::~FactoryNodeData() = default;

// Linux XP2 RVA 0x26e1f50
Factory::FactoryNodeDefinition::FactoryNodeDefinition(Database::IDatabaseQuery1* query) {
    NodeId = query->GetInt(0);
    NodeJump = query->GetInt(1);
    NodeType = int(Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash(query->GetText(2)))));
    NodeShape = query->GetInt(3);
    TreeName = query->GetText(4);
}

} // namespace GameCore::AI::BehaviorTree
