#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

namespace GameEffects::Objects {

class Emergency : public GameEffects::Objects::ModifierObject, public GameEffects::IEmergencyInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::ICityInterface {
    GameEffects::EmergencyReference m_Emergency;
public:
    // XP2 declaration 0x23eaba0
    Emergency(const GameEffects::EmergencyReference & emergency);
    // XP2 declaration 0x23eac60
    virtual ~Emergency() = default;
    // XP2 declaration 0x23eac80
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23eae80
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23eafa0
    virtual std::string ToString() const;
    // XP2 declaration 0x23eb110
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23eaca0
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23eace0
    virtual std::string GetName() const;
    // XP2 declaration 0x23eb120
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23eb1e0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23eb260
    virtual const GameEffects::EmergencyReference GetEmergency() const;
    // XP2 declaration 0x23eb280
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23eb2a0
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23eb2c0
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23eb2f0
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23eb320
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23eb340
    virtual GameCore::City::Instance * EditCity();
    // XP2 declaration 0x23eb3c0
    virtual const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23eb440
    virtual GameCore::Player::ComponentID GetCityComponentId() const;
};

} // namespace GameEffects::Objects
