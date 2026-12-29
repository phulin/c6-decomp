#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_TooltippedTrackedValue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371890
void TooltippedTrackedValue::UpdateTrackedValue(TrackedValue & value, GameCore::FixedPoint change) {
    if (change == GameCore::FixedPoint(0)) return;
    auto total = value.DeleteSteps(m_StringHash, false);
    total += change;
    value.AddStep(total, m_StringHash, m_Priority, m_String.c_str(), total.AsFloat());
}

// Linux XP2 RVA 0x2371690
bool TooltippedTrackedValue::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Divisor = args.GetNumericValue("Divisor", 1).AsInt();
    m_Priority = args.GetNumericValue("Priority", 0).AsInt();
    m_String = args.GetStringValue("Tooltip", "");
    m_StringHash = GameCore::Utilities::MakeHash(m_String.c_str());
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

GameCore::FixedPoint TooltippedTrackedValue::GetChangeAmount() {
    if (!m_Divisor) m_Divisor = 1;
    return GameCore::FixedPoint(m_Amount / m_Divisor);
}

} // namespace GameEffects::Effects
