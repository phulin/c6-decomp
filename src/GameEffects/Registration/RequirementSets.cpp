// Registers every requirement set type on startup, in XP2's order. XP2 keeps each
// registration beside its type and compiles them all as one file.
#include "GameEffects/AutoRegister.hpp"
#include "au/GameEffects/Registration/RequirementSets.cpp.h"

#define REGISTER(type) \
    namespace GameEffects::RequirementSets { class type; } \
    extern template class GameEffects::AutoRegister<GameEffects::IRequirementSetFactory, \
        GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::type>>; \
    static GameEffects::AutoRegister<GameEffects::IRequirementSetFactory, \
        GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::type>> s_##type;

namespace GameEffects { class IRequirementSetFactory; }
namespace GameEffects::Factories { template<class> class RequirementSetFactory; }

REGISTER(TestAll)
REGISTER(TestAny)
