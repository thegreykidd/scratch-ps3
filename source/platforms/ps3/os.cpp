#include <os.hpp>

namespace OS {
bool toExit = false;
bool loadedSettings = false;
std::string *customProjectsPath = nullptr;
}

bool OS::init() {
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
    return "/dev_hdd0/scratch-ps3/";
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
    (void)out;
    return false;
}
