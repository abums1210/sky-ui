#pragma once

#include <vector>

class DispatchGuard {
    bool& flag;

public:
    explicit DispatchGuard(bool& activeFlag);
    ~DispatchGuard();
    DispatchGuard(const DispatchGuard&) = delete;
    DispatchGuard& operator=(const DispatchGuard&) = delete;
};

// Third-party callbacks may register additional callbacks or reenter the API.
// Snapshot dispatch makes new registrations visible on the next outer call.
template<class Function>
class CallbackRegistry;

template<class Ret, class... Params>
class CallbackRegistry<Ret(*)(Params...)> {
    std::vector<Ret(*)(Params...)> entries;
    bool dispatching = false;

public:
    void Add(Ret(*callback)(Params...));
    Ret Invoke(Params... args);
};
