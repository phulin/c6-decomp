#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

using BoostFunction = std::function<bool (const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>;

} // namespace GameCore::AI

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI {

struct BoostSupport {
    ::String::Basic BehaviorTreeName;
    uint32 OperationNameHash;
    uint32 UniquenessHash;
    uint32 TestFunctionHash;
    GameCore::AI::BoostFunction BoostTestFunction;
    // XP2 declaration 0x21037b0
    BoostSupport();
    void Reset();
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { struct BoostSupport; }
namespace GameCore::Definition { class Boost; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class BoostManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BoostManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BoostManager &);
}

namespace GameCore::AI {

class BoostManager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BoostManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BoostManager &);
public:
    struct BoostManagement;
private:
    using BoostPresentValue = std::function<FixedPointT<8> (int)>;
    using TreeSystemName = std::function<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> (int)>;
public:
    struct BoostManagement {
        GameCore::IDType BehaviorTreeControlId;
        int BoostUniquenessHash;
    };
private:
    GameCore::Player::Instance * m_player;
    ::Types::Vector<GameCore::AI::BoostManager::BoostManagement, ::Types::LinearAlloc::Default<1, 0> > m_managedBoosts;
    ::Types::Vector<GameCore::AI::BoostSupport, ::Types::LinearAlloc::Default<1, 0> > m_supportFunctions;
    uint m_allowedActiveBoosts;
public:
    // XP2 declaration 0x1fc98a0
    BoostManager();
    // XP2 declaration 0x1fc9700
    void Initialize(GameCore::Player::Instance * player, uint allowedActiveBoosts);
    // XP2 declaration 0x1fc9940
    void Uninitialize();
    // XP2 declaration 0x1fc9970
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fca2b0
    void ManageBoosts(const ::Types::Vector<GameCore::TechTypes, ::Types::LinearAlloc::Default<1, 0> > & desiredTechs, const char * systemName);
    // XP2 declaration 0x1fc99c0
    void ManageBoosts(const ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > & desiredCivics, const char * systemName);
    // XP2 declaration 0x1fc9820
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x1fca490
    const GameCore::Definition::Boost * GetBoostPtr(GameCore::TechTypes tech);
    // XP2 declaration 0x1fc9ba0
    const GameCore::Definition::Boost * GetBoostPtr(GameCore::CivicTypes civic);
    // XP2 declaration 0x1fc9be0
    void ManageBoosts(const ::Types::Vector<const GameCore::Definition::Boost *, ::Types::LinearAlloc::Default<1, 0> > & desiredBoosts, GameCore::AI::BoostManager::BoostPresentValue valueFcn, GameCore::AI::BoostManager::TreeSystemName nameFcn);
};

} // namespace GameCore::AI

namespace GameCore::AI { struct BoostSupport; }
namespace GameCore::Definition { class Boost; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class BoostSupportFunctions {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_techBoostFunctions;
public:
    // XP2 declaration 0x1fca5c0
    BoostSupportFunctions();
    // XP2 declaration 0x1fca5f0
    void Initialize();
    // XP2 declaration 0x1fca9f0
    void Uninitialize();
    // XP2 declaration 0x1fc98e0
    void SetUpFunctions(::Types::Vector<GameCore::AI::BoostSupport, ::Types::LinearAlloc::Default<1, 0> > & boosts);
private:
    // XP2 declaration 0x1fcaa00
    bool HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcab20
    bool HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcab60
    bool HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcace0
    bool HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcae90
    bool NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcaee0
    bool CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcafe0
    bool NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcb000
    bool NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcb120
    bool NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
};

// Linux XP2 RVA 0x21037b0
inline BoostSupport::BoostSupport()
    : OperationNameHash(0xffffffffu), UniquenessHash(0), TestFunctionHash(0) {}

} // namespace GameCore::AI

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
namespace GameCore::AI {
inline const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::CivicTypes civic) {
    const auto & civicBoosts =
        Definitions::GetCivicDefinitions().At(static_cast<unsigned>(civic))->GetBoostCollectionRef();
    return civicBoosts.GetCount() != 0 ? civicBoosts.At(0) : nullptr;
}
}
namespace GameCore::AI {
inline const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::TechTypes tech) {
    const auto & techBoosts =
        Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(tech))->GetBoostCollectionReference();
    return techBoosts.GetCount() != 0 ? techBoosts.At(0) : nullptr;
}
}
