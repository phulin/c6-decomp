#pragma once
#include "GameCore/AI/Control/Contract.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/Contract.inl"
#include "FAutoArchive.hpp"
namespace GameCore::AI::Control {
inline IDType Contract::GetOwner() const { return m_owner.get(); }
}
namespace GameCore::AI::Control {
inline Contract::ContractProgress Contract::GetProgress() const { return m_status.get(); }
}
namespace GameCore::AI::Control {
inline FixedPoint Contract::GetPresentValue() const { return m_extraPresentValue.get(); }
}
namespace GameCore::AI::Control {
inline void Contract::SetPresentValue(FixedPoint value) { m_extraPresentValue = value; }
}
namespace GameCore::AI::Control {
inline void Contract::Claim(IDType owner) {
    m_status = ContractProgress::CP_CLAIMED;
    m_owner = owner;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress status) {
    m_status = status;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetEstimate(int estimate) {
    m_timeEstimate = estimate;
}
}
namespace GameCore::AI::Control {
inline void Contract::CompleteContract() {
    m_status = ContractProgress::CP_COMPLETED;
}
}
namespace GameCore::AI::Control {
inline FAutoArchive & Contract::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI::Control {
inline void Contract::SubmitContract() {
    m_status = ContractProgress::CP_SUBMITTED;
}
}
namespace GameCore::AI::Control {
inline void Contract::MarkContractAccepted() {
    m_status = ContractProgress::CP_ACCEPTED;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetTimeLimit(int limit) {
    m_timeLimit = limit;
}
}
inline int GameCore::AI::Control::Contract::GetPriority() const { return m_priority.get(); }
inline int GameCore::AI::Control::Contract::GetTimeLimit() const { return m_timeLimit.get(); }
inline int GameCore::AI::Control::Contract::TimeEstimate() const { return m_timeEstimate.get(); }
inline GameCore::PlayerTypes GameCore::AI::Control::Contract::GetPlayer() const { return m_player.get(); }
