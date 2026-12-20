#include "Serialization/MessageStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include <stdexcept>

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c310
TechResearchContract::TechResearchContract()
    : m_goalTech("m_goalTech", m_syncArchive, TechTypes{-1}),
      m_nextTech("m_nextTech", m_syncArchive, TechTypes{-1}),
      m_bestController("m_bestController", m_syncArchive, UINT32_MAX) {}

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
    if (goal == TechTypes{-1} || (GetProgress() == Progress::CP_IN_PROGRESS &&
                                 controller.GetCurrentResearch() != m_nextTech.m_value)) {
        CancelContract();
        return false;
    }
    if (techs->HasTech(rules, static_cast<int>(goal))) {
        SetStatus(Progress::CP_COMPLETED);
    } else if (techs->GetResearchingTech() == static_cast<int>(goal)) {
        m_nextTech.edit() = goal;
        SetStatus(Progress::CP_IN_PROGRESS);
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
            for (const auto prereq : rules.GetTechPrerequisites(current))
                if (!techs->HasTech(rules, static_cast<int>(prereq))) stack.push_back(prereq);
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
           GetProgress() != Simulation::AICities::Progress::CP_COMPLETED;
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

// Linux XP2 RVA 0x200c860
void TechResearchContract::Read(Serialization::IStream & stream) {
    Contract::Read(stream);
    auto& in = stream.bytes;
    unsigned version;
    Simulation::MessageStream::Read(in, version);
    if (version != 2) throw std::invalid_argument("unsupported XP2 TechResearchContract version");
    readPayload(in);
}

void TechResearchContract::loadArchiveFields(Serialization::IStream& stream) {
    Contract::loadArchiveFields(stream);
    readPayload(stream.bytes);
}

void TechResearchContract::readPayload(std::istream& in) {
    m_goalTech.edit() = TechTypes(Serialization::ReadHashToIndex(in, Definitions::GetTechnologyDefinitions()));
    m_nextTech.edit() = TechTypes(Serialization::ReadHashToIndex(in, Definitions::GetTechnologyDefinitions()));
    Simulation::MessageStream::Read(in, m_bestController.m_value);
}

// Linux XP2 RVA 0x200c950
void TechResearchContract::Write(Serialization::OStream & stream) const {
    Contract::Write(stream);
    auto& out = stream.bytes;
    Simulation::MessageStream::Write(out, 2u);
    Serialization::WriteIndexToHash(out, unsigned(m_goalTech.m_value), Definitions::GetTechnologyDefinitions());
    Serialization::WriteIndexToHash(out, unsigned(m_nextTech.m_value), Definitions::GetTechnologyDefinitions());
    Simulation::MessageStream::Write(out, m_bestController.m_value);
}

// Linux XP2 RVA 0x200e660
// Linux XP2 RVA 0x200e6a0
TechResearchContract::~TechResearchContract() = default;

// Linux XP2 RVA 0x26d1680
TechTypes TechResearchContract::GetTech() const {
    return m_goalTech.m_value;
}

} // namespace GameCore::AI::Control
