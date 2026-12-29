#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class IModifierFactory; }
namespace GameEffects { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class ModifierLibrary {
    GameEffects::Instance & m_GameEffects;
    GameEffects::FactoryRepository<unsigned int, std::shared_ptr<GameEffects::IModifierFactory> > m_ModifierFactories;
public:
    // XP2 declaration 0x232ec40
    ModifierLibrary(GameEffects::Instance & gameEffects);
    ModifierLibrary(const GameEffects::ModifierLibrary &);
    ModifierLibrary(GameEffects::ModifierLibrary &&);
    GameEffects::ModifierLibrary & operator=(const GameEffects::ModifierLibrary &);
    GameEffects::ModifierLibrary & operator=(GameEffects::ModifierLibrary &&);
    // XP2 declaration 0x232ec60
    // XP2 declaration 0x232ec80
    virtual ~ModifierLibrary() {}
    // XP2 declaration 0x232eca0
    void Initialize();
    // XP2 declaration 0x241ba10
    GameEffects::ModifierFactoryReference GetModifierFactoryByType(GameEffects::ModifierTypeId typeId) const;
};

} // namespace GameEffects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
namespace GameEffects {
inline ModifierLibrary::ModifierLibrary(GameEffects::Instance& gameEffects)
    : m_GameEffects(gameEffects) {}
}
namespace GameEffects {
inline ModifierFactoryReference ModifierLibrary::GetModifierFactoryByType(ModifierTypeId typeId) const {
    return m_ModifierFactories.Find(typeId);
}
}
