#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include <stdexcept>

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c310
TechResearchContract::TechResearchContract()
    : m_goalTech("m_goalTech", archive, TechTypes{-1}),
      m_nextTech("m_nextTech", archive, TechTypes{-1}),
      m_bestController("m_bestController", archive, UINT32_MAX) {}

// Linux XP2 RVA 0x200c460
GameCore::AI::Control::Handle TechResearchContract::Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner) {
    m_goalTech.edit() = goalTech;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

// Linux XP2 RVA 0x200c4e0
bool TechResearchContract::Execute(GameCore::AI::Research & controller) {
    controller.IncreasePriority(m_goalTech.m_value, GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200c520
bool TechResearchContract::Update(const GameCore::AI::Research & controller) {
    using Simulation::AICities::Progress;
    auto* player = controller.m_pPlayer->game->GameGetPlayer(static_cast<int>(GetPlayer()));
    if (!player || !player->active_upkeep()) throw std::logic_error("missing tech contract owner");
    const auto* techs = player->GetTechs();
    const auto& rules = player->active_upkeep()->tech_rules;
    const auto goal = m_goalTech.m_value;
    if (goal == TechTypes{-1} || (GetProgress() == Progress::active &&
                                 controller.GetCurrentResearch() != m_nextTech.m_value)) {
        CancelContract();
        return false;
    }
    if (techs->HasTech(rules, static_cast<int>(goal))) {
        SetStatus(Progress::completed);
    } else if (techs->GetResearchingTech() == static_cast<int>(goal)) {
        m_nextTech.edit() = goal;
        SetStatus(Progress::active);
    } else if (techs->CanResearch(rules, static_cast<int>(goal))) {
        m_nextTech.edit() = goal;
    } else if (m_nextTech.m_value == TechTypes{-1} ||
               !techs->CanResearch(rules, static_cast<int>(m_nextTech.m_value))) {
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> stack;
        stack.push_back(goal);
        while (!stack.empty()) {
            const auto current = stack.back();
            stack.erase(stack.end() - 1);
            const auto depth = stack.size();
            for (const int prereq : rules.GetTechPrerequisites(static_cast<int>(current)))
                if (!techs->HasTech(rules, prereq)) stack.push_back(TechTypes{prereq});
            if (depth == stack.size()) {
                m_nextTech.edit() = current;
                break;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x200c740
bool TechResearchContract::Validate(const GameCore::AI::Research & controller) const {
    return m_goalTech.m_value != TechTypes{-1} && !controller.HasTech(m_goalTech.m_value) &&
           GetProgress() != Simulation::AICities::Progress::completed;
}

// XP2 pending 0x200c7a0
void TechResearchContract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    /* XP2 assembly
    0x200c7a0: push   rbp
    0x200c7a1: push   r15
    0x200c7a3: push   r14
    0x200c7a5: push   r13
    0x200c7a7: push   r12
    0x200c7a9: push   rbx
    0x200c7aa: sub    rsp,0x18
    0x200c7ae: mov    rbx,rdx
    0x200c7b1: mov    r13,rsi
    0x200c7b4: mov    rbp,rdi
    0x200c7b7: test   r13,r13
    0x200c7ba: je     200c84b
    0x200c7c0: mov    rax,QWORD PTR [r13+0x0]
    0x200c7c4: mov    rax,QWORD PTR [rax+0x10]
    0x200c7c8: mov    QWORD PTR [rsp+0x8],rax
    0x200c7cd: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x200c7d2: mov    rdi,rax
    0x200c7d5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200c7da: mov    DWORD PTR [rsp+0x4],eax
    0x200c7de: mov    rdi,rbx
    0x200c7e1: call   1e35a70 <GameCore::AI::Research::GetOwner() const@plt>
    0x200c7e6: mov    r15d,eax
    0x200c7e9: mov    rdi,rbp
    0x200c7ec: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200c7f1: mov    r12d,eax
    0x200c7f4: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c7f9: mov    esi,DWORD PTR [rbp+0x180]
    0x200c7ff: mov    rdi,rax
    0x200c802: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x200c807: mov    rdi,rax
    0x200c80a: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x200c80f: mov    rbx,rax
    0x200c812: lea    r14,[rsp+0x10]
    0x200c817: mov    rdi,r14
    0x200c81a: mov    rsi,rbp
    0x200c81d: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200c822: mov    rdi,r14
    0x200c825: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x200c82a: cvtss2sd xmm0,xmm0
    0x200c82e: lea    rsi,[rip+0xdf1820]        # 2dfe055 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x525>
    0x200c835: mov    al,0x1
    0x200c837: mov    rdi,r13
    0x200c83a: mov    edx,DWORD PTR [rsp+0x4]
    0x200c83e: mov    ecx,r15d
    0x200c841: mov    r8d,r12d
    0x200c844: mov    r9,rbx
    0x200c847: call   QWORD PTR [rsp+0x8]
    0x200c84b: add    rsp,0x18
    0x200c84f: pop    rbx
    0x200c850: pop    r12
    0x200c852: pop    r13
    0x200c854: pop    r14
    0x200c856: pop    r15
    0x200c858: pop    rbp
    0x200c859: ret
    */
    xp2::unimplemented(0x200c7a0);
}

// XP2 pending 0x200c860
void TechResearchContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200c860: push   r15
    0x200c862: push   r14
    0x200c864: push   r12
    0x200c866: push   rbx
    0x200c867: sub    rsp,0x18
    0x200c86b: mov    rbx,rsi
    0x200c86e: mov    r14,rdi
    0x200c871: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200c876: lea    rsi,[rsp+0x14]
    0x200c87b: mov    rdi,rbx
    0x200c87e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200c883: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c888: mov    edx,DWORD PTR [rsp+0x14]
    0x200c88c: mov    DWORD PTR [rsp+0xc],0x2
    0x200c894: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c89c: lea    rcx,[rsp+0xc]
    0x200c8a1: lea    r8,[rsp+0x8]
    0x200c8a6: mov    rdi,rbx
    0x200c8a9: mov    rsi,rax
    0x200c8ac: call   1ebbba0 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, int, int&&, int&&)@plt>
    0x200c8b1: mov    DWORD PTR [rsp+0x10],eax
    0x200c8b5: lea    r15,[r14+0x170]
    0x200c8bc: lea    rsi,[rsp+0x10]
    0x200c8c1: mov    rdi,r15
    0x200c8c4: call   1f23dd0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator=(GameCore::TechTypes&&)@plt>
    0x200c8c9: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c8ce: mov    edx,DWORD PTR [rsp+0x14]
    0x200c8d2: mov    DWORD PTR [rsp+0xc],0x2
    0x200c8da: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c8e2: lea    rcx,[rsp+0xc]
    0x200c8e7: lea    r8,[rsp+0x8]
    0x200c8ec: mov    rdi,rbx
    0x200c8ef: mov    rsi,rax
    0x200c8f2: call   1ebbba0 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, int, int&&, int&&)@plt>
    0x200c8f7: mov    DWORD PTR [rsp+0x10],eax
    0x200c8fb: lea    r12,[r14+0x188]
    0x200c902: lea    rsi,[rsp+0x10]
    0x200c907: mov    rdi,r12
    0x200c90a: call   1f23dd0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator=(GameCore::TechTypes&&)@plt>
    0x200c90f: cmp    DWORD PTR [rsp+0x14],0x1
    0x200c914: jne    200c92c
    0x200c916: mov    rdi,rbx
    0x200c919: mov    rsi,r15
    0x200c91c: call   1e92d50 <Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c921: mov    rdi,rbx
    0x200c924: mov    rsi,r12
    0x200c927: call   1e92d50 <Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c92c: add    r14,0x1a0
    0x200c933: mov    rdi,rbx
    0x200c936: mov    rsi,r14
    0x200c939: call   1ef1cf0 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c93e: add    rsp,0x18
    0x200c942: pop    rbx
    0x200c943: pop    r12
    0x200c945: pop    r14
    0x200c947: pop    r15
    0x200c949: ret
    */
    xp2::unimplemented(0x200c860);
}

// XP2 pending 0x200c950
void TechResearchContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200c950: push   rbp
    0x200c951: push   r14
    0x200c953: push   rbx
    0x200c954: sub    rsp,0x10
    0x200c958: mov    rbx,rsi
    0x200c95b: mov    r14,rdi
    0x200c95e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200c963: mov    DWORD PTR [rsp+0xc],0x2
    0x200c96b: lea    rsi,[rsp+0xc]
    0x200c970: mov    rdi,rbx
    0x200c973: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200c978: mov    ebp,DWORD PTR [r14+0x180]
    0x200c97f: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c984: mov    rdi,rbx
    0x200c987: mov    esi,ebp
    0x200c989: mov    rdx,rax
    0x200c98c: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x200c991: mov    ebp,DWORD PTR [r14+0x198]
    0x200c998: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c99d: mov    rdi,rbx
    0x200c9a0: mov    esi,ebp
    0x200c9a2: mov    rdx,rax
    0x200c9a5: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x200c9aa: lea    rsi,[r14+0x1a0]
    0x200c9b1: mov    rdi,rbx
    0x200c9b4: call   1f23c10 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> const&)@plt>
    0x200c9b9: add    rsp,0x10
    0x200c9bd: pop    rbx
    0x200c9be: pop    r14
    0x200c9c0: pop    rbp
    0x200c9c1: ret
    */
    xp2::unimplemented(0x200c950);
}

// Linux XP2 RVA 0x200e660
// Linux XP2 RVA 0x200e6a0
TechResearchContract::~TechResearchContract() {
    for (int i = 0; i < 3; ++i) archive.ReleaseLast();
}

// Linux XP2 RVA 0x26d1680
TechTypes TechResearchContract::GetTech() const {
    return m_goalTech.m_value;
}

} // namespace GameCore::AI::Control
