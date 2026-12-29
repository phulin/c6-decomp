#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.parts/RequirementLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/RequirementLibrary.cpp.h"

#include <algorithm>
#include <tuple>

namespace GameEffects {

// Linux XP2 RVA 0x2336130
RequirementLibrary::RequirementLibrary() {
    const auto& requirementFactories = Registry<IRequirementFactory>::GetTypes();
    m_RequirementFactoryIndex.clear();
    m_RequirementFactoryIndex.reserve(requirementFactories.size());
    for (const auto& factory : requirementFactories) {
        m_RequirementFactoryIndex.emplace_back(GameCore::Utilities::MakeHash(factory->GetTypeName()));
    }

    const auto& requirementSetFactories = Registry<IRequirementSetFactory>::GetTypes();
    m_RequirementSetFactoryIndex.clear();
    m_RequirementSetFactoryIndex.reserve(requirementSetFactories.size());
    for (const auto& factory : requirementSetFactories) {
        m_RequirementSetFactoryIndex.emplace_back(GameCore::Utilities::MakeHash(factory->GetTypeName()));
    }
}

// Linux XP2 RVA 0x23362c0
void RequirementLibrary::Initialize() {
}

// Linux XP2 RVA 0x23362d0
IRequirementFactory* RequirementLibrary::GetRequirementFactoryByType(RequirementTypeId typeId) const {
    const auto type = std::find(m_RequirementFactoryIndex.begin(), m_RequirementFactoryIndex.end(), typeId);
    if (type != m_RequirementFactoryIndex.end()) {
        auto& factories = Registry<IRequirementFactory>::GetTypes();
        const auto index = static_cast<std::size_t>(type - m_RequirementFactoryIndex.begin());
        return factories.at(index).get();
    }

    const auto factory = std::find_if(m_RequirementFactories.begin(), m_RequirementFactories.end(),
        // Linux XP2 RVA 0x23f98a0
        [&typeId](const std::tuple<unsigned int, std::unique_ptr<IRequirementFactory> >& entry) {
            return std::get<0>(entry) == typeId;
        });
    if (factory != m_RequirementFactories.end()) return std::get<1>(*factory).get();
    return nullptr;
}

// Linux XP2 RVA 0x2336380
IRequirementSetFactory* RequirementLibrary::GetRequirementSetFactoryByType(RequirementSetTypeId typeId) const {
    const auto type = std::find(m_RequirementSetFactoryIndex.begin(), m_RequirementSetFactoryIndex.end(), typeId);
    if (type != m_RequirementSetFactoryIndex.end()) {
        auto& factories = Registry<IRequirementSetFactory>::GetTypes();
        const auto index = static_cast<std::size_t>(type - m_RequirementSetFactoryIndex.begin());
        return factories.at(index).get();
    }

    const auto factory = std::find_if(m_RequirementSetFactories.begin(), m_RequirementSetFactories.end(),
        // Linux XP2 RVA 0x23f98b0
        [&typeId](const std::tuple<unsigned int, std::unique_ptr<IRequirementSetFactory> >& entry) {
            return std::get<0>(entry) == typeId;
        });
    if (factory != m_RequirementSetFactories.end()) return std::get<1>(*factory).get();
    return nullptr;
}

} // namespace GameEffects
