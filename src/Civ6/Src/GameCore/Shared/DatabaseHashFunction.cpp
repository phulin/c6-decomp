#include "Civ6/Src/GameCore/Shared/DatabaseHashFunction.h"
#include "Reconstruction/src/Database/IDatabaseFunctionContext1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::Serializer {

// Linux XP2 RVA 0x2d32240
void DatabaseHashFunction::Execute(Database::IDatabaseFunctionContext1* context) {
    if (context->GetArgumentCount() == 1) {
        switch (context->GetArgumentType(0)) {
        case Database::ColumnTypes::COLTYPE_TEXT: {
            const int hash = Utilities::MakeHash(context->GetText(0));
            context->SetResult(hash);
            return;
        }
        case Database::ColumnTypes::COLTYPE_NULL:
            context->SetNULLResult();
            return;
        default:
            break;
        }
    }
    context->SetErrorResult("Invalid Argument(s).");
}

DatabaseHashFunction::DatabaseHashFunction() = default;
}

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
