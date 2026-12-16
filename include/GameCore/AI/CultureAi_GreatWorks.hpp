#pragma once

#include "AutoVariableString.hpp"
#include "Platform/Job.hpp"
#include "Serialization/CultureAIStream.hpp"
#include "XP2/Types.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "FixedPointT.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class CultureAi_GreatWorks : public Platform::Job {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const CultureAi_GreatWorks&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, CultureAi_GreatWorks&);
    friend struct CultureLifetimeTest;
public:
    // XP2 declaration 0x203de40
    GameCore::AI::CultureAi_GreatWorks & operator=(const GameCore::AI::CultureAi_GreatWorks &);
    ~CultureAi_GreatWorks() override;
    // XP2 declaration 0x2046d00
    GameCore::AI::CultureAi_GreatWorks & operator=(GameCore::AI::CultureAi_GreatWorks &&);
    void ResetTurn();
    // XP2 declaration 0x2053f40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CultureAi_GreatWorks();
    void Initialize(GameCore::Player::Instance * player);
    void DoTurnActivate();
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& workingGreatWorkValues();
    // XP2 declaration 0x2054060
    void ExecuteRequests();
    FixedPointT<8> GetGreatWorkValue(GameCore::GreatWorkListIndex index) const;
    // XP2 declaration 0x2054d10
    void Execute(const uint32_t nThreadID) override;
private:
    // XP2 declaration 0x2055950
    void CalculateGreatWorkValues();
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // 0x28
    bool m_doneOffTurn;  // 0x30
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>> m_greatWorkValues;  // 0x38
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>> m_workingGreatWorkValues;  // 0x50
    ::Types::Vector<GameCore::Player::Operations::Request, ::Types::LinearAlloc::Default<1, 0>> m_requests;  // 0x68
};

} // namespace GameCore::AI
