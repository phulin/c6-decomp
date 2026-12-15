#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/IRequirementSetFactory.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

namespace GameEffects {

class RequirementLibrary {
public:
    RequirementLibrary();
    virtual ~RequirementLibrary();
    void Initialize();
    GameEffects::IRequirementFactory* GetRequirementFactoryByType(std::uint32_t type) const;
    GameEffects::IRequirementSetFactory* GetRequirementSetFactoryByType(std::uint32_t type) const;

    void Register(std::uint32_t type, std::unique_ptr<GameEffects::IRequirementFactory> factory);
    void Register(std::uint32_t type, std::unique_ptr<GameEffects::IRequirementSetFactory> factory);

private:
    std::vector<std::uint32_t> leaves_, sets_;
    std::vector<std::tuple<std::uint32_t, std::unique_ptr<GameEffects::IRequirementFactory>>> factories_;
    std::vector<std::tuple<std::uint32_t, std::unique_ptr<GameEffects::IRequirementSetFactory>>> set_factories_;
};

} // namespace GameEffects
