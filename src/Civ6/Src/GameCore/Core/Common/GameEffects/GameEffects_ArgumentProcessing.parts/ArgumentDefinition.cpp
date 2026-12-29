#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "au/GameEffects/ArgumentDefinition.cpp.h"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x2325d80
ArgumentDefinition::ArgumentDefinition(ArgumentString name, ArgumentString value)
    : Name(std::move(name)), Value(std::move(value)) {}

// Linux XP2 RVA 0x2325dd0
ArgumentDefinition::ArgumentDefinition(ArgumentString name, ArgumentString value,
                                       ArgumentString function, ArgumentString extra,
                                       ArgumentString secondExtra)
    : Name(std::move(name)), Value(std::move(value)), Function(std::move(function)),
      Extra(std::move(extra)), SecondExtra(std::move(secondExtra)) {}

} // namespace GameEffects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "au/GameEffects/ArgumentFunction.cpp.h"

#include <algorithm>

namespace GameEffects {

// Linux XP2 RVA 0x2325c30
void ArgumentFunction::Add(ArgumentFunction* fn) {
    GetFunctions().push_back(fn);
}

// Linux XP2 RVA 0x2325c80
void ArgumentFunction::Remove(ArgumentFunction* fn) {
    auto& functions = GetFunctions();
    functions.erase(std::remove(functions.begin(), functions.end(), fn), functions.end());
}

// Linux XP2 RVA 0x2325ce0
std::vector<ArgumentFunction*, Memory::Allocator<ArgumentFunction*>>& ArgumentFunction::GetFunctions() {
    static std::vector<ArgumentFunction*, Memory::Allocator<ArgumentFunction*>> ms_Instance;
    return ms_Instance;
}

} // namespace GameEffects
