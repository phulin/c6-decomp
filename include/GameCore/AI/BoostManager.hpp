#pragma once
#include "Serialization/BoostStream.hpp"

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "String/Basic.hpp"
#include <functional>

namespace GameCore::AI {

class BoostManager {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const BoostManager&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, BoostManager&);
    friend struct CultureLifetimeTest;
    friend struct ImprovementTimingTest;
public:
    void Initialize(GameCore::Player::Instance * player, unsigned int allowedActiveBoosts);
    // XP2 declaration 0x1fc9820
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    BoostManager();
    bool boundTo(const Player::Instance& player) const;
    void Uninitialize();
    // XP2 declaration 0x1fc9970
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    void ManageBoosts(const ::Types::Vector<CivicTypes, ::Types::LinearAlloc::Default<1, 0>>& desiredCivics,
                      const char* systemName);
    void ManageBoosts(const ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>>& desiredTechs,
                      const char* systemName);
private:
    using BoostPresentValue = std::function<FixedPointT<8>(int)>;
    using TreeSystemName = std::function<String::Basic(int)>;

    const Definition::Boost* GetBoostPtr(CivicTypes civic);
    const Definition::Boost* GetBoostPtr(TechTypes tech);
    void ManageBoosts(const ::Types::Vector<const Definition::Boost*, ::Types::LinearAlloc::Default<1, 0>>& desiredBoosts,
                      BoostPresentValue valueFcn, TreeSystemName nameFcn);
public:
    ~BoostManager();
    // XP2 declaration 0x2043ab0
    GameCore::AI::BoostManager & operator=(GameCore::AI::BoostManager &&);
private:
    GameCore::Player::Instance * m_player = nullptr;  // 0x0
    struct BoostManagement {
        unsigned int BehaviorTreeControlId;
        int BoostUniquenessHash;
    };
    ::Types::Vector<BoostManagement, ::Types::LinearAlloc::Default<1, 0>> m_managedBoosts;  // 0x8
    ::Types::Vector<GameCore::AI::BoostSupport, ::Types::LinearAlloc::Default<1, 0>> m_supportFunctions;  // 0x20
    unsigned int m_allowedActiveBoosts;  // 0x38
};

} // namespace GameCore::AI
