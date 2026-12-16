#include "CallbackRegistry.h"
#include "TextLoader.h"
#include <algorithm>
#include <cstdint>
#include <type_traits>

DispatchGuard::DispatchGuard(bool& activeFlag) : flag(activeFlag) {
    flag = true;
}

DispatchGuard::~DispatchGuard() {
    flag = false;
}

template<class Ret, class... Params>
void CallbackRegistry<Ret(*)(Params...)>::Add(Ret(*callback)(Params...)) {
    if (!callback) {
        return;
    }
    if (std::find(entries.begin(), entries.end(), callback) == entries.end()) {
        entries.push_back(callback);
    }
}

template<class Ret, class... Params>
Ret CallbackRegistry<Ret(*)(Params...)>::Invoke(Params... args) {
    std::vector<Ret(*)(Params...)> snapshot;

    if (dispatching) {
        if constexpr (std::is_void_v<Ret>) {
            return;
        }
        else {
            return Ret{};
        }
    }

    snapshot = entries;
    DispatchGuard guard(dispatching);

    for (auto callback : snapshot) {
        if constexpr (std::is_void_v<Ret>) {
            callback(args...);
        }
        else {
            if (auto result = callback(args...)) {
                return result;
            }
        }
    }

    if constexpr (!std::is_void_v<Ret>) {
        return Ret{};
    }
}

template class CallbackRegistry<uint8_t(*)(uint32_t, int8_t, bool*, bool)>;
template class CallbackRegistry<plugin::char_t*(*)(uint32_t)>;
template class CallbackRegistry<void(*)(bool)>;
