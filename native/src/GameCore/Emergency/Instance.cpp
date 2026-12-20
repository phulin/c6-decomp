#include "GameCore/Emergency/Instance.hpp"

// Linux XP2 RVA 0x208e950
bool GameCore::Emergency::Instance::IsComplete() const {
    return bComplete;
}

// Linux XP2 RVA 0x2c4f5c0
bool GameCore::Emergency::Instance::IsExpired() const {
    return bExpired;
}

// Linux XP2 RVA 0x206dd50
GameCore::PlayerTypes GameCore::Emergency::Instance::GetTarget() const { return eTarget; }

// Linux XP2 RVA 0x208e960
GameCore::EmergencyTypes GameCore::Emergency::Instance::GetType() const { return eEmergencyType; }

// Linux XP2 RVA 0x2939630
int GameCore::Emergency::Instance::GetStartingTurn() const { return iStartingTurn; }

// Linux XP2 RVA 0x2c4f800
int GameCore::Emergency::Instance::GetEndingTurn() const { return iEndingTurn; }
