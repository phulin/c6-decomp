#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/ArgumentFunctions.cpp.h"

// The functions a modifier argument can name. Each registers itself on startup.
namespace {

using GameEffects::ArgumentNumeric;
using GameEffects::ArgumentString;
using GameEffects::ModifierObjectReference;

class ScaleByGameSpeedFunction : public GameEffects::ArgumentFunction {
public:
    // Linux XP2 RVA 0x23f8ba0
    const char* GetTypeName() const override { return "ScaleByGameSpeed"; }

    // Linux XP2 RVA 0x23f8bb0
    bool DependsOnOwner() const override { return false; }

    // Linux XP2 RVA 0x23f8bc0
    bool Apply(const ArgumentNumeric& input, const ArgumentString&, const ArgumentString&, ArgumentNumeric& output,
               const ModifierObjectReference&) const override {
        output = GameCore::Rules::Economic::Get().AdjustForGameSpeed(input);
        return true;
    }
};

class ScaleByHandicapFunction : public GameEffects::ArgumentFunction {
public:
    // Linux XP2 RVA 0x23f8c40
    const char* GetTypeName() const override { return "ScaleByHandicap"; }

    // Linux XP2 RVA 0x23f8c50
    bool DependsOnOwner() const override { return true; }

    // Linux XP2 RVA 0x23f8c60
    bool Apply(const ArgumentNumeric& input, const ArgumentString& extra, const ArgumentString&, ArgumentNumeric& output,
               const ModifierObjectReference&) const override {
        if (!extra.empty()) {
            ArgumentNumeric offset = 0;
            if (GameEffects::ArgumentProcessor::Parse(extra, offset)) output = input - offset;
        }
        output *= 2;
        return true;
    }
};

class LinearScaleFromDefaultHandicap : public GameEffects::ArgumentFunction {
public:
    // Linux XP2 RVA 0x23f8d20
    const char* GetTypeName() const override { return "LinearScaleFromDefaultHandicap"; }

    // Linux XP2 RVA 0x23f8d30
    bool DependsOnOwner() const override { return true; }

    // Linux XP2 RVA 0x23f8d40
    bool Apply(const ArgumentNumeric& input, const ArgumentString& extra, const ArgumentString& secondExtra, ArgumentNumeric& output,
               const ModifierObjectReference& owner) const override {
        if (!extra.empty() && owner) {
            ArgumentNumeric scale = 0;
            ArgumentNumeric steps = 0;
            auto* player = owner->QueryInterface<GameEffects::IPlayerInterface>();
            int defaultHandicap = 2;
            if (!secondExtra.empty())
                defaultHandicap = static_cast<int>(GameCore::Types::GetIndex(
                    static_cast<GameCore::HandicapTypes>(GameCore::Utilities::MakeHash(secondExtra.c_str()))));
            if (player) steps = static_cast<int>(player->GetPlayer()->GetHandicap()) - defaultHandicap;
            GameEffects::ArgumentProcessor::Parse(extra, scale);
            output = input + scale * steps;
        }
        return true;
    }
};

class SetValueAboveDifficulty : public GameEffects::ArgumentFunction {
public:
    // Linux XP2 RVA 0x23f8e90
    const char* GetTypeName() const override { return "SetValueAboveDifficulty"; }

    // Linux XP2 RVA 0x23f8ea0
    bool DependsOnOwner() const override { return true; }

    // Linux XP2 RVA 0x23f8eb0
    bool Apply(const ArgumentNumeric& input, const ArgumentString& extra, const ArgumentString&, ArgumentNumeric& output,
               const ModifierObjectReference& owner) const override {
        if (!extra.empty() && owner) {
            const auto* difficulty =
                GameCore::Definitions::GetDifficultyDefinitions().Find(GameCore::Utilities::MakeHash(extra.c_str()));
            if (difficulty) {
                auto* player = owner->QueryInterface<GameEffects::IPlayerInterface>();
                if (player && static_cast<int>(player->GetPlayer()->GetHandicap()) >= static_cast<int>(difficulty->GetCollectionIndex()))
                    output = input;
                else
                    output = 0;
            }
        }
        return true;
    }
};

ScaleByGameSpeedFunction gs;
ScaleByHandicapFunction s;
LinearScaleFromDefaultHandicap ls;
SetValueAboveDifficulty sv;

} // namespace
