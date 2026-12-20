#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "Serialization/StringStream.hpp"
#include "Simulation/CityAIStream.hpp"

#include "GameCore/Map/Plot/Yields.hpp"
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

// XP2 pending 0x2129e00
CitySiteEvaluation::CitySiteEvaluation(GameCore::AI::CitySiteEvaluation &&) {
    /* XP2 assembly
    0x2129e00: push   rbp
    0x2129e01: push   r15
    0x2129e03: push   r14
    0x2129e05: push   r13
    0x2129e07: push   r12
    0x2129e09: push   rbx
    0x2129e0a: push   rax
    0x2129e0b: mov    r13,rsi
    0x2129e0e: mov    rbx,rdi
    0x2129e11: mov    eax,DWORD PTR [r13+0x8]
    0x2129e15: mov    DWORD PTR [rbx+0x8],eax
    0x2129e18: mov    rax,QWORD PTR [r13+0x0]
    0x2129e1c: mov    QWORD PTR [rbx],rax
    0x2129e1f: lea    r14,[rbx+0x10]
    0x2129e23: lea    rsi,[r13+0x10]
    0x2129e27: mov    rdi,r14
    0x2129e2a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e2f: lea    r15,[rbx+0x28]
    0x2129e33: lea    rsi,[r13+0x28]
    0x2129e37: mov    rdi,r15
    0x2129e3a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e3f: lea    r12,[rbx+0x40]
    0x2129e43: lea    rsi,[r13+0x40]
    0x2129e47: mov    rdi,r12
    0x2129e4a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e4f: lea    rbp,[rbx+0x58]
    0x2129e53: lea    rsi,[r13+0x58]
    0x2129e57: mov    rdi,rbp
    0x2129e5a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e5f: add    rbx,0x70
    0x2129e63: add    r13,0x70
    0x2129e67: mov    rdi,rbx
    0x2129e6a: mov    rsi,r13
    0x2129e6d: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2129e72: add    rsp,0x8
    0x2129e76: pop    rbx
    0x2129e77: pop    r12
    0x2129e79: pop    r13
    0x2129e7b: pop    r14
    0x2129e7d: pop    r15
    0x2129e7f: pop    rbp
    0x2129e80: ret
    0x2129e81: mov    rbx,rax
    0x2129e84: mov    rdi,rbp
    0x2129e87: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129e8c: jmp    2129e91
    0x2129e8e: mov    rbx,rax
    0x2129e91: mov    rdi,r12
    0x2129e94: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129e99: jmp    2129e9e
    0x2129e9b: mov    rbx,rax
    0x2129e9e: mov    rdi,r15
    0x2129ea1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129ea6: jmp    2129eab
    0x2129ea8: mov    rbx,rax
    0x2129eab: mov    rdi,r14
    0x2129eae: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129eb3: mov    rdi,rbx
    0x2129eb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2129e00);
}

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
