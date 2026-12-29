#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "../Serialization/WordInput.hpp"

namespace {

struct Output final : Serialization::OStream {
    std::vector<uint> words;
    bool IsOpen() const override { return true; }
    size_t GetOffset() const override { return sizeof(uint) * words.size(); }
    void SetOffset(size_t) override { std::abort(); }
    int Write(const void* bytes, size_t size) override {
        assert(size == sizeof(uint));
        uint word;
        std::memcpy(&word, bytes, size);
        words.push_back(word);
        return 1;
    }
    int Write(const Platform::MemoryBuffer&) override { std::abort(); }
};

} // namespace

int main() {
    using namespace GameCore::AI::Control;
    Instance controller;
    controller.MarkForDestroy();
    Input in{2, 0xf0123456u, 1, 4, 1, 19, UINT32_MAX, 77};
    assert(&(in >> controller) == &in);
    assert(controller.GetRecruitPriority() == ControlPriority::CP_STRATEGIC_PRIORITY);
    assert(in.cursor == 4 && controller.ShouldDestroy());
    Output out;
    assert(&(out << controller) == &out);
    assert((out.words == std::vector<uint>{2, 0xf0123456u, 1, 4}));

    // A missing recruit priority resets the previous value without consuming the next word.
    in >> controller;
    assert(controller.GetRecruitPriority() == ControlPriority::CP_MEDIUM_PRIORITY);
    assert(in.cursor == 7 && controller.ShouldDestroy());
    out.words.clear();
    out << controller;
    assert((out.words == std::vector<uint>{2, 19, UINT32_MAX, 2}));
}
