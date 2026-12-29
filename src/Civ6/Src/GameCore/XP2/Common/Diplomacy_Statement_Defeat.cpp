#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/Defeat.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29192a0
void Defeat::Process(Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL &&
        Player::Manager::GetInstance().GetPlayer(GetToPlayer()).IsAI()) {
        const auto idSession = GetSessionID();
        Manager::AddStatement(idSession, MakeResponse(ResponseTypes::Type::NONE, SubTypes::Type::NONE));
        return;
    }
    Instance::Process(pkSession);
}

// Linux XP2 RVA 0x2919360
bool Defeat::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x2919370
bool Defeat::IsValid() const { return true; }

// Linux XP2 RVA 0x2919380
Instance* Defeat::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_Defeat.cpp"),
        75, 51, 0) Defeat(eStatementTypeID);
}

// Linux XP2 RVA 0x29194a0
void Defeat::Register() { Manager::Register(Types::Type::DEFEAT, &Defeat::Create); }

// Linux XP2 RVA 0x2919330
bool Defeat::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("DEFEAT", kMessage, kSummary);
}

} // namespace GameCore::Diplomacy::Statement
