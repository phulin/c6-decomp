#pragma once

#include <functional>
#include <utility>

namespace fastdelegate {

namespace detail { class GenericClass; }

// XP2 DWARF 0x070b65fe and 0x070b6368.
class DelegateMemento {
    using GenericMemFuncType = void (detail::GenericClass::*)();
    detail::GenericClass* m_pthis;
    GenericMemFuncType m_pFunction;
};

namespace detail {
template<class GenericMemFunc, class StaticFuncPtr, class UnvoidStaticFuncPtr>
class ClosurePtr : public DelegateMemento {};

template<class RetType, class... Params>
using DelegateClosure = ClosurePtr<RetType (GenericClass::*)(Params...),
                                   RetType (*)(Params...), RetType (*)(Params...)>;
}

template<class Param1, class RetType>
class FastDelegate1 {
    using StaticFunction = RetType (*)(Param1);
    using BoundFunction = RetType (*)(const void*, Param1);
    StaticFunction function_ = nullptr;
    const void* context_ = nullptr;
    BoundFunction invoke_ = nullptr;

public:
    FastDelegate1() = default;
    FastDelegate1(StaticFunction function) : function_(function) {}

    // Borrow the receiver. Keep the invocation typed without converting a
    // member function pointer to a free function pointer.
    template<auto Function, class Receiver>
    static FastDelegate1 Bind(const Receiver& receiver) {
        FastDelegate1 delegate;
        delegate.context_ = &receiver;
        delegate.invoke_ = [](const void* context, Param1 arg) -> RetType {
            return std::invoke(Function, *static_cast<const Receiver*>(context), std::forward<Param1>(arg));
        };
        return delegate;
    }

    RetType operator()(Param1 arg) const {
        if (function_) return function_(std::forward<Param1>(arg));
        if (!invoke_) throw std::bad_function_call();
        return invoke_(context_, std::forward<Param1>(arg));
    }
};

template<class Param1, class Param2, class RetType>
class FastDelegate2 {
    detail::DelegateClosure<RetType, Param1, Param2> m_Closure;
};

template<class Param1, class Param2, class Param3, class Param4, class RetType>
class FastDelegate4 {
    detail::DelegateClosure<RetType, Param1, Param2, Param3, Param4> m_Closure;
};

template<class Param1, class Param2, class Param3, class Param4, class Param5, class RetType>
class FastDelegate5 {
    detail::DelegateClosure<RetType, Param1, Param2, Param3, Param4, Param5> m_Closure;
};

} // namespace fastdelegate
