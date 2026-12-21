#include "GameEffects/ArgumentFunction.hpp"
#include "GameEffects/Memory/Allocator.inl"

#include <algorithm>

namespace GameEffects {

// Linux XP2 RVA 0x2325c10
ArgumentFunction::ArgumentFunction() {
    Add(this);
}

// Linux XP2 RVA 0x2325cd0
// Linux XP2 RVA 0x233df80
ArgumentFunction::~ArgumentFunction() {
    Remove(this);
}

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
