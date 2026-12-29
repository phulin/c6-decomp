#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cca0
void Instance::Initialize(const GameCore::Governor::Instance* pkGovernor, bool) {
    Fill(pkGovernor, &m_kConstants);
    Fill(pkGovernor, &m_kVariants, false);
    FillPromotions(pkGovernor);
}

// Linux XP2 RVA 0x276cd20
void Instance::Fill(const GameCore::Governor::Instance* pkGovernor, GameCore::Governor::Reflection::Variants1* pkData, bool) {
    pkData->m_iGovernorID = pkGovernor->GetID();
    pkData->m_eGovernorType = pkGovernor->GetType();
    pkData->m_sGovernorName = pkGovernor->GetName();
    pkData->m_AssignedCityID = pkGovernor->GetAssignedCityID();
    pkData->m_eOwningPlayer = pkGovernor->GetOwner();
    pkData->m_iTurnsOnSite = pkGovernor->GetTurnsOnSite(pkGovernor->GetAssignedCityID());
    pkData->m_iCulturalPressure = pkGovernor->GetIdentityPressure();
    pkData->m_bIsEstablished = pkGovernor->IsEstablished();
    pkData->m_bGovernCityState = pkGovernor->IsGovernCityState();
    pkData->m_bAssignToMajor = pkGovernor->CanAssignToMajorCiv();
    pkData->m_iNeutralizedTurns = pkGovernor->GetNeutralizedTurns();
    pkData->m_iTurnsToEstablish =
        GameCore::Player::Governors::Get(GameCore::Player::Manager::GetInstance().GetPlayer(pkGovernor->GetOwner()))
            .GetTurnsToEstablish(HashID(pkGovernor->GetDefinition()->GetTypeHash()));
}

// Linux XP2 RVA 0x276ce60
void Instance::FillPromotions(const GameCore::Governor::Instance* pkGovernor) {
    m_abHasPromotion.resize(pkGovernor->m_uiPromotionArraySize);
    for (uint i = 0; i < m_abHasPromotion.size(); ++i) m_abHasPromotion[i] = pkGovernor->m_abPromotionsEarned[i];
}

} // namespace GameCore::Cache::Governor

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

namespace GameCore::Cache::Governor {
Instance::Instance() = default;
}

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cf80
GameCore::Cache::City::Instance * Instance::GetAssignedCity() const {
    if (m_kVariants.m_AssignedCityID.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        auto& instance = GameCore::Cache::Player::Manager::GetInstance();
        auto& cities = instance.GetPlayer(m_kVariants.m_AssignedCityID.GetOwner()).GetCities();
        return cities.Find(m_kVariants.m_AssignedCityID.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x276cfe0
bool Instance::HasPromotion(GameCore::HashID ePromotionHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorPromotionTypes>(ePromotionHash);
    if (static_cast<int>(indexT) < m_abHasPromotion.size()) return m_abHasPromotion[static_cast<size_t>(indexT)];
    return false;
}

} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {

void Instance::Fill(const GameCore::Governor::Instance* pkGovernor, GameCore::Governor::Reflection::Constants1* pkData) {
    pkData->m_id = pkGovernor->GetID();
    pkData->m_eTypeIndex = pkGovernor->GetType();
    pkData->m_eOriginalOwner = pkGovernor->GetOwner();
}

} // namespace GameCore::Cache::Governor
