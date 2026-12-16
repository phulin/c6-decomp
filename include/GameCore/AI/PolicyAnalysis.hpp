#pragma once

#include "AutoVariableString.hpp"
#include "Serialization/CultureAIStream.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "Platform/Job.hpp"

namespace GameCore::AI {

class PolicyAnalysis : public Platform::Job {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const PolicyAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, PolicyAnalysis&);
public:
    using Rows = ::Types::Vector<PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0>>;

    void Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a5f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    PolicyAnalysis();
    void Execute(const uint32_t threadId) override;
    GameCore::FixedPoint Value() const;
    GameCore::PolicyTypes Policy() const;
    ~PolicyAnalysis() override;
    GameCore::GovernmentSlotTypes SlotType() const;
    GameCore::AI::PolicyAnalysis & operator=(const GameCore::AI::PolicyAnalysis &);
    PolicyAnalysis(GameCore::AI::PolicyAnalysis &&);
    PolicyAnalysis(const GameCore::AI::PolicyAnalysis &);
private:
    GameCore::PolicyTypes m_policy;  // 0x28
    GameCore::GovernmentSlotTypes m_slotType;  // 0x2c
    bool m_darkAgePolicy;  // 0x30
    bool m_goldenAgePolicy;  // 0x31
    int m_minEraChronology;  // 0x34
    int m_maxEraChronology;  // 0x38
    const GameCore::Player::Instance * m_player;  // 0x40
    GameCore::FixedPoint m_value;  // 0x48
};

} // namespace GameCore::AI
