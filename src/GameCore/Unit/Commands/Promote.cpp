#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Commands/Promote.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotion.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/FieldStreams.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Promote.cpp.h"

#include <EASTL/fixed_vector.h>

namespace GameCore::Unit::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d8f990
GameCore::Unit::Commands::Promote * Promote::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.cpp",
        24, 51, 0) Promote();
}

// Linux XP2 RVA 0x2d8fa50
bool Promote::ClassParameters::Read(const ::Data::TypedVariantMap& kParameters) {
    if (const auto* promotion = kParameters.FindVariant(0xc8b78a39u))
        ePromotion = static_cast<UnitPromotionTypes>(promotion->GetValue().m_iValue);
    return true;
}

// Linux XP2 RVA 0x2d8f9d0
bool Promote::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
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

// Linux XP2 RVA 0x2d8faa0
Promote::Promote() {
    m_uiCommandTypeHash = Types::PROMOTE;
}

// Linux XP2 RVA 0x2d8ff70
SharedParameters::InstanceRef Promote::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.cpp",
        182, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8fa80
GameCore::UnitCommandTypes Promote::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::PROMOTE);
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

// Linux XP2 RVA 0x2d90170
Promote::ClassParameters* Promote::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d900c0
const Promote::ClassParameters* Promote::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
