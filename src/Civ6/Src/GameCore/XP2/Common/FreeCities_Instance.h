#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit; }
namespace GameCore::FreeCities { class Manager; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    Instance();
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

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
inline int GameCore::FreeCities::Instance::GetIndex() const {
    return m_cityIndex;
}
inline const GameCore::PlotCoord & GameCore::FreeCities::Instance::GetLocation() const { return m_cityLocation; }
namespace GameCore::FreeCities {
inline int Instance::GetX() const {
    return m_cityLocation.x;
}
}
namespace GameCore::FreeCities {
inline int Instance::GetY() const {
    return m_cityLocation.y;
}
}
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

// Linux XP2 RVA 0x2167860
inline const int GameCore::FreeCities::Instance::GetUrbanDefenses() const {
    return m_iUrbanDefenses;
}
