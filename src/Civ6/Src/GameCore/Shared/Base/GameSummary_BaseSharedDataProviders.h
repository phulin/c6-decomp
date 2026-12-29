#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::GameSummary {

class GeneralPlayerDataProvider : public GameCore::GameSummary::TurnDataProvider {
public:
    // XP2 declaration 0x2642c80
    virtual void ProvideData();
protected:
    // XP2 declaration 0x2642e40
    virtual bool Initialize(GameCore::Game::Instance & game);
    // XP2 declaration 0x2643710
    virtual void CollectGameTurnData(GameCore::Game::Instance & game, int iTurn);
    // XP2 declaration 0x2643840
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int turn);
    // XP2 declaration 0x2643b20
    void CollectCityTurnData(const GameCore::City::Instance & city, int turn);
    // XP2 declaration 0x2642d00
    void ProvideGameData(GameCore::Game::Instance & game);
    // XP2 declaration 0x2642e00
    void ProvidePlayerData(GameCore::Player::Instance & player);
    // XP2 declaration 0x2643e40
    void OnBuildingConstructed(const GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, bool originalConstruction);
    // XP2 declaration 0x2643f50
    void OnCityBuilt(const GameCore::City::Instance * city);
    // XP2 declaration 0x2644010
    void OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x26440d0
    void OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city);
    // XP2 declaration 0x2644150
    void OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x26441d0
    void OnCombatOccurred(const GameCore::Combat::Results & combatResult);
    // XP2 declaration 0x2644520
    void OnDistrictConstructed(const GameCore::District::Instance * district);
    // XP2 declaration 0x26445f0
    void OnFindWonder(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2644660
    void OnGreatPersonCreated(const GameCore::Unit::Instance * greatPerson);
    // XP2 declaration 0x26446e0
    void OnNuclearWeaponDetonated(const GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2644750
    void OnPlayerTriggerGoodyHut(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x26447c0
    void OnReligionFounded(GameCore::PlayerTypes eFounder, GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2644890
    void OnUnitCreated(const GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2644930
    void OnWarDeclared(const GameCore::Player::Instance * attacker, const GameCore::Player::Instance * defender);
};

} // namespace GameCore::GameSummary
