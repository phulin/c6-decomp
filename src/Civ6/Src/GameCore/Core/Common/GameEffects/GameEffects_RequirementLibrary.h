#pragma once

#include <memory>
#include <tuple>
#include <vector>

namespace GameEffects { class IRequirementFactory; }
namespace GameEffects { class IRequirementSetFactory; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class RequirementLibrary {
    std::vector<unsigned int, std::allocator<unsigned int> > m_RequirementFactoryIndex;
    std::vector<unsigned int, std::allocator<unsigned int> > m_RequirementSetFactoryIndex;
    std::vector<std::tuple<unsigned int, std::unique_ptr<GameEffects::IRequirementFactory, std::default_delete<GameEffects::IRequirementFactory> > >, std::allocator<std::tuple<unsigned int, std::unique_ptr<GameEffects::IRequirementFactory, std::default_delete<GameEffects::IRequirementFactory> > > > > m_RequirementFactories;
    std::vector<std::tuple<unsigned int, std::unique_ptr<GameEffects::IRequirementSetFactory, std::default_delete<GameEffects::IRequirementSetFactory> > >, std::allocator<std::tuple<unsigned int, std::unique_ptr<GameEffects::IRequirementSetFactory, std::default_delete<GameEffects::IRequirementSetFactory> > > > > m_RequirementSetFactories;
public:
    // XP2 declaration 0x2336130
    RequirementLibrary();
    RequirementLibrary(const GameEffects::RequirementLibrary &);
    RequirementLibrary(GameEffects::RequirementLibrary &&);
    GameEffects::RequirementLibrary & operator=(const GameEffects::RequirementLibrary &);
    GameEffects::RequirementLibrary & operator=(GameEffects::RequirementLibrary &&);
    // XP2 declaration 0x241dd80
    // XP2 declaration 0x2438de0
    virtual ~RequirementLibrary() = default;
    // XP2 declaration 0x23362c0
    void Initialize();
    // XP2 declaration 0x23362d0
    GameEffects::IRequirementFactory * GetRequirementFactoryByType(GameEffects::RequirementTypeId typeId) const;
    // XP2 declaration 0x2336380
    GameEffects::IRequirementSetFactory * GetRequirementSetFactoryByType(GameEffects::RequirementSetTypeId typeId) const;
};

} // namespace GameEffects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
