#pragma once
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
namespace GameEffects {
inline ArgumentProcessor::~ArgumentProcessor() = default;
}
namespace GameEffects {
inline const ArgumentDefinition* ArgumentProcessor::FindArgument(ArgumentName name) const {
    for (const auto& arg : *m_Arguments)
        if (name.compare(arg.Name.c_str()) == 0) return &arg;
    return nullptr;
}
}
