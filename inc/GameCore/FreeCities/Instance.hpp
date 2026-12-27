#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit; }
namespace GameCore::FreeCities { class Manager; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::FreeCities { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::FreeCities::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::FreeCities::Instance &);
}

namespace GameCore::FreeCities {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::FreeCities::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::FreeCities::Instance &);
    friend class Manager;
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;
    int m_cityIndex;
    GameCore::PlotCoord m_cityLocation;
    bool m_living;
    int m_turnsSinceLastUnit;
    int m_iUrbanDefenses;
    GameCore::PlayerTypes m_retaliationTarget;
    GameCore::IDType m_retaliationBehaviorTree;
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> m_buildableUnits;
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> m_buildableWalls;
public:
    // XP2 declaration 0x294bc80
    Instance() = default;
    // XP2 declaration 0x294bce0
    void Initialize(GameCore::Player::Instance * player, const GameCore::City::Instance * referenceCity, int index);
    // XP2 declaration 0x294c230
    void Reset();
    // XP2 declaration 0x294c2a0
    void Uninitialize();
    // XP2 declaration 0x2cb2690
    int GetIndex() const;
    // XP2 declaration 0x2cb2630
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2cb26a0
    int GetX() const;
    // XP2 declaration 0x2cb26b0
    int GetY() const;
    // XP2 declaration 0x2167860
    const int GetUrbanDefenses() const;
    // XP2 declaration 0x294bc20
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x294bbc0
    void InitializeSignals();
    // XP2 declaration 0x294c2b0
    void SetAlive(bool living);
    // XP2 declaration 0x294c420
    void OnTurnActivate();
    // XP2 declaration 0x294cbd0
    bool StartRetaliationBehaviorTree(GameCore::PlayerTypes target);
    // XP2 declaration 0x294c040
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > CreateUnits(const char * tag, const GameCore::PlotCoord & location, int range, int numUnits);
};

} // namespace GameCore::FreeCities
