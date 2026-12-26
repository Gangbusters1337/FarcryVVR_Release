#pragma once
#include "FarCry5Shutdown.h"
#include <memory>
#include <mutex>
#include <spdlog/spdlog.h>

namespace fc5::shutdown {
// Track the main swap-chain window across resets and replacement.
inline std::mutex guard;
inline Watch watch;

inline void track(HWND wnd) {
    std::lock_guard lock{guard};
    watch.track(wnd);
}
inline bool monitor(HWND wnd) {
    std::lock_guard lock{guard};
    if (watch.armed && !watch.destroyed && GetTickCount64() - watch.since >= grace_ms && IsWindow(watch.main))
        watch.cancel(); // WM_CLOSE may have been cancelled.
    return wnd && wnd == watch.main && !watch.armed && IsWindow(wnd);
}
inline void observe(HWND wnd, UINT msg, const std::shared_ptr<spdlog::logger>&) {
    std::lock_guard lock{guard};
    watch.observe(wnd, msg, GetTickCount64());
}
}
