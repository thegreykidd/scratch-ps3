#include <os.hpp>
#include <malloc.h>
#include <sys/stat.h>
#include <cerrno>

namespace OS {
bool toExit = false;
bool loadedSettings = false;
std::string *customProjectsPath = nullptr;
}

bool OS::init() {
    const std::string folder = getScratchFolderLocation();
    if (mkdir(folder.c_str(), 0777) != 0 && errno != EEXIST) {
        return false;
    }
    // __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED
    return true;
}

void OS::deinit() {}

std::string OS::getPlatform() {
    return "PS3";
}

bool OS::isEnhancedPlatform() {
    return false;
}

std::string OS::getFilesystemRootPrefix() {
    return "/dev_hdd0/";
}

std::string OS::getConfigFolderLocation() {
    return getScratchFolderLocation();
}

std::string OS::getScratchFolderLocation() {
    const std::string custom = getCustomScratchFolderLocation();
    if (!custom.empty()) return custom;
    return "/dev_hdd0/game/SEPS30001/";
}

std::string OS::getRomFSLocation() {
#ifdef USE_BUNDLE
    return "";
#endif
    return "/app_home/romfs/";
}

bool OS::isOnline() {
    return false;
}

bool OS::initWifi() {
    return true;
}

void OS::deInitWifi() {}

std::string OS::getUsername() {
    return "Player";
}

bool OS::getMemoryStats(MemoryStats &out) {
    struct mallinfo info = mallinfo();
    out.processBytes = static_cast<size_t>(info.uordblks);
    out.availableBytes = static_cast<size_t>(info.fordblks);
    out.totalBytes = out.processBytes + out.availableBytes;
    out.largestFreeBlock = static_cast<size_t>(info.fordblks);
    return true;
}
