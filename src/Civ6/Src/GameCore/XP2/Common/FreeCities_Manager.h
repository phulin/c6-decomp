#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::FreeCities { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::FreeCities { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::FreeCities::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::FreeCities::Manager &);
}

namespace GameCore::FreeCities {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::FreeCities::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::FreeCities::Manager &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    static const int BARBARIAN_TRIBEMANAGER_LOGGING = -563505654;
private:
    FAutoArchiveClassContainer<GameCore::FreeCities::Manager> m_syncArchive;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::FreeCities::Manager> m_priority;
    FAutoVariable<::Types::Vector<GameCore::FreeCities::Instance, ::Types::LinearAlloc::Default<1, 0> >, GameCore::FreeCities::Manager> m_freeCities;
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;
    GameCore::Message::Handle m_cityLocationHandle;
    GameCore::Message::Handle m_cityTransferredHandle;
    GameCore::Message::Handle m_improvementPillagedHandle;
    GameCore::Message::Handle m_buildingPillagedHandle;
    GameCore::Message::Handle m_districtPillagedHandle;
    GameCore::Message::Handle m_combatOccurredHandle;
public:
    // XP2 declaration 0x294dd50
    static const GameCore::FreeCities::Manager & Get();
    // XP2 declaration 0x294dd70
    static GameCore::FreeCities::Manager & Edit();
    // XP2 declaration 0x294dd90
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x294de10
    static GameCore::FreeCities::Manager * CreateComponent();
    // XP2 declaration 0x294de80
    Manager();
    // XP2 declaration 0x294e0b0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x294e150
    virtual void Uninitialize();
    // XP2 declaration 0x294e0c0
    virtual void Reset();
    // XP2 declaration 0x294e170
    void InitializePlayer(GameCore::Player::Instance * freeCitiesPlayer);
    // XP2 declaration 0x294e1f0
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2cead50
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x294e8f0
    const GameCore::FreeCities::Instance * GetFreeCityAt(const GameCore::PlotCoord & location) const;
private:
    // XP2 declaration 0x294da20
    void InitializeSignals();
    // XP2 declaration 0x294e100
    void UninitializeSignals();
    // XP2 declaration 0x294e290
    void OnCityTransferred(const GameCore::City::Instance * oldCity, GameCore::PlayerTypes newOwner, GameCore::CityTransferTypes transfer);
    // XP2 declaration 0x294e400
    void OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x294e530
    void OnBuildingPillaged(const GameCore::City::Instance * city, GameCore::BuildingTypes building, bool pillaged);
    // XP2 declaration 0x294e630
    void OnDistrictPillaged(GameCore::District::Instance * district);
    // XP2 declaration 0x294e740
    void OnCombatOccurred(const GameCore::Combat::Results & combat);
    // XP2 declaration 0x294e870
    void RetaliateForCityAt(const GameCore::PlotCoord & location, GameCore::PlayerTypes target);
    // XP2 declaration 0x294e7f0
    GameCore::PlotCoord GetFreeCityLocation(GameCore::PlayerTypes player, int cityNumber);
};

} // namespace GameCore::FreeCities
