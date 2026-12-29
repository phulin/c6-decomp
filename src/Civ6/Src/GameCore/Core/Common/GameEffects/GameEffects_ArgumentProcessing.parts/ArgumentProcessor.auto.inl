#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
namespace GameEffects {
}
namespace GameEffects {
inline const ArgumentDefinition* ArgumentProcessor::FindArgument(ArgumentName name) const {
    for (const auto& arg : *m_Arguments)
        if (name.compare(arg.Name.c_str()) == 0) return &arg;
    return nullptr;
}
}
