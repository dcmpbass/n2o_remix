#include "host_executable_identity.h"
#include "psx_sha256_file.h"
#include <array>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <vector>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include "psx_sha256.h"
#include <cerrno>
#include <fcntl.h>
#include <libproc.h>
#include <mach-o/dyld.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace {
bool image_digest(uint8_t out[32]) {
#if defined(_WIN32)
    // Windows keeps an executing image mapped against in-place writes. Ask
    // the loader for that image, independent of shortcuts and caller cwd.
    std::vector<wchar_t> path(512);
    for (;;) {
        const DWORD n=GetModuleFileNameW(nullptr,path.data(),static_cast<DWORD>(path.size()));
        if (!n) return false;
        if (n<path.size())
            return psx_sha256_file(std::filesystem::path(std::wstring(path.data(),n)),out)==PsxFileHashResult::Ok;
        if (path.size()>=32768) return false;
        path.resize(path.size()*2);
    }
#elif defined(__linux__)
    // Open this procfs anchor directly: resolving its symlink to a pathname
    // would hash a replacement if the executable was renamed/unlinked.
    return psx_sha256_file(std::filesystem::path("/proc/self/exe"),out)==PsxFileHashResult::Ok;
#elif defined(__APPLE__)
    // Ask the kernel which vnode backs the main image's mapped header, open
    // that path and require the same device/inode, then hash through the open
    // descriptor: a rename or replacement after the check cannot be hashed.
    struct proc_regionwithpathinfo region{};
    const auto header=reinterpret_cast<uint64_t>(_dyld_get_image_header(0));
    if (!header||proc_pidinfo(getpid(),PROC_PIDREGIONPATHINFO,header,&region,sizeof region)!=
        static_cast<int>(sizeof region)||!region.prp_vip.vip_path[0]) return false;
    const int fd=open(region.prp_vip.vip_path,O_RDONLY|O_CLOEXEC);
    if (fd<0) return false;
    struct stat st{};
    const vinfo_stat &vs=region.prp_vip.vip_vi.vi_stat;
    bool ok=fstat(fd,&st)==0&&S_ISREG(st.st_mode)&&
        static_cast<uint32_t>(st.st_dev)==vs.vst_dev&&static_cast<uint64_t>(st.st_ino)==vs.vst_ino;
    if (ok) {
        psx_sha256_ctx sha;psx_sha256_init(&sha);
        std::vector<uint8_t> buffer(1024*1024);
        for (;;) {
            const ssize_t got=read(fd,buffer.data(),buffer.size());
            if (got<0&&errno==EINTR) continue;
            if (got<0) { ok=false; break; }
            if (!got) break;
            psx_sha256_update(&sha,buffer.data(),static_cast<size_t>(got));
        }
        if (ok) psx_sha256_final(&sha,out);
    }
    close(fd);
    return ok;
#else
    // No verified image anchor has been qualified here. Keep the portable
    // build functional, but never substitute a guessed argv/cwd identity.
    (void)out;
    return false;
#endif
}
}

extern "C" int psx_running_executable_sha256(uint8_t out[32]) {
    if (!out) return 0;
    static std::once_flag once;
    static std::array<uint8_t,32> digest{};
    static bool valid=false;
    try {
        std::call_once(once,[] {
            try { valid=image_digest(digest.data()); }
            catch (...) { valid=false; }
        });
    } catch (...) { return 0; }
    if (!valid) return 0;
    std::memcpy(out,digest.data(),digest.size());
    return 1;
}
