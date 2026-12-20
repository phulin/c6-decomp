#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerNukeLover : public SimpleRequirement {
public:
    PlayerNukeLover();
    ~PlayerNukeLover() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo& info);
private:
    bool OnInitialize(const RequirementParameters& parameters) override;
    RequirementState Test() override;
    void OnTurnStarted(const GameEffects::PlayerReference player);

    int m_iUsedNukeValue;  // 0x88
    int m_iBuiltNukeValue;  // 0x8c
    int m_iTotalScoreThreshold;  // 0x90
    bool m_bBelowThreshold;  // 0x94
    GameCore::Message::Handle m_OnTurnStartedHandle;  // 0x98
};

} // namespace GameEffects::Requirements
