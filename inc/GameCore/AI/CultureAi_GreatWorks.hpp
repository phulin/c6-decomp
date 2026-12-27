#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/ParentPtr.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class CultureAi_GreatWorks; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CultureAi_GreatWorks &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CultureAi_GreatWorks &);
}

namespace GameCore::AI {

class CultureAi_GreatWorks : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CultureAi_GreatWorks &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CultureAi_GreatWorks &);
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;
    bool m_doneOffTurn;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_greatWorkValues;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_workingGreatWorkValues;
    ::Types::Vector<GameCore::Player::Operations::Request, ::Types::LinearAlloc::Default<1, 0> > m_requests;
public:
    // XP2 declaration 0x2053f80
    CultureAi_GreatWorks();
    // XP2 declaration 0x2054010
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2051800
    void ResetTurn();
    // XP2 declaration 0x2054050
    void DoTurnActivate();
    // XP2 declaration 0x2054060
    void ExecuteRequests();
    // XP2 declaration 0x2054130
    GameCore::FixedPoint GetGreatWorkValue(GameCore::GreatWorkListIndex index) const;
    // XP2 declaration 0x2053f40
    AutoVariableString toString() const;
    // XP2 declaration 0x2054d10
    virtual void Execute(const uint32 nThreadID);
private:
    // XP2 declaration 0x2055950
    void CalculateGreatWorkValues();
};

} // namespace GameCore::AI
