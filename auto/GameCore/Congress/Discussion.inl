#pragma once
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Congress/Discussion.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
namespace GameCore::Congress {
inline bool Discussion::IsDiscussionAvailable(DiscussionTypes type) const {
    return std::find(vPossibleDiscussions.begin(), vPossibleDiscussions.end(), type) != vPossibleDiscussions.end();
}
}
namespace GameCore::Congress {
inline CongressPolicyTypes Discussion::GetPolicyType() const { return CongressPolicyTypes::DISCUSSION; }
}
namespace GameCore::Congress {
inline void Discussion::LogOptionsChosen(Interfaces::ILogFile1*, PlayerTypes, int, int) {}
}
