#include "GameCore/City/BuildingName.hpp"

#include <stdexcept>
#include <utility>

using GameCore::City::BuildingName;

int main() {
    static_assert(sizeof(BuildingName) == 0x88);
    std::weak_ptr<char> lifetime;
    {
        BuildingName original;
        auto& text = original.m_sNameLocString;
        if (text.base.buffer || text.language || !text.forms.empty() || !text.arguments.empty())
            throw std::runtime_error("default building name");
        original.m_eBuilding = static_cast<GameCore::BuildingTypes>(23);
        text.base.buffer = std::make_shared<char>('B');
        text.base.bufferLength = 1;
        lifetime = text.base.buffer;
        text.arguments.emplace_back().name = "building";
        text.forms.emplace_back().parameters.emplace_back().bindings[1].argument =
            std::make_shared<Localization::ParameterArgument>();

        BuildingName copy(original);
        auto& copied = copy.m_sNameLocString;
        if (copy.m_eBuilding != original.m_eBuilding || copied.base.buffer != text.base.buffer ||
            copied.forms.at(0).parameters.at(0).bindings[1].argument !=
                text.forms[0].parameters[0].bindings[1].argument)
            throw std::runtime_error("copy construction must share backing owners");
        copied.arguments.at(0).name.clear();
        if (text.arguments[0].name != "building")
            throw std::runtime_error("argument vector alias");

        BuildingName moved(std::move(copy));
        if (copied.base.buffer || moved.m_sNameLocString.base.buffer != text.base.buffer ||
            moved.m_eBuilding != original.m_eBuilding)
            throw std::runtime_error("move construction");
        BuildingName assigned;
        if (&(assigned = original) != &assigned || assigned.m_eBuilding != original.m_eBuilding ||
            assigned.m_sNameLocString.arguments.at(0).name != "building")
            throw std::runtime_error("copy assignment");
        if (&(copy = std::move(assigned)) != &copy || copy.m_eBuilding != original.m_eBuilding ||
            copied.arguments.at(0).name != "building" ||
            assigned.m_sNameLocString.base.buffer != text.base.buffer ||
            assigned.m_sNameLocString.arguments.at(0).name != "building")
            throw std::runtime_error("rvalue assignment must retain source text");
    }
    if (!lifetime.expired()) throw std::runtime_error("building string owner leaked");
}

// XP2 test 0x28634a0 BuildingName::toString
