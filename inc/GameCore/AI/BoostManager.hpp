#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { struct BoostSupport; }
namespace GameCore::Definition { class Boost; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/TechTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
