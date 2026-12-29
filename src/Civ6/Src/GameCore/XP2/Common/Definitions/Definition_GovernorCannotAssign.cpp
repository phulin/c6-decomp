#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.parts/GovernorCannotAssign.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c590
const char * GovernorCannotAssign::GetTypeName() const {
    return m_GovernorType.c_str();
}

GameCore::Definition::GovernorCannotAssign * GovernorCannotAssignCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236c00
    auto* row = new GovernorCannotAssign();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCannotAssign(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fb740
void GovernorCannotAssign::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
        m_GovernorTypeHash = GameCore::Utilities::MakeHash(governorType);
    } else {
        m_GovernorType.Empty();
        m_GovernorTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fb820
const char * GovernorCannotAssignCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorsCannotAssign";
}

// Linux XP2 RVA 0x21fb830
const char * GovernorCannotAssignCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CannotAssign, GovernorType FROM GovernorsCannotAssign ORDER BY rowid";
}

} // namespace GameCore::Definition
