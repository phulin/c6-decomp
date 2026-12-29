#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Objects {

class District : public GameEffects::Objects::ModifierObject, public GameEffects::IDistrictInterface, public GameEffects::ICityInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
    GameCore::Player::ComponentID m_District;
    GameEffects::DistrictSubType m_SubType;
    int32_t m_SubValue;
public:
    // XP2 declaration 0x23e9e40
    District(const GameCore::District::Instance * district, GameEffects::DistrictSubType subType, int32_t subValue);
    // XP2 declaration 0x23e9f80
    virtual ~District() = default;
    // XP2 declaration 0x23e9fa0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23e9fc0
    virtual GameEffects::ModifierObjectReference GetPrimaryObject();
    // XP2 declaration 0x23ea0d0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23ea250
    virtual std::string ToString() const;
    // XP2 declaration 0x23ea5b0
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ea030
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23ea070
    virtual std::string GetName() const;
    // XP2 declaration 0x23ea460
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ea530
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ea5c0
    GameEffects::DistrictSubType GetDistrictSubType() const;
    // XP2 declaration 0x23ea5d0
    int32_t GetDistrictSubValue() const;
    // XP2 declaration 0x23ea5e0
    virtual GameCore::District::Instance * EditDistrict();
    // XP2 declaration 0x23e9fe0
    virtual const GameCore::District::Instance * GetDistrict() const;
    // XP2 declaration 0x23ea680
    virtual GameCore::Player::ComponentID GetDistrictComponentId() const;
    // XP2 declaration 0x23ea6c0
    virtual GameCore::City::Instance * EditCity();
    // XP2 declaration 0x23ea6f0
    virtual const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ea720
    virtual GameCore::Player::ComponentID GetCityComponentId() const;
    // XP2 declaration 0x23ea940
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23ea960
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23ea8d0
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23ea900
    virtual const GameCore::Player::List * GetTeamPlayers() const;
    // XP2 declaration 0x23ea790
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23ea630
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23ea7e0
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23ea800
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23ea830
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ea860
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23ea8b0
    virtual bool IsFixedLocation() const;
};

} // namespace GameEffects::Objects
