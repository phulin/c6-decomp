#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game { class Stats; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Stats &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Stats &);
}

namespace GameCore::Game {

class Stats : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Stats &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Stats &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::Stats> m_syncArchive;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Stats> m_aiNumUnitsConstructed;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>, GameCore::Game::Stats> m_wondersBuilt;
    FAutoVariable<int, GameCore::Game::Stats> m_TotalAlliancesFormed;
    FAutoVariable<int, GameCore::Game::Stats> m_TotalEmergencyAlliancesFormed;
    FAutoVariable<int, GameCore::Game::Stats> m_TotalFreeCities;
    FAutoVariable<int, GameCore::Game::Stats> m_SmallestEmergencyAllianceSize;
    FAutoVariable<int, GameCore::Game::Stats> m_LargestEmergencyAllianceSize;
    FAutoVariable<float, GameCore::Game::Stats> m_AverageEmergencyAllianceSize;
    FAutoVariable<int, GameCore::Game::Stats> m_NumUnitsKilled;
    const GameCore::Game::Instance * m_pGame;
    GameCore::Message::Handle m_buildingConstructedHandle;
public:
    // XP2 declaration 0x2a1b730
    static const GameCore::Game::Stats & Get();
    // XP2 declaration 0x2a1b750
    static GameCore::Game::Stats & Edit();
    // XP2 declaration 0x2a1b770
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a1b7f0
    static GameCore::Game::Stats * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2a1c4d0
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2a1b860
    Stats();
    // XP2 declaration 0x2a1bc40
    // XP2 declaration 0x2a1bd80
    virtual ~Stats();
    // XP2 declaration 0x2a1bda0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2a1beb0
    virtual void Uninitialize();
    // XP2 declaration 0x2a1bee0
    virtual void Reset();
    // XP2 declaration 0x2a1c010
    virtual void DoTurn();
    // XP2 declaration 0x2a1c020
    void UnitConstructed(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x29c7510
    int GetNumUnitsConstructed(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2a1be80
    void OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool original);
    // XP2 declaration 0x28bcd80
    int GetNumBuildingsBuilt(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x2c88de0
    int GetTotalAlliancesFormed() const;
    // XP2 declaration 0x2c88df0
    int GetTotalEmergencyAlliances() const;
    // XP2 declaration 0x2c88e00
    int GetTotalFreeCities() const;
    // XP2 declaration 0x2c88e10
    int GetSmallestEmergencyAllianceSize() const;
    // XP2 declaration 0x2c88e20
    int GetLargestEmergencyAllianceSize() const;
    // XP2 declaration 0x2c88e30
    float GetAverageEmergencyAllianceSize() const;
    // XP2 declaration 0x241f0f0
    int GetNumUnitsKilled() const;
    // XP2 declaration 0x2a1c080
    void OnCombatOccuredBeforeSignal(const GameCore::Combat::Results & pCombat);
private:
    // XP2 declaration 0x2a1c040
    void IncrementNumUnitsConstructed(GameCore::UnitTypes eUnit);
};

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
inline int GameCore::Game::Stats::GetNumUnitsKilled() const { return m_NumUnitsKilled.get(); }

namespace GameCore::Game {
inline int Stats::GetNumBuildingsBuilt(GameCore::BuildingTypes building) const {
    return m_wondersBuilt.get()[static_cast<int>(building)];
}
}
namespace GameCore::Game {
inline int Stats::GetNumUnitsConstructed(GameCore::UnitTypes eUnit) const {
    return m_aiNumUnitsConstructed.get()[static_cast<uint>(eUnit)];
}
}

namespace GameCore::Game {
inline GameCore::Game::Instance & Stats::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}
}
inline int GameCore::Game::Stats::GetTotalAlliancesFormed() const { return m_TotalAlliancesFormed.get(); }
inline int GameCore::Game::Stats::GetTotalEmergencyAlliances() const { return m_TotalEmergencyAlliancesFormed.get(); }
inline int GameCore::Game::Stats::GetTotalFreeCities() const { return m_TotalFreeCities.get(); }
inline int GameCore::Game::Stats::GetSmallestEmergencyAllianceSize() const { return m_SmallestEmergencyAllianceSize.get(); }
inline int GameCore::Game::Stats::GetLargestEmergencyAllianceSize() const { return m_LargestEmergencyAllianceSize.get(); }
inline float GameCore::Game::Stats::GetAverageEmergencyAllianceSize() const {
    return m_AverageEmergencyAllianceSize.get();
}
