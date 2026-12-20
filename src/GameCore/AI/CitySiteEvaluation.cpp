#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "Serialization/StringStream.hpp"
#include "Simulation/CityAIStream.hpp"

#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2112ee0
CitySiteEvaluation& CitySiteEvaluation::operator=(const CitySiteEvaluation&) = default;

// Linux XP2 RVA 0x21131d0
void CitySiteEvaluation::Initialize(int i) {
    Condition = CitySiteConditions{i};
}

// Linux XP2 RVA 0x2129e00
CitySiteEvaluation::CitySiteEvaluation(GameCore::AI::CitySiteEvaluation &&) = default;

// Linux XP2 RVA 0x212a010
CitySiteEvaluation::CitySiteEvaluation(const CitySiteEvaluation&) = default;

// XP2 pending 0x2191fa0
AutoVariableString CitySiteEvaluation::toString() const {
    /* XP2 assembly
    0x2191fa0: push   r14
    0x2191fa2: push   rbx
    0x2191fa3: push   rax
    0x2191fa4: mov    r14,rsi
    0x2191fa7: mov    rbx,rdi
    0x2191faa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2191faf: mov    esi,0x40
    0x2191fb4: mov    rdi,rbx
    0x2191fb7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2191fbc: mov    edx,DWORD PTR [r14]
    0x2191fbf: mov    ecx,DWORD PTR [r14+0x4]
    0x2191fc3: mov    r8d,DWORD PTR [r14+0x8]
    0x2191fc7: lea    rsi,[rip+0xc9d7f1]        # 2e2f7bf <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x12f>
    0x2191fce: xor    eax,eax
    0x2191fd0: mov    rdi,rbx
    0x2191fd3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2191fd8: lea    rsi,[r14+0x10]
    0x2191fdc: mov    rdi,rbx
    0x2191fdf: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2191fe4: lea    rsi,[rip+0xc9d803]        # 2e2f7ee <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x15e>
    0x2191feb: mov    rdi,rbx
    0x2191fee: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2191ff3: lea    rsi,[r14+0x28]
    0x2191ff7: mov    rdi,rbx
    0x2191ffa: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2191fff: lea    rsi,[rip+0xc9d7f4]        # 2e2f7fa <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x16a>
    0x2192006: mov    rdi,rbx
    0x2192009: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x219200e: lea    rsi,[r14+0x40]
    0x2192012: mov    rdi,rbx
    0x2192015: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219201a: lea    rsi,[rip+0xc9d7e4]        # 2e2f805 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x175>
    0x2192021: mov    rdi,rbx
    0x2192024: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2192029: add    r14,0x58
    0x219202d: mov    rdi,rbx
    0x2192030: mov    rsi,r14
    0x2192033: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2192038: mov    rax,rbx
    0x219203b: add    rsp,0x8
    0x219203f: pop    rbx
    0x2192040: pop    r14
    0x2192042: ret
    0x2192043: mov    r14,rax
    0x2192046: mov    rdi,rbx
    0x2192049: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219204e: mov    rdi,r14
    0x2192051: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2191fa0);
}

// Linux XP2 RVA 0x2192660
void CitySiteEvaluation::AddSubValue(int value, const String::Basic& subType) {
    // Resolve the condition indices from the active repository (0x1fc8bf5 onward).
    const auto matches = [this](const char* name) {
        return Condition == Types::GetIndex(static_cast<CitySiteConditions>(Utilities::MakeHash(name)));
    };
    const auto add = [value](int& slot) { slot = static_cast<int>(static_cast<unsigned>(slot) + value); };
    if (matches("Total Yield") || matches("Inner Ring Yield")) {
        if (const auto* row = Definitions::GetYieldDefinitions().Find(Utilities::MakeHash(subType.c_str())))
            add(YieldValues.at(row->GetCollectionIndex()));
    } else if (matches("Specific Resource")) {
        if (const auto* row = Definitions::GetResourceDefinitions().Find(Utilities::MakeHash(subType.c_str())))
            add(ResourceValues.at(row->GetCollectionIndex()));
    } else if (matches("Specific Feature")) {
        const auto& features = Definitions::GetFeatureDefinitions();
        const auto* row = features.Find(Utilities::MakeHash(subType.c_str()));
        if (!row) return;
        auto& slot = FeatureValues.at(row->GetCollectionIndex());
        if (row->IsNaturalWonder()) {
            // 0x21927ad indexes the matched feature again for every natural wonder.
            for (const auto& feature : features)
                if (feature->IsNaturalWonder()) add(slot);
        } else add(slot);
    } else if (matches("Resource Class")) {
        const auto hash = Utilities::MakeHash(subType.c_str());
        if (hash == Utilities::MakeHash("RESOURCECLASS_BONUS")) add(ResourceClassValues[0]);
        else if (hash == Utilities::MakeHash("RESOURCECLASS_LUXURY")) add(ResourceClassValues[1]);
        else if (hash == Utilities::MakeHash("RESOURCECLASS_STRATEGIC")) add(ResourceClassValues[2]);
    }
}

// Linux XP2 RVA 0x2192520
CitySiteEvaluation::CitySiteEvaluation() : ThresholdValue(0), Value(0) {
    // Standalone turn owners can be constructed before the game context.
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        ResetDefinitionValues();
    ResourceClassValues.assign(3, 0);
}

void CitySiteEvaluation::ResetDefinitionValues() {
    ResourceValues.assign(Definitions::GetResourceDefinitions().GetCount(), 0);
    FeatureValues.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
    YieldValues.assign(Definitions::GetYieldDefinitions().GetCount(), 0);
}

} // namespace GameCore::AI

namespace Serialization {

// Linux XP2 RVA 0x211e6c0
OStream& operator<<(OStream& out, const GameCore::AI::CitySiteEvaluation& site) {
    using namespace GameCore::Definitions;
    CityAI::requireDefinitions();
    CityAI::put(out.bytes, 4u, site.Condition, site.ThresholdValue, site.Value);
    CityAI::writeIndexed(out.bytes, site.YieldValues, GetYieldDefinitions());
    CityAI::writeIndexed(out.bytes, site.ResourceValues, GetResourceDefinitions());
    CityAI::writeIndexed(out.bytes, site.FeatureValues, GetFeatureDefinitions());
    CityAI::writeValues(out.bytes, site.ResourceClassValues);
    Simulation::MessageStream::WriteString(out.bytes, site.TooltipString);
    return out;
}

// Linux XP2 RVA 0x211e790
IStream& operator>>(IStream& in, GameCore::AI::CitySiteEvaluation& site) {
    using namespace GameCore::Definitions;
    CityAI::requireDefinitions();
    CityAI::version(in.bytes, 4);
    CityAI::get(in.bytes, site.Condition, site.ThresholdValue, site.Value);
    CityAI::readIndexed(in.bytes, site.YieldValues, GetYieldDefinitions());
    CityAI::readIndexed(in.bytes, site.ResourceValues, GetResourceDefinitions());
    CityAI::readIndexed(in.bytes, site.FeatureValues, GetFeatureDefinitions());
    CityAI::readValues(in.bytes, site.ResourceClassValues);
    Simulation::MessageStream::ReadString(in.bytes, site.TooltipString);
    return in;
}

} // namespace Serialization
