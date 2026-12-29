#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_TestAll.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_TestAny.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"

#include <cassert>
#include <string_view>

int main() {
    using namespace GameEffects;
    using namespace GameEffects::RequirementSets;
    using namespace std::literals;

    TypeInfo all, any;
    TestAll::GetTypeInfo(all);
    TestAny::GetTypeInfo(any);
    assert(TestAll::GetTypeName() == "REQUIREMENTSET_TEST_ALL"sv);
    assert(TestAny::GetTypeName() == "REQUIREMENTSET_TEST_ANY"sv);
    assert(all.GetCommonName() == "Test All"sv);
    assert(any.GetCommonName() == "Test Any"sv);
    assert(std::string_view(all.GetDescription()).find("*all*") != std::string_view::npos);
    assert(std::string_view(any.GetDescription()).find("*any*") != std::string_view::npos);

    IRequirementSet::OnStateChangedEvent changed;
    int calls = 0;
    auto handle = changed.Subscribe([&](const IRequirementSet*, RequirementState old, RequirementState next) {
        assert(old == RequirementState::NotMet && next == RequirementState::MetOnce);
        ++calls;
    });
    changed.Dispatch(nullptr, RequirementState::NotMet, RequirementState::MetOnce);
    assert(calls == 1);
    assert(changed.Unsubscribe(handle));
    changed.Dispatch(nullptr, RequirementState::MetOnce, RequirementState::Met);
    assert(calls == 1);
}
