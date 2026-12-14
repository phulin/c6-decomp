#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c9d0
CivicResearchContract::CivicResearchContract()
    : m_goalCivic("m_goalCivic", archive, CivicTypes{-1}),
      m_nextCivic("m_nextCivic", archive, CivicTypes{-1}) {}

// Linux XP2 RVA 0x200cac0
GameCore::AI::Control::Handle CivicResearchContract::Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner) {
    if (goalCivic == CivicTypes{-1}) SetStatus(Simulation::AICities::Progress::invalid);
    m_goalCivic.edit() = goalCivic;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

// Linux XP2 RVA 0x200cb50
bool CivicResearchContract::Execute(GameCore::AI::CultureAi & controller) {
    controller.IncreasePriority(m_goalCivic.m_value, GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200cb90
bool CivicResearchContract::Update(const GameCore::AI::CultureAi & controller) {
    using Simulation::AICities::Progress;
    const auto& culture = controller.GetCulture();
    const auto goal = m_goalCivic.m_value;
    if (goal == CivicTypes{-1}) return false;
    if (culture.HasCivic(controller.civicRules(), static_cast<int>(goal))) {
        SetStatus(Progress::completed);
    } else if (culture.IsProgressingCivic(static_cast<int>(goal))) {
        m_nextCivic.edit() = goal;
        SetStatus(Progress::active);
    }
    return true;
}

// Linux XP2 RVA 0x200cc30
bool CivicResearchContract::Validate(const GameCore::AI::CultureAi & controller) const {
    const auto goal = m_goalCivic.m_value;
    return goal != CivicTypes{-1} && !controller.GetCulture().HasCivic(controller.civicRules(), static_cast<int>(goal))
        && GetProgress() != Simulation::AICities::Progress::completed;
}

// XP2 pending 0x200cc90
void CivicResearchContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200cc90: push   r14
    0x200cc92: push   rbx
    0x200cc93: sub    rsp,0x18
    0x200cc97: mov    r14,rsi
    0x200cc9a: mov    rbx,rdi
    0x200cc9d: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200cca2: lea    rsi,[rsp+0x14]
    0x200cca7: mov    rdi,r14
    0x200ccaa: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200ccaf: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200ccb4: mov    rdi,r14
    0x200ccb7: mov    rsi,rax
    0x200ccba: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200ccbf: mov    DWORD PTR [rsp+0x10],eax
    0x200ccc3: lea    rdi,[rbx+0x170]
    0x200ccca: lea    rsi,[rsp+0x10]
    0x200cccf: call   1fb3e90 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator=(GameCore::CivicTypes&&)@plt>
    0x200ccd4: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200ccd9: mov    rdi,r14
    0x200ccdc: mov    rsi,rax
    0x200ccdf: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cce4: mov    DWORD PTR [rsp+0xc],eax
    0x200cce8: add    rbx,0x188
    0x200ccef: lea    rsi,[rsp+0xc]
    0x200ccf4: mov    rdi,rbx
    0x200ccf7: call   1fb3e90 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator=(GameCore::CivicTypes&&)@plt>
    0x200ccfc: add    rsp,0x18
    0x200cd00: pop    rbx
    0x200cd01: pop    r14
    0x200cd03: ret
    */
    xp2::unimplemented(0x200cc90);
}

// XP2 pending 0x200cd10
void CivicResearchContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200cd10: push   rbp
    0x200cd11: push   r14
    0x200cd13: push   rbx
    0x200cd14: sub    rsp,0x10
    0x200cd18: mov    rbx,rsi
    0x200cd1b: mov    r14,rdi
    0x200cd1e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200cd23: mov    DWORD PTR [rsp+0xc],0x1
    0x200cd2b: lea    rsi,[rsp+0xc]
    0x200cd30: mov    rdi,rbx
    0x200cd33: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200cd38: mov    ebp,DWORD PTR [r14+0x180]
    0x200cd3f: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200cd44: mov    rdi,rbx
    0x200cd47: mov    esi,ebp
    0x200cd49: mov    rdx,rax
    0x200cd4c: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cd51: mov    ebp,DWORD PTR [r14+0x198]
    0x200cd58: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200cd5d: mov    rdi,rbx
    0x200cd60: mov    esi,ebp
    0x200cd62: mov    rdx,rax
    0x200cd65: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cd6a: add    rsp,0x10
    0x200cd6e: pop    rbx
    0x200cd6f: pop    r14
    0x200cd71: pop    rbp
    0x200cd72: ret
    */
    xp2::unimplemented(0x200cd10);
}

// Linux XP2 RVA 0x200e760
// Linux XP2 RVA 0x200e7a0
CivicResearchContract::~CivicResearchContract() {
    for (int i = 0; i < 2; ++i) archive.ReleaseLast();
}

// Linux XP2 RVA 0x26d16a0
CivicTypes CivicResearchContract::GetCivic() const {
    return m_goalCivic.m_value;
}

} // namespace GameCore::AI::Control
