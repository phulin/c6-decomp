#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

namespace GameEffects::Objects {

class Alliance final : public GameEffects::Objects::ModifierObject, public GameEffects::IAllianceInterface, public GameEffects::IGameInterface {
    GameEffects::AllianceReference m_Alliance;
public:
    // XP2 declaration 0x23e7e50
    Alliance(const GameEffects::AllianceReference & alliance);
    // XP2 declaration 0x23e7f00
    virtual ~Alliance() = default;
    // XP2 declaration 0x23e7f20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23e80e0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23e81a0
    virtual std::string ToString() const;
    // XP2 declaration 0x23e8310
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23e7f40
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23e7f80
    virtual std::string GetName() const;
    // XP2 declaration 0x23e8320
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e83e0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e8460
    virtual const GameEffects::AllianceReference GetAlliance() const;
    // XP2 declaration 0x23e8480
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23e84a0
    virtual const GameCore::Game::Instance * GetGame() const;
};

} // namespace GameEffects::Objects
