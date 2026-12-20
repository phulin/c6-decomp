#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"

#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x2052df0
ModifierAnalyzer::ModifierAnalyzer(const GameCore::AI::ModifierAnalyzer & other) {
    /* XP2 assembly
    0x2052df0: push   r14
    0x2052df2: push   rbx
    0x2052df3: push   rax
    0x2052df4: mov    rbx,rsi
    0x2052df7: mov    r14,rdi
    0x2052dfa: mov    eax,DWORD PTR [rbx+0x10]
    0x2052dfd: mov    DWORD PTR [r14+0x10],eax
    0x2052e01: movups xmm0,XMMWORD PTR [rbx]
    0x2052e04: movups XMMWORD PTR [r14],xmm0
    0x2052e08: lea    rdi,[r14+0x18]
    0x2052e0c: lea    rsi,[rbx+0x18]
    0x2052e10: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2052e15: mov    rax,QWORD PTR [rbx+0x30]
    0x2052e19: mov    QWORD PTR [r14+0x30],rax
    0x2052e1d: add    rsp,0x8
    0x2052e21: pop    rbx
    0x2052e22: pop    r14
    0x2052e24: ret
    */
    // RequestLinearBlock copies, then destroys the source. GrantAbility
    // reserves every link before filling any slot, so live growth never
    // relocates an owned payload. Reject that unsafe case explicitly.
    if (other.EffectAnalyzerData) throw std::logic_error("copying owned AI analysis data");
    EffectAnalyzer = other.EffectAnalyzer;
    CollectionAnalyzer = other.CollectionAnalyzer;
    SubjectRequirementHash = other.SubjectRequirementHash;
    ModifierId = other.ModifierId;
}

// Linux XP2 RVA 0x20e7c70
ModifierAnalyzer::ModifierAnalyzer() = default;

// Linux XP2 RVA 0x20e7c90
ModifierAnalyzer::~ModifierAnalyzer() {
    delete EffectAnalyzerData;
}

} // namespace GameCore::AI

namespace Simulation::AICities {
void AppendTreeModifiers(GameCore::AI::TreeModifierLists& lists, const char* query, const char* type, const char* level) {
    auto* game = GameCore::Context::Globals::GetGame();
    auto& list = lists.emplace_back();
    if (!game || !game->effects) return;
    auto& analyzer = game->GetGlobalAi().GetEffectAnalyzer();
    const auto& database = game->effects->GetDatabaseUtility();
    const auto definitions = level ? database.GetModifierDefinitions(query, type, level)
                                   : database.GetModifierDefinitions(query, type);
    list.reserve(definitions.size());
    for (const auto& definition : definitions)
        analyzer.InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(definition), list.emplace_back());
}
} // namespace Simulation::AICities
