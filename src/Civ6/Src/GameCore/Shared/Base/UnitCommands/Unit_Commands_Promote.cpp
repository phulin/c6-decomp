#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Promote.cpp.h"

#include <EASTL/fixed_vector.h>

namespace GameCore::Unit::Commands {

static const int CurrentVersion_GameCore_Unit_Commands_Promote = 1;

// Linux XP2 RVA 0x2d8fa50
bool Promote::ClassParameters::Read(const ::Data::TypedVariantMap& kParameters) {
    if (const auto* promotion = kParameters.FindVariant(0xc8b78a39u))
        ePromotion = static_cast<UnitPromotionTypes>(promotion->GetValue().m_iValue);
    return true;
}

// Linux XP2 RVA 0x2d8f9d0
bool Promote::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion_GameCore_Unit_Commands_Promote;
    saveTo << uiModifiers;
    Serialization::operator<<(saveTo, ePromotion);
    return true;
}

// Linux XP2 RVA 0x2d8fa10
bool Promote::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    Serialization::operator>>(loadFrom, ePromotion);
    return true;
}

// Linux XP2 RVA 0x2d8f910
void Promote::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8ff70
SharedParameters::InstanceRef Promote::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Promote.cpp"),
        182, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8fac0
bool Promote::CanStart(const GameCore::Unit::Instance* pkUnit,
                       const Command& kRequest,
                       bool,
                       ResultsType* pkResults) {
    const auto& experience = pkUnit->GetExperience();
    if (pkUnit->CanMove() && experience.CanPromote() && !pkUnit->HasPendingOperations()) {
        if (pkResults) {
            eastl::fixed_vector<int, 64, true, eastl::allocator> promotions;
            const auto& definitions = GameCore::Definitions::GetUnitPromotionDefinitions();
            for (auto it = definitions.begin(); it != definitions.end(); ++it) {
                const auto promotion = static_cast<GameCore::UnitPromotionTypes>((*it)->GetCollectionIndex());
                if (experience.CanEarnPromotion(promotion, false)) {
                    promotions.base_type::push_back(static_cast<int>(promotion));
                }
            }
            pkResults->SetVariant(0x315247e7u, &promotions.front(), promotions.size());
            return promotions.size() != 0;
        } else {
            const auto promotion = kRequest.pkParameters
                ? GetParameters(kRequest.pkParameters)->ePromotion
                : GameCore::UnitPromotionTypes::NO_PROMOTION;
            if (promotion != GameCore::UnitPromotionTypes::NO_PROMOTION) {
                if (experience.CanEarnPromotion(promotion, false)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d8fc70
bool Promote::GetResults(const GameCore::Unit::Instance* pkUnit,
                         const Command& kRequest,
                         bool,
                         ResultsType* pkResults) {
    const auto experience = pkUnit->GetExperience();
    if (pkResults) {
        eastl::fixed_vector<int, 64, true, eastl::allocator> promotions;
        const auto& definitions = GameCore::Definitions::GetUnitPromotionDefinitions();
        for (auto it = definitions.begin(); it != definitions.end(); ++it) {
            const auto promotion = static_cast<GameCore::UnitPromotionTypes>((*it)->GetCollectionIndex());
            if (experience.CanEarnPromotion(promotion, false)) {
                promotions.base_type::push_back(static_cast<int>(promotion));
            }
        }
        pkResults->SetVariant(0x315247e7u, &promotions.front(), promotions.size());
        return promotions.size() != 0;
    } else {
        const auto promotion = kRequest.pkParameters
            ? GetParameters(kRequest.pkParameters)->ePromotion
            : GameCore::UnitPromotionTypes::NO_PROMOTION;
        if (promotion != GameCore::UnitPromotionTypes::NO_PROMOTION) {
            if (experience.CanEarnPromotion(promotion, false)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d8fe30
void Promote::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    const auto promotion = GetParameters(kCommand.pkParameters)->ePromotion;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xfc7db95eu, GetHash()), pkUnit->GetComponentID(),
        static_cast<int>(promotion));
    pkUnit->EditExperience().Promote(promotion);
    if (!pkUnit->GetExperience().GetPromoteNoFinishMoves()) pkUnit->FinishMoves();
}

// Linux XP2 RVA 0x2d8fef0
bool Promote::MakeRequests(GameCore::UnitPromotionTypes ePromotionType, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::PROMOTE);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->ePromotion = ePromotionType;
    return true;
}

} // namespace GameCore::Unit::Commands
